# Recorded evidence — Stop statement.v from importing theorem unqualified and fail on notation overrides

Question: Should the statement-check gate require the theorem module without importing it and treat notation-override warnings as errors?

## FND-021689 — libshrincs Gate 5 imports theorem unqualified under -notation-overridden, allowing /\ hijack in theorem.v

- Severity: **low** · Reviews: 3
- Full record: [FND-021689](https://shrincs.review/findings/FND-021689/)

In SHRINCS/libshrincs, proof/audit/statement.v imports theorem unqualified while check.sh suppresses -notation-overridden, letting proof/theorem.v alone redefine type_scope /\ to True and bypass all 7 audit gates with statement.v untouched.

### What is happening

The audited statement file imports the theorem module unqualified, bringing any notations exported by that file into scope, while the audit script explicitly suppresses notation-override warnings. Because gate two blocks only axiom keywords and gate six skips the theorem file itself, editing only the theorem file to redefine logical conjunction to a trivial always-true operator makes the unmodified statement file re-parse the three-part main theorem as trivially true. All seven audit gates pass with zero changes to any audit script or public specification file.

### Why it matters

The currently committed proofs are intact, so no cryptographic property is broken today. However, gate five fails its core defense-in-depth guarantee of locking the theorem statement against edits confined to the theorem file.
