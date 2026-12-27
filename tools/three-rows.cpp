// three-rows.cpp: the winning first bite of every board with 3 rows, up to N columns.
// f(q,r) is the top row p that makes (p,q,r) a winning position (Brouwer and others, 2005).
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
using u64=uint64_t;using u32=uint32_t;
int main(int c,char**v){const u32 N=c>1?atoi(v[1]):1000;const u32 V=2*N+256;
  std::vector<u64> off(N+2,0);for(u32 q=0;q<=N;q++)off[q+1]=off[q]+(q*3/4+192)/64+2;   // column q holds the values q, q+1, ...
  std::vector<u64> C(off[N+1],0),D(V/64+4,0),R(V/64+4,0);std::vector<u32> bite(N+1,0);std::vector<uint8_t> row(N+1,0),n(N+1,0);
  auto put=[&](u32 p,u32 col,int y){if(p<=N&&p>0){bite[p]=col;row[p]=y;n[p]++;}};
  std::vector<u32> used;
  for(u32 r=0;r<=N;r++){used.clear();
    for(u32 q=r;q<=N;q++){u64*K=&C[off[q]];const u32 w=q>>6,s=q&63;u32 p=0;if(q==0)K[0]|=1;                    // 0 is not allowed
      for(u32 i=0;;i++){                                              // smallest value from q up that is free in the row and in the column
        if(off[q]+i+1>=off[q+1])return fprintf(stderr,"column too narrow at %u %u\n",q,r),1;
        u64 a=D[w+i]|R[w+i],b=D[w+i+1]|R[w+i+1],x=(s?(a>>s)|(b<<(64-s)):a)|K[i];
        if(~x){p=q+64*i+__builtin_ctzll(~x);break;}}
      K[(p-q)>>6]|=1ull<<((p-q)&63);R[p>>6]|=1ull<<(p&63);used.push_back(p>>6);
      if(q==r){D[p>>6]|=1ull<<(p&63);put(p,q+1,2);}
      if(p==q){if(q>r||r==0)put(q,r+1,3);break;}}
    for(u32 x:used)R[x]=0;}
  for(u32 p=2;p<=N;p++)printf("%u,%u:%d%s\n",p,bite[p],row[p],n[p]==1?"":" ?");}
