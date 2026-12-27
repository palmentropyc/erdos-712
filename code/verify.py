"""Exact check of a certificate (method 1: full tables).   usage: verify.py cert.json [--drop i]
(1) coverage: every coloured k-vertex pattern contains a selected r-vertex pattern;
(2) density : exact rational probability that a random r-set is selected.
Vertices get independent colours (law p); a pair whose colours {a,b} are listed in bit_prob gets an independent
bit, equal to 1 with the listed probability; other pairs have bit 0."""
import sys, json, itertools, time
from fractions import Fraction as F
from math import factorial
import numpy as np
def need(ok,why):
    if not ok: print("REJECT: invalid input:",why); sys.exit(1)
t0=time.time(); c=json.load(open(sys.argv[1])); r,k,C=c['r'],c['k'],c['colours']; p=[F(x) for x in c['p']]
need(len(p)==C and sum(p)==1 and all(x>0 for x in p),'colour law')
q={(a,b):F(s) for a,b,s in c['bit_prob']}; need(len(q)==len(c['bit_prob']) and all(0<=a<=b<C and 0<x<1 for (a,b),x in q.items()),'bit law')
sel=c['selected']
if '--drop' in sys.argv: d=int(sys.argv[sys.argv.index('--drop')+1]); sel=sel[:d]+sel[d+1:]
PR=list(itertools.combinations(range(r),2)); PK=list(itertools.combinations(range(k),2))
def bitpairs(col,P): return [x for x in P if (col[x[0]],col[x[1]]) in q]       # colours are sorted
tab={col:np.zeros(1<<len(bitpairs(col,PR)),bool) for col in itertools.combinations_with_replacement(range(C),r)}
for col,s in sel:                                                              # close under relabelling
    col=tuple(col); need(col in tab and len(s)==len(PR),'selected type'); M={}
    for (a,b),z in zip(PR,s):
        need(z=='0' or (z=='1' and (col[a],col[b]) in q),'bit on a pair without bit'); M[a,b]=M[b,a]=int(z)
    bp=bitpairs(col,PR); cells=[[v for v in range(r) if col[v]==a] for a in sorted(set(col))]
    for perms in itertools.product(*[itertools.permutations(x) for x in cells]):
        pi=[v for x in perms for v in x]; tab[col][sum(M[pi[a],pi[b]]<<i for i,(a,b) in enumerate(bp))]=True
# density
dens=F(0)
for col,t in tab.items():
    if not t.any(): continue
    mult=factorial(r); 
    for a in set(col): mult//=factorial(col.count(a))
    w=F(mult)
    for a in col: w*=p[a]
    bp=bitpairs(col,PR); ws=[1]; den=1                                         # integer weights of the bit vectors
    for a,b in bp: x=q[col[a],col[b]]; ws=[z*(x.denominator-x.numerator) for z in ws]+[z*x.numerator for z in ws]; den*=x.denominator
    dens+=w*F(sum(ws[i] for i in np.flatnonzero(t)),den)
# coverage
n=bad=0; subs=list(itertools.combinations(range(k),r))
for col in itertools.combinations_with_replacement(range(C),k):
    bp=bitpairs(col,PK); pos={x:i for i,x in enumerate(bp)}; m=1<<len(bp); idx=np.arange(m,dtype=np.uint32); ok=np.zeros(m,bool)
    for S in subs:
        sc=tuple(col[v] for v in S); sb=bitpairs(sc,PR); j=np.zeros(m,np.uint32)
        for i,(a,b) in enumerate(sb): j|=((idx>>np.uint32(pos[S[a],S[b]]))&np.uint32(1))<<np.uint32(i)
        ok|=tab[sc][j]
        if ok.all(): break
    n+=m; bad+=m-int(ok.sum())
print(f"r={r} k={k} colours={C} selected types={len(sel)} labelled k-patterns checked={n} uncovered={bad}")
print("density =",dens,"=",float(dens)); print("time %.1fs"%(time.time()-t0)); print("ACCEPT" if bad==0 else "REJECT"); sys.exit(bad!=0)
