// Independent check of a certificate (method 2: backtracking, no tables, no canonical forms).
// usage: verify2 cert.txt [drop]     cert.txt is written by to_txt.py from the JSON certificate.
// Grows patterns one vertex at a time (colours non-decreasing) and abandons a pattern as soon as it contains a
// selected r-pattern.  The certificate is valid iff no pattern on k vertices survives.
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <unordered_set>
#include <vector>
#include <fstream>
#include <iostream>
#include <gmpxx.h>
using namespace std;
int r,k,C; vector<mpq_class> p; vector<vector<int>> hasbit; vector<vector<mpq_class>> q;
unordered_set<string> sel; int col[10]; char adj[10][10]; long long nodes=0,surv=0,atk=0;
string code(const int*v){string s;for(int i=0;i<r;i++)s+=char('a'+col[v[i]]);for(int i=0;i<r;i++)for(int j=i+1;j<r;j++)s+=char('0'+adj[v[i]][v[j]]);return s;}
bool hit(int n){ // some r-subset containing the last vertex n-1 is selected
  if(n<r)return false;vector<int>v(r);v[r-1]=n-1;
  auto go=[&](auto&&self,int d,int from)->bool{if(d==r-1)return sel.count(code(v.data()))>0;for(int x=from;x<n-1;x++){v[d]=x;if(self(self,d+1,x+1))return true;}return false;};return go(go,0,0);}
void grow(int n){nodes++;if(n==k){surv++;if(surv==1){printf("uncovered pattern: colours");for(int i=0;i<k;i++)printf(" %d",col[i]);printf("\n");}return;}
  for(int c=n?col[n-1]:0;c<C;c++){col[n]=c;vector<int>f;for(int i=0;i<n;i++){adj[i][n]=adj[n][i]=0;if(hasbit[col[i]][c])f.push_back(i);}
    for(long m=0;m<(1L<<f.size());m++){for(size_t i=0;i<f.size();i++)adj[f[i]][n]=adj[n][f[i]]=(m>>i)&1;if(n+1==k)atk++;if(!hit(n+1))grow(n+1);}}}
int main(int ac,char**av){ifstream f(av[1]);int drop=ac>2?atoi(av[2]):-1;f>>r>>k>>C;p.resize(C);string s;mpq_class tot=0;for(auto&x:p){f>>s;x=mpq_class(s);tot+=x;if(x<=0)return puts("REJECT: colour law"),2;}if(tot!=1)return puts("REJECT: colour law"),2;
  hasbit.assign(C,vector<int>(C,0));q.assign(C,vector<mpq_class>(C,0));int nb;f>>nb;for(int i=0;i<nb;i++){int a,b;f>>a>>b>>s;hasbit[a][b]=hasbit[b][a]=1;q[a][b]=q[b][a]=mpq_class(s);if(q[a][b]<=0||q[a][b]>=1)return puts("REJECT: bit law"),2;}
  int ns;f>>ns;mpq_class dens=0;for(int t=0;t<ns;t++){vector<int>c(r);for(int&x:c)f>>x;f>>s;if(t==drop)continue;vector<vector<int>>M(r,vector<int>(r,0));int z=0;mpq_class w=1;
    for(int i=0;i<r;i++){w*=p[c[i]];for(int j=i+1;j<r;j++){int b=s[z++]-'0';M[i][j]=M[j][i]=b;if(hasbit[c[i]][c[j]])w*=b?q[c[i]][c[j]]:mpq_class(1-q[c[i]][c[j]]);else if(b)return puts("REJECT: bit on a pair without bit"),2;}}
    vector<int>pi(r);for(int i=0;i<r;i++)pi[i]=i;long fresh=0; // all r! orders; the orbit size is the number of distinct codes
    do{string u;for(int i=0;i<r;i++)u+=char('a'+c[pi[i]]);for(int i=0;i<r;i++)for(int j=i+1;j<r;j++)u+=char('0'+M[pi[i]][pi[j]]);if(sel.insert(u).second)fresh++;}while(next_permutation(pi.begin(),pi.end()));
    dens+=w*fresh;}
  dens.canonicalize();grow(0);printf("labelled selected patterns %zu, nodes %lld, k-patterns tried %lld, surviving %lld\n",sel.size(),nodes,atk,surv);
  cout<<"density = "<<dens<<" = "<<dens.get_d()<<endl;puts(surv?"REJECT":"ACCEPT");return surv!=0;}
