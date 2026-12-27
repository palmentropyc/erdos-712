"""Theorem 1, checked by machine.  usage: rule6.py [certificate for (7,6)]
Evaluates the hand-written rule on every 2-coloured labelled graph with 6 vertices (exact density) and tests every
2-coloured labelled graph with 7 vertices.  With an argument, also checks that the rule selects exactly the types of
that certificate (which came out of the computer search)."""
import sys, json, itertools
from fractions import Fraction as F
from math import comb
import numpy as np
P6=list(itertools.combinations(range(6),2)); P7=list(itertools.combinations(range(7),2)); I6={x:i for i,x in enumerate(P6)}
idx=np.arange(1<<15,dtype=np.uint32); E={x:((idx>>i)&1).astype(np.uint8) for i,x in enumerate(P6)}; E.update({(b,a):v for (a,b),v in list(E.items())})
def rule(na):                                   # vertices 0..na-1 in A, the rest in B; returns a table over the 15 edge bits
    A,B=list(range(na)),list(range(na,6))
    if len(A)<len(B): A,B=B,A
    if len(B)==0: return np.ones(1<<15,bool)
    if len(B)==1: return np.zeros(1<<15,bool)
    if len(B)==2:                               # colours c(a)=e(a,y)+e(a,y'); constant, or 2-2 with an even number of edges across
        c=[E[a,B[0]]^E[a,B[1]] for a in A]; s=c[0].astype(int)+c[1]+c[2]+c[3]
        cross=sum(((c[i]^c[j])&E[A[i],A[j]]).astype(int) for i in range(4) for j in range(i))%2
        return (s==0)|(s==4)|((s==2)&(cross==0))
    v=[2*(E[a,B[0]]^E[a,B[1]])+(E[a,B[0]]^E[a,B[2]]) for a in A]     # three distinct vectors, odd number of edges inside A and B
    ins=sum(E[X[i],X[j]].astype(int) for X in (A,B) for i in range(3) for j in range(i))%2
    return (v[0]!=v[1])&(v[0]!=v[2])&(v[1]!=v[2])&(ins==1)
R=[rule(k) for k in range(7)]; dens=sum(F(comb(6,k)*int(R[k].sum()),2**21) for k in range(7))
print('selected fraction by |A|:',[str(F(int(x.sum()),2**15)) for x in R]); print('density',dens,float(dens))
i7=np.arange(1<<21,dtype=np.uint32); bad=0; hist={}
for na in range(8):
    cnt=np.zeros(1<<21,int)
    for d in range(7):
        S=[v for v in range(7) if v!=d]; j=np.zeros(1<<21,np.uint32)
        for (a,b),i in I6.items(): j|=((i7>>np.uint32(P7.index((S[a],S[b]))))&np.uint32(1))<<np.uint32(i)
        cnt+=R[na-(d<na)][j]
    bad+=int((cnt==0).sum()); u,n=np.unique(cnt,return_counts=True); hist[na]=dict(zip(u.tolist(),n.tolist()))
print('uncovered 7-patterns',bad,'; number of selected 6-subsets, by |A|:',hist)
ok=bad==0 and dens==F(121,512)
if len(sys.argv)>1:
    c=json.load(open(sys.argv[1]))
    if not (c['colours']==2 and c['p']==['1/2','1/2'] and sorted(c['bit_prob'])==[[0,0,'1/2'],[0,1,'1/2'],[1,1,'1/2']]): print('REJECT: not the model of section 3'); sys.exit(1)
    t=[np.zeros(1<<15,bool) for _ in range(7)]
    for col,s in c['selected']:
        n0=col.count(0); M={}
        for (a,b),z in zip(P6,s): M[a,b]=M[b,a]=int(z)
        for x in itertools.permutations(range(n0)):
            for y in itertools.permutations(range(n0,6)): pi=x+y; t[n0][sum(M[pi[a],pi[b]]<<i for i,(a,b) in enumerate(P6))]=True
    same=all((t[k]==R[k]).all() for k in range(7)); print('rule equals the certificate:',same); ok&=same
print('ACCEPT' if ok else 'REJECT'); sys.exit(not ok)
