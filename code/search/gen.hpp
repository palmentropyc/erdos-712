// Types (isomorphism classes) of vertex-coloured, pair-labelled structures.
#pragma once
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std; typedef unsigned long long u64; typedef unsigned __int128 u128;
struct Spec{int C=1,P=2;bool ordered=false;vector<double>pc;vector<int>inv;vector<vector<vector<double>>>q;}; // q[a][b][v]
struct T{unsigned char c[9];unsigned char m[9][9];};
static Spec S;
struct H128{size_t operator()(const u128&x)const{u64 a=x,b=x>>64;a^=b*0x9E3779B97F4A7C15ULL;a^=a>>29;a*=0xBF58476D1CE4E5B9ULL;a^=a>>32;return a;}};
static int cb(){int b=0;while((1<<b)<S.C)b++;return b;} static int pb(){int b=0;while((1<<b)<S.P)b++;return b;}
static u128 enc(const T&t,const int*p,int n){const int CB=5,PB=2;u128 z=1;for(int i=0;i<n;i++)z=(z<<CB)|t.c[p[i]];for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)z=(z<<PB)|t.m[p[i]][p[j]];return z;}
static u128 canon(const T&t,int n,int&aut){
  int p[9];iota(p,p+n,0);aut=1;if(S.ordered)return enc(t,p,n);
  vector<int>col(n);for(int i=0;i<n;i++)col[i]=t.c[i];int k=0;
  while(true){vector<vector<int>>s(n);for(int i=0;i<n;i++){s[i].push_back(col[i]);vector<int>r;for(int j=0;j<n;j++)if(j!=i)r.push_back(col[j]*16+t.m[i][j]);sort(r.begin(),r.end());s[i].insert(s[i].end(),r.begin(),r.end());}
    auto u=s;sort(u.begin(),u.end());u.erase(unique(u.begin(),u.end()),u.end());for(int i=0;i<n;i++)col[i]=lower_bound(u.begin(),u.end(),s[i])-u.begin();if((int)u.size()==k)break;k=u.size();}
  vector<vector<int>>g(k);for(int i=0;i<n;i++)g[col[i]].push_back(i);
  u128 best=~(u128)0;aut=0;function<void(int,int)>rec=[&](int a,int d){if(a==k){u128 e=enc(t,p,n);if(e<best){best=e;aut=1;}else if(e==best)aut++;return;}auto v=g[a];do{for(size_t i=0;i<v.size();i++)p[d+i]=v[i];rec(a+1,d+v.size());}while(next_permutation(v.begin(),v.end()));};rec(0,0);return best;}
struct Lev{vector<T>t;vector<double>w;vector<int>aut;unordered_map<u128,int,H128>id;};
static double fact(int n){double f=1;while(n>1)f*=n--;return f;}
static double prob(const T&t,int n){double w=1;for(int i=0;i<n;i++){w*=S.pc[t.c[i]];for(int j=i+1;j<n;j++)w*=S.q[t.c[i]][t.c[j]][t.m[i][j]];}return w;}
static Lev extend(const Lev&L,int n){Lev R;for(const T&b:L.t)for(int c=0;c<S.C;c++){T t=b;t.c[n-1]=c;t.m[n-1][n-1]=0;
    function<void(int)>rec=[&](int i){if(i==n-1){int a;u128 z=canon(t,n,a);if(R.id.emplace(z,(int)R.t.size()).second){R.t.push_back(t);R.aut.push_back(a);R.w.push_back(prob(t,n)*(S.ordered?1:fact(n)/a));}return;}
      for(int v=0;v<S.P;v++)if(S.q[t.c[i]][c][v]>0){t.m[i][n-1]=v;t.m[n-1][i]=S.inv[v];rec(i+1);}};rec(0);}return R;}
static T del(const T&t,int n,int x){T s;memset(&s,0,sizeof s);int a=0;for(int i=0;i<n;i++)if(i!=x){s.c[a]=t.c[i];int b=0;for(int j=0;j<n;j++)if(j!=x)s.m[a][b++]=t.m[i][j];a++;}return s;}
static void readspec(const char*f){ifstream in(f);string k;while(in>>k){if(k=="C")in>>S.C;else if(k=="P"){in>>S.P;S.inv.resize(S.P);iota(S.inv.begin(),S.inv.end(),0);}else if(k=="ordered"){int o;in>>o;S.ordered=o;}
   else if(k=="pc"){S.pc.resize(S.C);for(auto&x:S.pc)in>>x;}else if(k=="inv"){S.inv.resize(S.P);for(auto&x:S.inv)in>>x;}
   else if(k=="q"){S.q.assign(S.C,vector<vector<double>>(S.C,vector<double>(S.P,0)));int a,b;while(in>>a){if(a<0)break;in>>b;vector<double>v(S.P);for(auto&x:v)in>>x;S.q[a][b]=v;for(int i=0;i<S.P;i++)S.q[b][a][S.inv[i]]=v[i];}}}
   if(S.inv.empty()){S.inv.resize(S.P);iota(S.inv.begin(),S.inv.end(),0);}}
