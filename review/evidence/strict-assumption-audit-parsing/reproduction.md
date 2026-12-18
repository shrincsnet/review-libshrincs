# Reproduction — Parse Print Assumptions output and theorem/probe files strictly

Pinned source commit: `e33b4a62a686330f68b043e1c75ff70deeb8db71` (`SHRINCS/libshrincs`).

## Files changed

- `proof/audit/allowed.txt`
- `proof/audit/check.sh`
- `proof/audit/declarations.awk`
- `proof/audit/probe.v`

## Cited source locations

- `proof/theorem.v:32-87` (`shrincs_correct_and_secure; sha256_c_correct`) — FND-001506
- `proof/theorem.v:32-87` (`shrincs_correct_and_secure; sha256_c_correct`) — FND-012079
- `proof/theorem.v:32-87` (`shrincs_correct_and_secure; sha256_c_correct`) — FND-005952

## Suggested fix for FND-012079

Add `Set Printing Fully Qualified.` to `proof/audit/probe.v`, list full constant paths and types in `allowed.txt`, and parse `probe.out` strictly across wrapped lines and Unicode names.

## Suggested fix for FND-005952

Parse `theorem.v` and `probe.v` with the comment- and attribute-stripping command scanner (`declarations.awk`), list every assertion keyword (`Example`, `Property`, `Goal`, `Definition`), reject any non-query declaration in `probe.v`, and require fully qualified `Print Assumptions Shrincs.theorem.<name>.` queries.
