# Reproduction — Make functional tests actually link libshrincs archives and cover the clang build

Pinned source commit: `e33b4a62a686330f68b043e1c75ff70deeb8db71` (`SHRINCS/libshrincs`).

## Files changed

- `dune`
- `test/dune`
- `test/wots/wots.c`

## Cited source locations

- `proof/theorem.v:32-55` (`shrincs_correct_and_secure theorem over src/wots.c whose archive member wots.o is bypassed by test/m`) — FND-009287
- `proof/theorem.v:32-87` (`shrincs_correct_and_secure; sha256_c_correct`) — FND-012193

## Suggested fix for FND-012193

Add a `main-clang` target and `check-clang` alias in `test/dune` linking `../lib/clang/libshrincs.a` against the full C test runner, and add `(alias test/check-clang)` to the root `dune` `check` alias.
