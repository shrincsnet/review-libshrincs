# Recorded evidence — Add non-zero and boundary counter vectors for WOTS+C recovery and grinding

Question: Should the WOTS+C known-answer vectors include a non-zero rejected counter and a 65534-pass / 65535-fail boundary case?

## FND-124200 — Negative recovery vectors reject only an all-zero WOTS+C counter

- Severity: **informational** · Reviews: 3
- Full record: [FND-124200](https://shrincs.review/findings/FND-124200/)

Both negative wots_c_pubkey_from_sig vectors use counter 0 because it is the first counter the digest map rejects. A recovery that fails only for counter 0, and skips the constant-sum test otherwise, still matches all four recovery vectors. Non-zero rejection is untested.

### What is happening

Those two none-results are the only ones, and both use counter 0. Sums there are 255 and 226, not 240. Counters 1 and 256 also miss 240 and never appear. Failing only when the counter is 0, and otherwise walking the chains with no sum test, still matches all four outputs, because 280 and 30 already sum to 240. The digest-map rows test the sum without calling wots_c_pubkey_from_sig.

### Why it matters

The library checks every counter. The vectors enforce that rule only at 0. They do not miss a swapped byte order: the low-leaf signature begins with 0118, and the other order is 6145, whose sum is 258, so the matching case would fail.

## FND-269216 — WOTS+C test vectors omit a 65534-pass and 65535-fail counter boundary

- Severity: **informational** · Reviews: 4
- Full record: [FND-269216](https://shrincs.review/findings/FND-269216/)

gen_vectors.py and wots_c.kat test counter 65535 only in H_grind. For wots_c_map_digest and wots_c_grind_to_constant_sum, they record only low counters (0, 30, 280), missing a 65534-pass / 65535-fail boundary case.

### What is happening

This is about the `libshrincs` WOTS+C test vectors rather than a bug in the SHRINCS scheme itself. The committed vector file (`test/spec/vectors/wots_c.kat`) does not include a boundary case where counter 65534 passes the constant-sum check and counter 65535 fails it.

### Why it matters

No defect is present in the implementation, and the chance of reaching counter 65534 in normal signing is negligible. However, the test vectors do not exercise the upper end of the 16-bit counter range in `wots_c_map_digest` or `wots_c_grind_to_constant_sum`.
