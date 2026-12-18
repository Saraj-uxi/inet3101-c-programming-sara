#!/bin/sh
set -eu
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
run() {
    printf '%b\n0\n' "$1" | ./calendar "$dir/test.db"
}
run '1\nStudy\n2032-02-29\n10:00\n11:00' | grep -q 'saved'
run '2' | grep -q Study
run '1\nOverlap\n2032-02-29\n09:30\n10:30' | grep -q Conflict
run '1\nLunch\n2032-02-29\n11:00\n12:00' | grep -q saved
run '3\n1\nReview\n2032-02-29\n10:15\n11:00' | grep -q saved
run '5\n2032-02-29' | grep -q Review
run '5\n2031-02-29' | grep -q Invalid
run '4\n1' | grep -q deleted
run '4\n1' | grep -q 'ID not found'
if run '2' | grep -q Review; then exit 1; fi
echo 'Calendar tests passed.'
