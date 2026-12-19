# Reproduction — Harden SHA-256 CAVS test parser against bad Len values and truncated hex

Pinned source commit: `e33b4a62a686330f68b043e1c75ff70deeb8db71` (`SHRINCS/libshrincs`).

## Files changed

- `test/sha256/sha256.c`

## Cited source locations

- `test/sha256/sha256.c:54-65` (`hex_decode`) — FND-106703
- `test/sha256/sha256.c:93-120` (`run_sha256_cavs`) — FND-106703

## Suggested fix for FND-106703

Reject leading signs or non-digits before `strtoul`, check `errno == ERANGE`, enforce `bits % 8 == 0` and a reasonable upper bound on `cur_len` before calling `realloc`, and test `hi < 0` before reading `src[2 * i + 1]` inside `hex_decode`.
