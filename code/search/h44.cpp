// (4,4) layer of the uniformity-8 family.  usage: h44 state53 seed seconds out
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <vector>
using namespace std; typedef chrono::steady_clock Cl; static double now(){static auto t0=Cl::now();return chrono::duration<double>(Cl::now()-t0).count();}
static mt19937_64 rng; struct Prob{vector<double>w;int V=0,M=0;vector<vector<int>>con,occ;};
static double lsearch(Prob&P,vector<char>&x0,double lim){auto&L=P;auto&con=P.con;auto&occ=P.occ;int V=P.V,M=P.M;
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

static vector<char> G53(1<<20,0); // index: v (5x2 bits) | e (10 bits)<<10
static int P5[5][5],P4[4][4];
static int g53(const int*v,int e[8][8],const int*id,int beta){int z=0;for(int i=0;i<5;i++)z|=v[i]<<(2*i);for(int i=0;i<5;i++)for(int j=i+1;j<5;j++)z|=((e[id[i]][id[j]]^(beta?0:1)))<<(10+P5[i][j]);return G53[z];}
// (4,4) code: m[4][4], a[4][4], b[4][4]
static int code(int m[4][4],int a[4][4],int b[4][4],const int*p,const int*q){int z=0,k=0;for(int i=1;i<4;i++)for(int j=1;j<4;j++)z|=(m[p[i]][q[j]]^m[p[0]][q[j]]^m[p[i]][q[0]]^m[p[0]][q[0]])<<k++;for(int i=0;i<4;i++)for(int j=i+1;j<4;j++)z|=a[p[i]][p[j]]<<k++;for(int i=0;i<4;i++)for(int j=i+1;j<4;j++)z|=b[q[i]][q[j]]<<k++;return z;}
static void dec(int z,int m[4][4],int a[4][4],int b[4][4]){memset(m,0,64);memset(a,0,64);memset(b,0,64);int k=0;for(int i=1;i<4;i++)for(int j=1;j<4;j++)m[i][j]=z>>k++&1;for(int i=0;i<4;i++)for(int j=i+1;j<4;j++)a[i][j]=a[j][i]=z>>k++&1;for(int i=0;i<4;i++)for(int j=i+1;j<4;j++)b[i][j]=b[j][i]=z>>k++&1;}
int main(int ac,char**av){rng.seed(atoi(av[2]));{int k=0;for(int i=0;i<5;i++)for(int j=i+1;j<5;j++)P5[i][j]=P5[j][i]=k++;}
 {ifstream f(av[1]);string s;while(f>>s&&s!="sel");int n;f>>n;for(int t=0;t<n;t++){int c[5];for(int&x:c)f>>x;f>>s;int M[5][5]={};int q=0;for(int i=0;i<5;i++)for(int j=i+1;j<5;j++)M[i][j]=M[j][i]=s[q++]-'0';int p[5]={0,1,2,3,4};do{int z=0;for(int i=0;i<5;i++)z|=c[p[i]]<<(2*i);for(int i=0;i<5;i++)for(int j=i+1;j<5;j++)z|=M[p[i]][p[j]]<<(10+P5[i][j]);G53[z]=1;}while(next_permutation(p,p+5));}}
 printf("d53=%.9f\n",accumulate(G53.begin(),G53.end(),0L)/double(1<<20));
 vector<int>id(1<<21,-1);vector<int>rep;vector<double>w;int pp[24][4];{int p[4]={0,1,2,3};int k=0;do memcpy(pp[k++],p,16);while(next_permutation(p,p+4));}
 for(int z=0;z<(1<<21);z++)if(id[z]<0){int m[4][4],a[4][4],b[4][4],mt[4][4];dec(z,m,a,b);for(int i=0;i<4;i++)for(int j=0;j<4;j++)mt[j][i]=m[i][j];int n=0;for(auto&p:pp)for(auto&q:pp){int c=code(m,a,b,p,q);if(id[c]<0){id[c]=rep.size();n++;}c=code(mt,b,a,p,q);if(id[c]<0){id[c]=rep.size();n++;}}rep.push_back(z);w.push_back(n/double(1<<21));}
 Prob P;P.w=w;P.V=rep.size();set<vector<int>>cs;long tot=0,open=0;
 // all (5,4) patterns: a (4,4) pattern (any labelled one up to symmetry = representative) plus a new A-vertex
 for(int z:rep)for(int sw=0;sw<2;sw++)for(int nw=0;nw<128;nw++){int m0[4][4],a0[4][4],b0[4][4];dec(z,m0,a0,b0);if(sw){int t[4][4];for(int i=0;i<4;i++)for(int j=0;j<4;j++)t[j][i]=m0[i][j];memcpy(m0,t,64);for(int i=0;i<4;i++)for(int j=0;j<4;j++)swap(a0[i][j],b0[i][j]);}
   int M[5][4],e[8][8]={};memcpy(M,m0,64);M[4][0]=0;for(int j=1;j<4;j++)M[4][j]=nw>>(j-1)&1;for(int i=0;i<4;i++)for(int j=0;j<4;j++)e[i][j]=a0[i][j];for(int i=0;i<4;i++)e[i][4]=e[4][i]=nw>>(3+i)&1;tot++;
   bool hit=false;int ids[5]={0,1,2,3,4};for(int o=0;o<4&&!hit;o++){int y[3],k=0;for(int j=0;j<4;j++)if(j!=o)y[k++]=j;int v[5];for(int i=0;i<5;i++)v[i]=(M[i][y[0]]^M[i][y[1]])*2+(M[i][y[0]]^M[i][y[2]]);hit=g53(v,e,ids,b0[y[0]][y[1]]^b0[y[0]][y[2]]^b0[y[1]][y[2]]);}
   if(hit)continue;open++;vector<int>c;int idp[4]={0,1,2,3};for(int o=0;o<5;o++){int m[4][4],a[4][4],k=0,r[4];for(int i=0;i<5;i++)if(i!=o)r[k++]=i;for(int i=0;i<4;i++)for(int j=0;j<4;j++){m[i][j]=M[r[i]][j];a[i][j]=e[r[i]][r[j]];}c.push_back(id[code(m,a,b0,idp,idp)]);}sort(c.begin(),c.end());c.erase(unique(c.begin(),c.end()),c.end());cs.insert(c);}
 for(auto&c:cs)P.con.push_back(c);P.M=P.con.size();P.occ.resize(P.V);for(int i=0;i<P.M;i++)for(int v:P.con[i])P.occ[v].push_back(i);
 printf("types %d patterns %ld open %ld distinct constraints %d\n",P.V,tot,open,P.M);fflush(stdout);
 vector<char>x(P.V,1);double best=2;double lim=atof(av[3]);for(int r=0;r<4;r++){vector<char>y(P.V,1);double b=lsearch(P,y,lim/4);printf("d44=%.10f  *2^9=%.6f *2^12=%.6f  D8*2^16=%.4f D8=%.9f\n",b,b*512,b*4096,65536*(2+56*121/512.+112*345/2048.+70*b)/256,(2+56*121/512.+112*345/2048.+70*b)/256);fflush(stdout);if(b<best){best=b;x=y;}}
 ofstream o(av[4]);for(int i=0;i<P.V;i++)if(x[i])o<<rep[i]<<"\n";}
