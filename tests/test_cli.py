"""Compile and run the linked-list menu with fictional integer input."""
from pathlib import Path
import subprocess
import tempfile
import unittest


class ListTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.exe = Path(self.tmp.name) / "sll"
        source = Path(__file__).resolve().parents[1] / "SLL_simulation.c"
        subprocess.run(["gcc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                        str(source), "-o", str(self.exe)], check=True)

    def run_app(self, script):
        p = subprocess.run([str(self.exe)], input=script, text=True,
                           capture_output=True, timeout=5)
        self.assertEqual(p.returncode, 0, p.stderr)
        return p.stdout

    def test_operations(self):
        out = self.run_app("1\n10\n2\n20\n3\n15 2\n8\n7\n15\n6\n2\n8\n9\n")
        self.assertIn("10 -> 15 -> 20 -> NULL", out)
        self.assertIn("Value 15 found at position 2.", out)
        self.assertIn("10 -> 20 -> NULL", out)

    def test_invalid_positions_and_input(self):
        out = self.run_app("4\n6\n0\n3\n5 0\n3\n6 -1\n1\n10\n3\n20 8\n"
                           "garbage\n6\n2\n8\n6\n1\n8\n9\n")
        self.assertGreaterEqual(out.count("Position out of range!"), 5)
        self.assertIn("Invalid integer.", out)
        self.assertIn("10 -> NULL", out)
        self.assertIn("List is empty.", out)

    def test_eof_during_menu_and_prompt(self):
        self.assertIn("Exiting...", self.run_app(""))
        self.assertIn("Exiting...", self.run_app("2\n"))


if __name__ == "__main__":
    unittest.main()
