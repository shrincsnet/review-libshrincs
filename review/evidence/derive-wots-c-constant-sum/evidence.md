# Recorded evidence — Derive the WOTS+C constant sum from chain parameters and fix its comment

Question: Should the WOTS+C constant sum 240 be derived from the chain width and count with a compile-time check, instead of being a bare literal with a misleading comment?

## FND-199376 — The constant sum 240 is a bare literal with no guard, and a libshrincs comment gives a different formula

- Severity: **informational** · Reviews: 3
- Full record: [FND-199376](https://shrincs.review/findings/FND-199376/)

The BIP derives WOTS_C_CONSTANT_SUM by formula, but the hashstone C++ verifier and libshrincs write 240 as a literal with no compile-time tie to the chain width. The libshrincs comment ceildiv(COUNT*MAX, 2) matches the BIP formula only when the width divides 128.

### What is happening

This concerns two C implementations of SHRINCS, not the scheme itself. Neither ties 240 to the chain width through a compile-time check, a derivation or a named test, and both hard-code four-bit digits when splitting the hash. The libshrincs comment is also not the BIP's formula: the two agree at width 4, but differ at widths such as 3, 5, 6 and 7.

### Why it matters

At the deployed width of 4 nothing differs, so no signature is affected. If someone edits the width, the literal and the digit splitting do not follow, and the only symptom is valid test vectors failing at run time with no pointer to the cause. A reader who trusts the comment would also compute the wrong constant for widths that do not divide 128.
