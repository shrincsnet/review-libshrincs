# Changes and sources — Stop statement.v from importing theorem unqualified and fail on notation overrides

statement.v imports theorem unqualified while check.sh suppresses -notation-overridden. theorem.v can therefore redefine `/\` in type_scope and make the pinned statements trivially true without touching statement.v.

| File | Reason | Findings |
| --- | --- | --- |
| `proof/audit/statement.v` | Require the theorem module without importing it and pin the theorems by qualified name, so notations from theorem.v cannot alter how the reviewed statements are read. | [FND-021689](https://shrincs.review/findings/FND-021689/) |
| `proof/audit/statement.sh` | Match the qualified theorem names in the pin check to follow the statement.v change. | [FND-021689](https://shrincs.review/findings/FND-021689/) |