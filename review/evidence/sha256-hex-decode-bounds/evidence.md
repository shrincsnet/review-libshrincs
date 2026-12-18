# Recorded evidence — Fix one-byte over-read in SHA-256 test hex_decode

Question: Should hex_decode stop at the NUL terminator before reading the low nibble?

## FND-021691 — test/sha256/sha256.c hex_decode reads 1 byte past NUL terminator on truncated CAVS lines

- Severity: **low** · Reviews: 3
- Full record: [FND-021691](https://shrincs.review/findings/FND-021691/)

In SHRINCS/libshrincs, test/sha256/sha256.c hex_decode evaluates both src[2*i] and src[2*i+1] before checking hi < 0, reading 1 byte past the NUL terminator on even-length truncated CAVS lines and triggering MSan uninitialized-value UB.

### What is happening

Inside the decoding loop, the helper reads both the high hex character and the following low hex character before checking whether the high character was invalid. When a truncated line ends cleanly after an even number of hex digits with no trailing newline, the next loop step reads the terminating zero byte as the high character and then immediately reads one byte past the end of the string as the low character. Because the line buffer comes from a fresh heap allocation, that extra byte is uninitialized memory under MemorySanitizer or out-of-bounds memory on an exact-sized string.

### Why it matters

The core cryptographic library is unaffected because this bug lives only in the SHA-256 test parser. However, the helper triggers undefined behavior and aborts under the repository's own MemorySanitizer target on the exact truncated-line case it claims to handle safely.
