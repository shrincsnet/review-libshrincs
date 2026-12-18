# Changes and sources — Make WOTS+C KAT parsing strict and consistent between C and awk

kat_number clamps values of 2^64 or more to UINT64_MAX, kat_add accepts duplicate keys, and run_wots_kat treats read errors as EOF. kat_to_v.awk drops stanzas without `function`, leaks stale fields into later stanzas, and handles whitespace-only lines differently from wots.c. generate.sh ignores the target names passed by dune.

| File | Reason | Findings |
| --- | --- | --- |
| `test/wots/wots.c` | Reject integers that overflow 64 bits, duplicate keys, fields no check read, read errors, and files with no usable case; add tests for each. | [FND-006502](https://shrincs.review/findings/FND-006502/) · [FND-023088](https://shrincs.review/findings/FND-023088/) |
| `test/spec/kat_to_v.awk` | Fail on a non-empty case without a function line, never carry fields into the next case, and treat only truly empty lines as case separators like the C reader. | [FND-024848](https://shrincs.review/findings/FND-024848/) |
| `test/spec/generate.sh` | Check that the generated case file names equal the declared targets, not just their count. | [FND-023088](https://shrincs.review/findings/FND-023088/) |