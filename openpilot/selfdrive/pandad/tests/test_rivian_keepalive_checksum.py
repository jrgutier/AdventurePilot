import random
import re
import unittest
from pathlib import Path

from opendbc.can import CANPacker

HEADER = Path(__file__).resolve().parents[1] / "rivian_keepalive.h"
SLOT_RE = re.compile(r"\{(0x[0-9A-Fa-f]+), (\d+), (\d+), (0x[0-9A-Fa-f]+)\},\s*// (\w+)")
COUNTER_MOD = 15

# per keepalive slot: its counter signal and one payload signal with its range, so each case packs real data
SIGNALS = {
  "ACM_Status": ("ACM_Status_Counter", "ACM_FeatureStatus", (0, 7)),
  "ACM_SteeringControl": ("ACM_SteeringControl_Counter", "ACM_EacEnabled", (0, 3)),
  "ACM_lkaHbaCmd": ("ACM_lkaHbaCmd_Counter", "ACM_lkaStrToqReq", (-1024, 1023)),
  "ACM_longitudinalRequest": ("ACM_longitudinalRequest_Counter", "ACM_AccelerationRequest", (-350, 200)),
  "VDM_AdasSts": ("VDM_AdasStatus_Counter", "VDM_AdasInterfaceStatus", (0, 3)),
}


def keepalive_checksum(dat: bytes | bytearray, length: int, xor_out: int) -> int:
  # rivian_keepalive.h RivianKeepalive::checksum
  crc = 0
  for byte in dat[1:length]:
    crc ^= byte
    for _ in range(8):
      crc = ((crc << 1) ^ 0x1D) if crc & 0x80 else (crc << 1)
      crc &= 0xFF
  return crc ^ xor_out


def keepalive_apply(dat: bytes, length: int, xor_out: int, offset: int) -> bytes:
  # rivian_keepalive.h RivianKeepalive::apply
  out = bytearray(dat)
  out[1] = (out[1] & 0xF0) | ((out[1] & 0x0F) + offset) % COUNTER_MOD
  out[0] = keepalive_checksum(out, length, xor_out)
  return bytes(out)


def load_slots():
  slots = [(int(a, 16), int(bus), int(length), int(x, 16), name) for a, bus, length, x, name in SLOT_RE.findall(HEADER.read_text())]
  assert {s[4] for s in slots} == set(SIGNALS), f"keepalive slots changed: {slots}"
  return slots


class TestRivianKeepaliveChecksum(unittest.TestCase):
  """pandad re-checksums the frames it fills or counter-shifts. They must match what opendbc's packer, and so the car, expects."""

  def setUp(self):
    self.packer = CANPacker("rivian_primary_actuator")
    self.rng = random.Random(0)

  def _pack(self, name, bus, counter, payload):
    counter_sig, payload_sig, _ = SIGNALS[name]
    value = payload / 100 if name == "ACM_longitudinalRequest" else payload
    return self.packer.make_can_msg(name, bus, {counter_sig: counter, payload_sig: value})

  def _payload(self, name):
    return self.rng.randint(*SIGNALS[name][2])

  def test_checksum_matches_packer(self):
    for addr, bus, length, xor_out, name in load_slots():
      for counter in range(COUNTER_MOD):
        msg_addr, dat, _ = self._pack(name, bus, counter, self._payload(name))
        self.assertEqual(msg_addr, addr, name)
        self.assertEqual(len(dat), length, name)
        self.assertEqual(keepalive_checksum(dat, length, xor_out), dat[0], f"{name} counter={counter}")

  def test_counter_shift_matches_packer(self):
    for _, bus, length, xor_out, name in load_slots():
      for counter in range(COUNTER_MOD):
        for offset in range(1, COUNTER_MOD):
          payload = self._payload(name)
          _, dat, _ = self._pack(name, bus, counter, payload)
          _, expected, _ = self._pack(name, bus, (counter + offset) % COUNTER_MOD, payload)
          self.assertEqual(keepalive_apply(dat, length, xor_out, offset), bytes(expected), f"{name} counter={counter} offset={offset}")


if __name__ == "__main__":
  unittest.main()
