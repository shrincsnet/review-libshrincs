# Reproduction — Make the WOTS KAT parser reject malformed and missing vector input

Pinned source commit: `e33b4a62a686330f68b043e1c75ff70deeb8db71` (`SHRINCS/libshrincs`).

## Files changed

- `test/wots/wots.c`

## Cited source locations

- `docs/SSPROVE_SECURITY_REVIEW.tex:235-238` (`sec:trust`) — FND-150958
- `test/wots/wots.c:29-65` (`struct kat_case, kat_add`) — FND-150958

## Suggested fix for FND-150958

Validate exact line endings and NUL bounds before indexing `src[(2 * i) + 1]`, zero-initialize and track a required-field mask per stanza, reject unknown lines and incomplete trailing stanzas, and fail rather than skip when the vector file is missing (as later done on `main`).
