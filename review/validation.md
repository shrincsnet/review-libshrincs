# Verification & Combined Compatibility — `SHRINCS/libshrincs`

Pinned commit: `e33b4a62a686330f68b043e1c75ff70deeb8db71`

## Per-Proposal Sandbox Checks

| Branch | Files changed | Lines (+/-) | Command | Result |
| --- | --- | --- | --- | --- |
| `proposal/fix-wots-docs-claims` | 2 | +4/-2 | `mkdir -p _build && (cd _build && gcc -std=c99 -Wall -Wextra -Wpedantic -Werror -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all -I../src -I../include -c ../src/*.c && ar rcs libshrincs.a *.o) && gcc -std=c99 -Wall -Wextra -Wpedantic -Werror -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all -Isrc -Iinclude -Itest -D_DEFAULT_SOURCE=1 -o _build/main test/common.c test/sha256/sha256.c test/wots/wots.c test/runner.c _build/libshrincs.a && _build/main && rm -rf _build` | PASS |
| `proposal/pin-reference-source-in-gen-vectors` | 1 | +8/-7 | `mkdir -p _build && (cd _build && gcc -std=c99 -Wall -Wextra -Wpedantic -Werror -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all -I../src -I../include -c ../src/*.c && ar rcs libshrincs.a *.o) && gcc -std=c99 -Wall -Wextra -Wpedantic -Werror -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all -Isrc -Iinclude -Itest -D_DEFAULT_SOURCE=1 -o _build/main test/common.c test/sha256/sha256.c test/wots/wots.c test/runner.c _build/libshrincs.a && _build/main && rm -rf _build` | PASS |

## 3-Way Combined Merge Check

- Status: **CLEAN**
- Detail: All 2 proposal branches combined cleanly onto pinned main (3 total files touched).
- Combined changed files (3): `README.md`, `test/runner.c`, `test/spec/gen_vectors.py`
