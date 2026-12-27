// Lists every V left for each class of U in the search of note, section 4 (pairs.cpp stops at the first one).
// Used for p = 59, 67 and 71 (about 1 min and 4 min on four cores for the last two).
// g++ -O3 -std=c++17 -pthread -o pairs_all code/pairs_all.cpp && ./pairs_all 59
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <cstdint>
#include <atomic>
#include <thread>
using namespace std; typedef uint64_t u;
int p,h,k;
static thread_local int target; static thread_local u found; static thread_local vector<u> all;
static int ssq(u m){int s=0;for(;m;m&=m-1){int a=__builtin_ctzll(m)+1;s=(s+a*a)%p;}return s;}
// enumerates the independent sets S of size k; true if one has sum v^2 = target
static bool mis(const u*adj,u P,int need,u S=0){
  if(need<=0){ if(ssq(S)==target){found=S;all.push_back(S);} return false;}
  if(__builtin_popcountll(P)<need) return false;
  int v=-1,bd=-1; for(u q=P;q;q&=q-1){int w=__builtin_ctzll(q);int d=__builtin_popcountll(adj[w]&P); if(d>bd)bd=d,v=w;}
  if(mis(adj,P&~(1ull<<v)&~adj[v],need-1,S|1ull<<v)) return true;
  return mis(adj,P&~(1ull<<v),need,S);
}
int main(int c,char**v){ p=atoi(v[1]);h=(p-1)/2;k=(h+1)/2;
  auto nm=[&](int x){x%=p;if(x<0)x+=p;return x>h?p-x:x;};
  vector<vector<int>> mul(h+1,vector<int>(h+1)); for(int s=1;s<=h;s++)for(int a=1;a<=h;a++)mul[s][a]=nm(s*a)-1;
  atomic<long long> classes{0},sol{0},tot{0}; int T=4; vector<thread> th;
  for(int t=0;t<T;t++) th.emplace_back([&,t]{ long long idx=0,g=0,so=0,n=0; u m=(1ull<<k)-1;
    while(m<(1ull<<h)){ if((idx++)%T==t){ n++;
        bool rep=true; for(int s=2;s<=h&&rep;s++){u q=0;for(u z=m;z;z&=z-1)q|=1ull<<mul[s][__builtin_ctzll(z)+1]; if(q<m)rep=false;}
        if(rep){g++; u adj[64]={0}; int e[64],ne=0; for(u z=m;z;z&=z-1)e[ne++]=__builtin_ctzll(z)+1;
          for(int i=0;i<ne;i++)for(int j=0;j<i;j++){int a=nm(e[i]-e[j])-1,b=nm(e[i]+e[j])-1; adj[a]|=1ull<<b;adj[b]|=1ull<<a;}
          target=2*ssq(m)%p; all.clear(); mis(adj,(1ull<<h)-1,k); if(!all.empty()){so++; for(u fz:all){found=fz;printf("  U:");for(int i=0;i<ne;i++)printf(" %d",e[i]);printf(" | V:");for(u z=found;z;z&=z-1)printf(" %d",__builtin_ctzll(z)+1);puts("");}}}}
      u x=m&-m,r=m+x; m=(((r^m)>>2)/x)|r; }
    classes+=g;sol+=so;tot+=n;});
  for(auto&x:th)x.join(); printf("p=%d |U|=%d sets=%lld classes=%lld with_V=%lld\n",p,k,(long long)tot,(long long)classes,(long long)sol);}
