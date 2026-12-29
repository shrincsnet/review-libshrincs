# Changes and sources — Add nonzero-counter boundary and valid FXMSS leaf vectors to wots_c.kat

All negative wots_c.kat rows use counter=0 (nibble sums 235 and 247), so the boundary sums 239 and 241 are untested. The LEAVES tuples used are also unreachable, so no valid FXMSS leaf configuration is exercised. The generator should be extended and the KAT regenerated.

| File | Reason | Findings |
| --- | --- | --- |
| `test/spec/gen_vectors.py` | Emit negative map_digest and pubkey_from_sig rows at nonzero counters with nibble sums 239 and 241, so near-miss sums are covered. | [FND-330139](https://shrincs.review/findings/FND-330139/) |
| `test/spec/gen_vectors.py` | Add a reachable leaf position (height 3, index below 2^32, depth 17) alongside the two extreme ones. | [FND-330139](https://shrincs.review/findings/FND-330139/) |