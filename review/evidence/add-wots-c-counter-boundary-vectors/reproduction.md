# Reproduction — Add non-zero and boundary counter vectors for WOTS+C recovery and grinding

Pinned source commit: `e33b4a62a686330f68b043e1c75ff70deeb8db71` (`SHRINCS/libshrincs`).

## Files changed

- `test/spec/gen_vectors.py`
- `test/spec/vectors/wots_c.kat`

## Cited source locations

- `test/spec/gen_vectors.py:149-180` (`rejected = next failing counter; bad = rejected.to_bytes(2) + signature[2:]`) — FND-124200
- `test/spec/vectors/wots_c.kat:165-179` (`low leaf recovery: counter 280 (0118) and counter 0 (0000)`) — FND-124200
- `test/spec/vectors/wots_c.kat:303-317` (`high leaf recovery: counter 30 (001e) and counter 0 (0000)`) — FND-124200
- `include/shrincs.h:69-73` (`SHRINCS_VERIFY_FAILED unless the digest is constant-sum`) — FND-124200
- `src/wots.c:228-242` (`counter = signature[0]<<8 + signature[1]; map_digest gate`) — FND-124200
- `test/wots/wots.c:416-439` (`kat_pubkey_from_sig treats output none as SHRINCS_VERIFY_FAILED`) — FND-124200
- `test/spec/gen_vectors.py:137-161` (`generate`) — FND-269216
- `test/spec/vectors/wots_c.kat:135-143` (`wots_c_map_digest`) — FND-269216

## Suggested fix for FND-124200

Add one none-result per leaf at a non-zero miss such as 1 or 256, with the same chain bytes.

## Suggested fix for FND-269216

Add a crafted known-answer test vector for `wots_c_map_digest` and `wots_c_grind_to_constant_sum` where counter 65534 satisfies the constant sum and counter 65535 does not.
