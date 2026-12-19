# Recorded evidence — Load pinned reference source directly in gen_vectors.py, bypassing bytecode cache

Question: Should load_reference in gen_vectors.py read impl/shrincs.py from the pinned git commit instead of importing it through a loader that can run a stale __pycache__ .pyc?

## FND-107087 — load_reference one-file git check misses __pycache__ bytecode cache for impl/shrincs.py

- Severity: **informational** · Reviews: 3
- Full record: [FND-107087](https://shrincs.review/findings/FND-107087/)

GRV-071385 claims no other file in a shrincs-bip checkout can alter vectors because impl/shrincs.py imports only stdlib. In fact, spec_from_file_location runs CPython SourceFileLoader, which executes an unchecked timestamp-matched impl/__pycache__/shrincs.cpython-*.pyc instead of the pinned source.

### What is happening

That broad conclusion misses the bytecode cache of `impl/shrincs.py` itself. While `test/spec/gen_vectors.py` (L16-17) promises any other checkout state is refused, L44-45 checks `git status --porcelain -- impl/shrincs.py` alone and L47-51 loads the file via `importlib.util.spec_from_file_location` and `exec_module` (CPython's `SourceFileLoader`). Under PEP 552 default timestamp invalidation, `SourceFileLoader` checks `impl/__pycache__/shrincs.cpython-XY.pyc` before reading the source file. If an untracked `.pyc` in `impl/__pycache__/` has a header matching the magic number, 32-bit `mtime`, and 32-bit size of the unmodified `impl/shrincs.py`, both `git` checks pass while CPython executes the unpinned bytecode.

### Why it matters

A reader or developer relying on this record would assume the one-file `git status` guard guarantees vector generation executes only the pinned `impl/shrincs.py` source text and overlook an unchecked bytecode path in the same checkout. Committed `wots_c.kat` vectors and SHRINCS signatures are unaffected.
