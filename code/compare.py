"""Compares the exact densities printed by verify.py and verify2 with each other and with the earlier bounds.  usage: compare.py logdir"""
import re, sys
from fractions import Fraction as F
OLD={'t7_6':F(499,2048),'t6_5':F(5,16),'t7_4':F(443,5120),'t6_4':F(154101,10**6)}
ok=True
for c,old in OLD.items():
    d=[F(re.search(r'density = (\d+/\d+)',open(f'{sys.argv[1]}/{c}.{v}.log').read()).group(1)) for v in ('verify','verify2')]
    good=d[0]==d[1]<old; ok&=good; print(f'{c}: both programs {float(d[0]):.9f}, earlier bound {float(old):.9f}, difference {float(old-d[0]):.2e}', 'ok' if good else 'PROBLEM')
print('ACCEPT' if ok else 'REJECT'); sys.exit(not ok)
