# Reproduction — Correct thash layout summary: address starts at byte 64, not 48

Pinned source commit: `e33b4a62a686330f68b043e1c75ff70deeb8db71` (`SHRINCS/libshrincs`).

## Files changed

- `src/thash.c`

## Cited source locations

- `src/thash.c:46-76` (`THASH_AT_PAD through THASH_BUF_BYTES and their uses in shrincs_thash`) — FND-105498
- `src/thash.h:19-49` (`Lengths of the seed, padding and address, message bound and shrincs_thash prototype`) — FND-105498
- `src/sha256.h:44-44` (`shrincs_sha256 length parameter`) — FND-105498
- `src/util.h:15-18` (`Length parameters of shrincs_memcpy and shrincs_memset`) — FND-105498

## Suggested fix for FND-105498

Change the summary to give the three starts as 16, 64 and 86. Label 598 as the buffer size. Keep 48 as the padding length.
