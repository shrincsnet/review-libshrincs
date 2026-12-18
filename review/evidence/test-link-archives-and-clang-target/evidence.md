# Recorded evidence — Make functional tests actually link libshrincs archives and cover the clang build

Question: Should the functional tests link against libshrincs.a members rather than #include src/wots.c, and should lib/clang/libshrincs.a get its own functional test target?

## FND-009287 — test/wots/wots.c including src/wots.c prevents all five functional test binaries from linking libshrincs.a(wots.o)

- Severity: **low** · Reviews: 3
- Full record: [FND-009287](https://shrincs.review/findings/FND-009287/)

In libshrincs, test/wots/wots.c #includes ../../src/wots.c while test/dune links wots/wots.c before libshrincs.a across main, main-asan, main-msan, main-ccomp, and main-fanalyzer, so the linker never extracts wots.o from libshrincs.a—masking poisoned or missing archive members.

### What is happening

This finding answers `TASK-023961`: **yes**, `#include "../../src/wots.c"` in `test/wots/wots.c` completely prevents `test/main` (and `main-asan`, `main-msan`, `main-ccomp`, and `main-fanalyzer`) from ever extracting or executing the compiled `wots.o` archive member inside `libshrincs.a`:

1. **Static archive lazy extraction bypasses `wots.o` completely:** When linking `cc ... common.c sha256/sha256.c wots/wots.c runner.c ../lib/<cfg>/libshrincs.a`, `wots/wots.c` is compiled into a direct input object that exports strong global definitions of all three public symbols of `src/wots.c`: `shrincs_wots_c_pubkey_gen`, `shrincs_wots_c_sign`, and `shrincs_wots_c_pubkey_from_sig`. Because `wots.o` inside `libshrincs.a` defines **only** those three global symbols (`src/wots.c` L185–250; all eight helpers are `static`), no unresolved reference to any symbol in `wots.o` remains when the linker reaches `libshrincs.a`. Standard POSIX/ELF/Mach-O archive resolution therefore skips `wots.o` entirely without even reporting a duplicate-symbol error.
2. **Even compile flags diverge between `libshrincs.a(wots.o)` and `wots/wots.c`:** `test/dune` compiles `wots/wots.c` with `-D_DEFAULT_SOURCE=1 -I. -I../src -I../include` (`L35–36`) after `<stdio.h>`, `<stdlib.h>`, `<string.h>` (`test/wots/wots.c` L16–18), whereas `dune` compiles `lib/<cfg>/libshrincs.a(wots.o)` without `-D_DEFAULT_SOURCE=1` and without libc stdio/stdlib/string headers in scope (`dune` L34, L52, L74).
3. **Archive-only bugs go 100% undetected by `dune test` and `@test/check-ccomp`:** As demonstrated live below, even if `libshrincs.a(wots.o)` is completely broken (calling `abort()`) or completely omitted from `libshrincs.a`, `test/main` still builds, links with zero warnings/errors, and passes 100% of WOTS+C tests—while any real external consumer linking against `libshrincs.a` either crashes or fails to link!

## FND-012193 — libshrincs lib/clang/libshrincs.a has no functional test target and runs zero SHA-256 or WOTS+C vectors

- Severity: **informational** · Reviews: 3
- Full record: [FND-012193](https://shrincs.review/findings/FND-012193/)

In libshrincs, root dune builds six library archives including Clang -O2 lib/clang/libshrincs.a, yet test/dune defines functional test binaries only for gcc, asan, msan (-O1), ccomp, and fanalyzer. lib/clang links only into Linux-only ctgrind-clang, which verifies zero KAT outputs.

### What is happening

This finding concerns the `libshrincs` build and test matrix, not the SHRINCS signature scheme itself. While `test/dune` defines functional test binaries for `lib/gcc` (`main`), `lib/asan` (`main-asan`), `lib/msan` (`main-msan`, compiled with Clang at `-O1`), `lib/ccomp` (`main-ccomp`), and `lib/fanalyzer` (`main-fanalyzer`), it defines no `main-clang` test binary or `check-clang` alias for `lib/clang/libshrincs.a`. The Clang `-O2` archive is linked only into `ctgrind-clang` (`test/dune` lines 172–181), whose harness `test/ctgrind/ctgrind.c` (lines 28–63) runs no SHA-256 or WOTS+C reference vectors, never calls `shrincs_wots_c_pubkey_from_sig`, and never checks a single output byte.

### Why it matters

No current cryptographic bug is shown, because GCC `-O2`, CompCert `-O2`, ASan/UBSan, and Clang `-O1` MSan all execute the test suite. However, any Clang `-O2` miscompilation or wrong-output regression in `lib/clang/libshrincs.a` passes `dune test` and `dune build @check` undetected, and on `aarch64-darwin` (where Valgrind is unavailable per `flake.nix` lines 44–48 and 106–108), `lib/clang/libshrincs.a` is not even built by portable test aliases. Severity is **informational**.
