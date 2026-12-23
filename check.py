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
        # Windows text streams translate CRLF and treat Ctrl-Z as end-of-file.
        windows = sys.platform == "win32"
        line_break = b"\r\n" if windows else b"\n"
        alphabet = bytes(range(256)).replace(b"\n", b"")
        if windows:
            alphabet = alphabet.replace(b"\x1a", b"")

        for message, ending in (
            (b"", b"\n"),
            (b"Hi", b"\n"),
            (b"  two words  ", b"\n"),
            ("Grüße".encode(), b"\n"),
            (b"a\x00b\xff", b"\n"),
            (alphabet, b"\n"),
            (b"first\rline", b"\nignored\n"),
            (b"first" if windows else b"first\r", line_break),
            (b"until EOF\x00\xff", b""),
        ):
            with self.subTest(message=message, ending=ending):
                result = self.run_demo(message + ending)
                self.assertEqual(result.returncode, 0, result.stderr)
                # splitlines() also treats a carriage return in the payload as a delimiter.
                lines = result.stdout.split(line_break)
                start = lines.index(b"--- Encapsulation ---") + 1
                self.assertEqual(lines[start:start + 5], [
                    b"[Application Data]",
                    b"[HTTP Encapsulation]",
                    b"[TCP Encapsulation]",
                    b"[IP Encapsulation]",
                    b"[Ethernet Encapsulation]",
                ])
                packet = HEADERS + message
                hex_line = lines[lines.index(b"Final Packet (HEX):") + 1]
                bit_line = lines[lines.index(b"Final Packet (BITS):") + 1]
                self.assertEqual(bytes.fromhex(hex_line.decode("ascii")), packet)
                self.assertEqual(bit_line.split(), [f"{byte:08b}".encode() for byte in packet])
                self.assertEqual(lines[-7:], [
                    b"--- Decapsulation ---",
                    b"[Ethernet Decapsulation]",
                    b"[IP Decapsulation]",
                    b"[TCP Decapsulation]",
                    b"[HTTP Decapsulation]",
                    b"[Payload Extracted]: " + message,
                    b"",
                ])

    def test_missing_input(self):
        self.assertNotEqual(self.run_demo(b"").returncode, 0)


if __name__ == "__main__":
    unittest.main()
