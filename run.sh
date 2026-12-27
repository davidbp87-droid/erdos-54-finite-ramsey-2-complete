#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O3 -o cover cover.c
gcc -O3 -o adv adv.c
gcc -O3 -o exhaustive_thresholds exhaustive_thresholds.c
for k in 10 11 12 13 14 15 16; do nice -n 10 ./cover 2 $k; done
nice -n 10 python3 verify_independent.py
nice -n 10 ./exhaustive_thresholds
for args in "11 2 10" "22 2 11" "27 2 12"; do echo "CEGAR $args"; out=$(nice -n 10 timeout 900 python3 cegar.py $args | tail -2); echo "$out"; echo "$out" | grep -q "INFEASIBLE.*status=2" || { echo "CEGAR NOT PROVEN INFEASIBLE: $args"; exit 1; }; done
sha256sum -c SHA256SUMS
echo "RUN PASS"
