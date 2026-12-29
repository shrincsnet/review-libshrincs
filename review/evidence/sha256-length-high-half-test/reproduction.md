# Reproduction — Add SHA-256 test that exercises the high 32 bits of the message length

Pinned source commit: `e33b4a62a686330f68b043e1c75ff70deeb8db71` (`SHRINCS/libshrincs`).

## Files changed

- `test/sha256/sha256.c`

## Cited source locations

- `src/sha256.c:384-390` (`the two 32-bit stores of the 64-bit length field, high half (uint32_t)(inlen >> 29)`) — FND-318015
- `src/sha256.h:39-44` (`inlen bounded by 2^61 - 1, the documented range of the exported function and the precondition of spe`) — FND-318015
- `test/sha256/sha256.c:147-153` (`the two CAVS vector files the SHA-256 section reads, the longest message in them 6,400 bytes`) — FND-318015
- `test/sha256/sha256.c:89-114` (`the vector reader: a message is a hex literal on one Msg line, with no generated input`) — FND-318015
- `src/thash.c:68-75` (`the longest input any call inside src/ passes, 86 + msglen, at most 598 bytes`) — FND-318015

## Suggested fix for FND-318015

No vector alone closes it, since the reader takes a message only as a hex literal on one line and a 512 MiB case would mean a file twice that. Generating the message inside the harness closes it, and changes a test file.
