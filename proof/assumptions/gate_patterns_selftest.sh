#!/usr/bin/env bash
# Stricter matching for the assumption check gates, with self-tests.
#
# Gate 1: proof-gap keywords may be followed by whitespace, newlines or
# comments before the dot, and `Admit Obligations` is also a proof gap.
# Gate 2: the allowlist is tested against the path field only, anchored
# at the start of the printed `path:line:text` record.
set -eu

# Print a Rocq source file with (possibly nested) comments blanked out.
strip_comments() {
  perl -0777 -pe '1 while s/\(\*(?:(?!\(\*|\*\)).)*\*\)/ /gs' "$1"
}

# Exit 0 when the file contains a proof gap.
gate1_matches() {
  strip_comments "$1" | perl -0777 -ne \
    'exit((/\b(?:Admitted|admit|give_up)\s*\./ || /\bAdmit\s+Obligations\b/) ? 0 : 1)'
}

# Read `path:line:text` records, print the ones outside the allowlist.
gate2_unallowed() {
  grep -Ev '^ssprove/axioms\.v:[0-9]+:' || true
}

fail=0
check_gap() {
  if gate1_matches "$1"; then :; else echo "FAIL: gate 1 missed: $2"; fail=1; fi
}
check_clean() {
  if gate1_matches "$1"; then echo "FAIL: gate 1 flagged clean file: $2"; fail=1; fi
}

tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

printf 'Lemma a : True.\nProof. exact I. Admitted .\n' > "$tmp/spaced.v"
printf 'Lemma a : True.\nProof. exact I. Admitted (* later *) .\n' > "$tmp/commented.v"
printf 'Lemma a : True.\nProof. exact I. Admitted\n.\n' > "$tmp/newline.v"
printf 'Lemma a : True.\nProof. admit .\n' > "$tmp/admit.v"
printf 'Lemma a : True.\nProof. give_up\n.\n' > "$tmp/give_up.v"
printf 'Admit Obligations.\n' > "$tmp/obl.v"
printf 'Lemma a : True.\nProof. exact I. Qed.\n(* Admitted. is not used here *)\n' > "$tmp/clean.v"

check_gap "$tmp/spaced.v" 'spaced Admitted .'
check_gap "$tmp/commented.v" 'Admitted with comment before the dot'
check_gap "$tmp/newline.v" 'Admitted with newline before the dot'
check_gap "$tmp/admit.v" 'spaced admit .'
check_gap "$tmp/give_up.v" 'give_up with newline before the dot'
check_gap "$tmp/obl.v" 'Admit Obligations'
check_clean "$tmp/clean.v" 'proof gap only inside a comment'

expect_kept() {
  out=$(printf '%s\n' "$1" | gate2_unallowed)
  if [ -z "$out" ]; then echo "FAIL: gate 2 dropped: $2"; fail=1; fi
}
expect_dropped() {
  out=$(printf '%s\n' "$1" | gate2_unallowed)
  if [ -n "$out" ]; then echo "FAIL: gate 2 kept allowlisted: $2"; fail=1; fi
}

expect_kept 'ssprove/lib/x.v:3:Axiom foo : True. (* ssprove/axioms.v: ok *)' 'comment naming axioms.v'
expect_kept 'lib/ssprove/axioms.v:3:Axiom a : True.' 'nested path ending in axioms.v'
expect_kept 'ssprove/lib/sig/eucma.v:9:Axiom a : True.' 'unrelated file'
expect_dropped 'ssprove/axioms.v:12:Axiom a : True.' 'real axioms.v line'

if [ "$fail" -ne 0 ]; then exit 1; fi
echo 'gate pattern self-tests passed'
