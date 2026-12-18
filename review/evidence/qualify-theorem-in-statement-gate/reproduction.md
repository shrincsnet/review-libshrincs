# Reproduction — Stop statement.v from importing theorem unqualified and fail on notation overrides

Pinned source commit: `e33b4a62a686330f68b043e1c75ff70deeb8db71` (`SHRINCS/libshrincs`).

## Files changed

- `proof/audit/statement.sh`
- `proof/audit/statement.v`

## Cited source locations

- `proof/theorem.v:32-83` (`Theorem shrincs_correct_and_secure`) — FND-021689

## Suggested fix for FND-021689

Require the theorem module without importing it into the statement file, reference the theorem names with qualified paths, update the statement script's match pattern accordingly, and turn notation-override warnings into compile errors during gate five.
