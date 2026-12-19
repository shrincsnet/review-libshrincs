# Changes and sources — Harden SHA-256 CAVS test parser against bad Len values and truncated hex

In test/sha256/sha256.c, run_sha256_cavs parses Len with an unchecked strtoul and passes the result to realloc. hex_decode also reads src[2*i+1] before checking whether the first digit was valid, which can read one byte past the terminating NUL on truncated lines. The fix adds input validation to both functions and a small test for malformed input.

| File | Reason | Findings |
| --- | --- | --- |
| `test/sha256/sha256.c` | Validate the Len field (digit start, ERANGE, multiple of 8, size cap) before realloc, and check the first hex digit before reading the second in hex_decode. | [FND-106703](https://shrincs.review/findings/FND-106703/) |
| `test/sha256/sha256.c` | Add a test that feeds overflowing, negative, unaligned, oversized, and truncated vector input and checks the runner reports failure. | [FND-106703](https://shrincs.review/findings/FND-106703/) |