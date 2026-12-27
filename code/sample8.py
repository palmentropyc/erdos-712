"""Third check of the t(9,8) family, on actual hypergraphs, straight from the definition in PROOF.md.
usage: sample8.py certificates/t9_8.txt n trials seed"""
import sys, itertools, random
C=itertools.combinations; L=[l.split() for l in open(sys.argv[1]) if l.strip() and l[0]!='#']; n,tr=int(sys.argv[2]),int(sys.argv[3]); rnd=random.Random(int(sys.argv[4]))
def part(s): d={}; return ''.join(str(d.setdefault(x,len(d))) for x in s)
def key5(cl,E): return min((part([cl[v] for v in p]),''.join(str(E[p[i]][p[j]]) for i,j in C(range(5),2))) for p in itertools.permutations(range(5)))
def key4(M,EA,EB):
    best=None
    for m,x,y in ((M,EA,EB),(list(zip(*M)),EB,EA)):
        for p in itertools.permutations(range(4)):
            for q in itertools.permutations(range(4)):
                k=(''.join(str(m[p[i]][q[j]]^m[p[0]][q[j]]^m[p[i]][q[0]]^m[p[0]][q[0]]) for i in range(1,4) for j in range(1,4)),''.join(str(x[p[i]][p[j]]) for i,j in C(range(4),2)),''.join(str(y[q[i]][q[j]]) for i,j in C(range(4),2)))
                if best is None or k<best: best=k
    return best
def sq(s,n):
    M=[[0]*n for _ in range(n)]
    for (i,j),z in zip(C(range(n),2),s): M[i][j]=M[j][i]=int(z)
    return M
S5={key5(l[1],sq(l[2],5)) for l in L if l[0]=='53'}
S4={key4([[0]*4]+[[0]+[int(z) for z in l[1][3*i:3*i+3]] for i in range(3)],sq(l[2],4),sq(l[3],4)) for l in L if l[0]=='44'}
def four(A,c,e):
    s=sum(c[a] for a in A)
    return s in (0,4) or (s==2 and sum(e[a][b] for a,b in C(A,2) if c[a]!=c[b])%2==0)
def split(S,x):
    A=[v for v in S if x[v]]; B=[v for v in S if not x[v]]; return (A,B) if len(A)>=len(B) else (B,A)
def six(S,x,e):
    A,B=split(S,x)
    if len(B)<2: return not B
    if len(B)==2: return four(A,{a:e[a][B[0]]^e[a][B[1]] for a in A},e)
    return len({(e[a][B[0]]^e[a][B[1]],e[a][B[0]]^e[a][B[2]]) for a in A})==3 and (sum(e[a][b] for a,b in C(A,2))+sum(e[a][b] for a,b in C(B,2)))%2==1
def eight(S,x,e):
    A,B=split(S,x)
    if len(B)<2: return not B
    if len(B)==2: return six(A,{a:e[a][B[0]]^e[a][B[1]] for a in A},e)
    if len(B)==3:
        t=1^(sum(e[a][b] for a,b in C(B,2))&1); return key5([(e[a][B[0]]^e[a][B[1]],e[a][B[0]]^e[a][B[2]]) for a in A],[[0 if a==b else e[a][b]^t for b in A] for a in A]) in S5
    return key4([[e[a][b] for b in B] for a in A],[[e[a][b] for b in A] for a in A],[[e[a][b] for b in B] for a in B]) in S4
def draw(n):
    x=[rnd.getrandbits(1) for _ in range(n)]; e=[[0]*n for _ in range(n)]
    for a,b in C(range(n),2): e[a][b]=e[b][a]=rnd.getrandbits(1)
    return x,e
N=bad=0
for _ in range(tr):
    x,e=draw(n); F={S for S in C(range(n),8) if eight(S,x,e)}
    for U in C(range(n),9): N+=1; bad+=not any(S in F for S in C(U,8))
Z=20000; m=sum(eight(tuple(range(8)),*draw(8)) for _ in range(Z))/Z; D=6325/32768; se=(D*(1-D)/Z)**.5
print(f"n={n} trials={tr} 9-sets {N} uncovered {bad}; density on {Z} independent 8-sets {m:.4f}, exact {D:.4f}, standard error {se:.4f}"); ok=bad==0 and abs(m-D)<4*se; print('ACCEPT' if ok else 'REJECT'); sys.exit(not ok)
