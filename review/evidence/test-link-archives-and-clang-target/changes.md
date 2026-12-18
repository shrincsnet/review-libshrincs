# Changes and sources — Make functional tests actually link libshrincs archives and cover the clang build

test/wots/wots.c includes ../../src/wots.c and is linked before libshrincs.a. The linker never extracts wots.o from the archive, so poisoned or missing archive members go unnoticed in all five test binaries. The Clang -O2 archive has no functional test at all, only a KAT-less ctgrind check.

| File | Reason | Findings |
| --- | --- | --- |
| `test/wots/wots.c` | Rename the included copy's public WOTS+C entry points so the test binary links them from libshrincs.a instead of shadowing the archive member. | [FND-009287](https://shrincs.review/findings/FND-009287/) |
| `test/dune` | Add a main-clang binary and check-clang alias that run the full C test runner against lib/clang/libshrincs.a. | [FND-012193](https://shrincs.review/findings/FND-012193/) |
| `dune` | Include test/check-clang in the root check alias. | [FND-012193](https://shrincs.review/findings/FND-012193/) |