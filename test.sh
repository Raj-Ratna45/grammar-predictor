#!/bin/sh
set -eu
bin=$(mktemp)
trap 'rm -f "$bin"' EXIT
cc -std=c11 -Wall -Wextra -Werror -pedantic predictor.c -o "$bin"
printf 'She play cricket.\nThey is here!\ni has a apple.\nAn user waits an hour.\nWe\nShe, they run.\n' | "$bin" | diff -u - /dev/fd/3 3<<'EXPECTED'
She plays cricket.
1 suggestion
They are here!
1 suggestion
I have an apple.
3 suggestions
A user waits an hour.
1 suggestion
We
Possible next words: are, have, play
0 suggestions
She, they run.
0 suggestions
EXPECTED
