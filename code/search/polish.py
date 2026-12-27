# CP-SAT large-neighbourhood polish of a saved state. usage: polish.py r k state out seconds threads
import sys,subprocess,os,time,warnings; warnings.filterwarnings("ignore")
from ortools.sat.python import cp_model
r,k,st,out,sec,th=int(sys.argv[1]),int(sys.argv[2]),sys.argv[3],sys.argv[4],float(sys.argv[5]),int(sys.argv[6])
here=os.path.dirname(os.path.abspath(__file__)); tmp=out+'.inst'
subprocess.run([here+'/evo',str(r),str(k),'1','1','1','5000000',tmp,st,'32','9'],check=True,stdout=subprocess.DEVNULL)
f=open(tmp); V,M=map(int,f.readline().split()); w=[];x=[];ty=[]
for i in range(V):
    a=f.readline().split(None,2); w.append(float(a[0])); x.append(int(a[1])); ty.append(a[2].strip())
cons=[list(map(int,l.split())) for l in f]; os.remove(tmp)
m=cp_model.CpModel(); X=[m.NewBoolVar('') for _ in range(V)]
SC=10**10
for c in cons: m.AddBoolOr([X[v] for v in c])
m.Minimize(sum(max(1,round(SC*w[i]))*X[i] for i in range(V)))
for i in range(V): m.AddHint(X[i],x[i])
s=cp_model.CpSolver(); s.parameters.max_time_in_seconds=sec; s.parameters.num_workers=th; s.parameters.random_seed=int(time.time())%1000
if len(sys.argv)>7: s.parameters.log_search_progress=True
res=s.Solve(m); y=[s.Value(v) for v in X]; v0=sum(a*b for a,b in zip(w,x)); v1=sum(a*b for a,b in zip(w,y))
print(s.StatusName(res),'V',V,'M',M,'before %.9f after %.9f bound %.9f'%(v0,v1,s.BestObjectiveBound()/SC))
if v1<v0-1e-12:
    h=open(st).read(); h=h[:h.index('\nvalue')]
    open(out,'w').write(h+f"\nvalue {v1:.17g}\nsel {sum(y)}\n"+''.join(ty[i]+'\n' for i in range(V) if y[i]))
else: open(out,'w').write(open(st).read())
