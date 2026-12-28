# Reproduction — Add WOTS tests for high-byte counter tampering and counter >= 256 rejection

Pinned source commit: `e33b4a62a686330f68b043e1c75ff70deeb8db71` (`SHRINCS/libshrincs`).

## Files changed

- `test/wots/wots.c`

## Cited source locations

- `test/wots/wots.c:311-366` (`kat_grind_to_constant_sum and kat_map_digest`) — FND-125670
- `test/wots/wots.c:648-690` (`tampered(TAMPER_COUNTER) flips signature[1] ^= 0x01 only`) — FND-125670

## Suggested fix for FND-125670

Add a `TAMPER_COUNTER_HIGH` case in `test/wots/wots.c` that flips `signature[0] ^= 0x01` and asserts verification failure, and/or add an explicit failing `counter >= 256` (`output = none`) row to `wots_c.kat`.
