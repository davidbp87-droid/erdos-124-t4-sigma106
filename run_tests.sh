#!/bin/sh
# Controls + clean-copy check. --full also re-verifies all six new T4 values
# with the independent Python implementation (several minutes, ~1 GB RAM).
set -e
cd "$(dirname "$0")"
cc -O2 -o /tmp/solver_test solver.c

echo "== enumeration: 91 minimal sets, 9 with sigma>=1.06 =="
python3 enumerate_sets.py | grep -q "minimal: 91"
python3 enumerate_sets.py | grep -q "sigma>=1.06: 9"

echo "== solver controls (known values) =="
nice -n 10 /tmp/solver_test 3 2000000 3 5 6 7 | grep -q '"T":242741'
nice -n 10 /tmp/solver_test 2 30000000 3 4 9 16 | grep -q '"T":3948300'
nice -n 10 /tmp/solver_test 1 10000 3 4 9 12 | grep -q '"T":879'
nice -n 10 /tmp/solver_test 4 100000000 3 5 6 7 | grep -q '"T":10058142'

echo "== negative controls =="
if nice -n 10 /tmp/solver_test 1 10000 3 5 7 13 >/dev/null 2>&1; then
  echo "FAIL: sigma=1 set not rejected by solver"; exit 1; fi
nice -n 10 python3 verify_indep.py 3,5,6,7 3 242741 24 | grep -q PASS
if nice -n 10 python3 verify_indep.py 3,5,6,7 3 242742 24 >/dev/null 2>&1; then
  echo "FAIL: tampered T+1 accepted"; exit 1; fi
if nice -n 10 python3 verify_indep.py 3,5,6,7 3 242740 24 >/dev/null 2>&1; then
  echo "FAIL: tampered T-1 accepted"; exit 1; fi
if nice -n 10 python3 verify_indep.py 3,5,7,13 1 112 20 >/dev/null 2>&1; then
  echo "FAIL: sigma=1 set not rejected by verifier"; exit 1; fi

if [ "$1" = "--full" ]; then
  echo "== independent verification of the six new values =="
  nice -n 10 python3 verify_indep.py 3,4,8,9 4 1159522641 42 | grep -q PASS
  nice -n 10 python3 verify_indep.py 3,4,8,10 4 110408048 38 | grep -q PASS
  nice -n 10 python3 verify_indep.py 3,4,8,11 4 145817563 38 | grep -q PASS
  nice -n 10 python3 verify_indep.py 3,5,6,9 4 1187389234 41 | grep -q PASS
  nice -n 10 python3 verify_indep.py 3,4,9,10 4 831744614 41 | grep -q PASS
  nice -n 10 python3 verify_indep.py 3,4,8,12 4 183800401 36 | grep -q PASS
fi
echo "ALL TESTS PASS"
