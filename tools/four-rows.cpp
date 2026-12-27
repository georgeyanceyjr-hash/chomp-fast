// four-rows.cpp: the winning first bite of every board with 4 rows, up to N columns.
// F(b,c,d) is the top row a that makes (a,b,c,d) a winning position.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
using u64=uint64_t;using u32=uint32_t;
int main(int argc,char**v){const u32 N=argc>1?atoi(v[1]):300,W=N/64+2;
  auto at=[](u32 c,u32 d){return (u64)c*(c+1)/2+d;};
  std::vector<u64> S(at(N+1,0)*W,0);                       // S[c,d]: values taken by smaller second rows b
  std::vector<u32> shut(at(N+1,0),0);                      // F(b,c,d) once it is below b, where it stays
  std::vector<u64> T((u64)(N+1)*W,0),U(W,0);std::vector<u32> bite(N+1,0);std::vector<uint8_t> row(N+1,0),n(N+1,0);
  auto put=[&](u32 p,u32 col,int y){if(p<=N&&p>1){bite[p]=col;row[p]=y;n[p]++;}};
  // Q[d]: values F(x,x,d) for x below the current b.  G, H: the same along F(x,x,x) and F(b,x,x), which count for every longer d.
  std::vector<u64> Q((u64)(N+1)*W,0),G(W,0),H(W,0);std::vector<u32> qshut(N+1,0),diag(N+1,0);
  for(u32 b=0;b<=N;b++){std::memcpy(&Q[(u64)b*W],G.data(),W*8);std::memset(H.data(),0,W*8);
    for(u32 c=0;c<=b;c++){std::memset(U.data(),0,W*8);std::memcpy(&T[(u64)c*W],H.data(),W*8);
      for(u32 d=0;d<=c;d++){const u64 k=at(c,d);u64*s=&S[k*W];
        if(b==c){std::memcpy(s,&Q[(u64)d*W],W*8);shut[k]=qshut[d];diag[d]=0;}
        if(shut[k])continue;
        u64*t=&T[(u64)d*W];const u32 from=b?b:1;u32 i=from>>6;u64 x=~(s[i]|t[i]|U[i])&(~0ull<<(from&63));
        while(!x&&++i<W)x=~(s[i]|t[i]|U[i]);
        const u32 a=x?64*i+__builtin_ctzll(x):N+1;if(a>N)continue;
        const u64 m=1ull<<(a&63);const u32 g=a>>6;s[g]|=m;t[g]|=m;U[g]|=m;if(c==d)H[g]|=m;
        if(b==c){diag[d]=a;if(c==d)put(a,b+1,2);}
        if(a==b){shut[k]=a;if(c==d&&b>c)put(b,c+1,3);if(b==c&&c>d)put(b,d+1,4);}
      }
    }
    for(u32 d=0;d<=b;d++)if(const u32 a=diag[d]){Q[(u64)d*W+(a>>6)]|=1ull<<(a&63);if(a==b)qshut[d]=a;if(d==b)G[a>>6]|=1ull<<(a&63);}
    std::memset(diag.data(),0,(b+1)*4);
  }
  for(u32 p=2;p<=N;p++)printf("%u,%u:%d%s\n",p,bite[p],row[p],n[p]==1?"":" ?");}
