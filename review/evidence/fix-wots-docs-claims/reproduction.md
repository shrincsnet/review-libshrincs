# Reproduction — Correct documentation claims about WOTS+C cross-checks and the chain function

Pinned source commit: `e33b4a62a686330f68b043e1c75ff70deeb8db71` (`SHRINCS/libshrincs`).

## Files changed

- `README.md`
- `test/runner.c`

## Cited source locations

- `docs/SSPROVE_SECURITY_REVIEW.tex:107-115` (`tutorial document at the same commit as the runner, README, tests and vectors discussed`) — FND-091568
- `test/wots/wots.c:720-729` (`run_wots_tests reference known-answer run on main, for contrast`) — FND-091568
- `docs/SSPROVE_SECURITY_REVIEW.tex:714-716` (`collection does not expose the challenged function`) — FND-092769

## Suggested fix for FND-091568

Update the runner comment and the README line in the tutorial tree to name the WOTS+C known-answer cross-check against the reference implementation, as the main tree already does, keeping the note that the committed vectors need no Python or reference checkout to run.

## Suggested fix for FND-092769

Say that a one-element compression at a caller-chosen address is the chain function, or stop that collection from accepting a one-element list at a chain address.
