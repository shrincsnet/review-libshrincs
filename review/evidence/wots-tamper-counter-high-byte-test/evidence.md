# Recorded evidence — Add WOTS tests for high-byte counter tampering and counter >= 256 rejection

Question: Should test/wots/wots.c explicitly test that flipping the high counter byte (signature[0]) and using a counter >= 256 both cause verification to fail?

## FND-125670 — test/wots/wots.c never flips signature[0] or explicitly tests a failing counter >= 256

- Severity: **informational** · Reviews: 3
- Full record: [FND-125670](https://shrincs.review/findings/FND-125670/)

Answering TASK-926820: in test/wots/wots.c, TAMPER_COUNTER (L664-666) flips only signature[1] ^= 0x01 and never flips signature[0], while kat_map_digest runs only committed rows (none rows at counter 0); high-byte counter >= 256 rejection is tested only implicitly.

### What is happening

`test/wots/wots.c` contains no explicit test that flips the high byte `signature[0]` of the 16-bit WOTS+C counter or asserts constant-sum rejection on a failing counter `>= 256`. `TAMPER_COUNTER` (lines 664-666) executes only `signature[1] ^= 0x01` (low byte), and `kat_map_digest` (lines 341-366) runs only committed rows in `test/spec/vectors/wots_c.kat`, whose two rejected (`output = none`) rows both use `counter = 0`.

### Why it matters

This is an `informational` test-coverage gap rather than a production defect in `src/wots.c`. High-byte (`counter >= 256`) constant-sum rejection is exercised only implicitly when `kat_grind_to_constant_sum` skips rejected misses `256..279` before hitting `280` on the low leaf (and only on low-byte flips if a random `test_wots_tamper_counter` draw happens to sign with `counter >= 256`).
