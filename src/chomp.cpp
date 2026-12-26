// Block Sieve for Chomp: every P-position in a WIDTH x HEIGHT box, hundreds of boards per step.
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <tuple>
#include <vector>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#if defined(__AVX512F__)
#include <immintrin.h>
#elif defined(__ARM_NEON)
#include <arm_neon.h>
#endif
typedef uint64_t u64; typedef uint32_t u32; typedef uint16_t u16;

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
constexpr int L=LEAF, LW=LEAF<=10?4:LEAF==11?8:16, MAXM=32;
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
    const int D=DD>=0?DD:r0-L; u64*cur=b0.data(),*nxt=b1.data(); u32 pos[34];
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
    if(d&1){--d;u32 np[34],o=0;int r=r0-d;
      for(int a=0;a<=d;++a){int b=d-a,q=k-1-b;np[a]=o;if(q<0||q>r)continue;
        u64*t=d?nxt+o:T;u32 n0=sz(r-1,q),n1=sz(r-1,q-1);
        if(d){if(n0)cp2(t,cur+pos[a+1],XS(a,b+1),n0);if(n1)cp1(t+n0,cur+pos[a],n1);}
        else{if(n0)or2(t,cur+pos[1],XS(0,1),n0);if(n1)or1(t+n0,cur+pos[0],n1);}
        o+=n0+n1;}
      std::swap(cur,nxt);memcpy(pos,np,sizeof pos);}
    while(d){d-=2;u32 np[34],o=0;int r=r0-d;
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
static inline u64 mix(u64 x){x^=x>>30;x*=0xbf58476d1ce4e5b9ull;x^=x>>27;x*=0x94d049bb133111ebull;return x^x>>31;}
#ifdef CROSSCHECK
// Build with -DCROSSCHECK to test a square run against itself: the set must equal its mirror image,
// and the positions that fit in the next smaller square must be that square's own set.
static inline u64 reverse64(u64 x){x=__builtin_bswap64(x);x=(x>>4&0x0f0f0f0f0f0f0f0full)|(x&0x0f0f0f0f0f0f0f0full)<<4;
  x=(x>>2&0x3333333333333333ull)|(x&0x3333333333333333ull)<<2;return (x>>1&0x5555555555555555ull)|(x&0x5555555555555555ull)<<1;}
#endif
static inline u64 now(){return std::chrono::steady_clock::now().time_since_epoch().count();}
struct Block{std::vector<u64> keys;u32 pre;int phi;int k;int last=-1;u32 count=0;std::vector<u32> dir;u16*low=nullptr;};

// Where finished blocks live: ordinary memory, or a scratch file mapped into memory (CHOMP_SPILL)
// so that the system can move idle blocks to disk. The file is unlinked at once, so it cleans itself up.
struct Store{
  static constexpr size_t SEG=1ull<<30;int fd=-1;std::mutex m;char*seg=nullptr;size_t used=SEG,segs=0;
  void open(const char*path){fd=::open(path,O_RDWR|O_CREAT|O_EXCL,0600);if(fd<0)throw std::runtime_error("CHOMP_SPILL: file exists or cannot be created");unlink(path);}
  u16*get(size_t bytes){
    if(fd<0){u16*p=(u16*)malloc(bytes);if(!p)fail();return p;}
    bytes=(bytes+63)&~size_t(63);std::lock_guard<std::mutex> l(m);
    if(bytes>SEG)fail();
    if(used+bytes>SEG){                                     // reserve real space, so a full disk fails here
#ifdef __APPLE__
      fstore_t f={F_ALLOCATEALL,F_PEOFPOSMODE,0,(off_t)SEG,0};(void)fcntl(fd,F_PREALLOCATE,&f);
      if(ftruncate(fd,(off_t)((segs+1)*SEG)))fail();
#else
      if(posix_fallocate(fd,(off_t)(segs*SEG),(off_t)SEG))fail();
#endif
      void*p=mmap(nullptr,SEG,PROT_READ|PROT_WRITE,MAP_SHARED,fd,(off_t)(segs*SEG));if(p==MAP_FAILED)fail();
      seg=(char*)p;used=0;++segs;}
    u16*r=(u16*)(seg+used);used+=bytes;return r;}
  void put(u16*p){if(fd<0)free(p);}                         // spilled space is not reused
  [[noreturn]] static void fail(){fprintf(stderr,"out of memory or scratch disk space\n");exit(1);}
};

struct Sieve{
  Store store;
  int W,H,H0,M,AN;unsigned T;std::vector<Block> bl;std::vector<int> at;std::vector<u32> order;
  FILE*out=nullptr;bool wantOpenings=false;std::vector<Worker> ws;u64 live=0,peak=0;
  Sieve(int w,int h,unsigned t,int m):W(w),H(h),H0(h),T(t){
    if(W<1||H<1||T<1||T>1024)throw std::runtime_error("width, height and workers must be positive");
    if(W+H>MAXM+24)throw std::runtime_error("board too large: width + height can be at most 56");
    if(W+H<L)H=L-W>0?std::max(H,L-W):H;
    int n=W+H; M=std::max(L,std::min({m,n,MAXM}));if(n-M>24)M=n-24;if(M>MAXM)throw std::runtime_error("board too large");
    AN=n-M;tables(M);at.assign(1u<<AN,-1);
    for(u32 a=0;a<(1u<<AN);++a){int k=W-__builtin_popcount(a);if(k<0||k>M)continue;
      Block b;b.pre=a;b.k=k;b.phi=0;for(int i=0;i<AN;++i)if(a>>i&1)b.phi+=i+1;at[a]=bl.size();bl.push_back(std::move(b));}
    order.resize(bl.size());for(u32 i=0;i<bl.size();++i)order[i]=i;
    std::stable_sort(order.begin(),order.end(),[&](u32 x,u32 y){return bl[x].phi!=bl[y].phi?bl[x].phi<bl[y].phi:sz(M,bl[x].k)>sz(M,bl[y].k);});
  }
  const Block&get(u32 a)const{return bl[at[a]];}
  template<class F>static void range(const Block&b,u64 lo,u64 hi,F f){   // bit addresses [lo,hi)
    if(!b.count||lo>=hi)return;
    for(u64 c=lo>>16;c<=(hi-1)>>16;++c){const u16*p=b.low+b.dir[c],*e=b.low+b.dir[c+1];u64 base=c<<16;
      if(base<lo)p=std::lower_bound(p,e,u16(lo-base));if(hi-base<65536)e=std::lower_bound(p,e,u16(hi-base));
      for(;p<e;++p)f(base|*p);}
  }
  static void orRange(const Block&b,u64 lo,u64 hi,u64*dst,int64_t shift){range(b,lo,hi,[=](u64 v){v+=shift;dst[v>>6]|=1ull<<(v&63);});}
  u64 prefixOff(int k,const char*s,int len)const{u64 o=0;int m=M;for(int i=0;i<len;++i){--m;if(s[i]){o+=sz(m,k);--k;}}return o;}
  void block(Worker&w,Block&b){
    const int k=b.k;const u32 n=sz(M,k),a=b.pre;u64*S=w.S.data();u64 t0=now(),t1;memset(S,0,n*8);
    if(b.pre==(1u<<std::max(0,W-M))-1)S[0]|=1;                // 0^H 1^W, the empty board, is not a P-position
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
    const u64*P=w.P.data();b.dir.assign((n+1023)/1024+1,0);b.low=store.get(b.count*2ull+2);u32 c=0;
    const int extra=H-H0,nb=W+H;u32 nextDir=0;const bool keep=out!=nullptr;w.keys.clear();
    auto rec=[&](auto&&self,int m,int kk,u32 off,u64 pre)->void{
      if(m>L){if(kk<m)self(self,m-1,kk,off,pre<<1);if(kk>0)self(self,m-1,kk-1,off+sz(m-1,kk),pre<<1|1);return;}
      const u32 len=sz(L,kk);const u16*lw=leafWord[kk];
      for(u32 i=0;i<len;++i){const u32 q=off+i;if(!(q&1023))b.dir[nextDir++]=c;
        for(u64 f=P[q];f;f&=f-1){int bit=__builtin_ctzll(f);b.low[c++]=(q&1023)*64+bit;
          u64 word=pre<<L|lw[i*64+bit];if(extra&&(word>>(nb-extra)))continue;
          u64 key=word>>__builtin_ctzll(~word);++w.found;w.hash+=mix(key);if(keep)w.keys.push_back(key);
#ifdef CROSSCHECK
          {u64 r=reverse64(~word)>>(64-nb);w.mirrorHash+=mix(r>>__builtin_ctzll(~r));if((word&1)&&!(word>>(nb-1))){++w.innerCount;w.innerHash+=mix(key);}}
#endif

          if(wantOpenings&&__builtin_popcountll(key&~(key>>1))==2){int a=__builtin_ctzll(key);u64 q=key>>a;int d=__builtin_ctzll(~q);q>>=d;int b2=__builtin_ctzll(q),v=__builtin_popcountll(q);w.openings.push_back({v+d,a+b2,v+1,a+1});}}}};
    rec(rec,M,k,0,b.pre);b.dir.back()=c;if(c!=b.count)abort();
    if(keep&&!w.keys.empty()){std::vector<u64> kv(w.keys);b.keys.swap(kv);}
    w.ns[3]+=now()-t0;
  }
  void run(){
    u32 mx=0;for(int k=0;k<=M;++k)mx=std::max(mx,sz(M,k));
    ws.resize(T);for(auto&w:ws)w.init(mx);
    // Last phase that reads each block; its storage is released after that.
    int maxPhi=AN*(AN+1)/2;std::vector<std::vector<u32>> expire(maxPhi+1);
    for(auto&b:bl)sources(b.pre,[&](u32 c){int i=at[c];if(i>=0)bl[i].last=std::max(bl[i].last,b.phi);});
    for(u32 i=0;i<bl.size();++i)expire[std::max(bl[i].last,bl[i].phi)].push_back(i);
    // equal phi => no bite connects the blocks, so a whole level runs in parallel
    std::atomic<u32> next{0};std::atomic<unsigned> done{0};u32 end=0;std::atomic<int> gen{0};
    std::vector<std::thread> pool;std::atomic<bool> stop{false};
    auto work=[&](unsigned t){for(u32 i;(i=next.fetch_add(1))<end;)block(ws[t],bl[order[i]]);};
    for(unsigned t=1;t<T;++t)pool.emplace_back([&,t]{int g=0;for(;;){int spins=0;while(gen.load()==g)if(++spins>2000)std::this_thread::yield();++g;if(stop)return;work(t);done.fetch_add(1);}});
    for(u32 i=0;i<order.size();){u32 e=i;while(e<order.size()&&bl[order[e]].phi==bl[order[i]].phi)++e;
      end=e;next=i;done=0;gen.fetch_add(1);work(0);while(done.load()<T-1)std::this_thread::yield();
      for(u32 j=i;j<e;++j){Block&b=bl[order[j]];live+=b.count*2ull+b.dir.size()*4;if(out&&!b.keys.empty()){if(fwrite(b.keys.data(),8,b.keys.size(),out)!=b.keys.size())throw std::runtime_error("write failed");std::vector<u64>().swap(b.keys);}}
      peak=std::max(peak,live);for(u32 j:expire[bl[order[i]].phi]){Block&b=bl[j];live-=b.count*2ull+b.dir.size()*4;store.put(b.low);b.low=nullptr;std::vector<u32>().swap(b.dir);}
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
int main(int c,char**v){try{
  if(c<4){fprintf(stderr,"usage: %s WIDTH HEIGHT WORKERS [OUTPUT.bin|openings|-] [BLOCK=24]\n",v[0]);return 2;}
  auto t0=now();Sieve s(atoi(v[1]),atoi(v[2]),atoi(v[3]),c>5?atoi(v[5]):24);
  if(const char*p=getenv("CHOMP_SPILL"))s.store.open(p);
  if(c>4&&!strcmp(v[4],"openings"))s.wantOpenings=true;
  else if(c>4&&strcmp(v[4],"-")){s.out=fopen(v[4],"wbx");if(!s.out)throw std::runtime_error("output exists or cannot be opened");}
  s.run();if(s.out&&fclose(s.out))throw std::runtime_error("write failed");
  if(s.wantOpenings){std::vector<Opening> o;for(auto&w:s.ws)o.insert(o.end(),w.openings.begin(),w.openings.end());
    std::sort(o.begin(),o.end(),[](const Opening&x,const Opening&y){return std::tie(x.h,x.w,x.r,x.c)<std::tie(y.h,y.w,y.r,y.c);});
    for(size_t i=0;i<o.size();++i){bool same=i&&o[i].w==o[i-1].w&&o[i].h==o[i-1].h;if(!same)printf("%s%dx%d",i?"\n":"",o[i].w,o[i].h);printf(" (%d,%d)",o[i].c,o[i].r);}
    if(!o.empty())puts("");}
#ifdef CROSSCHECK
  {u64 a=0,b=0,d=0;for(auto&w:s.ws){a+=w.mirrorHash;b+=w.innerCount;d+=w.innerHash;}
   printf("mirror_hash %016llx inner_count %llu inner_hash %016llx\n",(unsigned long long)a,(unsigned long long)b,(unsigned long long)d);}
#endif
  u64 cnt=0,h=0,ns[4]={};for(auto&w:s.ws){cnt+=w.found;h+=w.hash;for(int i=0;i<4;++i)ns[i]+=w.ns[i];}
  printf("{\"width\":%d,\"height\":%d,\"workers\":%u,\"block\":%d,\"p_positions\":%llu,\"set_hash\":\"%016llx\",\"peak_store_bytes\":%llu,\"cpu_seconds\":{\"gather\":%.2f,\"lift\":%.2f,\"solve\":%.2f,\"store\":%.2f},\"seconds\":%.3f}\n",s.W,s.H0,s.T,s.M,(unsigned long long)cnt,(unsigned long long)h,(unsigned long long)s.peak,ns[0]/1e9,ns[1]/1e9,ns[2]/1e9,ns[3]/1e9,(now()-t0)/1e9);
}catch(const std::exception&e){fprintf(stderr,"%s\n",e.what());return 1;}}
