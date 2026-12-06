#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT
for source in FIFO-page-replacement fifo lru-page lru optimal-page optimal; do
    "${CC:-cc}" -std=c11 -Wall -Wextra -Werror "$source.c" -o "$tmp/$source"
    case "$source" in
        fifo) valid='5 2 1 2 1 3 1'; invalid='5 0' ;;
        *) valid='2 5 1 2 1 3 1'; invalid='0 5' ;;
    esac
    case "$source" in
        FIFO-page-replacement|fifo) hits=1; faults=4 ;;
        *) hits=2; faults=3 ;;
    esac
    results="$(printf '%s\n' "$valid" | "$tmp/$source")"
    printf '%s\n' "$results" | grep -Ei "(total (page )?hits) *[=:] *$hits$" >/dev/null
    printf '%s\n' "$results" | grep -Ei "(total (page )?faults) *[=:] *$faults$" >/dev/null
    for malformed in "$invalid" '2 2' '2 2 -1 0' '2 2 1oops 2' '8888888888888 2'; do
        if printf '%s\n' "$malformed" | "$tmp/$source" >"$tmp/stdout" 2>"$tmp/stderr"; then
            echo "$source accepted invalid input: $malformed" >&2
            exit 1
        fi
        grep -q 'Invalid ' "$tmp/stderr"
    done
    echo "$source: passed"
done
