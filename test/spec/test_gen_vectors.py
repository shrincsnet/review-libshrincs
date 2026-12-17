# SPDX-License-Identifier: MIT
#
# libshrincs - formally verified SHRINCS implementations.
# Copyright (c) 2026 remix7531 <remix7531@mailbox.org>
#
# Checks for the vector generator's loader and output rendering.
#
#     python3 -m unittest test/spec/test_gen_vectors.py

import os
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gen_vectors  # noqa: E402


def run_git(directory, *arguments):
    environment = {k: v for k, v in os.environ.items() if not k.startswith("GIT_")}
    return subprocess.run(
        ["git", "-c", "user.name=t", "-c", "user.email=t@example.com",
         "-C", str(directory), *arguments],
        capture_output=True, text=True, check=True, env=environment,
    ).stdout.strip()


class RenderOutput(unittest.TestCase):
    def test_err_renders_as_none(self):
        class Err:
            pass

        self.assertEqual(gen_vectors.render_output(Err()), "none")
        self.assertEqual(gen_vectors.render_output(None), "none")


class LoadReference(unittest.TestCase):
    def test_git_environment_cannot_redirect_the_check(self):
        with tempfile.TemporaryDirectory() as root:
            clean = Path(root) / "clean"
            (clean / "impl").mkdir(parents=True)
            (clean / gen_vectors.REFERENCE).write_text("VALUE = 1\n")
            run_git(clean, "init", "-q")
            run_git(clean, "add", ".")
            run_git(clean, "commit", "-q", "-m", "pin")
            head = run_git(clean, "rev-parse", "HEAD")

            edited = Path(root) / "edited"
            shutil.copytree(clean, edited)
            (edited / gen_vectors.REFERENCE).write_text("VALUE = 2\n")

            with mock.patch.object(gen_vectors, "PINNED_COMMIT", head):
                with self.assertRaises(SystemExit):
                    with mock.patch.dict(os.environ, {
                        "GIT_DIR": str(clean / ".git"),
                        "GIT_WORK_TREE": str(clean),
                    }):
                        gen_vectors.load_reference(edited)


if __name__ == "__main__":
    unittest.main()
