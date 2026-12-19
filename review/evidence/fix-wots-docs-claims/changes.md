# Changes and sources — Correct documentation claims about WOTS+C cross-checks and the chain function

The tutorial tree's runner comment and README say there is no reference cross-check for WOTS+C, but the runner executes eight known-answer cases generated from shrincs.py. Separately, the security-review note says no collection exposes the challenged function, yet a one-element compression at a chain address is the chain hash. Both are wording fixes that bring the docs in line with the code.

| File | Reason | Findings |
| --- | --- | --- |
| `test/runner.c` | The header comment now says the WOTS+C known-answer cases are a cross-check against the reference shrincs.py and need no Python to run. | [FND-091568](https://shrincs.review/findings/FND-091568/) |
| `README.md` | The vectors paragraph now names the WOTS+C known-answer cross-check next to the other tests and notes that the committed vectors need no Python or reference checkout. | [FND-091568](https://shrincs.review/findings/FND-091568/) |