"""Turn a search state into an exact certificate (JSON).  usage: finalize.py r k state out.json [denominator]"""
import sys, json
from fractions import Fraction as F
r,k,st,out=int(sys.argv[1]),int(sys.argv[2]),sys.argv[3],sys.argv[4]; D=int(sys.argv[5]) if len(sys.argv)>5 else 1000
L=open(st).read().split('\n'); C=int(L[0].split()[1]); pc=[float(x) for x in next(l for l in L if l.startswith('pc')).split()[1:]]
i=L.index('q')+1; bits={}
while L[i]!='-1':
    a,b,*q=L[i].split(); a,b=int(a),int(b); q=[float(x) for x in q]
    if min(q)>0: bits[(a,b)]=F(min(D-1,max(1,round(q[1]*D))),D)
    else: assert q[0]==1.0
    i+=1
p=[round(x*D) for x in pc]
while sum(p)!=D:                                   # largest-remainder repair
    s=1 if sum(p)<D else -1; j=max(range(C),key=lambda j:s*(pc[j]*D-p[j])); p[j]+=s
i=next(j for j,l in enumerate(L) if l.startswith('sel'))+1; sel=[]
pairs=[(a,b) for a in range(r) for b in range(a+1,r)]
for l in L[i:]:
    if not l.strip(): continue
    *c,m=l.split(); c=[int(x) for x in c]; perm=sorted(range(r),key=lambda v:c[v]); M={}
    for (a,b),z in zip(pairs,m): M[a,b]=M[b,a]=z
    sel.append([[c[v] for v in perm],''.join(M[perm[a],perm[b]] for a,b in pairs)])
sel.sort()
json.dump({"r":r,"k":k,"colours":C,"p":[str(F(x,D)) for x in p],"bit_prob":[[a,b,str(q)] for (a,b),q in sorted(bits.items())],"selected":sel},open(out,'w'),separators=(',',':'))
print('colours',C,'selected types',len(sel),'->',out)
