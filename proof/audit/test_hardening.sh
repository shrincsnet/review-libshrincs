#!/usr/bin/env bash
# Negative and positive fixtures for the hardened audit scripts.
# Run from anywhere: bash proof/audit/test_hardening.sh
# Needs only awk and bash (no Rocq).

set -u
here=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
failures=0

# expect <0|1> <label> <awk args...>   (1 means the audit must reject)
expect() {
  want=$1; label=$2; shift 2
  if awk "$@" > /dev/null 2>&1; then got=0; else got=1; fi
  if [ "$got" -ne "$want" ]; then
    printf 'FAIL: %s (wanted status %s, got %s)\n' "$label" "$want" "$got" >&2
    failures=$((failures + 1))
  fi
}

AWK="$here/declarations.awk"

cat > "$tmp/top_variable.v" <<'EOF'
Set Warnings "-x".
Variable A : Type.
EOF
cat > "$tmp/top_variable_only.v" <<'EOF'
Variable A : Type.
EOF
cat > "$tmp/top_context.v" <<'EOF'
Context (A : Type).
EOF
cat > "$tmp/set_warnings.v" <<'EOF'
Set Warnings "-declaration-outside-section".
EOF
cat > "$tmp/module_type_variable.v" <<'EOF'
Module Type T.
Variable A : Type.
End T.
EOF
cat > "$tmp/section_variable.v" <<'EOF'
Section S.
Variable A : Type.
Context (B : Type).
End S.
Variable C : Type.
EOF
cat > "$tmp/section_ok.v" <<'EOF'
Section S.
Variable A : Type.
End S.
Module Hash := Foo.bar.
EOF
cat > "$tmp/open_comment.v" <<'EOF'
(* never closed
EOF
cat > "$tmp/fine.v" <<'EOF'
Definition x := 1.
EOF
cat > "$tmp/import_public.v" <<'EOF'
From Shrincs Require Import spec.
From Shrincs Require Import clight.sha256.
From Stdlib Require Import List.
EOF
cat > "$tmp/import_suffix.v" <<'EOF'
From Shrincs Require Import vst.link.
EOF
cat > "$tmp/import_internal.v" <<'EOF'
From Shrincs.internal.vst Require Import link.
EOF

expect 1 "Variable at top level"        -f "$AWK" "$tmp/top_variable_only.v"
expect 1 "Context at top level"         -f "$AWK" "$tmp/top_context.v"
expect 1 "Set Warnings"                 -f "$AWK" "$tmp/set_warnings.v"
expect 1 "Set Warnings with Variable"  -f "$AWK" "$tmp/top_variable.v"
expect 1 "Variable in Module Type"      -f "$AWK" "$tmp/module_type_variable.v"
expect 1 "Variable after Section ends" -f "$AWK" "$tmp/section_variable.v"
expect 0 "Variable inside Section"      -f "$AWK" "$tmp/section_ok.v"
expect 1 "unclosed comment"             -f "$AWK" "$tmp/open_comment.v"
expect 1 "unclosed comment in 1st file" -f "$AWK" "$tmp/open_comment.v" "$tmp/fine.v"
expect 0 "clean file"                   -f "$AWK" "$tmp/fine.v"
expect 0 "public imports"               -v forbid_internal=1 -f "$AWK" "$tmp/import_public.v"
expect 1 "suffix import of internal"    -v forbid_internal=1 -f "$AWK" "$tmp/import_suffix.v"
expect 1 "explicit internal import"     -v forbid_internal=1 -f "$AWK" "$tmp/import_internal.v"

# statement.sh must not count a commented-out pin. It fails on the missing
# pin before it ever calls coqc.
printf 'thm\n' > "$tmp/names"
cat > "$tmp/statement.v" <<'EOF'
(* old pin, kept for reference
(* nested *)
Check (thm : True).
*)
Definition unrelated := 0.
EOF
if bash "$here/statement.sh" "$tmp/names" "$tmp/statement.v" "$tmp/out" > /dev/null 2>&1; then
  printf 'FAIL: commented-out Check pin was accepted\n' >&2
  failures=$((failures + 1))
fi

if [ "$failures" -ne 0 ]; then
  printf '%s hardening check(s) failed\n' "$failures" >&2
  exit 1
fi
echo "audit hardening checks passed"
