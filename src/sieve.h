// Block Sieve in 2D: every P-position in a WIDTH x HEIGHT box, hundreds of boards per step. Width + height up to 63.
#pragma once
#include "common.h"
#include <fcntl.h>
#include <unistd.h>
namespace sieve{
// ---- word-parallel primitives (lengths are always even word counts) ----
#if defined(__AVX512F__)
#define VLOOP(BODY) {size_t i=0;for(;i+8<=n;i+=8){const __mmask8 m=0xff;(void)m;BODY}if(i<n){const __mmask8 m=(__mmask8)((1u<<(n-i))-1);BODY}}
#define LD(p) _mm512_maskz_loadu_epi64(m,(p)+i)
#define ST(p,v) _mm512_mask_storeu_epi64((p)+i,m,v)
#define OR(a,b) _mm512_or_si512(a,b)
#endif
#if defined(__AVX512F__)
static inline void or1(u64*d,const u64*a,size_t n){VLOOP(ST(d,OR(LD(d),LD(a)));)}
static inline void cp1(u64*d,const u64*a,size_t n){VLOOP(ST(d,LD(a));)}
static inline void or2(u64*d,const u64*a,const u64*b,size_t n){VLOOP(ST(d,OR(LD(d),OR(LD(a),LD(b))));)}
static inline void cp2(u64*d,const u64*a,const u64*b,size_t n){VLOOP(ST(d,OR(LD(a),LD(b)));)}
static inline void or3(u64*d,const u64*a,const u64*b,const u64*c,size_t n){VLOOP(ST(d,_mm512_or_si512(LD(d),_mm512_ternarylogic_epi64(LD(a),LD(b),LD(c),0xfe)));)}
static inline void cp3(u64*d,const u64*a,const u64*b,const u64*c,size_t n){VLOOP(ST(d,_mm512_ternarylogic_epi64(LD(a),LD(b),LD(c),0xfe));)}
#elif defined(__ARM_NEON)
#define NL(E) for(size_t i=0;i<n;i+=2)vst1q_u64(d+i,E);
#define L(p) vld1q_u64((p)+i)
#define O(a,b) vorrq_u64(a,b)
static inline void or1(u64*d,const u64*a,size_t n){NL(O(L(d),L(a)))}
static inline void cp1(u64*d,const u64*a,size_t n){NL(L(a))}
static inline void or2(u64*d,const u64*a,const u64*b,size_t n){NL(O(L(d),O(L(a),L(b))))}
static inline void cp2(u64*d,const u64*a,const u64*b,size_t n){NL(O(L(a),L(b)))}
static inline void or3(u64*d,const u64*a,const u64*b,const u64*c,size_t n){NL(O(O(L(d),L(a)),O(L(b),L(c))))}
static inline void cp3(u64*d,const u64*a,const u64*b,const u64*c,size_t n){NL(O(L(a),O(L(b),L(c))))}
#undef L
#undef O
#else
#define SL(E) for(size_t i=0;i<n;++i)d[i]=E;
static inline void or1(u64*d,const u64*a,size_t n){SL(d[i]|a[i])}
static inline void cp1(u64*d,const u64*a,size_t n){SL(a[i])}
static inline void or2(u64*d,const u64*a,const u64*b,size_t n){SL(d[i]|a[i]|b[i])}
static inline void cp2(u64*d,const u64*a,const u64*b,size_t n){SL(a[i]|b[i])}
static inline void or3(u64*d,const u64*a,const u64*b,const u64*c,size_t n){SL(d[i]|a[i]|b[i]|c[i])}
static inline void cp3(u64*d,const u64*a,const u64*b,const u64*c,size_t n){SL(a[i]|b[i]|c[i])}
#endif

// ---- layout ----
// A leaf is every L-symbol word of one weight, in numerical order.
#ifndef LEAF
#define LEAF 12
#endif
constexpr int L=LEAF, LW=LEAF<=10?4:LEAF==11?8:16, MAXM=40;
static_assert(L>=9&&L<=12,"LEAF must be 9..12");
static u32 szT[MAXM+2][MAXM+5];                 // words for (length, ones)
static inline u32 sz(int m,int k){return szT[m][k+2];}
static u32 oneT[MAXM+1][MAXM+2][MAXM+2];        // offset of prefix 1^b
static u32 leafCount[L+1]; static u16 leafRank[1<<L]; static u16 leafWord[L+1][1024];
struct alignas(64) Leaf{u64 w[LW];};
static Leaf fullMask[L+1], par[1<<L];           // par[c]: parents of c inside its own leaf
static std::vector<Leaf> gt; static u32 gOff[1<<L]; static uint8_t gRun[1<<L], gLead[1<<L];

static void tables(int M){
  for(int c=0;c<(1<<L);++c){int k=__builtin_popcount(c);leafRank[c]=leafCount[k];leafWord[k][leafCount[k]++]=c;}
  for(int k=0;k<=L;++k){for(u32 i=0;i<leafCount[k];++i)fullMask[k].w[i>>6]|=1ull<<(i&63);szT[L][k+2]=((leafCount[k]+127)/128)*2;}
  for(int m=L+1;m<=M;++m)for(int k=0;k<=m;++k)szT[m][k+2]=sz(m-1,k)+sz(m-1,k-1);
  for(int m=L;m<=M;++m)for(int k=0;k<=m;++k){u32 o=0;for(int b=0;b<=k&&m-b>=L;++b){oneT[m][k][b]=o;if(m-b-1>=L)o+=sz(m-b-1,k-b);}}
  auto set=[&](Leaf&f,int u){u32 r=leafRank[u];f.w[r>>6]|=1ull<<(r&63);};
  for(int p=0;p<(1<<L);++p){                    // p bites to c: sort a segment 1..0
    for(int x=L-1;x>0;--x)if(p>>x&1){int z=0,o=1;for(int y=x-1;y>=0;--y){if(p>>y&1){++o;continue;}++z;
      int c=(p&~((2<<x)-1))|(((1<<o)-1)<<y)|(p&((1<<y)-1));set(par[c],p);}}
  }
  // gt[gOff[c]+i]: c=0^e 1^r R -> all Q 0 R, Q having e+i zeros and j-1-i ones, j=i+1..r
  for(int c=0;c<(1<<L);++c){int e=0;while(e<L&&!(c>>(L-1-e)&1))++e;int r=0;while(e+r<L&&(c>>(L-1-e-r)&1))++r;
    gOff[c]=gt.size();gRun[c]=r;gLead[c]=e;
    for(int i=0;i<r;++i){Leaf f{};for(int j=i+1;j<=r;++j){int len=e+j-1,rest=L-len-1,R=c&((1<<rest)-1);
        for(int q=0;q<(1<<len);++q)if(__builtin_popcount(q)==j-1-i)set(f,(q<<(rest+1))|R);}
      gt.push_back(f);}}
}

// ---- worker: solves one dense block ----
// A bite of a full rectangle: row lengths w (a times) then v (b times), so the bite is (v+1,a+1).
struct Opening{int w,h,c,r;};
struct Worker{std::vector<Opening> openings;
  std::vector<u64> S,P,Y,b0,b1; u64 mirrorHash=0,innerCount=0,innerHash=0,found=0,hash=0,ns[4]={};std::vector<u64> keys;
  void init(size_t w){S.resize(w+8);P.resize(w+8);Y.resize(w+8);b0.resize(w*2+4096);b1.resize(w*2+4096);}
  u32 leaf(int k,u64*s,u64*p){
    const u32 n=sz(L,k);u32 cnt=0;const u16*lw=leafWord[k];
    for(u32 i=0;i<n;++i){u64 f=~s[i]&fullMask[k].w[i],out=0;
      while(f){int b=__builtin_ctzll(f);out|=1ull<<b;++cnt;const Leaf&m=par[lw[i*64+b]];
        or1(s+(i&~1u),m.w+(i&~1u),n-(i&~1u));   // parents only have higher ranks
        f=~s[i]&fullMask[k].w[i]&~((2ull<<b)-1);}
      p[i]=out;}
    return cnt;
  }
  // T |= every word B (weight k-1) such that biting 1B at its leading 1 lands in 0X.
  void lift(int r0,int k,const u64*X,u64*T){switch(r0-L){case 0:return liftD<0>(r0,k,X,T);case 1:return liftD<1>(r0,k,X,T);case 2:return liftD<2>(r0,k,X,T);case 3:return liftD<3>(r0,k,X,T);case 4:return liftD<4>(r0,k,X,T);default:return liftD<-1>(r0,k,X,T);}}
  template<int DD>void liftD(int r0,int k,const u64*X,u64*T){
    const int D=DD>=0?DD:r0-L; u64*cur=b0.data(),*nxt=b1.data(); u32 pos[MAXM+2];
    // leaf level: V[a], a+b=D, weight k-1-b
    {u32 o=0;for(int a=0;a<=D;++a){pos[a]=o;int q=k-1-(D-a);if(q>=0&&q<=L)o+=sz(L,q);}
     u64*V=D?cur:T;if(D)memset(V,0,o*8);
     for(int a1=0;a1<=D;++a1){int b1_=D-a1,q=k-b1_;if(q<1||q>L)continue;
       const u64*x=X+oneT[r0-a1][k][b1_];u32 n=sz(L,q);
       for(u32 i=0;i<n;++i)for(u64 f=x[i];f;f&=f-1){int c=leafWord[q][i*64+__builtin_ctzll(f)];
         if(b1_&&gLead[c])continue;
         int top=std::min<int>(gRun[c]-1,a1);
         for(int j=0;j<=top;++j)or1(V+pos[a1-j],gt[gOff[c]+j].w,sz(L,q-1-j));}}
     if(!D)return;}
    int d=D;
    auto XS=[&](int a,int b){return X+oneT[r0-a][k][b];};
    if(d&1){--d;u32 np[MAXM+2],o=0;int r=r0-d;
      for(int a=0;a<=d;++a){int b=d-a,q=k-1-b;np[a]=o;if(q<0||q>r)continue;
        u64*t=d?nxt+o:T;u32 n0=sz(r-1,q),n1=sz(r-1,q-1);
        if(d){if(n0)cp2(t,cur+pos[a+1],XS(a,b+1),n0);if(n1)cp1(t+n0,cur+pos[a],n1);}
        else{if(n0)or2(t,cur+pos[1],XS(0,1),n0);if(n1)or1(t+n0,cur+pos[0],n1);}
        o+=n0+n1;}
      std::swap(cur,nxt);memcpy(pos,np,sizeof pos);}
    while(d){d-=2;u32 np[MAXM+2],o=0;int r=r0-d;
      for(int a=0;a<=d;++a){int b=d-a,q=k-1-b;np[a]=o;if(q<0||q>r)continue;
        u32 n0=sz(r-2,q),n1=sz(r-2,q-1),n2=sz(r-2,q-2);
        const u64*v0=cur+pos[a+2],*v1=cur+pos[a+1],*v2=cur+pos[a];
        if(d){u64*t=nxt+o;
          if(n0)cp3(t,v0,XS(a+1,b+1),XS(a,b+1),n0);
          if(n1){cp2(t+n0,v1,XS(a,b+2),n1);cp1(t+n0+n1,t+n0,n1);}
          if(n2)cp1(t+n0+2*n1,v2,n2);
        }else{u64*t=T;
          if(n0)or3(t,v0,XS(1,1),XS(0,1),n0);
          if(n1){const u64*x=XS(0,2);or2(t+n0,v1,x,n1);or2(t+n0+n1,v1,x,n1);}
          if(n2)or1(t+n0+2*n1,v2,n2);}
        o+=n0+2*n1+n2;}
      std::swap(cur,nxt);memcpy(pos,np,sizeof pos);}
  }
  u32 solve(int m,int k,u64*s,u64*p){
    if(m==L)return leaf(k,s,p);
    u32 c=0,o=0;
    if(k<m){c=solve(m-1,k,s,p);o=sz(m-1,k);}
    if(k>0){if(c)lift(m-1,k,p,s+o);c+=solve(m-1,k-1,s+o,p+o);}
    return c;
  }
};

// ---- finished blocks, 2 bytes per P-position ----
#ifdef CROSSCHECK
// Build with -DCROSSCHECK to test a square run against itself: the set must equal its mirror image,
// and the positions that fit in the next smaller square must be that square's own set.
static inline u64 reverse64(u64 x){x=__builtin_bswap64(x);x=(x>>4&0x0f0f0f0f0f0f0f0full)|(x&0x0f0f0f0f0f0f0f0full)<<4;
  x=(x>>2&0x3333333333333333ull)|(x&0x3333333333333333ull)<<2;return (x>>1&0x5555555555555555ull)|(x&0x5555555555555555ull)<<1;}
#endif
// There can be more than 100 million of these, so they have to be small. `more` is only there when writing a file or using scratch files,
// and `dir` only when the block has more than one page.
struct More{std::vector<u64> keys;u64 sum=0;int64_t disk=-1;};
struct Block{u16*low=nullptr;u32*dir=nullptr;More*more=nullptr;u32 pre=0,count=0;short phi=0,last=-1;u8 k=0;
  u32 from(u64 page)const{return dir?dir[page]:page?count:0;}};

// ---- scratch file for boards whose blocks do not fit in memory ----
// Plain reads and writes at 4 KB boundaries. Every block carries a checksum that is tested each time it comes back.
struct Scratch{
  static constexpr u64 A=4096;int fd=-1,fd2=-1;u64 cap=~0ull,end=0,readBytes=0,wroteBytes=0;std::map<u64,u64> holes;   // offset -> length
  static u64 pad(u64 n){return (n+A-1)/A*A;}
  // A second file, on another disk, takes whatever lies beyond the first `cap` bytes.
  static int open(const char*p){int fd=::open(p,O_RDWR|O_CREAT|O_EXCL,0600);if(fd<0)throw std::runtime_error("scratch file exists or cannot be created");unlink(p);
#ifdef F_NOCACHE
    fcntl(fd,F_NOCACHE,1);
#endif
    return fd;}
  int at(u64&o)const{if(o<cap)return fd;o-=cap;return fd2;}
  u64 take(u64 n){for(auto i=holes.begin();i!=holes.end();++i)if(i->second>=n){u64 o=i->first,l=i->second;holes.erase(i);if(l>n)holes[o+n]=l-n;return o;}
    if(end<cap&&end+n>cap)end=cap;u64 o=end;end+=n;return o;}
  void give(u64 o,u64 n){auto i=holes.lower_bound(o);if(i!=holes.end()&&o+n==i->first&&i->first!=cap){n+=i->second;i=holes.erase(i);}
    if(i!=holes.begin()){auto j=std::prev(i);if(j->first+j->second==o&&o!=cap){j->second+=n;return;}}holes[o]=n;}
  static u64 sum(const u16*p,u32 c){u64 h=c;const u64 n=c*2ull;u64 i=0,x;for(;i+8<=n;i+=8){memcpy(&x,(const char*)p+i,8);h=(h^x)*0x9e3779b97f4a7c15ull;h^=h>>32;}
    if(i<n){x=0;memcpy(&x,(const char*)p+i,n-i);h=(h^x)*0x9e3779b97f4a7c15ull;h^=h>>32;}return h;}
  [[noreturn]] static void fail(const char*m){fprintf(stderr,"%s\n",m);exit(1);}
  void write(const Block&b){u64 n=pad(b.count*2ull),d=0,o=b.more->disk;const int f=at(o);while(d<n){ssize_t g=pwrite(f,(char*)b.low+d,n-d,o+d);if(g<=0)fail("scratch file: write failed (disk full?)");d+=g;}}
  void read(Block&b){u64 n=pad(b.count*2ull),d=0,o=b.more->disk;const int f=at(o);b.low=(u16*)malloc(n);if(!b.low)fail("out of memory");
    while(d<n){ssize_t g=pread(f,(char*)b.low+d,n-d,o+d);if(g<=0)fail("scratch file: read failed");d+=g;}
    if(sum(b.low,b.count)!=b.more->sum)fail("scratch file: a block came back changed; do not trust this disk");}
};

struct Sieve{
  Scratch scratch;u64 budget=0,ram=0;           // budget 0: keep everything in memory
  int W,H,H0,M,AN;unsigned T;std::vector<Block> bl;std::vector<u32> order;
  // the block for each prefix, or -1. Blocks are numbered in the order of their prefixes, so it's enough to count the ones before it.
  struct Index{std::vector<u64> bit;std::vector<u32> before;
    int operator[](u32 a)const{const u64 w=bit[a>>6],b=1ull<<(a&63);return w&b?(int)(before[a>>6]+__builtin_popcountll(w&(b-1))):-1;}}at;
  FILE*out=nullptr;bool wantOpenings=false;std::vector<Worker> ws;u64 live=0,peak=0;
  Sieve(int w,int h,unsigned t,int m):W(w),H(h),H0(h),T(t){
    if(W<1||H<1||T<1||T>1024)throw std::runtime_error("width, height and workers must be positive");
    if(W+H>MAXM+31)throw std::runtime_error("the sieve method takes boards up to width + height = 71");
    if(W+H<L)H=L-W>0?std::max(H,L-W):H;
    int n=W+H; M=std::max(L,std::min({m,n,MAXM}));if(n-M>28)M=std::min(n-28,MAXM);
    AN=n-M;tables(M);at.bit.assign(((size_t)1<<AN)/64+1,0);at.before.resize(at.bit.size());
    for(int ones=std::max(0,W-M);ones<=std::min(AN,W);++ones){if(!ones){at.bit[0]|=1;continue;}   // every prefix with that many ones
      for(u64 a=(1ull<<ones)-1;a<1ull<<AN;){at.bit[a>>6]|=1ull<<(a&63);const u64 c=a&-a,q=a+c;a=(((q^a)>>2)/c)|q;}}
    u32 nb=0;for(size_t i=0;i<at.bit.size();++i){at.before[i]=nb;nb+=__builtin_popcountll(at.bit[i]);}
    bl.reserve(nb);for(size_t i=0;i<at.bit.size();++i)for(u64 f=at.bit[i];f;f&=f-1){
      Block b;b.pre=i*64+__builtin_ctzll(f);b.k=W-__builtin_popcount(b.pre);for(u32 p=b.pre;p;p&=p-1)b.phi+=__builtin_ctz(p)+1;bl.push_back(b);}
    // lowest score first, and among equals the ones with the most work first
    u32 big[MAXM+1];for(int k=0;k<=M;++k){big[k]=0;for(int j=0;j<=M;++j)big[k]+=sz(M,j)>sz(M,k);}
    auto key=[&](const Block&b){return (size_t)b.phi*(MAXM+1)+big[b.k];};
    std::vector<u32> to((size_t)(AN*(AN+1)/2+1)*(MAXM+1)+1,0);for(auto&b:bl)++to[key(b)+1];for(size_t i=1;i<to.size();++i)to[i]+=to[i-1];
    order.resize(nb);for(u32 i=0;i<nb;++i)order[to[key(bl[i])]++]=i;
  }
  const Block&get(u32 a)const{const Block&b=bl[at[a]];if(b.count&&!b.low)Scratch::fail("internal error: block not loaded");return b;}
  template<class F>static void range(const Block&b,u64 lo,u64 hi,F f){   // bit addresses [lo,hi)
    if(!b.count||lo>=hi)return;
    for(u64 c=lo>>16;c<=(hi-1)>>16;++c){const u16*p=b.low+b.from(c),*e=b.low+b.from(c+1);u64 base=c<<16;
      if(base<lo)p=std::lower_bound(p,e,u16(lo-base));if(hi-base<65536)e=std::lower_bound(p,e,u16(hi-base));
      for(;p<e;++p)f(base|*p);}
  }
  static void orRange(const Block&b,u64 lo,u64 hi,u64*dst,int64_t shift){range(b,lo,hi,[=](u64 v){v+=shift;dst[v>>6]|=1ull<<(v&63);});}
  u64 prefixOff(int k,const char*s,int len)const{u64 o=0;int m=M;for(int i=0;i<len;++i){--m;if(s[i]){o+=sz(m,k);--k;}}return o;}
  // The same bookkeeping for a board whose word has more than 63 symbols.
  typedef unsigned __int128 u128;
  void longWord(Worker&w,u128 word){const u64 lo=word,hi=word>>64;const int ones=~lo?__builtin_ctzll(~lo):64+__builtin_ctzll(~hi);
    const u128 key=word>>ones;const u64 k0=key,k1=key>>64;++w.found;w.hash+=k1?mix(k0^mix(k1)):mix(k0);
    if(wantOpenings){const u128 top=key&~(key>>1);if(__builtin_popcountll((u64)top)+__builtin_popcountll((u64)(top>>64))==2){
      auto run=[](u128&q,bool one){int c=0;while((bool)(q&1)==one&&q){q>>=1;++c;}return c;};
      u128 q=key;const int a=run(q,false),d=run(q,true),b2=run(q,false),v=run(q,true);w.openings.push_back({v+d,a+b2,v+1,a+1});}}}
  void block(Worker&w,Block&b){
    const int k=b.k;const u32 n=sz(M,k),a=b.pre;u64*S=w.S.data();u64 t0=now(),t1;memset(S,0,n*8);
    if(b.pre==(1ull<<std::max(0,W-M))-1)S[0]|=1;                // 0^H 1^W, the empty board, is not a P-position
    const bool haveY=k+1<=M;const u32 yn=haveY?sz(M,k+1):0;u64*Y=w.Y.data();if(haveY&&a)memset(Y,0,yn*8);
    bool anyY=false;
    for(int x=0;x<AN;++x)if(a>>x&1){
      const u32 hiA=a>>(x+1)<<(x+1);int z=0,o=1;
      for(int y=x-1;y>=0;--y){if(a>>y&1){++o;continue;}++z;
        u32 c=hiA|(((1u<<o)-1)<<y)|(a&((1u<<y)-1));const Block&s=get(c);
        if(s.count)orRange(s,0,(u64)n*64,S,0);}
      if(!haveY)continue;
      const int ob=o-1;                                      // path after x: za zeros, ob ones
      for(int i=0;i<M;++i){                                     // Y slice 0^i 1 R
        const int rl=M-i-1;if(k>rl)break;
        const int keep=std::max(0,ob-i);const u32 c=hiA|((1u<<keep)-1);
        const Block*sp=at[c]<0?nullptr:&get(c);if(!sp||!sp->count)continue;
        char s[MAXM+2];int len=0;for(int t=ob;t<i;++t)s[len++]=0;for(int t=0;t<=std::min(i,ob);++t)s[len++]=1;
        if(rl>=L){u64 so=prefixOff(sp->k,s,len);u64 doff=0;{int m=M-i-1;doff=m>=L?sz(m,k+1):0;}
          u64 sn=sz(rl,k);orRange(*sp,so*64,(so+sn)*64,Y,((int64_t)doff-(int64_t)so)*64);anyY=true;}
        else{const int tl=M-L;u64 so=prefixOff(sp->k,s,tl);int kk=sp->k;for(int t=0;t<tl;++t)kk-=s[t];
          if(kk<0||kk>L)continue;int want=0;for(int t=tl;t<len;++t)want=want*2+s[t];const int sh=L-(len-tl);
          range(*sp,so*64,(so+sz(L,kk))*64,[&](u64 v){int c2=leafWord[kk][v-so*64];if((c2>>sh)!=want)return;
            int R=c2&((1<<rl)-1);int y=(1<<rl)|R;u32 r=leafRank[y];Y[r>>6]|=1ull<<(r&63);anyY=true;});}
      }
    }
    t1=now();w.ns[0]+=t1-t0;t0=t1;
    if(anyY)w.lift(M,k+1,Y,S);t1=now();w.ns[1]+=t1-t0;t0=t1;
    b.count=w.solve(M,k,S,w.P.data());
    t1=now();w.ns[2]+=t1-t0;t0=t1;
    // Compress to 16-bit addresses; decode, count and hash in the same pass.
    const u64*P=w.P.data();if(!b.count&&!budget){w.ns[3]+=now()-t0;return;}
    const u32 pages=(n+1023)/1024;if(pages>1)b.dir=(u32*)calloc(pages+1,4);b.low=(u16*)calloc(1,budget?Scratch::pad(b.count*2ull+2):b.count*2ull);if(!b.low||(pages>1&&!b.dir))Scratch::fail("out of memory");u32 c=0;
    const int extra=H-H0,nb=W+H;u32 nextDir=0;const bool keep=out!=nullptr;w.keys.clear();
    auto rec=[&](auto&&self,int m,int kk,u32 off,u64 pre)->void{
      if(m>L){if(kk<m)self(self,m-1,kk,off,pre<<1);if(kk>0)self(self,m-1,kk-1,off+sz(m-1,kk),pre<<1|1);return;}
      const u32 len=sz(L,kk);const u16*lw=leafWord[kk];
      for(u32 i=0;i<len;++i){const u32 q=off+i;if(!(q&1023)&&b.dir)b.dir[nextDir++]=c;
        for(u64 f=P[q];f;f&=f-1){int bit=__builtin_ctzll(f);b.low[c++]=(q&1023)*64+bit;
          if(nb>63){longWord(w,(u128)pre<<L|lw[i*64+bit]);continue;}
          u64 word=pre<<L|lw[i*64+bit];if(extra&&(word>>(nb-extra)))continue;
          u64 key=word>>__builtin_ctzll(~word);++w.found;w.hash+=mix(key);if(keep)w.keys.push_back(key);
#ifdef CROSSCHECK
          {u64 r=reverse64(~word)>>(64-nb);w.mirrorHash+=mix(r>>__builtin_ctzll(~r));if((word&1)&&!(word>>(nb-1))){++w.innerCount;w.innerHash+=mix(key);}}
#endif

          if(wantOpenings&&__builtin_popcountll(key&~(key>>1))==2){int a=__builtin_ctzll(key);u64 q=key>>a;int d=__builtin_ctzll(~q);q>>=d;int b2=__builtin_ctzll(q),v=__builtin_popcountll(q);w.openings.push_back({v+d,a+b2,v+1,a+1});}}}};
    rec(rec,M,k,0,b.pre);if(b.dir)b.dir[pages]=c;if(c!=b.count)abort();
    if((budget||keep)&&!b.more)b.more=new More;
    if(budget)b.more->sum=Scratch::sum(b.low,b.count);
    if(keep&&!w.keys.empty()){std::vector<u64> kv(w.keys);b.more->keys.swap(kv);}
    w.ns[3]+=now()-t0;
  }
  void run(){
    u32 mx=0;for(auto&b:bl)for(int k=b.k;k<=std::min(M,b.k+1);++k)mx=std::max(mx,sz(M,k));   // k+1: the lift
    ws.resize(T);for(auto&w:ws)w.init(mx);
    // Last phase that reads each block; its storage is released after that.
    int maxPhi=AN*(AN+1)/2;std::vector<std::vector<u32>> expire(maxPhi+1);
    // equal phi => no bite connects the blocks, so a whole level runs in parallel
    std::atomic<u32> next{0};std::atomic<unsigned> done{0};u32 end=0;std::atomic<int> gen{0};
    std::vector<std::thread> pool;std::atomic<bool> stop{false};std::function<void(unsigned,u32)> job;
    auto work=[&](unsigned t){for(u32 i;(i=next.fetch_add(1))<end;)job(t,i);};
    for(unsigned t=1;t<T;++t)pool.emplace_back([&,t]{int g=0;for(;;){int spins=0;while(gen.load()==g)if(++spins>2000)std::this_thread::yield();++g;if(stop)return;work(t);done.fetch_add(1);}});
    auto each=[&](u32 lo,u32 hi,std::function<void(unsigned,u32)> f){if(lo>=hi)return;job=f;end=hi;next=lo;done=0;gen.fetch_add(1);work(0);while(done.load()<T-1)std::this_thread::yield();};
    const u32 step=4096;each(0,(bl.size()+step-1)/step,[&](unsigned,u32 x){for(size_t j=(size_t)x*step;j<std::min<size_t>(bl.size(),(size_t)(x+1)*step);++j)
      sources(bl[j].pre,[&](u32 c){const int i=at[c];if(i<0)return;const short v=bl[j].phi;short o=__atomic_load_n(&bl[i].last,__ATOMIC_RELAXED);
        while(o<v&&!__atomic_compare_exchange_n(&bl[i].last,&o,v,true,__ATOMIC_RELAXED,__ATOMIC_RELAXED));});});
    for(u32 i=0;i<bl.size();++i)expire[std::max(bl[i].last,bl[i].phi)].push_back(i);
    // With a budget, a level runs in batches: load what a batch reads, and first move out whatever is needed latest.
    const u32 NB=bl.size(),LW2=(maxPhi+64)/64;std::vector<u64> useAt,batchMask;std::vector<u32> stamp,held;
    if(budget){useAt.assign((u64)NB*LW2,0);batchMask.assign(NB,0);stamp.assign(NB,0);
      for(auto&b:bl)sources(b.pre,[&](u32 c){int i=at[c];if(i>=0)useAt[(u64)i*LW2+b.phi/64]|=1ull<<(b.phi&63);});}
    auto bytes=[](const Block&b){return Scratch::pad(b.count*2ull+2);};
    auto kept=[&](const Block&b){return b.count*2ull+(b.dir?((sz(M,b.k)+1023)/1024+1)*4ull:0);};   // what a finished block takes
    auto drop=[&](Block&b){ram-=bytes(b);free(b.low);b.low=nullptr;};
    double bits=0,found=0;u32 stampNo=0;
    for(u32 i=0;i<order.size();){const int phi=bl[order[i]].phi;u32 e=i;while(e<order.size()&&bl[order[e]].phi==phi)++e;
      std::vector<u32> cut{i};
      if(budget){                                               // split the level into batches
        std::sort(order.begin()+i,order.begin()+e,[&](u32 x,u32 y){return bl[x].pre<bl[y].pre;});
        const double dens=bits?1.3*2*found/bits:0;double need=0;++stampNo;std::vector<u32> touched;
        for(u32 j=i;j<e;++j){double add=0;const Block&b=bl[order[j]];const double made=dens*sz(M,b.k)*64+4096;
          auto scan=[&]{add=made;sources(b.pre,[&](u32 c){int q=at[c];if(q>=0&&bl[q].count&&stamp[q]!=stampNo){stamp[q]=stampNo;add+=bytes(bl[q]);}});};
          scan();if(need+add>budget&&j>cut.back()){cut.push_back(j);need=0;++stampNo;scan();}
          need+=add;const u64 bit=1ull<<std::min<size_t>(cut.size()-1,63);
          sources(b.pre,[&](u32 c){int q=at[c];if(q>=0&&bl[q].count){if(!batchMask[q])touched.push_back(q);batchMask[q]|=bit;}});}
        cut.push_back(e);
        for(size_t c=0;c+1<cut.size();++c){const u32 lo=cut[c],hi=cut[c+1];
          std::sort(order.begin()+lo,order.begin()+hi,[&](u32 x,u32 y){return sz(M,bl[x].k)>sz(M,bl[y].k);});
          ++stampNo;std::vector<u32> load;double want=0;
          for(u32 j=lo;j<hi;++j){want+=dens*sz(M,bl[order[j]].k)*64+4096;
            sources(bl[order[j]].pre,[&](u32 a){int q=at[a];if(q>=0&&bl[q].count&&stamp[q]!=stampNo){stamp[q]=stampNo;if(!bl[q].low){load.push_back(q);want+=bytes(bl[q]);}}});}
          if(ram+want>budget){                                   // move out blocks, latest next use first
            std::vector<std::vector<u32>> far(66+maxPhi);
            for(u32 q:held)if(bl[q].low&&stamp[q]!=stampNo){
              u64 m=c<63?batchMask[q]>>c:batchMask[q]>>63;int f=65+maxPhi;
              if(m)f=__builtin_ctzll(m);
              else for(int l=phi+1;l<=maxPhi;++l){u64 x=useAt[(u64)q*LW2+l/64]>>(l&63);if(x){f=64+l+__builtin_ctzll(x);break;}l|=63;}
              far[f].push_back(q);}
            std::vector<u32> go,wr;double left=ram+want;
            for(size_t f=far.size();f-->0&&left>budget;)for(u32 q:far[f]){if(left<=budget)break;left-=bytes(bl[q]);go.push_back(q);
              if(bl[q].more->disk<0){u64 n=Scratch::pad(bl[q].count*2ull);bl[q].more->disk=scratch.take(n);scratch.wroteBytes+=n;wr.push_back(q);}}
            each(0,wr.size(),[&](unsigned,u32 x){scratch.write(bl[wr[x]]);});
            for(u32 q:go)drop(bl[q]);}
          std::sort(load.begin(),load.end(),[&](u32 x,u32 y){return bl[x].more->disk<bl[y].more->disk;});
          each(0,load.size(),[&](unsigned,u32 x){scratch.read(bl[load[x]]);});
          for(u32 q:load){ram+=bytes(bl[q]);scratch.readBytes+=Scratch::pad(bl[q].count*2ull);held.push_back(q);}
          each(lo,hi,[&](unsigned t,u32 x){block(ws[t],bl[order[x]]);});
          for(u32 j=lo;j<hi;++j){Block&b=bl[order[j]];ram+=bytes(b);bits+=sz(M,b.k)*64.0;found+=b.count;held.push_back(order[j]);}
          size_t n=0;for(u32 q:held)if(bl[q].low)held[n++]=q;held.resize(n);}
        for(u32 q:touched)batchMask[q]=0;
      }else each(i,e,[&](unsigned t,u32 x){block(ws[t],bl[order[x]]);});
      for(u32 j=i;j<e;++j){Block&b=bl[order[j]];live+=kept(b);if(out&&b.more&&!b.more->keys.empty()){auto&k=b.more->keys;if(fwrite(k.data(),8,k.size(),out)!=k.size())throw std::runtime_error("write failed");std::vector<u64>().swap(k);}}
      peak=std::max(peak,live);for(u32 j:expire[phi]){Block&b=bl[j];live-=kept(b);
        if(budget){if(b.low)drop(b);if(b.more&&b.more->disk>=0){scratch.give(b.more->disk,Scratch::pad(b.count*2ull));b.more->disk=-1;}b.count=0;}else{free(b.low);b.low=nullptr;}free(b.dir);b.dir=nullptr;if(b.more){delete b.more;b.more=nullptr;}}
      if(budget){size_t n=0;for(u32 q:held)if(bl[q].low)held[n++]=q;held.resize(n);
        if(getenv("CHOMP_PROGRESS"))fprintf(stderr,"level %d/%d batches %zu live %.2f GB ram %.2f file %.2f read %.0f wrote %.0f\n",phi,maxPhi,cut.size()-1,live/1e9,ram/1e9,scratch.end/1e9,scratch.readBytes/1e9,scratch.wroteBytes/1e9);}
      i=e;}
    stop=true;gen.fetch_add(1);for(auto&t:pool)t.join();
  }
  // every block prefix that block(a) may read
  template<class F>void sources(u32 a,F f)const{
    for(int x=0;x<AN;++x)if(a>>x&1){const u32 hiA=a>>(x+1)<<(x+1);int o=1;
      for(int y=x-1;y>=0;--y){if(a>>y&1){++o;continue;}f(hiA|(((1u<<o)-1)<<y)|(a&((1u<<y)-1)));}
      for(int i=0;i<=o-1;++i)f(hiA|((1u<<(o-1-i))-1));}
  }
};

struct Options{int block=0;double memory=0,first=0;const char*scratch=nullptr,*second=nullptr,*file=nullptr;bool openings=false;};
static double choose(int n,int k){double c=k<0||k>n?0:1;for(int i=1;i<=k;++i)c=c*(n+1-i)/i;return c;}
// Past 63 symbols, memory decides. Bytes for the blocks, and for one worker.
static double blocks(int w,int h,int m){const int a=w+h-m,s=std::min(w,h);double c=0;for(int z=0;z<=std::min(s,a);++z)if(a-z<=std::max(w,h)&&s-z<=m)c+=choose(a,z);return c*80+(a>0?std::ldexp(1.0,a)*3/16:0);}
static double room(int w,int h,int m){return choose(m+1,std::min({w,h,(m+1)/2}))*7/8;}
// The most workers that fit, and then the biggest block that leaves room for them. 0 workers: it doesn't fit.
static std::pair<int,int> fit(int w,int h,int workers,double bytes){std::pair<int,int> best{0,0};
  for(int m=std::max(28,w+h-31);m<=MAXM;++m){const int t=std::min<double>(workers,std::max(0.0,(bytes-blocks(w,h,m))/room(w,h,m)));if(t&&std::min(t,8)>=std::min(best.first,8))best={t,m};}return best;}
static void run(int w,int h,int workers,const Options&o,Result&R){
  const int n=w+h;const bool slim=std::max(w,h)*2>=std::min(w,h)*5;int m=o.block?o.block:slim?(n<=36?24:n<=46?28:32):n<=40?24:n<=47?26:28;   // the fastest in tests
  if(!o.block)while(n-m>24&&m<MAXM){                          // past 56, bigger blocks save a lot of time, if every worker has room for one
    double c=1;for(int i=1,k=std::min({w,h,(m+1)/2});i<=k;++i)c=c*(m+2-i)/i;if(workers*c*7/8>o.memory*5e8)break;++m;}
  if(n>63){if(o.file)throw std::runtime_error("a file holds words of up to 63 symbols: width + height can be 63 at most");
    if(!o.block){const auto f=fit(w,h,workers,o.memory*1e9);if(!f.first)throw std::runtime_error("not enough memory for this board");R.workers=workers=f.first;m=f.second;}}
  Sieve s(w,h,workers,m);s.wantOpenings=o.openings;
  if(o.file){s.out=fopen(o.file,"wbx");if(!s.out)throw std::runtime_error("output exists or cannot be opened");}
  if(o.scratch){s.budget=(u64)(o.memory*1e9);s.scratch.fd=Scratch::open(o.scratch);
    if(o.second){s.scratch.cap=Scratch::pad((u64)(o.first*1e9));s.scratch.fd2=Scratch::open(o.second);}}
  s.run();if(s.out&&fclose(s.out))throw std::runtime_error("write failed");
  for(auto&k:s.ws){for(auto&x:k.openings)R.openings.push_back({{x.w,x.h,1},{x.c,x.r,1}});R.found+=k.found;R.hash+=k.hash;}R.hasHash=true;R.bytes=s.peak;R.detail="\"block\":"+std::to_string(s.M);
#ifdef CROSSCHECK
  {u64 a=0,b=0,d=0;for(auto&k:s.ws){a+=k.mirrorHash;b+=k.innerCount;d+=k.innerHash;}
   printf("mirror_hash %016llx inner_count %llu inner_hash %016llx\n",(unsigned long long)a,(unsigned long long)b,(unsigned long long)d);}
#endif
}
}
#undef VLOOP
#undef LD
#undef ST
#undef OR
#undef NL
#undef SL
