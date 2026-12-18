# Reproduction — Fix one-byte over-read in SHA-256 test hex_decode

Pinned source commit: `e33b4a62a686330f68b043e1c75ff70deeb8db71` (`SHRINCS/libshrincs`).

## Files changed

- `test/sha256/sha256.c`

## Cited source locations

- `test/spec/gen_vectors.py:1-20` (`libshrincs C test harness vector suite (paired with test/sha256/sha256.c)`) — FND-021691

## Suggested fix for FND-021691

Check whether the high nibble is negative and return immediately before reading the next byte, or check the string length against twice the expected byte count before entering the loop.
