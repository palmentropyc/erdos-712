#!/bin/sh
# Reproduces every check. Needs python3 with numpy, a C++17 compiler and GMP (gmpxx). Exits non-zero if any check fails.
# usage: ./run_all.sh          environment: PY (python), CXX (compiler), GMP (prefix of GMP if it is not in the default path),
#                              JOBS (independent groups of checks run at the same time, default 6; use 1 for a serial run)
set -eu
cd "$(dirname "$0")"
PY=${PY:-python3}; CXX=${CXX:-c++}; GMP=${GMP:-/opt/homebrew}; JOBS=${JOBS:-6}; EXPECTED=35
B=$(mktemp -d); trap 'rm -rf "$B"' EXIT; mkdir -p logs "$B/out"
rm -f logs/*.log
INC=""; [ -d "$GMP/include" ] && INC="-I$GMP/include -L$GMP/lib"
$CXX -O3 -std=c++17 $INC -o "$B/verify2" code/verify2.cpp -lgmpxx -lgmp
$CXX -O3 -std=c++17 -o "$B/verify8" code/verify8.cpp
"$PY" - "$B" <<'EOF'
import json, sys
from fractions import Fraction as F
for name in ('negative', 'sum'):            # two invalid colour laws
    c = json.load(open('certificates/t7_4.json')); p = c['p']
    if name == 'negative': p[1] = str(F(p[1]) + F(p[0]) + F(1, 50)); p[0] = '-1/50'      # the sum is still 1
    else: p[0] = '1/7'                                                                   # the sum is not 1
    json.dump(c, open(f'{sys.argv[1]}/{name}.json', 'w'))
EOF
cat > "$B/group.sh" <<'EOF'
set -u
g=$1; bad=0
accept() { n=$1; shift; if "$@" > "logs/$n.log" 2>&1 && grep -q '^ACCEPT' "logs/$n.log"; then echo "ok   accepted  $n   $(grep -h density "logs/$n.log" | tail -1)"; else echo "FAIL (should accept): $n"; bad=1; fi; }
reject() { n=$1; shift; if "$@" > "logs/$n.log" 2>&1; then echo "FAIL (should reject): $n"; bad=1; elif grep -q '^REJECT' "logs/$n.log"; then echo "ok   rejected  $n"; else echo "FAIL (no REJECT, the program broke): $n"; bad=1; fi; }
S=certificates/t9_8.txt
case $g in
  rule6) accept rule6 "$PY" code/rule6.py certificates/t7_6.json; accept t7_6.sample "$PY" code/sample_test.py certificates/t7_6.json 10 40 1 0.236328125;;
  py.*) c=${g#py.}; accept $c.verify "$PY" code/verify.py certificates/$c.json
     case $c in t6_5) n=9;; t7_6) n=;; *) n=12;; esac
     [ -z "$n" ] || accept $c.sample "$PY" code/sample_test.py certificates/$c.json $n 40 1 "$(sed -n 's/^density = \([^ ]*\) =.*/\1/p' logs/$c.verify.log)";;
  drop.*) c=${g#drop.}; reject $c.verify.drop "$PY" code/verify.py certificates/$c.json --drop 3;;
  cpp.*) c=${g#cpp.}; "$PY" code/to_txt.py certificates/$c.json "$B/$c.txt" > /dev/null
     accept $c.verify2 "$B/verify2" "$B/$c.txt"; reject $c.verify2.drop "$B/verify2" "$B/$c.txt" 3;;
  invalid) for x in negative sum; do "$PY" code/to_txt.py "$B/$x.json" "$B/$x.txt" > /dev/null
     reject invalid.$x.verify "$PY" code/verify.py "$B/$x.json"; reject invalid.$x.verifyO "$PY" -O code/verify.py "$B/$x.json"; reject invalid.$x.verify2 "$B/verify2" "$B/$x.txt"; done;;
  8a) accept t9_8.verify8 "$B/verify8" $S;;
  8b) accept t9_8.verify8b "$PY" code/verify8b.py $S;;
  8s) accept t9_8.sample "$PY" code/sample8.py $S 11 40 1;;
  8adrop.*) i=${g#8adrop.}; reject t9_8.verify8.drop$i "$B/verify8" $S $i;;
  8bdrop.*) i=${g#8bdrop.}; reject t9_8.verify8b.drop$i "$PY" code/verify8b.py $S --drop $i;;
  *) echo "FAIL unknown group $g"; bad=1;;
esac > "$B/out/$g" 2>&1
exit $bad
EOF
export PY B
st=0
printf '%s\n' py.t6_5 drop.t6_5 cpp.t6_5 8b 8bdrop.5 8bdrop.500 8a 8adrop.5 8adrop.500 py.t6_4 drop.t6_4 cpp.t6_4 py.t7_6 drop.t7_6 cpp.t7_6 py.t7_4 drop.t7_4 cpp.t7_4 rule6 8s invalid |
  xargs -P "$JOBS" -n 1 sh "$B/group.sh" || st=1
cat "$B"/out/*
"$PY" code/compare.py logs | tee logs/compare.log; if grep -q '^ACCEPT' logs/compare.log; then echo "ok   compare" > "$B/out/compare"; else st=1; fi
n=$(cat "$B"/out/* | grep -c '^ok ')
[ "$st" = 0 ] && [ "$n" = "$EXPECTED" ] || { echo "SOME CHECK FAILED ($n of $EXPECTED ok)"; exit 1; }
echo "ALL CHECKS PASSED ($n of $EXPECTED)"
