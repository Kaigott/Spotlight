#!/bin/sh
set -eu
exe=$(mktemp)
trap 'rm -f "$exe"' EXIT
for addr in 1 247 511; do
    cc -std=c11 -Wall -Wextra -Werror -O2 -DDMX_ADDRESS=$addr fixture.c test.c -lm -o "$exe"
    "$exe"
done
