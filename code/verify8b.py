"""Second, separately written check of the t(9,8) family: numpy tables, sets handled one class of patterns at a time.
usage: verify8b.py certificates/t9_8.txt [--drop i]"""
import sys, itertools
from fractions import Fraction as F
import numpy as np
L=[l.split() for l in open(sys.argv[1]) if l.strip() and l[0]!='#']
if '--drop' in sys.argv: L.pop(int(sys.argv[sys.argv.index('--drop')+1]))
C=lambda n:list(itertools.combinations(range(n),2)); P4,P5,P6=C(4),C(5),C(6)
def bit(x,i): return (x>>np.uint32(i))&np.uint32(1)
# --- layer (5,3): dictionary  partition (as restricted growth string) -> set of edge vectors, closed under S5
canon=lambda s:(lambda d:tuple(d.setdefault(x,len(d)) for x in s))({})
G={}
for l in L:
    if l[0]!='53': continue
    M={}
    for (a,b),z in zip(P5,l[2]): M[a,b]=M[b,a]=int(z)
    for pi in itertools.permutations(range(5)):
        G.setdefault(canon([l[1][v] for v in pi]),np.zeros(1024,bool))[sum(M[pi[a],pi[b]]<<i for i,(a,b) in enumerate(P5))]=True
zero=np.zeros(1024,bool); d53=sum(int(G.get(canon(c),zero).sum()) for c in itertools.product(range(4),repeat=5))
# --- layer (4,4): start from the listed codes and close under generators of S4 x S4 x swap until stable
code=np.arange(1<<21,dtype=np.uint32); D=[(i,j) for i in range(1,4) for j in range(1,4)]
def act(p,q,swap):                              # image of every code under relabelling a_i -> a_p(i), b_j -> b_q(j)
    m={(i,j):(bit(code,D.index((i,j))) if i and j else 0*code) for i in range(4) for j in range(4)}
    ea={x:bit(code,9+i) for i,x in enumerate(P4)}; eb={x:bit(code,15+i) for i,x in enumerate(P4)}
    if swap: m={(j,i):v for (i,j),v in m.items()}; ea,eb=eb,ea
    g=lambda e,a,b:e[min(a,b),max(a,b)]; out=0*code
    for k,(i,j) in enumerate(D): out|=(m[p[i],q[j]]^m[p[0],q[j]]^m[p[i],q[0]]^m[p[0],q[0]])<<np.uint32(k)
    for k,(i,j) in enumerate(P4): out|=g(ea,p[i],p[j])<<np.uint32(9+k); out|=g(eb,q[i],q[j])<<np.uint32(15+k)
    return out
I=(0,1,2,3); gens=[act((1,0,2,3),I,0),act((1,2,3,0),I,0),act(I,(1,0,2,3),0),act(I,(1,2,3,0),0),act(I,I,1)]
H=np.zeros(1<<21,bool)
for l in L:
    if l[0]=='44': H[int((l[1]+l[2]+l[3])[::-1],2)]=True
while True:
    n=H.sum()
    for g in gens: H=H|H[g]
    if H.sum()==n: break
if not all((H==H[g]).all() for g in gens): print('REJECT: the (4,4) layer is not closed'); sys.exit(1)
dens=(2+56*F(121,512)+112*F(d53,2**20)+70*F(int(H.sum()),2**21))/256
# --- the six-vertex rule as a table over (colours, edges)
e6=np.arange(1<<15,dtype=np.uint32); E={}
for i,(a,b) in enumerate(P6): E[a,b]=E[b,a]=bit(e6,i)
def six(c):
    A=[v for v in range(6) if c[v]]; B=[v for v in range(6) if not c[v]]
    if len(A)<len(B): A,B=B,A
    if len(B)<2: return np.full(1<<15,len(B)==0)
    if len(B)==2:
        d=[E[a,B[0]]^E[a,B[1]] for a in A]; s=sum(d); x=sum((d[i]^d[j])*E[A[i],A[j]] for i,j in P4)
        return (s==0)|(s==4)|((s==2)&(x%2==0))
    v=[(E[a,B[0]]^E[a,B[1]])+2*(E[a,B[0]]^E[a,B[2]]) for a in A]
    s=sum(E[X[i],X[j]] for X in (A,B) for i,j in C(3)); return (v[0]!=v[1])&(v[1]!=v[2])&(v[0]!=v[2])&(s%2==1)
SIX={c:six(c) for c in itertools.product((0,1),repeat=6)}
bad63=n63=0; seen=set()
for w in itertools.product(range(4),repeat=6):  # classes of six A-vertices; only the partition matters (relabelling F_2^2)
    k=canon(w)
    if k in seen: continue
    seen.add(k); base=np.zeros(1<<15,bool)
    for l in (1,2,3): base|=SIX[tuple(bin(x&l).count('1')&1 for x in k)]
    for t in (0,1):
        ok=base.copy()
        for o in range(6):
            r=[v for v in range(6) if v!=o]; T=G.get(canon([k[v] for v in r]))
            if T is None: continue
            j=np.zeros(1<<15,np.uint32)
            for i,(a,b) in enumerate(P5): j|=(E[r[a],r[b]]^np.uint32(1-t))<<np.uint32(i)
            ok|=T[j]
        n63+=1<<15; bad63+=int((~ok).sum())
bad54=n54=0; x=np.arange(1<<16,dtype=np.uint32); ea={p:bit(x,i) for i,p in enumerate(P5)}; eb={p:bit(x,10+i) for i,p in enumerate(P4)}
for m in range(4096):
    M=[[0]*4]+[[0]+[m>>(3*i+j)&1 for j in range(3)] for i in range(4)]; ok=np.zeros(1<<16,bool)
    for y in itertools.combinations(range(4),3):
        T=G.get(canon([(M[a][y[0]]^M[a][y[1]],M[a][y[0]]^M[a][y[2]]) for a in range(5)]))
        if T is None: continue
        t=eb[y[0],y[1]]^eb[y[0],y[2]]^eb[y[1],y[2]]; j=np.zeros(1<<16,np.uint32)
        for i,p in enumerate(P5): j|=(ea[p]^t^np.uint32(1))<<np.uint32(i)
        ok|=T[j]
    for o in range(5):
        r=[a for a in range(5) if a!=o]; j=np.full(1<<16,sum((M[r[i]][k]^M[r[0]][k]^M[r[i]][0]^M[r[0]][0])<<n for n,(i,k) in enumerate(D)),np.uint32)
        for i,(a,b) in enumerate(P4): j|=ea[r[a],r[b]]<<np.uint32(9+i); j|=eb[a,b]<<np.uint32(15+i)
        ok|=H[j]
    n54+=1<<16; bad54+=int((~ok).sum())
print(f"(6,3): partitions {len(seen)}, patterns {n63}, uncovered {bad63}; (5,4): patterns {n54}, uncovered {bad54}")
print("density",dens,float(dens)); ok=bad63==bad54==0; print("ACCEPT" if ok else "REJECT"); sys.exit(not ok)
