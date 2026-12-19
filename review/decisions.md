# Proposal & Decision Index — `SHRINCS/libshrincs`

| Bucket | Slug | Severity | Findings | Title / Question | Rationale |
| --- | --- | --- | --- | --- | --- |
| `draft_pr` | `fix-wots-docs-claims` | informational | FND-091568, FND-092769 | Correct documentation claims about WOTS+C cross-checks and the chain function | Both findings are informational documentation corrections that touch the same documentation set and need no design decision. Grouping them into one docs PR avoids two tiny PRs. The code-change alternative in FND-092769 is not needed, since the wording fix resolves the discrepancy. |
| `draft_pr` | `pin-reference-source-in-gen-vectors` | informational | FND-107087 | Load pinned reference source directly in gen_vectors.py, bypassing bytecode cache | The fix is specific and confined to one file, and it can be verified by regenerating the vectors. It is a different subsystem (vector-generation tooling) from the docs fixes, so it gets its own PR. |
