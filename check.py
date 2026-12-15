"""Check the console demo at its byte boundaries. Run after compiling the executable."""

import subprocess
import sys
import unittest
from pathlib import Path


PROGRAM = Path(sys.argv.pop(1) if len(sys.argv) > 1 else "layerchain").resolve()
HEADERS = bytes.fromhex("aa " * 6 + "bb " * 6 + "08 00 45 00 40 04 d2 00 50") + b"GET / HTTP/1.1"


class RoundTrip(unittest.TestCase):
    def run_demo(self, data):
        return subprocess.run([PROGRAM], input=data, capture_output=True, timeout=5)

    def test_round_trip(self):
        for message in (b"", b"Hi", b"  two words  ", "Grüße".encode(), b"a\x00b\xff"):
            with self.subTest(message=message):
                result = self.run_demo(message + b"\n")
                self.assertEqual(result.returncode, 0, result.stderr)
                lines = result.stdout.splitlines()
                packet = HEADERS + message
                hex_line = lines[lines.index(b"Final Packet (HEX):") + 1]
                bit_line = lines[lines.index(b"Final Packet (BITS):") + 1]
                self.assertEqual(bytes.fromhex(hex_line.decode("ascii")), packet)
                self.assertEqual(bit_line.split(), [f"{byte:08b}".encode() for byte in packet])
                self.assertEqual(lines[-5:], [
                    b"[Ethernet Decapsulation]",
                    b"[IP Decapsulation]",
                    b"[TCP Decapsulation]",
                    b"[HTTP Decapsulation]",
                    b"[Payload Extracted]: " + message,
                ])

    def test_missing_input(self):
        self.assertNotEqual(self.run_demo(b"").returncode, 0)


if __name__ == "__main__":
    unittest.main()
