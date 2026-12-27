// Second program for the finite search: every U containing 1 (no canonical representative), all V, with a
// different branching (lowest vertex in or out, bound by a greedy clique cover).
// g++ -O3 -std=c++17 -pthread -o pairs_second code/pairs_second.cpp && ./pairs_second 59   (p >= 23)
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <thread>
#include <vector>
#include <atomic>
#include <mutex>
typedef uint64_t W;
static int p,h,k,sq[64],red_[200];
struct S{ W g[64]; int target; std::vector<W> out;
 bool small(W P,int need){ int c=0; while(P){int v=__builtin_ctzll(P);P&=P-1;W q=g[v]&P; while(q){int w=__builtin_ctzll(q);P&=~(1ull<<w);q&=g[w];} if(++c>=need) return false;} return true; }
 void go(W P,int need,W V,int s){
  if(!need){ if(s%p==target) out.push_back(V); return; }
  if(__builtin_popcountll(P)<need||small(P,need)) return;
  int v=__builtin_ctzll(P);
  // include v, then exclude v
  go(P&~g[v]&~(1ull<<v),need-1,V|1ull<<v,s+sq[v]);
  go(P&~(1ull<<v),need,V,s);
 } };
int main(int c,char**a){ p=atoi(a[1]);h=(p-1)/2;k=(h+1)/2; for(int i=0;i<h;i++)sq[i]=(i+1)*(i+1)%p;
 std::atomic<long long> n{0},pairs{0}; std::mutex mu; std::vector<std::thread> T; std::atomic<int> job{0};
 // jobs: choice of elements among 2..11 (bits 1..10)
 for(int t=0;t<4;t++)T.emplace_back([&]{ S s; for(;;){int j=job++; if(j>=1024)break; int r=k-1-__builtin_popcount(j); int m=h-11; if(r<0||r>m)continue;
   W x=(1ull<<r)-1; long long cnt=0; for(;;){ W U=1ull|((W)j<<1)|(x<<11); cnt++; int e[64],ne=0,ss=0; for(W z=U;z;z&=z-1){int b=__builtin_ctzll(z);e[ne++]=b+1;ss+=sq[b];}
     for(int i=0;i<h;i++)s.g[i]=0; for(int i=0;i<ne;i++)for(int l=i+1;l<ne;l++){int d=e[l]-e[i],q=e[l]+e[i]; if(q>h)q=p-q; s.g[d-1]|=1ull<<(q-1); s.g[q-1]|=1ull<<(d-1);}
     s.target=2*ss%p; s.out.clear(); s.go((1ull<<h)-1,k,0,0);
     if(!s.out.empty()){std::lock_guard<std::mutex> l(mu); for(W V:s.out){pairs++; if(pairs<=3){printf("  U:");for(int i=0;i<ne;i++)printf(" %d",e[i]);printf(" | V:");for(W z=V;z;z&=z-1)printf(" %d",__builtin_ctzll(z)+1);puts("");}}}
     if(!r)break; W u=x&-x,w=x+u; x=(((w^x)>>2)/u)|w; if(x>>m)break; }
   n+=cnt; }});
 for(auto&t:T)t.join(); printf("p=%d sets containing 1: %lld, pairs (U,V): %lld\n",p,(long long)n,(long long)pairs); }
