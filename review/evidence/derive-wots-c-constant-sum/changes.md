# Changes and sources — Derive the WOTS+C constant sum from chain parameters and fix its comment

The constant sum is a bare literal with no compile-time link to the chain width or count. The comment in src/wots.c, ceildiv(COUNT*MAX, 2), matches the BIP formula only when the width divides 128. This PR derives the value, adds static assertions, and corrects the comment.

| File | Reason | Findings |
| --- | --- | --- |
| `src/params.h` | Add compile-time checks that chain count, chain max and the constant sum follow from the chain width, and note in the comment that the constant is checked. | [FND-199376](https://shrincs.review/findings/FND-199376/) |
| `src/wots.c` | Add compile-time checks that the nibble-based digit splitting matches the configured chain width and count. | [FND-199376](https://shrincs.review/findings/FND-199376/) |