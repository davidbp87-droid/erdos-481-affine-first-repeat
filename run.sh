#!/bin/sh
set -e
gcc -O3 -o census481 census481.c
gcc -O3 -o target481 target481.c
nice -n 10 ./census481 8 6 12
nice -n 10 python3 verify_independent.py
echo "Full 16-box: nice -n 10 ./census481 16 16 12 && nice -n 10 ./target481"
echo "(58 families unresolved at depth 12 are resolved by target481: 12 at 13, 46 at 14)"
