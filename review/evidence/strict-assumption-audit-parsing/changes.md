# Changes and sources — Parse Print Assumptions output and theorem/probe files strictly

Gate 4 keeps only ASCII `name : type` lines, so wrapped or Unicode-named axioms and the unsafe-kernel lines (guard, positivity, universe, UIP) are dropped. Short-name allowlisting can be spoofed by project constants. Gate 3 uses raw grep/sed on theorem.v and probe.v, so Example/Property, indented or attributed claims, and commented or shadowed probes escape pinning.

| File | Reason | Findings |
| --- | --- | --- |
| `proof/audit/declarations.awk` | Adds a list mode that prints each comment- and attribute-stripped command so the gates can read real command structure. | [FND-005952](https://shrincs.review/findings/FND-005952/) |
| `proof/audit/probe.v` | Prints constants fully qualified and queries theorems by their full Shrincs.theorem path so short names cannot be shadowed. | [FND-012079](https://shrincs.review/findings/FND-012079/) · [FND-005952](https://shrincs.review/findings/FND-005952/) |
| `proof/audit/check.sh` | Gate 3 now counts every claim keyword and rejects anything but queries in probe.v; gate 4 parses the whole Print Assumptions output and fails on unrecognized lines, wrapped lines and Unicode names included. | [FND-001506](https://shrincs.review/findings/FND-001506/) · [FND-012079](https://shrincs.review/findings/FND-012079/) · [FND-005952](https://shrincs.review/findings/FND-005952/) |
| `proof/audit/allowed.txt` | Lists allowed assumptions by full constant path so a project constant cannot pass under an allowlisted short name. | [FND-012079](https://shrincs.review/findings/FND-012079/) |