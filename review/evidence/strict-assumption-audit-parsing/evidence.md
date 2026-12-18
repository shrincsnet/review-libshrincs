# Recorded evidence — Parse Print Assumptions output and theorem/probe files strictly

Question: Should the honesty gate parse the full Print Assumptions output and the real command structure of theorem.v and probe.v instead of using anchored greps?

## FND-001506 — libshrincs's proof audit drops the unsafe-kernel lines of Print Assumptions, so a guard or positivity bypass passes all seven gates

- Severity: **low** · Reviews: 3
- Full record: [FND-001506](https://shrincs.review/findings/FND-001506/)

check.sh gate 4 keeps only 'name : type' lines of Print Assumptions. Rocq 9.2 prints guard, positivity, universe and UIP bypasses and an inconsistent Theory as other line shapes, and gates 1-2 do not search for them, so the honesty gate can report a smaller trust base than the kernel uses.

## FND-012079 — libshrincs gate 4 drops wrapped or Unicode axioms and allows short-name spoofing of allowed.txt

- Severity: **low** · Reviews: 3
- Full record: [FND-012079](https://shrincs.review/findings/FND-012079/)

In libshrincs proof/audit/check.sh L133-145, gate 4 filters Print Assumptions with ASCII '^[A-Za-z_][^[:space:]]* : ' and diffs bare names against allowed.txt. Wrapped or Unicode-initial Constant axioms are dropped, and project constants can spoof allowlisted short names.

### What is happening

This finding concerns the `libshrincs` proof-audit script, not the SHRINCS scheme itself. Gate 4 misses three kinds of constant axioms from `Print Assumptions`. First, `probe.v` does not enable fully qualified printing and gate 4 discards the type after the colon, so a project module declaring an allowlisted short name such as `Axioms.R` of type `False` passes whenever the real library constant is unreached. Second, when a printed constant exceeds 4000 columns or wraps, Rocq breaks after the colon with no trailing space, so the ` : ` filter drops it. Third, Rocq accepts non-ASCII Unicode letters starting identifiers, which ASCII `^[A-Za-z_]` drops.

### Why it matters

All 84 current proof files are clean, so no proved SHRINCS or SHA-256 property is shown broken. However, gate 4 can report `gates 0-6 green` and label a project `False` axiom with a library provenance note. Severity is **low**.

## FND-005952 — libshrincs gate 3 misses prefixed/Example claims in theorem.v and commented/shadowed probes in probe.v

- Severity: **low** · Reviews: 2
- Full record: [FND-005952](https://shrincs.review/findings/FND-005952/)

In SHRINCS/libshrincs at e33b4a62, gate 3 in proof/audit/check.sh L117-125 uses raw anchored grep/sed on theorem.v and probe.v, so Example/Property or indented/attributed claims escape pinning and block-commented or locally shadowed Print Assumptions in probe.v pass gates 3 and 4.

### What is happening

Gate 3 relies on raw line-anchored `sed` and `grep` checks without parsing Rocq commands or comments. In `theorem.v`, any claim using `Example`, `Property`, `Goal`, or `Definition`, or preceded by whitespace, a comment, an attribute, or a modifier (such as `Local` or `#[export]`), or separated by a tab, escapes both patterns and is never probed or statement-pinned. In `probe.v`, wrapping `Print Assumptions <name>.` inside a multi-line `(* ... *)` comment or adding `Local Definition <name> := I.` still satisfies gate 3 while dropping or emptying that theorem's assumption cone in gate 4.

### Why it matters

Low severity. At the pinned commit, `proof/theorem.v` contains only the two unindented `Theorem` declarations and `proof/audit/probe.v` probes both without comments or local shadowing, so no current proof or SHRINCS security claim is broken. The bug defeats both documented enforcement goals of gate 3 against future edits to `theorem.v` or `probe.v`.
