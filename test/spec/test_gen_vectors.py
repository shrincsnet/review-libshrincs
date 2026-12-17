# SPDX-License-Identifier: MIT
#
# Checks for the reference loader in gen_vectors.py. Run with
#
#     python3 -m unittest discover -s test/spec -p 'test_*.py'
#
# The tests build a throwaway git repository, so no shrincs-bip checkout is
# needed.

import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

if sys.version_info < (3, 11):
    raise unittest.SkipTest("gen_vectors.py needs Python 3.11 or later")

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gen_vectors  # noqa: E402


def run_git(repository, *arguments):
    return subprocess.run(
        ["git", "-C", str(repository), "-c", "user.name=t", "-c", "user.email=t@example.com",
         "-c", "commit.gpgsign=false", *arguments],
        capture_output=True, text=True, check=True,
    ).stdout.strip()


class LoadReferenceTest(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        self.repo = self.root / "repo"
        (self.repo / "impl").mkdir(parents=True)
        self.reference = self.repo / gen_vectors.REFERENCE
        self.reference.write_bytes(b"import hashlib\nVALUE = 7\n")
        run_git(self.repo, "init", "-q")
        run_git(self.repo, "add", ".")
        run_git(self.repo, "commit", "-q", "-m", "reference")
        patcher = mock.patch.object(gen_vectors, "PINNED_COMMIT", run_git(self.repo, "rev-parse", "HEAD"))
        patcher.start()
        self.addCleanup(patcher.stop)
        self.addCleanup(sys.modules.pop, "shrincs", None)
        self.empty = self.root / "empty"
        self.empty.mkdir()

    def test_loads_pinned_source_without_bytecode(self):
        module = gen_vectors.load_reference(self.repo, self.empty)
        self.assertEqual(module.VALUE, 7)
        self.assertFalse((self.reference.parent / "__pycache__").exists())

    def test_refuses_modified_source(self):
        self.reference.write_bytes(b"VALUE = 8\n")
        with self.assertRaises(SystemExit):
            gen_vectors.load_reference(self.repo, self.empty)

    def test_refuses_shadowing_module(self):
        shadow = self.root / "shadow"
        shadow.mkdir()
        (shadow / "hashlib.py").write_bytes(b"")
        with self.assertRaises(SystemExit):
            gen_vectors.load_reference(self.repo, shadow)

    def test_blob_id_matches_git(self):
        data = self.reference.read_bytes()
        self.assertEqual(gen_vectors.git_blob_id(data),
                         run_git(self.repo, "hash-object", gen_vectors.REFERENCE))

    def test_imported_modules(self):
        source = b"import os.path\nfrom hashlib import sha256\nfrom . import x\ndef f():\n    import json\n"
        self.assertEqual(gen_vectors.imported_modules(source), {"os", "hashlib", "json"})


if __name__ == "__main__":
    unittest.main()
