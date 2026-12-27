// Exhaustive check of the family for t(9,8) (see PROOF.md, section 4).   usage: verify8 certificates/t9_8.txt [line to drop]
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std; typedef unsigned u32;
static vector<char> G(1<<20,0),H(1<<21,0); static int I5[5][5],I6[6][6],I4[4][4];
// the rule for uniformity 4 and 6 on a set A with colours c and edges e (section 2 of PROOF.md)
static int rule4(const int*c,const int(*e)[9],const int*v){int s=0;for(int i=0;i<4;i++)s+=c[v[i]];if(s==0||s==4)return 1;if(s!=2)return 0;int q=0;for(int i=0;i<4;i++)for(int j=0;j<i;j++)if(c[v[i]]!=c[v[j]])q^=e[v[i]][v[j]];return 1^q;}
static int rule6(const int*c,const int(*e)[9]){vector<int>A,B;for(int i=0;i<6;i++)(c[i]?A:B).push_back(i);if(A.size()<B.size())swap(A,B);if(B.empty())return 1;if(B.size()==1)return 0;
  if(B.size()==2){int d[6]={0};for(int a:A)d[a]=e[a][B[0]]^e[a][B[1]];return rule4(d,e,A.data());}
  int w[3];for(int i=0;i<3;i++)w[i]=2*(e[A[i]][B[0]]^e[A[i]][B[1]])+(e[A[i]][B[0]]^e[A[i]][B[2]]);if(w[0]==w[1]||w[1]==w[2]||w[0]==w[2])return 0;
  return e[A[0]][A[1]]^e[A[0]][A[2]]^e[A[1]][A[2]]^e[B[0]][B[1]]^e[B[0]][B[2]]^e[B[1]][B[2]];}
int main(int ac,char**av){int drop=ac>2?atoi(av[2]):-1;{int k=0;for(int i=0;i<5;i++)for(int j=i+1;j<5;j++)I5[i][j]=I5[j][i]=k++;k=0;for(int i=0;i<6;i++)for(int j=i+1;j<6;j++)I6[i][j]=I6[j][i]=k++;k=0;for(int i=0;i<4;i++)for(int j=i+1;j<4;j++)I4[i][j]=I4[j][i]=k++;}
  ifstream f(av[1]);string l;int n=0,n5=0,n4=0;while(getline(f,l)){if(l.empty()||l[0]=='#')continue;if(n++==drop)continue;istringstream s(l);string t,a,b,c;s>>t>>a>>b>>c;
    if(t=="53"){n5++;int p[5]={0,1,2,3,4};do{int col[4]={0,1,2,3};do{u32 z=0;for(int i=0;i<5;i++)z|=col[a[p[i]]-'0']<<(2*i);for(int i=0;i<5;i++)for(int j=i+1;j<5;j++)z|=u32(b[I5[p[i]][p[j]]]-'0')<<(10+I5[i][j]);G[z]=1;}while(next_permutation(col,col+4));}while(next_permutation(p,p+5));}
    else{n4++;int m[4][4]={};for(int i=1;i<4;i++)for(int j=1;j<4;j++)m[i][j]=a[3*(i-1)+j-1]-'0';for(int sw=0;sw<2;sw++){int p[4]={0,1,2,3};do{int q[4]={0,1,2,3};do{u32 z=0;for(int i=1;i<4;i++)for(int j=1;j<4;j++){auto M=[&](int x,int y){return sw?m[q[y]][p[x]]:m[p[x]][q[y]];};z|=u32(M(i,j)^M(0,j)^M(i,0)^M(0,0))<<(3*(i-1)+j-1);}
        const string&ea=sw?c:b,&eb=sw?b:c;for(int i=0;i<4;i++)for(int j=i+1;j<4;j++){z|=u32(ea[I4[p[i]][p[j]]]-'0')<<(9+I4[i][j]);z|=u32(eb[I4[q[i]][q[j]]]-'0')<<(15+I4[i][j]);}H[z]=1;}while(next_permutation(q,q+4));}while(next_permutation(p,p+4));}}}
  long g=count(G.begin(),G.end(),1),h=count(H.begin(),H.end(),1);printf("types: (5,3) %d, (4,4) %d; labelled patterns %ld of 2^20, %ld of 2^21\n",n5,n4,g,h);
  long bad=0,tot=0; // (6,3): v in (F_2^2)^6, 15 edge bits, parity t of the edges inside B
  for(int v=0;v<4096;v++){int w[6];for(int i=0;i<6;i++)w[i]=v>>(2*i)&3;for(int x=0;x<32768;x++){int e[9][9]={};for(int i=0;i<6;i++)for(int j=i+1;j<6;j++)e[i][j]=e[j][i]=x>>I6[i][j]&1;
      bool ok=false;for(int l=1;l<4&&!ok;l++){int c[6];for(int i=0;i<6;i++)c[i]=__builtin_parity(w[i]&l);ok=rule6(c,e);}
      for(int t=0;t<2;t++){tot++;bool k=ok;for(int o=0;o<6&&!k;o++){int r[5],m=0;for(int i=0;i<6;i++)if(i!=o)r[m++]=i;u32 z=0;for(int i=0;i<5;i++)z|=w[r[i]]<<(2*i);for(int i=0;i<5;i++)for(int j=i+1;j<5;j++)z|=u32(e[r[i]][r[j]]^t^1)<<(10+I5[i][j]);k=G[z];}bad+=!k;}}}
  printf("(6,3) patterns %ld uncovered %ld\n",tot,bad);long bad2=0;tot=0;
  // (5,4): M normalised (first row and first column zero): 12 bits; 10 edges in A; 6 edges in B
  vector<int> tri={0,1,2,0,1,3,0,2,3,1,2,3};
  for(int m=0;m<4096;m++){int M[5][4]={};for(int i=1;i<5;i++)for(int j=1;j<4;j++)M[i][j]=m>>(3*(i-1)+j-1)&1;
    u32 v[4];for(int o=0;o<4;o++){const int*y=&tri[3*o];v[o]=0;for(int i=0;i<5;i++)v[o]|=u32(2*(M[i][y[0]]^M[i][y[1]])+(M[i][y[0]]^M[i][y[2]]))<<(2*i);}
    u32 d[5];int r[5][4];for(int o=0;o<5;o++){int k=0;for(int i=0;i<5;i++)if(i!=o)r[o][k++]=i;d[o]=0;for(int i=1;i<4;i++)for(int j=1;j<4;j++)d[o]|=u32(M[r[o][i]][j]^M[r[o][0]][j])<<(3*(i-1)+j-1);} // column 0 is zero
    for(u32 a=0;a<1024;a++){u32 s[5];for(int o=0;o<5;o++){s[o]=d[o];for(int i=0;i<4;i++)for(int j=i+1;j<4;j++)s[o]|=(a>>I5[r[o][i]][r[o][j]]&1)<<(9+I4[i][j]);}
      for(u32 b=0;b<64;b++){tot++;bool ok=false;for(int o=0;o<4&&!ok;o++){const int*y=&tri[3*o];int t=(b>>I4[y[0]][y[1]]^b>>I4[y[0]][y[2]]^b>>I4[y[1]][y[2]])&1;ok=G[v[o]|((t?a:a^1023)<<10)];}
        for(int o=0;o<5&&!ok;o++)ok=H[s[o]|b<<15];bad2+=!ok;}}}
  printf("(5,4) patterns %ld uncovered %ld\n",tot,bad2);
  // density = [2 + 56*121/512 + 112*g/2^20 + 70*h/2^21]/256, printed over 2^29
  long num=2*(1L<<21)+56L*121*4096+112L*g*2+70L*h,den=1L<<29,a=num,b=den;while(b){long t=a%b;a=b;b=t;}printf("density = %ld/%ld = %.12f\n",num/a,den/a,double(num)/den);
  puts(bad+bad2?"REJECT":"ACCEPT");return bad+bad2?1:0;}
