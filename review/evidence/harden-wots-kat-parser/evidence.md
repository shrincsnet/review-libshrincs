# Recorded evidence — Make the WOTS KAT parser reject malformed and missing vector input

Question: Should the test/wots/wots.c KAT parser bounds-check hex decoding, require every field per stanza, and fail when the vector file is missing?

## FND-150958 — Tutorial test/wots/wots.c KAT parser reads past NUL, passes uninitialized buffers, and skips missing files

- Severity: **low** · Reviews: 3
- Full record: [FND-150958](https://shrincs.review/findings/FND-150958/)

In libshrincs tutorial commit 0c572e74, test/wots/wots.c kat_hex_decode reads past NUL on truncated lines, run_wots_kat passes uninitialized or stale stack buffers with no seen mask, accepts trailing garbage, and skips absent wotsc.kat with exit 0.

### What is happening

This is about the `libshrincs` tutorial branch test harness, not the SHRINCS signature scheme itself. `kat_hex_decode` reads `src[(2 * i) + 1]` before testing whether `src[2 * i]` is a valid hex character or NUL, reading one byte past the string terminator on truncated inputs, and never checks for trailing characters after the expected hex digits. `run_wots_kat` leaves all eight case buffers uninitialized without tracking which fields were read, silently ignores unknown lines and trailing partial stanzas, accepts trailing garbage after `counter`, and exits zero when the vector file is missing.

### Why it matters

The committed `wotsc.kat` file is well-formed and the verified WOTS+C C implementation is unaffected. However, a corrupted, truncated, or missing reference vector file can silently pass the tutorial test suite or trigger ISO C99 undefined behavior under sanitizers, undermining the tutorial branch's cross-check against the Python reference vectors.
