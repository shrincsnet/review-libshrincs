# Changes and sources — Add WOTS tests for high-byte counter tampering and counter >= 256 rejection

The existing TAMPER_COUNTER case flips only signature[1], and the KAT runner covers only committed rows, so the high-byte counter path and counter >= 256 rejection are only tested implicitly. Add a TAMPER_COUNTER_HIGH case that flips signature[0] and asserts failure, and optionally add an explicit failing counter >= 256 row to wots_c.kat.

| File | Reason | Findings |
| --- | --- | --- |
| `test/wots/wots.c` | Added a tamper case that flips the high byte of the grinding counter (counter changes by 256) and asserts that verification fails, covering the half of the counter the existing test never touched. | [FND-125670](https://shrincs.review/findings/FND-125670/) |