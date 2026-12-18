"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math
from enum import StrEnum

from opendbc.car import Bus, structs
from opendbc.can.parser import CANParser
from opendbc.car.common.conversions import Conversions as CV
from opendbc.car.rivian.values import DBC
from opendbc.safety import ALTERNATIVE_EXPERIENCE
from opendbc.sunnypilot.car.rivian.acc_fault_recorder import AccFaultRecorder
from opendbc.sunnypilot.car.rivian.values import RivianFlagsSP

ButtonType = structs.CarState.ButtonEvent.Type

MAX_SET_SPEED = 85 * CV.MPH_TO_MS
MIN_SET_SPEED = 20 * CV.MPH_TO_MS

# Stalk up-taps, counted in update_stalk_controls calls (100 Hz): a second tap within 0.6 s is a double tap,
# and a re-press within 0.1 s is contact bounce, not a tap.
DOUBLE_TAP_FRAMES = 60
TAP_DEBOUNCE_FRAMES = 10

# Maps the physical scroll direction onto the personality axis. Asserted from logs;
# flip this one constant if on-vehicle test shows the toggle stepping the wrong way.
RIVIAN_DIRECTION_SIGN: int = -1


class CarStateExt:
  def __init__(self, CP: structs.CarParams, CP_SP: structs.CarParamsSP):
    self.CP = CP
    self.CP_SP = CP_SP

    self.set_speed = 10
    self.increase_button = False
    self.decrease_button = False
    self.distance_button: int | None = None  # None until the first scroll counter value is seen
    self.increase_counter = 0
    self.decrease_counter = 0
    self.vdm_user_adas_request = 0
    self._lkas_pending = False
    self._lkas_pending_suppressed = False
    self._frames_since_tap = DOUBLE_TAP_FRAMES + 1
    self._double_tap_armed = False
    self.acc_fault_recorder = AccFaultRecorder()
    # lazy openpilot import: opendbc must stay importable standalone (safety test suite)
    from openpilot.common.params import Params

    params = Params()
    self._resume_enabled: bool = params.get_bool("RivianResumeEnabled")
    self.last_active_set_speed: float | None = None
    self._prev_cruise_enabled: bool = False
    self._resume_eligible: bool = False
    self._resume_acc_counter: int = 0
    self._prev_stalk_down2: bool = False
    self._prev_stalk_down: bool = False
    self._frames_since_acc_on: int = 0

    # A short press acts on release, so holding the button no longer also nudges the speed by one.
    self._increase_long_pressed: bool = False
    self._decrease_long_pressed: bool = False
    # Shifts the grid a long press snaps to, so it can land on the numbers the driver actually wants.
    self.cruise_button_offset = max(0, min(6, params.get("RivianCruiseButtonOffset", return_default=True)))

    # What the driver actually sees on the speedometer, mirrored from speed_renderer.py, so the set
    # speed can be snapped to that number rather than to the dash cluster's own.
    self._params = params
    self._speed_pref_counter = 0
    # the comma 4 speedometer always shows the cluster speed, whatever Always Display True Speed says
    try:
      from openpilot.common.hardware import HARDWARE
      self._shows_true_speed_setting = HARDWARE.get_device_type() != "mici"
    except ImportError:  # opendbc on its own (its test suite): no device to ask
      self._shows_true_speed_setting = True
    self._refresh_speed_prefs()

  def _refresh_speed_prefs(self) -> None:
    self._true_v_ego_ui = self._shows_true_speed_setting and self._params.get_bool("TrueVEgoUI")
    self._live_speed_correction = self._params.get_bool("SPLiveSpeedCorrectionEnabled")
    raw_spd = self._params.get("SPCruiseSpeedOffset", return_default=True)
    self.cruise_speed_offset_ms = max(-5, min(5, raw_spd)) * CV.KPH_TO_MS

  def _display_reference_speed(self, ret: structs.CarState) -> float:
    # The number on the speedometer (see speed_renderer.py), which is what the driver is aiming at.
    if not self._true_v_ego_ui:
      return ret.vEgoCluster
    if self._live_speed_correction:
      return max(0.0, ret.vEgo - self.cruise_speed_offset_ms)
    return ret.vEgo

  @staticmethod
  def _stalk_samples(cp: CANParser) -> list[int]:
    """Every VDM_UserAdasRequest value received this cycle, oldest first.

    card.py drains the CAN socket and hands the whole batch to CI.update() in one call, so
    cp.vl latches only the LAST value per address. A stalk transition that begins and ends
    inside one drained batch is therefore invisible to cp.vl -- the class of bug that hid
    UP_2 presses. cp.vl_all keeps every sample in the batch, so edges cannot be swallowed
    no matter how many messages the device coalesces under load.

    Use this for EDGE detection only. Level/hold logic (the resume counter) must keep
    reading cp.vl, which is the current state -- see update_longitudinal_upgrade.

    Returns [] when no frame arrived this cycle, which correctly means "no transition".

    Two traps, both silent:
      - cp.vl_all is a plain dict and VDM_AdasSts is registered LAZILY (both Rivian parser
        factories pass an empty message list), so this KeyErrors unless a cp.vl read for the
        same message happened first. carstate.py reads cp.vl["VDM_AdasSts"] and then
        cp.vl_all["VDM_AdasSts"] before calling CarStateExt.update(), so registration is
        already guaranteed by the time we get here. Deliberately not adding a static parser
        entry: declaring a frequency changes can_valid/timeout behaviour, and canValid is
        safety-relevant.
      - cp.vl_all[msg] is a defaultdict(list), so a MISSPELLED signal name returns [] rather
        than raising -- it would look like "no stalk activity, ever" and pass every test.
    """
    return [int(v) for v in cp.vl_all["VDM_AdasSts"]["VDM_UserAdasRequest"]]

  def update_stalk_controls(self, ret: structs.CarState, can_parsers: dict[StrEnum, CANParser]) -> list:
    cp = can_parsers[Bus.pt]

    button_events = []

    # Every sample in this cycle's batch, not just the last one cp.vl would expose.
    # All of the logic below is edge detection against self.vdm_user_adas_request, so it
    # must run once per sample or a transition inside the batch is lost.
    self._frames_since_tap += 1
    for vdm in self._stalk_samples(cp):
      # Resolve an UP_1 tap one frame later, once it is clear the stalk is not on its way to UP_2.
      # A single tap sends lkas, which only ever turns MADS lateral on; a second tap within
      # DOUBLE_TAP_FRAMES turns it off the way a push to UP_2 does (altButton2, see _up_tap).
      if self._lkas_pending:
        if vdm != 2:
          button_events += self._up_tap(self._lkas_pending_suppressed)
        self._lkas_pending = False

      # UP_1 rising edge (from IDLE or DOWN only, not from UP_2 release).
      # In DISENGAGE mode with ACC active, the tap still counts toward a double tap but sends no lkas:
      # UP_1 cancels Rivian ACC natively, and the panda only counts UP_1 as the MADS button while ACC
      # is off (rivian.h), so enabling lateral here would leave openpilot and the panda out of step.
      # The brake mode comes from alternativeExperience, which card sets after this object is built.
      disengage_on_brake = bool(self.CP.alternativeExperience & ALTERNATIVE_EXPERIENCE.MADS_DISENGAGE_LATERAL_ON_BRAKE)
      if vdm == 1 and self.vdm_user_adas_request not in (1, 2):
        self._lkas_pending = True
        self._lkas_pending_suppressed = disengage_on_brake and ret.cruiseState.enabled

      # A full pull to UP_2 already turns MADS off and counts as the first tap, so an up-tap soon after it is
      # released does not turn MADS back on (the window runs from the release). A stalk down between two taps
      # means they are not a double tap.
      if vdm == 2:
        self._double_tap_armed = True
        self._frames_since_tap = 0
      elif vdm in (3, 4):
        self._double_tap_armed = False

      # Signal UP_2 state via altButton2 so car_specific.py can fire lkasDisable
      # and suppress pcmEnable. UP_2 disengages ACC; without this, MADS can persist
      # in Mode B (lateral only) after ACC cancels.
      if vdm == 2 and self.vdm_user_adas_request != 2:
        button_events.append(structs.CarState.ButtonEvent(pressed=True, type=ButtonType.altButton2))
      elif vdm != 2 and self.vdm_user_adas_request == 2:
        button_events.append(structs.CarState.ButtonEvent(pressed=False, type=ButtonType.altButton2))

      self.vdm_user_adas_request = vdm

    return button_events

  def _up_tap(self, suppressed: bool) -> list:
    if self._frames_since_tap <= TAP_DEBOUNCE_FRAMES:
      return []
    double = self._double_tap_armed and self._frames_since_tap <= DOUBLE_TAP_FRAMES
    self._double_tap_armed = not double
    self._frames_since_tap = 0
    if double:
      # the UP_2 press car_specific.py turns into lkasDisable, released in the same frame so its
      # "UP_2 held" pcmEnable block does not stick (car.capnp has no spare button type for this)
      return [structs.CarState.ButtonEvent(pressed=True, type=ButtonType.altButton2),
              structs.CarState.ButtonEvent(pressed=False, type=ButtonType.altButton2)]
    return [] if suppressed else [structs.CarState.ButtonEvent(pressed=True, type=ButtonType.lkas)]

  def update_longitudinal_upgrade(self, ret: structs.CarState, can_parsers: dict[StrEnum, CANParser]) -> list:
    cp_park = can_parsers[Bus.alt]
    cp_adas = can_parsers[Bus.adas]
    cp = can_parsers[Bus.pt]
    button_events = []

    prev_increase_button = self.increase_button
    prev_decrease_button = self.decrease_button

    if self.CP.openpilotLongitudinalControl:
      # distance scroll wheel
      #
      # RightButton_Scroll is a bidirectional 8-bit rotary counter (mod 256), NOT a
      # press/release signal. 255 is an ordinary mid-stream value, so the old `!= 255`
      # guard was not skipping an "unconnected" sentinel -- it silently dropped every
      # scroll event that happened to land on 255, once per wrap of the counter.
      right_scroll = int(cp_park.vl["WheelButtons_Fwd"]["RightButton_Scroll"])
      if self.distance_button is None:
        # Seed only: the first value carries no delta, so it must not emit an event.
        self.distance_button = right_scroll
      elif self.distance_button != right_scroll:
        # Signed delta across the mod-256 wrap, in [-128, 127]. A one-detent 255 -> 0 step
        # is +1 here, not -255, and 0 -> 255 is -1, not +255.
        delta = ((right_scroll - self.distance_button + 128) % 256) - 128
        # Direction rides on ButtonEvent.pressed so the consumer needs no second signal:
        #   pressed=True  -> one step toward more aggressive
        #   pressed=False -> one step toward more relaxed
        pressed = (RIVIAN_DIRECTION_SIGN * (1 if delta > 0 else -1)) > 0
        button_events.append(structs.CarState.ButtonEvent(pressed=pressed, type=ButtonType.gapAdjustCruise))
        self.distance_button = right_scroll

      # button logic for set-speed
      self.increase_button = cp_park.vl["WheelButtons_Fwd"]["RightButton_RightClick"] == 2
      self.decrease_button = cp_park.vl["WheelButtons_Fwd"]["RightButton_LeftClick"] == 2

      # pick up a display preference changed while parked without needing a new drive
      self._speed_pref_counter += 1
      if self._speed_pref_counter >= 100:  # ~1 s at the 100 Hz car loop
        self._speed_pref_counter = 0
        self._refresh_speed_prefs()

      self.increase_counter = self.increase_counter + 1 if self.increase_button else 0
      self.decrease_counter = self.decrease_counter + 1 if self.decrease_button else 0

      metric = cp_adas.vl["Cluster"]["Cluster_Unit"] == 0
      conversion = CV.KPH_TO_MS if metric else CV.MPH_TO_MS
      long_press_step = 10.0 if metric else 5.0
      set_speed_converted = self.set_speed * (CV.MS_TO_KPH if metric else CV.MS_TO_MPH)

      offset = self.cruise_button_offset
      if self.increase_button:
        if self.increase_counter % 66 == 0:
          self._increase_long_pressed = True
          self.set_speed = (int(math.ceil((set_speed_converted + 1 - offset) / long_press_step)) * long_press_step + offset) * conversion
      elif prev_increase_button:
        # trailing edge: a press that never became a long press is the single-step press
        if not self._increase_long_pressed:
          self.set_speed += conversion
        self._increase_long_pressed = False

      if self.decrease_button:
        if self.decrease_counter % 66 == 0:
          self._decrease_long_pressed = True
          self.set_speed = (int(math.floor((set_speed_converted - 1 - offset) / long_press_step)) * long_press_step + offset) * conversion
      elif prev_decrease_button:
        if not self._decrease_long_pressed:
          self.set_speed -= conversion
        self._decrease_long_pressed = False

      # VDM_UserAdasRequest: 0=IDLE, 1=UP_1, 2=UP_2, 3=DOWN_1, 4=DOWN_2
      #
      # Two different semantics are taken off this one signal and they must not be conflated:
      #   LEVEL  - cp.vl, the current detent. Drives the resume hold counter below, which
      #            counts CI.update() calls and fires at exactly 50. Feeding that from
      #            cp.vl_all would make it tick per CAN frame and silently redefine "50".
      #   EDGE   - cp.vl_all, every sample this cycle. Drives resume arming and the set-speed
      #            snap, which would miss a transition that starts and ends inside one
      #            drained CAN batch if they only saw the latched value.
      stalk_level = int(cp.vl["VDM_AdasSts"]["VDM_UserAdasRequest"])
      stalk_down2 = stalk_level == 4

      # Save set speed on ACC deactivation (before vEgoCluster reset so value is intact)
      if self._resume_enabled:
        if self._prev_cruise_enabled and not ret.cruiseState.enabled:
          self.last_active_set_speed = self.set_speed
          self._resume_eligible = False
          self._resume_acc_counter = 0

      # Arm resume on the ACC rising edge while DOWN_2 is held. This one is a CRUISE edge
      # gated on the stalk LEVEL, so it stays per-tick.
      if self._resume_enabled:
        if not self._prev_cruise_enabled and ret.cruiseState.enabled and stalk_down2:
          self._resume_eligible = True

      if not ret.cruiseState.enabled:
        self.set_speed = self._display_reference_speed(ret)

      # Everything below is driven by a STALK edge, so it runs once per sample.
      for sample in self._stalk_samples(cp):
        sample_down2 = sample == 4
        sample_down = sample in (3, 4)

        if self._resume_enabled:
          # Arm on DOWN_2 rising edge within ~100ms of ACC activation: handles the case
          # where the stalk transitions through DOWN_1 before reaching DOWN_2 (~40-50ms delay
          # observed in logs), so ACC activates while the stalk is still in DOWN_1 detent.
          if (ret.cruiseState.enabled and not self._prev_stalk_down2 and sample_down2
              and not self._resume_eligible and self._frames_since_acc_on < 10):
            self._resume_eligible = True
          # Arm on first DOWN_2 press while ACC is on and speed is below minimum: handles
          # stop-and-go where ACC has been engaged continuously (frames_since_acc_on > 10) and
          # the driver presses DOWN_2 to resume to a previously set higher speed.
          elif (ret.cruiseState.enabled and not self._prev_stalk_down2 and sample_down2
                and ret.vEgoCluster < MIN_SET_SPEED and not self._resume_eligible):
            self._resume_eligible = True

        if sample_down and not self._prev_stalk_down and not self._resume_eligible:
          # Mimic Rivian ACC: tapping stalk down snaps set speed to current speed (never decreases)
          self.set_speed = max(self.set_speed, self._display_reference_speed(ret))

        self._prev_stalk_down2 = sample_down2
        self._prev_stalk_down = sample_down

      self._prev_cruise_enabled = ret.cruiseState.enabled
      self._frames_since_acc_on = (self._frames_since_acc_on + 1) if ret.cruiseState.enabled else 0

      # Resume: count consecutive CI.update() calls where ACC is on and DOWN_2 is held after
      # arming. Uses the LEVEL, so 50 keeps meaning 50 ticks regardless of CAN batching.
      if self._resume_enabled and self._resume_eligible and ret.cruiseState.enabled and stalk_down2:
        self._resume_acc_counter += 1
      else:
        self._resume_acc_counter = 0

      if self._resume_acc_counter == 50 and self.last_active_set_speed is not None:
        self.set_speed = self.last_active_set_speed
        # Forget the remembered speed so a later DOWN_2 hold in the same ACC session cannot
        # re-resume to a stale value; only a fresh ACC deactivation re-stashes a set speed.
        self.last_active_set_speed = None
        self._resume_eligible = False
        self._resume_acc_counter = 0

      self.set_speed = max(MIN_SET_SPEED, min(self.set_speed, MAX_SET_SPEED))
      ret.cruiseState.speed = self.set_speed

    if self.CP_SP.flags & RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE:
      ret.leftBlindspot = cp_park.vl["BSM_BlindSpotIndicator_Fwd"]["BSM_BlindSpotIndicator_Left"] != 0
      ret.rightBlindspot = cp_park.vl["BSM_BlindSpotIndicator_Fwd"]["BSM_BlindSpotIndicator_Right"] != 0

    return button_events

  def update_ext(self, ret: structs.CarState, can_parsers: dict[StrEnum, CANParser]) -> None:
    button_events = []

    if self.CP_SP.flags & RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE:
      button_events.extend(self.update_longitudinal_upgrade(ret, can_parsers))

    # Watch the ACC command and response channel so a cruise fault leaves a readable record.
    # Silent on a healthy drive; see acc_fault_recorder.py for what it emits and why.
    self.acc_fault_recorder.update(ret, can_parsers[Bus.pt], can_parsers[Bus.cam])

    # The MADS stalk is part of "Use enhanced Rivian MADS". Off, MADS is stock: no stalk toggle.
    if self.CP_SP.flags & RivianFlagsSP.ENHANCED_MADS:
      button_events.extend(self.update_stalk_controls(ret, can_parsers))
    ret.buttonEvents = button_events

  @staticmethod
  def get_parser(CP, CP_SP) -> dict[StrEnum, CANParser]:
    messages = {}

    if CP_SP.flags & RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE:
      messages[Bus.alt] = CANParser(DBC[CP.carFingerprint][Bus.alt], [], 1)

    return messages
