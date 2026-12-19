# Recorded evidence — Correct thash layout summary: address starts at byte 64, not 48

Question: Should the thash layout summary be corrected to list the three field starts as 16, 64 and 86, with 598 as the buffer size and 48 as the padding length?

## FND-105498 — The thash offset summary places the address at byte 48 instead of byte 64

- Severity: **informational** · Reviews: 2
- Full record: [FND-105498](https://shrincs.review/findings/FND-105498/)

The summary uses the length of the zero padding as the start of the address. Its own detailed list and src/thash.c place the address at byte 64. Using 48 in a layout check puts the first 16 address bytes in the padding.

### What is happening

The error is in the report about the C code. In src/thash.h, lines 19–21, the seed takes 16 bytes and the padding takes 48 more. The address therefore starts at byte 64, as src/thash.c, lines 49–51 and 72, specifies.

### Why it matters

A reader checking a byte layout against the summary would look for the first byte of the address inside the zero padding. For example, with a nonzero first address byte, that check would reject the correct layout. The conclusion about integer conversions still holds.
