# Changes and sources — Fix one-byte over-read in SHA-256 test hex_decode

hex_decode reads src[2*i] and src[2*i+1] before checking the high nibble, so a truncated even-length CAVS line reads one byte past the NUL. This triggers MSan errors in the test harness.

| File | Reason | Findings |
| --- | --- | --- |
| `test/sha256/sha256.c` | hex_decode now returns right after an invalid high nibble instead of reading the next byte, which could be past the string's NUL terminator. | [FND-021691](https://shrincs.review/findings/FND-021691/) |
| `test/sha256/sha256.c` | Added a regression test that decodes a truncated even-length string held in an exact-sized heap buffer, so a sanitizer catches any over-read. | [FND-021691](https://shrincs.review/findings/FND-021691/) |