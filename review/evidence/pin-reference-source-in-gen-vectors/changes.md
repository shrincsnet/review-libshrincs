# Changes and sources — Load pinned reference source directly in gen_vectors.py, bypassing bytecode cache

load_reference verifies a single pinned source file, but spec_from_file_location uses SourceFileLoader, which can execute a timestamp-matched impl/__pycache__/shrincs.cpython-*.pyc instead of the verified source. Reading the pinned source text and compiling it in memory makes the one-file guarantee hold.

| File | Reason | Findings |
| --- | --- | --- |
| `test/spec/gen_vectors.py` | Load the reference module from `git show` output compiled in memory, so no bytecode cache can substitute unpinned code. | [FND-107087](https://shrincs.review/findings/FND-107087/) |