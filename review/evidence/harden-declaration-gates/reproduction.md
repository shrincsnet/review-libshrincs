# Reproduction — Harden declaration and import audit gates and make the audit scripts portable

Pinned source commit: `e33b4a62a686330f68b043e1c75ff70deeb8db71` (`SHRINCS/libshrincs`).

## Files changed

- `proof/audit/check.sh`
- `proof/audit/declarations.awk`
- `proof/audit/statement.sh`
- `proof/audit/test_hardening.sh`

## Cited source locations

- `proof/theorem.v:32-87` (`shrincs_correct_and_secure; sha256_c_correct`) — FND-011020
- `proof/theorem.v:32-87` (`shrincs_correct_and_secure; sha256_c_correct`) — FND-004110
- `proof/theorem.v` (`proof/audit/statement.sh (L14-19), proof/audit/declarations.awk (L92-97), proof/audit/check.sh (L68,`) — FND-023627

## Suggested fix for FND-011020

Track `Section` / `End` depth in `declarations.awk`, reject `Variable`, `Variables`, and `Context` at depth zero (including inside `Module Type`), and reject `Set Warnings`.

## Suggested fix for FND-004110

For `From Shrincs Require` commands in public definition files, allow only explicit top-level public module names (`spec`, `sha256`, `contracts`, `games`, `schemes`) and `clight.*`, or verify the compiled dependency graph via `rocq dep` against `Shrincs.internal`.

## Suggested fix for FND-023627

Parse `statement.v` through a comment-stripping lexer (like `declarations.awk`) before matching `Check (<theorem> :`, replace `ENDFILE` in `declarations.awk` with a portable EOF helper called on `NR > 1 && FNR == 1` and in `END`, and replace `mapfile -t` with a portable `while IFS= read -r` loop.
