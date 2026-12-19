# Reproduction — Load pinned reference source directly in gen_vectors.py, bypassing bytecode cache

Pinned source commit: `e33b4a62a686330f68b043e1c75ff70deeb8db71` (`SHRINCS/libshrincs`).

## Files changed

- `test/spec/gen_vectors.py`

## Cited source locations

- `test/spec/gen_vectors.py:16-52` (`PINNED_COMMIT; REFERENCE; load_reference`) — FND-107087

## Suggested fix for FND-107087

Read `impl/shrincs.py` directly from `git show PINNED_COMMIT:impl/shrincs.py` (or compile the verified source text in memory with `compile()` and `exec()` without `SourceFileLoader` bytecode caching) instead of loading from the working tree via `spec_from_file_location`.
