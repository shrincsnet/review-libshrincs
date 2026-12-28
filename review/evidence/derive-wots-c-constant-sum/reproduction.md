# Reproduction — Derive the WOTS+C constant sum from chain parameters and fix its comment

Pinned source commit: `e33b4a62a686330f68b043e1c75ff70deeb8db71` (`SHRINCS/libshrincs`).

## Files changed

- `src/params.h`
- `src/wots.c`

## Cited source locations

- `src/crypto/shrincs.cpp:24-56` — FND-199376
- `src/crypto/shrincs.cpp:156-165` — FND-199376
- `src/params.h:16-22` — FND-199376
- `src/wots.c:132-141` — FND-199376
- `bip-0363.md:1636-1650` — FND-199376

## Suggested fix for FND-199376

Derive the constant from the width and count with the BIP formula (or add a static_assert comparing it), replace the comment with the exact formula, and add a static_assert that the digit splitting matches the width.
