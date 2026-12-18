# Changes and sources — Harden declaration and import audit gates and make the audit scripts portable

Gate 2 exempts Variable/Context on the assumption they are discharged by a section, but Set Warnings can make them global axioms. Gate 6 only checks the literal Shrincs.internal prefix, so `From Shrincs Require` can reach internal modules. The awk script also depends on gawk-only ENDFILE and check.sh on Bash-4 mapfile, so EOF checks can be silently disabled on other platforms.

| File | Reason | Findings |
| --- | --- | --- |
| `proof/audit/declarations.awk` | Track Section/Module scopes so Variable, Variables and Context are only accepted inside a Section, reject Set Warnings, and allow only public Shrincs modules in From Shrincs Require imports of public definition files. | [FND-011020](https://shrincs.review/findings/FND-011020/) · [FND-004110](https://shrincs.review/findings/FND-004110/) |
| `proof/audit/declarations.awk` | Replace the gawk-only ENDFILE rule with an end_of_file helper called when a new file starts and in END. | [FND-023627](https://shrincs.review/findings/FND-023627/) |
| `proof/audit/check.sh` | Replace Bash 4 mapfile with portable while-read loops and update the gate 2 comment to match the stricter rule. | [FND-023627](https://shrincs.review/findings/FND-023627/) · [FND-011020](https://shrincs.review/findings/FND-011020/) |
| `proof/audit/statement.sh` | Strip nested comments before looking for the Check pin so a commented-out pin no longer counts. | [FND-023627](https://shrincs.review/findings/FND-023627/) |
| `proof/audit/test_hardening.sh` | Add fixtures that exercise each bypass (top-level Variable/Context, Set Warnings, Module Type, suffix imports, EOF checks across files, commented pins) and a few legitimate cases. | [FND-011020](https://shrincs.review/findings/FND-011020/) · [FND-004110](https://shrincs.review/findings/FND-004110/) · [FND-023627](https://shrincs.review/findings/FND-023627/) |