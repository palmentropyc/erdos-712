"""Third check, on actual hypergraphs: draw random colours and bits on n vertices, build the r-graph, test every
k-set.  The density is compared on independent random r-sets, whose number of selected ones is binomial.   usage: sample_test.py cert.json n trials seed density"""
import sys, json, itertools, random
from fractions import Fraction as F
c=json.load(open(sys.argv[1])); n,tr=int(sys.argv[2]),int(sys.argv[3]); rnd=random.Random(int(sys.argv[4])); D=float(F(sys.argv[5]))
r,k=c['r'],c['k']; p=[float(F(x)) for x in c['p']]; q={(a,b):float(F(s)) for a,b,s in c['bit_prob']}
P=list(itertools.combinations(range(r),2)); lab=set()
for col,s in c['selected']:
    M={}
    for (a,b),z in zip(P,s): M[a,b]=M[b,a]=z
    for pi in itertools.permutations(range(r)): lab.add((tuple(col[v] for v in pi),''.join(M[pi[a],pi[b]] for a,b in P)))
N=bad=0
for t in range(tr):
    col=rnd.choices(range(len(p)),p,k=n); e={}
    for a,b in itertools.combinations(range(n),2): x=q.get((min(col[a],col[b]),max(col[a],col[b]))); e[a,b]='0' if x is None else ('1' if rnd.random()<x else '0')
    E={S for S in itertools.combinations(range(n),r) if (tuple(col[v] for v in S),''.join(e[S[a],S[b]] for a,b in P)) in lab}
    for K in itertools.combinations(range(n),k): N+=1; bad+=not any(S in E for S in itertools.combinations(K,r))
m=0; Z=200000
for _ in range(Z):
    col=rnd.choices(range(len(p)),p,k=r); s=''
    for a,b in P: x=q.get((min(col[a],col[b]),max(col[a],col[b]))); s+='0' if x is None else ('1' if rnd.random()<x else '0')
    m+=(tuple(col),s) in lab
se=(D*(1-D)/Z)**.5; print(f"n={n} trials={tr} k-sets tested={N} uncovered={bad}; density on {Z} independent r-sets {m/Z:.5f}, exact {D:.5f}, standard error {se:.5f}")
ok=bad==0 and abs(m/Z-D)<4*se; print("ACCEPT" if ok else "REJECT"); sys.exit(not ok)
