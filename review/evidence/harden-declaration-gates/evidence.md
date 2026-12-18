# Recorded evidence — Harden declaration and import audit gates and make the audit scripts portable

Question: Should the declaration audit track Section depth, reject Set Warnings, restrict From Shrincs Require imports, and avoid gawk/Bash-4-only constructs?

## FND-011020 — libshrincs gate 2 allows Set Warnings with Variable and Context outside sections to declare global axioms

- Severity: **low** · Reviews: 3
- Full record: [FND-011020](https://shrincs.review/findings/FND-011020/)

Gate 2 in libshrincs (proof/audit/declarations.awk) exempts Variable, Variables, and Context assuming section discharge, without tracking sections or blocking Set Warnings. In Rocq 9.2, disabling declaration-outside-section or context-outside-section turns them into global axioms passing gate 2.

### What is happening

This concerns the `libshrincs` proof-audit scanner, not the SHRINCS scheme. Although Rocq rejects an unclosed `Section` at EOF and treats out-of-section `Variable` and `Context` as errors by default, both checks are suppressible warnings (`declaration-outside-section` and `context-outside-section`). Because `declarations.awk` never tracks open `Section` blocks or rejects `Set Warnings`, a file can disable those warnings and declare top-level or `Module Type` `Variable`, `Variables`, or `Context` assumptions (and typeclass instances) as real global axioms while passing gate 2.

### Why it matters

Low severity. All 82 non-audit `.v` files at this commit have zero `Set Warnings` commands and keep every `Variables` and `Context` binder inside a closed `Section`, and any global axiom used in the two headline theorems still appears in gate 4 `Print Assumptions`. However, gate 2 fails its stated guarantee of catching unused or auxiliary smuggled assumptions by source text.

## FND-004110 — libshrincs gate 6 misses From Shrincs Require imports of all 76 Shrincs.internal modules

- Severity: **low** · Reviews: 3
- Full record: [FND-004110](https://shrincs.review/findings/FND-004110/)

Gate 6 in libshrincs proof/audit/declarations.awk rejects only imports whose prefixed path starts with Shrincs.internal. Under Rocq 9.2 load-path resolution, From Shrincs Require resolves suffix paths, so public definitions can import all 76 internal modules without failing gate 6.

### What is happening

This finding is about the `libshrincs` proof-audit script, not about the SHRINCS signature scheme itself. When a file writes `From Shrincs Require Import` followed by a subpath that omits the word `internal`, Rocq 9.2 resolves that subpath as a suffix beneath the `Shrincs` root even under recursive `-Q` load paths. Because `declarations.awk` only checks whether the root plus the written module name begins with `Shrincs.internal`, every one of the 76 internal modules can be imported into any public definition file while passing all seven audit gates.

### Why it matters

Low severity. None of the five public definition files at this commit imports an internal module, so no proof or SHRINCS security property is broken today. However, gate 6 cannot catch a future public-definition edit that pulls in internal proof code through a shortened `From Shrincs Require` path.

## FND-023627 — libshrincs statement.sh matches block-commented Check pins and declarations.awk uses gawk-only ENDFILE

- Severity: **low** · Reviews: 3
- Full record: [FND-023627](https://shrincs.review/findings/FND-023627/)

In SHRINCS/libshrincs, proof/audit/statement.sh L15 uses raw grep matching block-commented (* Check (...) *) lines in statement.v (skipping Gate 5 type checks), declarations.awk L92 uses gawk-only ENDFILE (disabling EOF checks on POSIX/BSD awk), and check.sh uses Bash-4 mapfile.

### What is happening

Three defects weaken these checks. First, `statement.sh` line 15 never strips Rocq comments, so enclosing `Check (<theorem> : ...).` inside a multiline `(* ... *)` comment still matches `^Check ($theorem :` while `coqc` ignores it completely. Second, `ENDFILE` is a GNU `gawk`-only extension; on POSIX `awk`, `mawk`, or macOS BSD `awk`, `ENDFILE` evaluates as an uninitialized false pattern and never executes, silently dropping all four EOF checks (and failing `proof/audit/test.sh` line 47). Third, `mapfile -t` fails on macOS `/bin/bash` 3.2 despite `#!/usr/bin/env bash`.

### Why it matters

Moderately, for audit-harness hardening and portability. The comment-blind Gate 5 check weakens `statement.sh`'s guarantee that `statement.v` cannot silently drop a pin, and the `gawk`/Bash-4 dependencies break standalone runs outside the Nix devShell on supported `aarch64-darwin` and Debian (`mawk`) hosts.
