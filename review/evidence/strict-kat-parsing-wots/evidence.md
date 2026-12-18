# Recorded evidence — Make WOTS+C KAT parsing strict and consistent between C and awk

Question: Should the WOTS+C KAT readers reject overflowing numbers, duplicate keys, stale or unconsumed fields and I/O errors, and behave identically in C and awk?

## FND-006502 — libshrincs test/wots/wots.c clamps overflowing >= 2^64 KAT integers to UINT64_MAX and ignores duplicates

- Severity: **low** · Reviews: 3
- Full record: [FND-006502](https://shrincs.review/findings/FND-006502/)

In SHRINCS/libshrincs, kat_number in test/wots/wots.c calls strtoull without checking errno == ERANGE—silently clamping overflowing >= 2^64 node_index values to UINT64_MAX—while kat_add accepts duplicate field names (returning the first, unlike kat_to_v.awk) and ignores extra trailing fields.

### What is happening

This finding concerns the C KAT parser in `test/wots/wots.c`, not the verified WOTS+C library. First, `kat_number` (lines 128–140) calls `strtoull(text, &end, 10)` without resetting `errno = 0` or checking `errno == ERANGE`, checking only `value > max`. When `kat_anchor` (line 169) passes `max = UINT64_MAX` for `index` / `node_index` (where `ULLONG_MAX == UINT64_MAX` on 64-bit targets), `strtoull` saturates every overflowing integer `>= 2^64` to `ULLONG_MAX`, passing `value <= max` and silently clamping `node_index` to `2^64 - 1`. Second, `kat_add` (lines 61–80) does not reject duplicate field names within a stanza (with `kat_field` returning the first occurrence, diverging from `kat_to_v.awk` line 127) and ignores unread extra fields.

### Why it matters

Low severity. Committed `wots_c.kat` stanzas use valid 64-bit indices and unique keys, so `dune test` is unaffected today. However, `kat_number`'s documented `<= max` check fails completely at the `UINT64_MAX` boundary, masking `>= 2^64` overflows as `UINT64_MAX`.

## FND-023088 — libshrincs run_wots_kat conflates getline I/O errors with EOF and generate.sh ignores target names

- Severity: **informational** · Reviews: 3
- Full record: [FND-023088](https://shrincs.review/findings/FND-023088/)

In SHRINCS/libshrincs, test/wots/wots.c run_wots_kat treats getline() <= 0 as clean EOF without checking ferror(f), silently passing on partial reads or ENOMEM/EIO; test/spec/generate.sh validates only target count $# and ignores the declared target filenames passed by dune.

### What is happening

First, `run_wots_kat` terminates its read loop on `at_end = getline(&line, &capacity, f) <= 0` (line 495) and returns `rc` (line 514) without ever checking `ferror(f)`. Because POSIX `getline` returns `-1` for both clean EOF and stream or allocation errors (`EIO`, `EISDIR`, `ENOMEM`), a read error exits cleanly with `rc = 0` (and if `c.count > 0`, flushes the truncated stanza into `kat_check`). Second, `generate.sh` checks only `[ "$case_count" -ne "$#" ]` (lines 15–18) and never verifies that the hardcoded `case_%03d.v` filenames emitted by `kat_to_v.awk` match the declared target filenames `"$@"`.

### Why it matters

Yes. If `wots_c.kat` hits an I/O error, directory path, or allocation failure (or fails mid-file between stanzas), the C KAT runner silently reports `0` (pass) with zero or partial vector coverage. Likewise, `generate.sh` accepts mismatched or duplicate declared target names as long as `$# == case_count`.

## FND-024848 — kat_to_v.awk emit() drops stanzas lacking function, leaks stale field[] across stanzas, splits wots.c

- Severity: **low** · Reviews: 3
- Full record: [FND-024848](https://shrincs.review/findings/FND-024848/)

In SHRINCS/libshrincs (PIN-R1-libshrincs), test/spec/kat_to_v.awk emit() (L100-117) returns before delete field when function is absent, silently dropping trailing stanzas, leaking stale fields into subsequent Rocq proofs, and diverging from wots.c on whitespace-only lines.

### What is happening

At line 101, `emit()` checks only `if (!('function' in field)) return` without checking whether `field` is non-empty and before executing `delete field` (line 116). A trailing stanza with `key = value` lines but no `function` line is silently skipped with exit code `0`, whereas `wots.c` (lines 461–464, 499–508) fails with `KAT_MISMATCH`. Worse, a non-trailing stanza lacking `function` leaks all of its parsed keys across the blank line into the next stanza—either silently filling missing fields in the next Rocq `Example` file or triggering a misattributed duplicate-field failure at line 127. Separately, line 122 treats whitespace-only lines (`/^[[:space:]]*$/`) as stanza delimiters, whereas `wots.c` line 496 rejects them.

### Why it matters

Yes. Malformed KAT edits silently bypass Rocq vector verification or contaminate adjacent generated `.v` test cases while the C and awk harnesses disagree on whitespace-only lines.
