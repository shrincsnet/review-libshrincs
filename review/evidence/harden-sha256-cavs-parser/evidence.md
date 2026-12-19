# Recorded evidence — Harden SHA-256 CAVS test parser against bad Len values and truncated hex

Question: Should the SHA-256 CAVS test runner validate the Len field and check hex digits in order, so malformed vector files cannot cause huge reallocations or an out-of-bounds read?

## FND-106703 — run_sha256_cavs allows unbounded realloc via uncapped strtoul Len and 1-byte OOB read in hex_decode

- Severity: **low** · Reviews: 2
- Full record: [FND-106703](https://shrincs.review/findings/FND-106703/)

In libshrincs test/sha256/sha256.c (L54-65, L93-114), run_sha256_cavs parses Len with unchecked strtoul (no ERANGE, negative, %8, or cap check) before realloc(msg, cur_len), and hex_decode loads src[2*i+1] before checking hi < 0, reading 1 byte past NUL on truncated even-length EOF lines.

### What is happening

The length parser calls `strtoul` without checking `errno` for overflow, without rejecting negative numbers or non-byte-aligned bit counts, and without capping the byte length before calling `realloc`. A corrupted length line such as a negative value or huge decimal requests an arbitrary heap allocation (up to gigabytes or exabytes), and a bit count not divisible by eight silently truncates instead of failing. In addition, the hex decoder reads both `src[2 * i]` and `src[2 * i + 1]` before checking whether the first character was invalid, reading one byte past the terminating NUL on an un-terminated truncated end-of-file line.

### Why it matters

Production cryptographic code is unaffected because this parser lives only in the test suite. However, the harness fails its documented parse-error contract and triggers avoidable memory exhaustion or a one-byte heap over-read under sanitizers if fed a corrupted or fuzzed vector file.
