// Search for r-uniform families on coloured, pair-labelled types that meet every k-type, minimising density.
// usage: evo r k seed total_seconds ls_seconds maxM out start(spec file | saved state) [maxC]
#include "gen.hpp"
typedef chrono::steady_clock Cl; static double now(){static auto t0=Cl::now();return chrono::duration<double>(Cl::now()-t0).count();}
static int r_,k_;static size_t maxM;static mt19937_64 rng;
struct Prob{Lev L;int V=0,M=0;vector<vector<int>>con,occ;bool ok=false;};
static Lev base(){Lev L;T t;memset(&t,0,sizeof t);for(int c=0;c<S.C;c++){t.c[0]=c;int a;L.id[canon(t,1,a)]=L.t.size();L.t.push_back(t);L.w.push_back(S.pc[c]);L.aut.push_back(1);}return L;}

// HOOK=83: colours are points of F_2^2; skip 6-patterns already covered by the (6,2) part of the uniformity-8 family
static int f4(const int*c,int e[9][9],const int*v){int s=c[v[0]]+c[v[1]]+c[v[2]]+c[v[3]];if(s==0||s==4)return 1;if(s!=2)return 0;int q=0;for(int i=0;i<4;i++)for(int j=i+1;j<4;j++)if(c[v[i]]!=c[v[j]])q^=e[v[i]][v[j]];return !q;}
static int f6(const int*c,int e[9][9]){int a[6],b[6],na=0,nb=0;for(int i=0;i<6;i++)if(c[i])a[na++]=i;else b[nb++]=i;if(na==0||nb==0)return 1;if(na==1||nb==1)return 0;if(na<nb){swap(a,b);swap(na,nb);}
  if(na==4){int d[9];for(int i=0;i<6;i++)d[i]=e[i][b[0]]^e[i][b[1]];return f4(d,e,a);}
  int w[3];for(int i=0;i<3;i++)w[i]=(e[a[i]][b[0]]^e[a[i]][b[1]])*2+(e[a[i]][b[0]]^e[a[i]][b[2]]);if(w[0]==w[1]||w[0]==w[2]||w[1]==w[2])return 0;
  return (e[a[0]][a[1]]^e[a[0]][a[2]]^e[a[1]][a[2]]^e[b[0]][b[1]]^e[b[0]][b[2]]^e[b[1]][b[2]]);}
static int HOOK=getenv("HOOK")?atoi(getenv("HOOK")):0;
static bool skip(const T&t){if(HOOK!=83)return false;int e[9][9];for(int i=0;i<6;i++)for(int j=0;j<6;j++)e[i][j]=i==j?0:t.m[i][j];for(int l=1;l<4;l++){int c[6];for(int i=0;i<6;i++)c[i]=__builtin_parity(t.c[i]&l);if(f6(c,e))return true;}return false;}
static Prob build(){Prob P;P.L=base();for(int n=2;n<=r_;n++){P.L=extend(P.L,n);if(P.L.t.size()>maxM)return P;}Lev U=P.L;for(int n=r_+1;n<=k_;n++){U=extend(U,n);if(U.t.size()>maxM)return P;}
  if(HOOK){vector<T>z;for(auto&t:U.t)if(!skip(t))z.push_back(t);U.t.swap(z);}P.V=P.L.t.size();P.M=U.t.size();P.con.resize(P.M);P.occ.resize(P.V);
  for(int i=0;i<P.M;i++){auto&c=P.con[i];for(int ms=0;ms<(1<<k_);ms++)if(__builtin_popcount(ms)==r_){T t=U.t[i];int n=k_;for(int x=k_-1;x>=0;x--)if(!(ms>>x&1)){t=del(t,n,x);n--;}int a;c.push_back(P.L.id.at(canon(t,r_,a)));}
    sort(c.begin(),c.end());c.erase(unique(c.begin(),c.end()),c.end());for(int v:c)P.occ[v].push_back(i);}
  P.ok=true;return P;}
static double value(const Prob&P,const vector<char>&x){double z=0;for(int i=0;i<P.V;i++)if(x[i])z+=prob(P.L.t[i],r_)*(S.ordered?1:fact(r_)/P.L.aut[i]);return z;}
static double lsearch(Prob&P,vector<char>&x0,double lim){auto&L=P.L;auto&con=P.con;auto&occ=P.occ;int V=P.V,M=P.M;for(int i=0;i<V;i++)L.w[i]=prob(L.t[i],r_)*(S.ordered?1:fact(r_)/L.aut[i]);
 vector<char>x=x0,best=x0;double bw=0;for(int v=0;v<V;v++)if(x[v])bw+=L.w[v];double W=bw;
 vector<int>cnt(M,0);vector<double>cw(M,1),sc(V,0);vector<long>last(V,0);double t0=now();
 for(int i=0;i<M;i++)for(int v:con[i])cnt[i]+=x[v];
 vector<int>unc,pos(M,-1);auto addU=[&](int i){pos[i]=unc.size();unc.push_back(i);};auto rmU=[&](int i){int p=pos[i];unc[p]=unc.back();pos[unc[p]]=p;unc.pop_back();pos[i]=-1;};
 for(int i=0;i<M;i++)if(!cnt[i])addU(i);if(!unc.empty())bw=1e9;
 for(int v=0;v<V;v++)for(int i:occ[v])if((x[v]&&cnt[i]==1)||(!x[v]&&cnt[i]==0))sc[v]+=cw[i];
 auto flip=[&](int v){if(x[v]){x[v]=0;W-=L.w[v];for(int i:occ[v]){cnt[i]--;if(cnt[i]==0){addU(i);for(int u:con[i])if(u!=v)sc[u]+=cw[i];}else if(cnt[i]==1){for(int u:con[i])if(x[u])sc[u]+=cw[i];}}}
   else{x[v]=1;W+=L.w[v];for(int i:occ[v]){cnt[i]++;if(cnt[i]==1){rmU(i);for(int u:con[i])if(u!=v)sc[u]-=cw[i];}else if(cnt[i]==2){for(int u:con[i])if(u!=v&&x[u])sc[u]-=cw[i];}}}};
 vector<int>in,ip(V,-1);auto ia=[&](int v){ip[v]=in.size();in.push_back(v);};auto ir=[&](int v){int p=ip[v];in[p]=in.back();ip[in[p]]=p;in.pop_back();ip[v]=-1;};
 for(int v=0;v<V;v++)if(x[v])ia(v);
 long it=0;auto pick=[&](){int b=-1;double bs=1e300;int n=in.size(),K=min(n,120);for(int k=0;k<K;k++){int v=n<=120?in[k]:in[rng()%n];if(last[v]>it-2-(long)(rng()%6)&&last[v]>0)continue;double s=sc[v]/L.w[v];if(s<bs||(s==bs&&last[v]<last[b])){bs=s;b=v;}}return b;};
 while(true){it++;if((it&63)==0&&now()-t0>lim)break;
  if(unc.empty()){bool ch=true;while(ch){ch=false;int b=-1;for(int v:in)if(sc[v]==0&&(b<0||L.w[v]>L.w[b]))b=v;if(b>=0){flip(b);ir(b);ch=true;}}
    if(W<bw-1e-12){bw=W;best=x;}
    int v=pick();if(v<0)v=in[rng()%in.size()];flip(v);ir(v);last[v]=it;continue;}
  if(W>bw-1e-12||rng()%3==0){int v=pick();if(v>=0){flip(v);ir(v);last[v]=it;}}
  if(unc.empty())continue;
  int c=unc[rng()%unc.size()];int b=-1;double bs=-1;for(int v:con[c]){if(last[v]>it-3&&last[v]>0&&con[c].size()>1)continue;double s=sc[v]/L.w[v];if(s>bs){bs=s;b=v;}}
  if(b<0)b=con[c][rng()%con[c].size()];
  flip(b);ia(b);last[b]=it;
  if(unc.size()<3000||it%8==0)for(int i:unc){cw[i]+=1;for(int u:con[i])sc[u]+=1;}}
 x0=best;return bw;}
static double params(const Prob&P,const vector<char>&x,int maxit){double cur=value(P,x);if(HOOK)return cur;double st=0.03;normal_distribution<double>nd;int fail=0;
  for(int k=0;k<maxit&&st>1e-6;k++){Spec old=S;bool ok=true;
    if(S.C>1&&rng()%2){int a=rng()%S.C,b=rng()%S.C;if(a==b)continue;double d=st*nd(rng)*min(1.0,S.pc[a]*4);S.pc[a]+=d;S.pc[b]-=d;ok=S.pc[a]>1e-4&&S.pc[b]>1e-4;}
    else{int a=rng()%S.C,b=rng()%S.C;vector<int>nz;for(int v=0;v<S.P;v++)if(S.q[a][b][v]>0)nz.push_back(v);if(nz.size()<2)continue;int u=nz[rng()%nz.size()],w=nz[rng()%nz.size()];if(u==w||(a==b&&S.inv[u]!=u))continue;double d=2*st*nd(rng);auto q=S.q[a][b];q[u]+=d;q[w]-=d;ok=q[u]>1e-3&&q[w]>1e-3;for(int i=0;i<S.P;i++){S.q[a][b][i]=q[i];S.q[b][a][S.inv[i]]=q[i];}}
    if(!ok){S=old;continue;}double z=value(P,x);if(z<cur-1e-13){cur=z;fail=0;}else{S=old;if(++fail>15){st*=0.6;fail=0;}}}
  return cur;}
static void save(const char*f,const Prob&P,const vector<char>&x,double v){ofstream o(string(f)+".tmp");o.precision(17);o<<"C "<<S.C<<"\nP "<<S.P<<"\nordered "<<S.ordered<<"\ninv";for(int i:S.inv)o<<" "<<i;o<<"\npc";for(double p:S.pc)o<<" "<<p;o<<"\nq\n";for(int a=0;a<S.C;a++)for(int b=a;b<S.C;b++){o<<a<<" "<<b;for(double p:S.q[a][b])o<<" "<<p;o<<"\n";}o<<"-1\nvalue "<<v<<"\nsel "<<accumulate(x.begin(),x.end(),0)<<"\n";
  for(int i=0;i<P.V;i++)if(x[i]){const T&t=P.L.t[i];for(int a=0;a<r_;a++)o<<(int)t.c[a]<<" ";for(int a=0;a<r_;a++)for(int b=a+1;b<r_;b++)o<<(int)t.m[a][b];o<<"\n";}o.close();rename((string(f)+".tmp").c_str(),f);}
int main(int ac,char**av){r_=atoi(av[1]);k_=atoi(av[2]);rng.seed(atoi(av[3]));double tot=atof(av[4]),lt=atof(av[5]);maxM=atol(av[6]);const char*out=av[7];readspec(av[8]);int maxC=ac>9?atoi(av[9]):16;int mode=ac>10?atoi(av[10]):0;now();
 Prob P=build();if(!P.ok){puts("too big");return 1;}vector<char>x(P.V,1);double cur=1;
 {ifstream f(av[8]);string s;while(f>>s)if(s=="sel"){int n;f>>n;x.assign(P.V,0);for(int i=0;i<n;i++){T t;memset(&t,0,sizeof t);for(int a=0;a<r_;a++){int c;f>>c;t.c[a]=c;}string z;f>>z;int q=0;for(int a=0;a<r_;a++)for(int b=a+1;b<r_;b++){int v=z[q++]-'0';t.m[a][b]=v;t.m[b][a]=S.inv[v];}int au;x[P.L.id.at(canon(t,r_,au))]=1;}cur=value(P,x);}}
 printf("start C=%d V=%d M=%d cur=%.9f\n",S.C,P.V,P.M,cur);fflush(stdout);
 if(mode==9){ofstream o(out);o.precision(17);o<<P.V<<" "<<P.M<<"\n";for(int i=0;i<P.V;i++){const T&t=P.L.t[i];o<<prob(t,r_)*(S.ordered?1:fact(r_)/P.L.aut[i])<<" "<<(int)x[i]<<" ";for(int a=0;a<r_;a++)o<<(int)t.c[a]<<" ";for(int a=0;a<r_;a++)for(int b=a+1;b<r_;b++)o<<(int)t.m[a][b];o<<"\n";}for(auto&c:P.con){for(int v:c)o<<v<<" ";o<<"\n";}return 0;}
 for(int i=0;i<4;i++){lsearch(P,x,lt);cur=params(P,x,800);}printf("%.0fs init %.9f\n",now(),cur);save(out,P,x,cur);fflush(stdout);
 while(now()<tot){Spec old=S;vector<int>cm(S.C);iota(cm.begin(),cm.end(),0);string mv="ls";int typ=rng()%7;bool dbl=false;if(mode==1)typ=3;if(mode==2)typ=(rng()%3)?4:3;if(mode==3){dbl=true;mode=1;typ=3;}
   if((typ<=1||typ>=4)&&S.C<maxC){int c=rng()%S.C;cm.push_back(c);int n=S.C++;double f=0.3+0.4*(rng()%1000)/1000.;S.pc.push_back(S.pc[c]*(1-f));S.pc[c]*=f;for(auto&row:S.q)row.push_back(row[c]);S.q.push_back(S.q[c]);mv="split";if(typ>=4&&S.P>1){int a=c,b=S.C-1;if(typ==6)a=rng()%(S.C-1);int nz=0;for(double p:S.q[a][b])nz+=p>0;if(nz==1){for(int v=0;v<S.P;v++)S.q[a][b][v]=1.0/S.P;for(int v=0;v<S.P;v++)S.q[b][a][S.inv[v]]=S.q[a][b][v];mv="split+bit";}}}
   else if(typ==2&&S.P>1){int a=rng()%S.C,b=rng()%S.C;int nz=0;for(double p:S.q[a][b])nz+=p>0;if(nz==1&&(a!=b||S.inv[0]==0)){for(int v=0;v<S.P;v++)S.q[a][b][v]=1.0/S.P;for(int v=0;v<S.P;v++)S.q[b][a][S.inv[v]]=S.q[a][b][v];mv="bit";}}
   if(dbl){int C0=S.C;for(int c=0;c<C0;c++){cm.push_back(c);S.C++;S.pc.push_back(S.pc[c]*0.5);S.pc[c]*=0.5;for(auto&row:S.q)row.push_back(row[c]);S.q.push_back(S.q[c]);}
     for(int c=0;c<C0;c++)for(int v=0;v<S.P;v++){S.q[c][c+C0][v]=1.0/S.P;S.q[c+C0][c][v]=1.0/S.P;}mv="double";}
   if(mv=="ls"){vector<char>y=x;Prob Q=P;lsearch(Q,y,lt);double z=params(Q,y,600);if(z<cur-1e-10){printf("%.0fs %s C=%d V=%d M=%d %.9f\n",now(),mv.c_str(),S.C,P.V,P.M,z);cur=z;x=y;save(out,P,x,cur);fflush(stdout);}else S=old;continue;}
   Prob Q=build();if(!Q.ok){S=old;continue;}
   vector<char>y(Q.V);for(int i=0;i<Q.V;i++){T t=Q.L.t[i];for(int a=0;a<r_;a++)t.c[a]=cm[t.c[a]];for(int a=0;a<r_;a++)for(int b=a+1;b<r_;b++)if(old.q[t.c[a]][t.c[b]][t.m[a][b]]==0){int v=0;while(old.q[t.c[a]][t.c[b]][v]==0)v++;t.m[a][b]=v;t.m[b][a]=S.inv[v];}int au;y[i]=x[P.L.id.at(canon(t,r_,au))];}
   lsearch(Q,y,lt);double z=params(Q,y,600);
   if(z<cur-1e-7||dbl){printf("%.0fs %s C=%d V=%d M=%d %.9f\n",now(),mv.c_str(),S.C,Q.V,Q.M,z);cur=z;x=y;P=std::move(Q);save(out,P,x,cur);fflush(stdout);}else S=old;}
 printf("END %.10f\n",cur);}
