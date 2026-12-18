#!/usr/bin/env bash
set -eu

names=$1
statement=$2
output=$3
shift 3

if ! [ -s "$names" ]; then
  printf 'No theorem names in %s\n' "$names" >&2
  exit 1
fi

# Drop nested comments and the text of comments so a commented-out pin does
# not count; coqc ignores it too. Newlines are kept.
strip_comments() {
  awk '
  {
    s = $0 "\n"
    for (i = 1; i <= length(s); i++) {
      c = substr(s, i, 1); p = substr(s, i, 2)
      if (depth) {
        if (c == "\n") printf "\n"
        if (cs) { if (p == "\"\"") i++; else if (c == "\"") cs = 0 }
        else if (c == "\"") cs = 1
        else if (p == "(*") { depth++; i++ }
        else if (p == "*)") { depth--; i++ }
        continue
      }
      if (st) {
        if (p == "\"\"") { printf "%s", p; i++ }
        else { printf "%s", c; if (c == "\"") st = 0 }
        continue
      }
      if (p == "(*") { depth++; i++; continue }
      if (c == "\"") st = 1
      printf "%s", c
    }
  }' "$1"
}

stripped=$(strip_comments "$statement")

while IFS= read -r theorem; do
  if ! printf '%s\n' "$stripped" | grep -q "^Check ($theorem :"; then
    printf 'Statement pin missing for %s in %s\n' "$theorem" "$statement" >&2
    exit 1
  fi
done < "$names"

if ! coqc "$@" "$statement" > "$output" 2>&1; then
  grep -v '^Fetching opaque proofs from disk' "$output" >&2 || true
  exit 1
fi
