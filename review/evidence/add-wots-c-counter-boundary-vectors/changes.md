# Changes and sources — Add non-zero and boundary counter vectors for WOTS+C recovery and grinding

Both negative wots_c_pubkey_from_sig vectors use counter 0, so an implementation that skips the constant-sum check for any other counter still passes. The map-digest and grind-to-constant-sum vectors only cover low counters (0, 30, 280) and never test the 65534/65535 boundary. This PR adds the missing cases.

| File | Reason | Findings |
| --- | --- | --- |
| `test/spec/gen_vectors.py` | Also emit a negative recovery vector at the first non-zero counter whose digest misses the constant sum, for each leaf. | [FND-124200](https://shrincs.review/findings/FND-124200/) |
| `test/spec/vectors/wots_c.kat` | Add counter-1 negative recovery vectors for the low and high leaf, using the same chain bytes as the counter-0 negatives; counter 1 is below each leaf's first valid counter (280 and 30), so it must be rejected. | [FND-124200](https://shrincs.review/findings/FND-124200/) |