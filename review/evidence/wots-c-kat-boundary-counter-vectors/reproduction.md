# Reproduction — Add nonzero-counter boundary and valid FXMSS leaf vectors to wots_c.kat

Pinned source commit: `e33b4a62a686330f68b043e1c75ff70deeb8db71` (`SHRINCS/libshrincs`).

## Files changed

- `test/spec/gen_vectors.py`

## Cited source locations

- `test/spec/gen_vectors.py:102-107` (`LEAVES array defining only two invalid/unreachable FXMSS leaf configurations`) — FND-330139
- `test/spec/gen_vectors.py:157-180` (`generate() picking the first rejected counter from range(2**16), landing on counter=0 for both leave`) — FND-330139
- `test/spec/vectors/wots_c.kat:138-180` (`Low-leaf negative wots_c_map_digest and wots_c_pubkey_from_sig KAT rows fixed at counter=0 (sum=235)`) — FND-330139
- `test/spec/vectors/wots_c.kat:276-317` (`High-leaf negative wots_c_map_digest and wots_c_pubkey_from_sig KAT rows fixed at counter=0 (sum=247`) — FND-330139
- `src/wots.c:238-242` (`shrincs_wots_c_pubkey_from_sig enforcing shrincs_wots_c_map_digest constant-sum 240 check`) — FND-330139

## Suggested fix for FND-330139

Extend `test/spec/gen_vectors.py` to emit negative `wots_c_map_digest` and `wots_c_pubkey_from_sig` rows for nonzero counters yielding exact boundary sums `239` and `241` (e.g. `"high"` counters `78` and `96`), and add a valid reachable FXMSS leaf tuple (`1 <= tree_depth <= 32`, `height < 255`, `index < 2^32`).
