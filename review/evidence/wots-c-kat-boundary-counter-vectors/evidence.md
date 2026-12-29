# Recorded evidence — Add nonzero-counter boundary and valid FXMSS leaf vectors to wots_c.kat

Question: Should gen_vectors.py emit negative wots_c digest/recovery vectors with nonzero counters at the exact boundary sums 239 and 241, plus a reachable FXMSS leaf configuration?

## FND-330139 — wots_c.kat tests negative digest/recovery only at counter=0 and zero valid FXMSS leaf configurations

- Severity: **informational** · Reviews: 2
- Full record: [FND-330139](https://shrincs.review/findings/FND-330139/)

In SHRINCS/libshrincs db679c5747bb, gen_vectors.py picks counter=0 (nibble sums 235 and 247) for all negative wots_c.kat rows and uses two unreachable LEAVES tuples, missing sum=239/241 boundary checks.

### What is happening

`gen_vectors.py` selects `rejected = next(c for c in range(2**16) ...)` from `0`, choosing `counter = 0` for both `"low"` (`H_grind` nibble sum `235`, `wots_c.kat` lines 75, 143, 174) and `"high"` (nibble sum `247`, lines 213, 281, 312). A buggy verifier rejecting only `counter == 0` or accepting `sum in [236..246]` (including `sum = 241` 1-step chain forgery) passes 100% of `wots_c.kat`. Moreover, both `LEAVES` entries (`tree_depth = 0` and `height = 255, index = 2^64 - 1, tree_depth = 255`) are unreachable FXMSS states.

### Why it matters

`src/wots.c` (lines 161–164, 238–242) enforces `sum == 240` properly. However, external WOTS+C verifiers validating against `wots_c.kat` never exercise `sum = 239`, `sum = 241`, nonzero rejected counters, or any valid FXMSS leaf tuple.
