#!/usr/bin/env bash
# Checks that kat_to_v.awk rejects malformed fields and accepts CRLF and 'none' grind vectors.
#
#   bash test/spec/test_kat_to_v.sh
set -euo pipefail

here=$(cd "$(dirname "$0")" && pwd)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

hex() { printf '00%.0s' $(seq 1 "$1"); }

run() { awk -v out="$work" -f "$here/kat_to_v.awk" "$work/case.kat" >/dev/null 2>&1; }

expect_reject() {
  local name=$1
  shift
  printf "$@" > "$work/case.kat"
  if run; then
    printf 'test_kat_to_v: %s was accepted\n' "$name" >&2
    exit 1
  fi
}

expect_accept() {
  local name=$1
  shift
  printf "$@" > "$work/case.kat"
  if ! run; then
    printf 'test_kat_to_v: %s was rejected\n' "$name" >&2
    exit 1
  fi
}

f_case='function = F\npk_seed = %s\nheight = %s\nindex = 0\nchain_index = 0\nhash_index = 0\nM_1 = %s\noutput = %s\n'

expect_accept 'well-formed F case' "$f_case" "$(hex 16)" 0 "$(hex 16)" "$(hex 16)"
expect_reject 'short pk_seed' "$f_case" 00 0 "$(hex 16)" "$(hex 16)"
expect_reject 'empty pk_seed' "$f_case" empty 0 "$(hex 16)" "$(hex 16)"
expect_reject 'long M_1' "$f_case" "$(hex 16)" 0 "$(hex 17)" "$(hex 16)"
expect_reject 'oversized U8' "$f_case" "$(hex 16)" 256 "$(hex 16)" "$(hex 16)"

grind='function = wots_c_grind_to_constant_sum\npk_seed = %s\nmessage_digest = %s\nnode_height = 0\nnode_index = 0\noutput = %s\n'

expect_accept 'grind output none' "$grind" "$(hex 16)" "$(hex 32)" none
expect_reject 'wildcard grind counter' "$grind" "$(hex 16)" "$(hex 32)" '_ : 1'
expect_reject 'oversized grind counter' "$grind" "$(hex 16)" "$(hex 32)" '65536 : 1'

expect_accept 'CRLF file' 'function = base_2b\r\nx = 00\r\nb = 4\r\noutlen = 1\r\noutput = 0\r\n'

printf 'test_kat_to_v: ok\n'
