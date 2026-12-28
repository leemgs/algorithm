#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
for src in *.c; do
  "${CC:-cc}" -std=c11 -Wall -Wextra -Wpedantic -Werror "$src" -o "$dir/${src%.c}"
done
printf '%s\n' 0 -1 2 3 4 -1 | "$dir/hash-table" | grep -q '검색되었습니다'
printf '%s\n' 0 1 2 3 4 0 | "$dir/hash-table" | grep -q '검색되었습니다'
printf '%s\n' 1 2 3 4 5 0 | "$dir/hash-table" | grep -q '입력하신 값은 없습니다'
if printf 'x\n' | "$dir/hash-table"; then
  echo 'Invalid input unexpectedly accepted' >&2
  exit 1
fi
for invalid in 9999999999999999999999999999999999 0abc + -; do
  if printf '%s\n' 1 2 3 4 5 "$invalid" | "$dir/hash-table" >/dev/null; then
    echo "Invalid search key unexpectedly accepted: $invalid" >&2
    exit 1
  fi
done
"$dir/hash_table1" | grep -q '37'
"$dir/hash-function-seq-search" >/dev/null
[[ $("$dir/linked_list_two_nodes") == $'10\n20' ]]
[[ $("$dir/linked_list_add_first") == $'30\n20\n10' ]]
[[ $("$dir/linked_list_remove_first") == $'20\n10' ]]
[[ $("$dir/linked_list_add_last" | tail -n 1) == 990 ]]
[[ $("$dir/linked-list-remove-node") == $'10\n20\n30\n40\n60\n70\n80\n90\n100' ]]
echo 'All C example regression checks passed.'
