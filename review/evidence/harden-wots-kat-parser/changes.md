# Changes and sources — Make the WOTS KAT parser reject malformed and missing vector input

The kat_hex_decode function can read past the terminating NUL on truncated lines. run_wots_kat can pass uninitialised or stale buffers because it tracks no required fields. It also accepts trailing garbage and exits 0 when wotsc.kat is absent. This PR makes the parser strict and fail-closed.

| File | Reason | Findings |
| --- | --- | --- |
| `test/wots/wots.c` | kat_add now rejects a repeated field name in a stanza instead of letting the first value silently win. | [FND-150958](https://shrincs.review/findings/FND-150958/) |
| `test/wots/wots.c` | Added a negative test proving the parser rejects truncated or non-hex input, duplicate fields, separator-less lines, incomplete stanzas and a missing vector file. | [FND-150958](https://shrincs.review/findings/FND-150958/) |