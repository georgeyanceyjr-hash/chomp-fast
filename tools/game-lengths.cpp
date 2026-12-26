// depth of every P-position in an n x n box: moves left when the loser stalls and the winner hurries. Independent full DP, one byte per board.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <vector>
using namespace std;typedef uint32_t u32;typedef uint64_t u64;
int n,N;u64 C[40][40];
static inline u64 rk(u64 w){u64 r=0;int k=0;while(w){int b=__builtin_ctzll(w);w&=w-1;++k;r+=C[b][k];}return r;} // combinatorial rank by weight n
int main(int c,char**v){n=atoi(v[1]);N=2*n;for(int i=0;i<40;++i)for(int j=0;j<40;++j)C[i][j]=j==0?1:i==0?0:C[i-1][j-1]+C[i-1][j];
 u64 T=C[N][n];vector<uint8_t> d(T,255);// 255 = not yet reached by a P child => P
 u64 w=(1ull<<n)-1;const u64 lim=1ull<<N;int mx=0;u64 cnt=0;vector<pair<u64,uint8_t>> out;
 // tables for fast rank: split in 2 halves
 vector<vector<u32>> hi(17);vector<u32> lo(1u<<n);for(u32 x=0;x<(1u<<n);++x)lo[x]=rk(x);
 vector<vector<u64>> H(n+1,vector<u64>(1u<<n));for(int k0=0;k0<=n;++k0)for(u32 x=0;x<(1u<<n);++x){u64 r=0;int k=k0;for(u32 y=x;y;y&=y-1)r+=C[n+__builtin_ctz(y)][++k];H[k0][x]=r;}
 auto R=[&](u64 x){u32 l=x&((1u<<n)-1);return (u64)lo[l]+H[__builtin_popcount(l)][x>>n];};
 auto poison=((1ull<<(n-1))-1)|(1ull<<n); // word for single square: 0^(n-1) 1 0 1^(n-1)
 u64 i=0;
 while(w<lim){
  if(i>0&&d[i]==255){int best=0; // P: all bites lead to N boards
   if(w!=poison){for(int x=N-1;x>0;--x)if(w>>x&1){int o=1;for(int y=x-1;y>=0;--y){if(w>>y&1){++o;continue;}
       u64 q=(w&~((2ull<<x)-1))|(((1ull<<o)-1)<<y)|(w&((1ull<<y)-1));u64 r=R(q);if(!r)continue;if(d[r]==255||d[r]==254)abort();best=max(best,1+d[r]);}}}
   // mark parents: unsort segments: parent p has 1 at x, 0 at y; segment sorted = 0^z1^o in w
   for(int y=0;y<N;++y){ if(!(w>>y&1))continue; // y = lowest bit of run result, the bite's 0 end; o ones start at y
     // segment [y..x]: zeros on top z>=1, ones o>=1 contiguous from y
     int o=1;while(1){ // o ones y..y+o-1 then z zeros
       int s=y+o;int z=0;while(s+z<N&&!(w>>(s+z)&1)){++z;int x=s+z-1; // parents: bit x=1, bit y=0, middle any with o-1 ones among z+o-2
           int m=z+o-2;u64 base=w&~(((2ull<<x)-1)&~((1ull<<y)-1));
           if(o-1==0){u64 p=base|1ull<<x;u64 r=R(p);if(d[r]==255)d[r]=best+1;else d[r]=min<int>(d[r],best+1);}
           else{u64 q=(1ull<<(o-1))-1,L=1ull<<m;while(q<L){u64 p=base|1ull<<x|q<<(y+1);u64 r=R(p);if(d[r]==255)d[r]=best+1;else d[r]=min<int>(d[r],best+1);u64 cc=q&-q,rr=q+cc;q=(((rr^q)>>2)/cc)|rr;}}
       }
       if(s<N&&(w>>s&1))++o;else break;}
   }
   mx=max(mx,best);++cnt;if(best>250)abort();
   out.push_back({(u64)0,(uint8_t)best});out.back().first=(w>>__builtin_ctzll(~w));
   }
  u64 cc=w&-w,rr=w+cc;w=(((rr^w)>>2)/cc)|rr;++i;}
 fprintf(stderr,"n=%d boards %llu P %llu max depth %d\n",n,(unsigned long long)T,(unsigned long long)cnt,mx);
 // d stays 255 for P
 sort(out.begin(),out.end());for(auto&p:out){fwrite(&p.first,8,1,stdout);fwrite(&p.second,1,1,stdout);}
 map<int,int> hs;for(auto&p:out)hs[p.second]++;for(auto&h:hs)fprintf(stderr,"%d:%d ",h.first,h.second);fputs("\n",stderr);}
