# Changes and sources — Correct thash layout summary: address starts at byte 64, not 48

The summary in the thash documentation confuses the length of the zero padding (48) with the start of the address (64). Its own detailed list and src/thash.c both use byte 64. The edit is documentation only and has no behavior change.

| File | Reason | Findings |
| --- | --- | --- |
| `src/thash.c` | Spell out that the fields start at 16, 64 and 86, that 598 is the buffer size and that 48 is only the padding length. | [FND-105498](https://shrincs.review/findings/FND-105498/) |