# Recorded evidence — Correct documentation claims about WOTS+C cross-checks and the chain function

Question: Should the test runner comment, README and security-review note be corrected so they match what the tests and the chain-hash collection actually do?

## FND-091568 — Tutorial test runner and README deny a WOTS+C reference cross-check that runs

- Severity: **informational** · Reviews: 3
- Full record: [FND-091568](https://shrincs.review/findings/FND-091568/)

At the tutorial commit, test/runner.c says there is no cross-check against a reference implementation for WOTS+C and README.md describes make test as only self-consistency, tamper and SHA-256 tests, yet the same runner executes eight WOTS+C known-answer cases generated from shrincs.py.

### What is happening

The same tree runs exactly that cross-check. The runner calls the WOTS+C test driver, whose known-answer section is headed as a cross-check against shrincs.py: eight committed cases generated from the reference implementation, byte-compared for public key, signature, counter and grinding value, with a mismatch failing the suite.

### Why it matters

A reader judging what make test guarantees is told the WOTS+C reference oracle does not exist and that correctness rests only on the proof, when the suite in fact checks the compiled code against reference answers. The tests themselves are fine; the description of them is stale, and the main tree already carries corrected wording.

## FND-092769 — A one-element compression call is the chain hash

- Severity: **informational** · Reviews: 2
- Full record: [FND-092769](https://shrincs.review/findings/FND-092769/)

The note says no collection exposes the challenged function. Concrete compression of a one-element list is the same truncated hash as the chain function at the same address, and the chain collection makes that call.

### What is happening

This is not a defect in SHRINCS. In the concrete hash that note uses, the chain function and the compression function are the same truncated hash of the seed, the padding, the address, and the message bytes. Compression of a one-element list flattens to that one block. At the same address, that call is the chain function. The chain function's collection makes that call, so a one-element list exposes the challenged function.

### Why it matters

A reader who trusts the sentence will think the concrete programs keep the challenged chain function out of its collection. They do not, for a one-element list at a chain address.
