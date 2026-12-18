# Reproduction — Make WOTS+C KAT parsing strict and consistent between C and awk

Pinned source commit: `e33b4a62a686330f68b043e1c75ff70deeb8db71` (`SHRINCS/libshrincs`).

## Files changed

- `test/spec/generate.sh`
- `test/spec/kat_to_v.awk`
- `test/wots/wots.c`

## Cited source locations

- `test/spec/gen_vectors.py:1-30` (`Generator producing test/spec/vectors/wots_c.kat parsed by run_wots_kat in test/wots/wots.c`) — FND-006502
- `proof/theorem.v:25-55` (`Verified WOTS+C C entry points exercised by test/wots/wots.c`) — FND-006502
- `test/spec/gen_vectors.py` (`test/wots/wots.c run_wots_kat (L478-515); test/spec/generate.sh (L4-18); test/spec/kat_to_v.awk (L10`) — FND-023088
- `test/spec/gen_vectors.py` (`test/spec/kat_to_v.awk emit, blank-line rule, END block (L100-136); test/wots/wots.c kat_check and r`) — FND-024848

## Suggested fix for FND-006502

Set `errno = 0` before `strtoull` in `kat_number` and reject `errno == ERANGE`, reject duplicate keys in `kat_add`, and verify in `kat_check` that every parsed stanza field was consumed.

## Suggested fix for FND-023088

Check `if (ferror(f)) rc = -1;` before calling `kat_check` or returning in `run_wots_kat` (and require `*agree + *absent > 0`), and verify in `generate.sh` that the sorted set of generated `case_%03d.v` filenames equals the declared `"$@"` arguments.

## Suggested fix for FND-024848

In `emit()`, return only when `field` has zero keys; if non-empty and `!("function" in field)`, call `fail("case has no field function")` and always clear `field`. Align whitespace-only line handling between `kat_to_v.awk` line 122 and `wots.c` line 496.
