// Stack Sieve, for 3D Chomp: every P-position in a LAYERS x ROWS x COLUMNS block. The same ideas as Block Sieve (sieve.h), one dimension up.
//
// A position is a stack of layers r1 >= r2 >= ... Each layer is a flat Chomp board, numbered so that every bite gives a smaller number.
// The bottom layers name a block. The top DEPTH layers are solved inside it, a whole top layer (924 boards when it is 6 x 6) per step.
// A bite at cell m, from layer i up, cuts every layer from i up at m. So for each cell m we keep one bitmap:
// the endings that some bite at m lower down turns into a P-position. Bites that miss a layer pass its bitmap straight through.
#pragma once
#include "common.h"
namespace stack{
// ---- word-parallel primitives (lengths are always even word counts) ----
#if defined(__AVX512F__)
#define EACH(BODY) size_t i=0;for(;i+8<=n;i+=8){const __mmask8 k=0xff;BODY}if(i<n){const __mmask8 k=(__mmask8)((1u<<(n-i))-1);BODY}
static inline void or1(u64*d,const u64*a,size_t n){EACH(_mm512_mask_storeu_epi64(d+i,k,_mm512_or_si512(_mm512_maskz_loadu_epi64(k,d+i),_mm512_maskz_loadu_epi64(k,a+i)));)}
static inline void cp2(u64*d,const u64*a,const u64*b,size_t n){EACH(_mm512_mask_storeu_epi64(d+i,k,_mm512_or_si512(_mm512_maskz_loadu_epi64(k,a+i),_mm512_maskz_loadu_epi64(k,b+i)));)}
#elif defined(__ARM_NEON)
static inline void or1(u64*d,const u64*a,size_t n){for(size_t i=0;i<n;i+=2)vst1q_u64(d+i,vorrq_u64(vld1q_u64(d+i),vld1q_u64(a+i)));}
static inline void cp2(u64*d,const u64*a,const u64*b,size_t n){for(size_t i=0;i<n;i+=2)vst1q_u64(d+i,vorrq_u64(vld1q_u64(a+i),vld1q_u64(b+i)));}
#else
static inline void or1(u64*d,const u64*a,size_t n){for(size_t i=0;i<n;++i)d[i]|=a[i];}
static inline void cp2(u64*d,const u64*a,const u64*b,size_t n){for(size_t i=0;i<n;++i)d[i]=a[i]|b[i];}
#endif

typedef u64 V2 __attribute__((vector_size(16)));
static inline V2 ld2(const u64*p){V2 v;memcpy(&v,p,16);return v;}

// ---- flat boards: one layer ----
constexpr int MAXD=4,CORNERS=16,MAXCELLS=1024;
static int KW;                                  // words of 64 cells
static int A,B,C,CELLS,N,W;                     // layers, rows, columns, rows*columns, boards in a layer, words for all of them
static std::vector<u64> cellsOf;                // cells of a board, one bit each, KW words
static inline u64 cw(u32 p,int k){return cellsOf[(size_t)p*KW+k];}
#define FOR_CELLS(m,WORD) for(int k=0;k<KW;++k)for(u64 c_=(WORD);c_;c_&=c_-1)if(const int m=k*64+__builtin_ctzll(c_);true)   // WORD may use k
static inline bool has(u32 p,int m){return cellsOf[(size_t)p*KW+(m>>6)]>>(m&63)&1;}
static std::vector<u16> cutT,flipT,sizeOf;static std::vector<std::vector<int>> rowsOf;      // cut[p][m]: p after biting m; flip: mirror image
static inline u16 cut(u32 p,int m){return cutT[p*CELLS+m];}
struct End{int cell;u16 cut;u8 no;};static std::vector<End> ends;                          // [p][row]: the row's last cell (-1 if the row is empty), p after a bite there, and which corner of that board the cell is
static std::vector<std::vector<u16>> subs;      // boards inside p, smallest first
static std::vector<u64> subMask,parent,above;   // rows of W words: boards inside p; boards one bite above p; boards that a bite at m cuts to p
static std::vector<int> aboveAt;                // [p][m], or -1 when m can't be added to p
static std::vector<u8> cornerNo;static std::vector<u64> corners,hasCorner;static inline u64 kw(u32 p,int k){return corners[(size_t)p*KW+k];}static bool DIRECT;   // number the last two layers by their bit
static std::vector<u32> sp[MAXD+1],off[MAXD+1]; // words for n more layers inside p; where layer q starts among them
static inline const u32*offs(int n,u32 p){return off[n].data()+(size_t)p*N;}
static bool LEAN;                               // big layers, solved two at a time: off[2] is made for one block at a time instead of kept
static std::vector<u64> pairAt;static std::vector<u32> pairBit,pairFlip; // the last two layers inside p, numbered in order: their bit, and their mirror image's bit

static void tables(int D){
  CELLS=B*C;KW=(CELLS+63)/64;std::vector<std::vector<int>> s;{std::vector<int> r(B,0);std::function<void(int,int)> go=[&](int i,int m){if(i==B){s.push_back(r);return;}for(int x=0;x<=m;++x){r[i]=x;go(i+1,x);}};go(0,C);}
  auto area=[](const std::vector<int>&a){int t=0;for(int x:a)t+=x;return t;};
  std::sort(s.begin(),s.end(),[&](auto&x,auto&y){int a=area(x),b=area(y);return a!=b?a<b:x<y;});N=s.size();W=(N+127)/128*2;
  std::map<std::vector<int>,u16> id;cellsOf.assign((size_t)N*KW,0);sizeOf.resize(N);
  for(int p=0;p<N;++p){for(int y=0;y<B;++y)for(int x=0;x<s[p][y];++x){const int m=y*C+x;cellsOf[(size_t)p*KW+(m>>6)]|=1ull<<(m&63);}id[s[p]]=p;sizeOf[p]=area(s[p]);}
  cutT.resize((size_t)N*CELLS);flipT.resize(N);subs.resize(N);subMask.assign((size_t)N*W,0);parent.assign((size_t)N*W,0);corners.assign((size_t)N*KW,0);hasCorner.assign((size_t)CELLS*W,0);
  aboveAt.assign((size_t)N*CELLS,-1);cornerNo.assign((size_t)N*CELLS,0);
  auto set=[](u64*r,int i){r[i>>6]|=1ull<<(i&63);};
  for(int p=0;p<N;++p){for(int m=0;m<CELLS;++m){auto z=s[p];for(int y=m/C;y<B;++y)z[y]=std::min(z[y],m%C);cutT[(size_t)p*CELLS+m]=id[z];if(has(p,m))set(&parent[(size_t)cut(p,m)*W],p);}
    if(B==C){std::vector<int> f(B,0);for(int y=0;y<B;++y)for(int x=0;x<s[p][y];++x)++f[x];flipT[p]=id[f];}else flipT[p]=p;
    for(int q=0;q<=p;++q)if([&]{for(int y=0;y<B;++y)if(s[q][y]>s[p][y])return false;return true;}()){subs[p].push_back(q);set(&subMask[(size_t)p*W],q);}
    int c=0;for(int m=0;m<CELLS;++m)if(!has(p,m)&&(m%C==0||has(p,m-1))&&(m<C||has(p,m-C))){corners[(size_t)p*KW+(m>>6)]|=1ull<<(m&63);set(&hasCorner[(size_t)m*W],p);cornerNo[(size_t)p*CELLS+m]=c++;}
    if(c>CORNERS)fail("layer too wide");}
  rowsOf=s;ends.resize((size_t)N*B);for(int p=0;p<N;++p)for(int y=0;y<B;++y){End e{-1,0,0};if(s[p][y]){e.cell=y*C+s[p][y]-1;e.cut=cut(p,e.cell);e.no=cornerNo[(size_t)e.cut*CELLS+e.cell];}ends[(size_t)p*B+y]=e;}
  for(int p=0;p<N;++p)FOR_CELLS(m,kw(p,k)){aboveAt[(size_t)p*CELLS+m]=above.size();above.resize(above.size()+W,0);}
  for(int q=0;q<N;++q)for(int m=0;m<CELLS;++m){int a=aboveAt[cut(q,m)*CELLS+m];if(a>=0)set(&above[a],q);}
  sp[1].resize(N);for(int p=0;p<N;++p)sp[1][p]=(p+128)/128*2;
  pairAt.assign(N+1,0);for(int p=0;p<N;++p){u64 t=0;for(u16 q:subs[p])t+=subs[q].size();pairAt[p+1]=pairAt[p]+t;}
  DIRECT=B!=C&&pairAt[N]>50000000;LEAN=DIRECT&&D==2;
  for(int n=2;n<=D;++n){sp[n].resize(N);if(!LEAN)off[n].assign((size_t)N*N,0);for(int p=0;p<N;++p){u64 o=0;for(u16 q:subs[p]){if(!LEAN)off[n][(size_t)p*N+q]=o;o+=sp[n-1][q];}if(o>>32)fail("DEPTH too large");sp[n][p]=o;}}
  if(DIRECT)return;
  pairBit.resize(pairAt[N]);if(B==C)pairFlip.resize(pairAt[N]);
  for(int p=0;p<N;++p){u64 i=pairAt[p];const u32*o=offs(2,p),*f=offs(2,flipT[p]);for(u16 q:subs[p])for(u16 y:subs[q]){pairBit[i]=o[q]*64+y;if(B==C)pairFlip[i]=f[flipT[q]]*64+flipT[y];++i;}}
}

// ---- worker: solves one block ----
// Working memory that is not filled with zeros first, so the computer only hands over the part that gets used.
struct Raw{u64*p=nullptr;size_t n=0;Raw()=default;Raw(const Raw&)=delete;Raw(Raw&&o)noexcept:p(o.p),n(o.n){o.p=nullptr;o.n=0;}~Raw(){free(p);}
  size_t size()const{return n;}u64*data(){return p;}u64&operator[](size_t i){return p[i];}
  void resize(size_t k){free(p);p=(u64*)malloc(k*8);n=k;if(!p)fail("out of memory");}};
struct Worker{
  std::vector<u32> o2;u32 o2of=~0u;                              // off[2] for the block being solved, when it isn't kept for all
  const u32*two(u32 p){if(!LEAN)return offs(2,p);if(o2of!=p){o2.resize(N);u32 o=0;for(u16 q:subs[p]){o2[q]=o;o+=sp[1][q];}o2of=p;}return o2.data();}
  u16 at[MAXCELLS];                                                // the bottom layers of the block it is solving
  Raw S,P,X,Y[MAXD+1];std::vector<const u64*> yp[MAXD+1];std::vector<u8> pack,run,text;std::vector<u64> hist;u64 found=0,mirrored=0,ns[3]={};
  // The last two layers inside p, when the block is solved two layers at a time.
  // S: endings already ruled out. low[q]: for each corner cell m that can be added to q, the last layers y for which q, y is a P-position after some bite at m lower down.
  // The bites in row r of q that land further in than its last cell are the same as for q after a bite at that last cell. So each row keeps one bitmap, and only the last cell's bite is new.
  Raw L,E;std::vector<u32> lowAt;std::vector<const u64*> rowT,cornerE;
  u32 last2(u32 p,u64*S,u64*P){
    const u32*o=two(p);const u32 full=sp[1][p];u32 total=0;const size_t room=(subs[p].size()*(2*B+1)+1)*full;if(E.size()<room)E.resize(room+room/4);u64*fresh=E.data();
    if(rowT.empty()){rowT.resize((size_t)N*B);cornerE.resize((size_t)N*(B+1));}
    for(const u16 q:subs[p]){const u32 w=sp[1][q];u64*s=S+o[q],*out=P+o[q];
      for(int y=0;y<B;++y){const End&e=ends[(size_t)q*B+y];const u64*&t=rowT[(size_t)q*B+y];if(e.cell<0){t=nullptr;continue;}
        const u64*a=rowT[(size_t)e.cut*B+y],*b=cornerE[(size_t)e.cut*(B+1)+e.no];if(a&&b){cp2(fresh,a,b,full);t=fresh;fresh+=full;}else t=a?a:b;
        if(t)or1(s,t,w);}
      const u64*in=&subMask[(size_t)q*W];u32 cnt=0;
      for(u32 i=0;i<w;++i){u64 got=0,f=in[i]&~s[i];
        while(f){const int b=__builtin_ctzll(f);got|=1ull<<b;++cnt;const u32 e=i&~1u;or1(s+e,&parent[(size_t)(i*64+b)*W+e],w-e);f=in[i]&~s[i]&~((2ull<<b)-1);}
        out[i]=got;}
      total+=cnt;
      // what a bite at m does when it cuts this layer to q: the last layer y stays, or it was one that the same bite cuts to y
      FOR_CELLS(m,cw(p,k)&kw(q,k)){const int no=cornerNo[(size_t)q*CELLS+m];const u64*x=L.data()+lowAt[q]+(size_t)no*w,*h=&hasCorner[(size_t)m*W];u64 any=0;
        memset(fresh+w,0,(full-w)*8);for(u32 i=0;i<w;++i)any|=fresh[i]=x[i]|out[i];const u64*&e=cornerE[(size_t)q*(B+1)+no];if(!any){e=nullptr;continue;}
        u64*d=fresh;for(u32 i=0;i<w;++i)for(u64 f=(x[i]|out[i])&h[i];f;f&=f-1)or1(d,&above[aboveAt[(i*64+__builtin_ctzll(f))*CELLS+m]],full);
        e=fresh;fresh+=full;}}
    return total;
  }
  // The same with more layers underneath: X[m] holds, for the endings of p cut at m, the P-positions that some bite at m lower down leaves.
  u32 under2(u32 p,u64*S,const u64*const*X,u64*P){
    const u32*o=offs(2,p);const u32 full=sp[1][p];u32 total=0;const size_t room=(subs[p].size()*(2*B+1)+1)*full;if(E.size()<room)E.resize(room+room/4);u64*fresh=E.data();
    if(rowT.empty()){rowT.resize((size_t)N*B);cornerE.resize((size_t)N*(B+1));}
    const u64*xb[MAXCELLS];const u32*xo[MAXCELLS];FOR_CELLS(m,cw(p,k)){xb[m]=X[m];xo[m]=offs(2,cut(p,m));}
    for(const u16 q:subs[p]){const u32 w=sp[1][q];u64*s=S+o[q],*out=P+o[q];u32 cnt=0;
      if(full==2){V2 a=ld2(s);
        FOR_CELLS(m,cw(p,k)&~cw(q,k)){a|=ld2(xb[m]+xo[m][q]);}
        for(int y=0;y<B;++y){const End&e=ends[(size_t)q*B+y];const u64*&t=rowT[(size_t)q*B+y];if(e.cell<0){t=nullptr;continue;}
          const u64*c=rowT[(size_t)e.cut*B+y],*b=cornerE[(size_t)e.cut*(B+1)+e.no];if(c&&b){const V2 v=ld2(c)|ld2(b);memcpy(fresh,&v,16);t=fresh;fresh+=2;}else t=c?c:b;
          if(t)a|=ld2(t);}
        const V2 in=ld2(&subMask[(size_t)q*W]);V2 got={0,0};
        for(u64 f;(f=in[0]&~a[0]);){const int b=__builtin_ctzll(f);got[0]|=1ull<<b;++cnt;a|=ld2(&parent[(size_t)b*W]);a[0]|=1ull<<b;}
        for(u64 f;(f=in[1]&~a[1]);){const int b=__builtin_ctzll(f);got[1]|=1ull<<b;++cnt;a|=ld2(&parent[(size_t)(64+b)*W]);a[1]|=1ull<<b;}
        memcpy(out,&got,16);
        FOR_CELLS(m,cw(p,k)&kw(q,k)){const V2 t=ld2(xb[m]+xo[m][q])|got;const u64*&e=cornerE[(size_t)q*(B+1)+cornerNo[(size_t)q*CELLS+m]];if(!(t[0]|t[1])){e=nullptr;continue;}
          const V2 h=t&ld2(&hasCorner[(size_t)m*W]);V2 d=t;
          for(u64 f=h[0];f;f&=f-1)d|=ld2(&above[aboveAt[__builtin_ctzll(f)*CELLS+m]]);
          for(u64 f=h[1];f;f&=f-1)d|=ld2(&above[aboveAt[(64+__builtin_ctzll(f))*CELLS+m]]);
          memcpy(fresh,&d,16);e=fresh;fresh+=2;}
      }else{
        FOR_CELLS(m,cw(p,k)&~cw(q,k)){or1(s,xb[m]+xo[m][q],w);}
        for(int y=0;y<B;++y){const End&e=ends[(size_t)q*B+y];const u64*&t=rowT[(size_t)q*B+y];if(e.cell<0){t=nullptr;continue;}
          const u64*a=rowT[(size_t)e.cut*B+y],*b=cornerE[(size_t)e.cut*(B+1)+e.no];if(a&&b){cp2(fresh,a,b,full);t=fresh;fresh+=full;}else t=a?a:b;
          if(t)or1(s,t,w);}
        const u64*in=&subMask[(size_t)q*W];
        for(u32 i=0;i<w;++i){u64 got=0,f=in[i]&~s[i];
          while(f){const int b=__builtin_ctzll(f);got|=1ull<<b;++cnt;const u32 e=i&~1u;or1(s+e,&parent[(size_t)(i*64+b)*W+e],w-e);f=in[i]&~s[i]&~((2ull<<b)-1);}
          out[i]=got;}
        FOR_CELLS(m,cw(p,k)&kw(q,k)){const u64*x=xb[m]+xo[m][q],*h=&hasCorner[(size_t)m*W];u64 any=0;
          for(u32 i=0;i<w;++i)any|=fresh[i]=x[i]|out[i];const u64*&e=cornerE[(size_t)q*(B+1)+cornerNo[(size_t)q*CELLS+m]];if(!any){e=nullptr;continue;}
          memset(fresh+w,0,(full-w)*8);u64*d=fresh;for(u32 i=0;i<w;++i)for(u64 f=(x[i]|out[i])&h[i];f;f&=f-1)or1(d,&above[aboveAt[(i*64+__builtin_ctzll(f))*CELLS+m]],full);
          e=fresh;fresh+=full;}}
      total+=cnt;}
    return total;
  }
  // n more layers inside p. S: endings already ruled out. X[m]: endings, of p cut at m, that are P-positions after some bite at m lower down.
  template<int n>u32 solve(u32 p,u64*S,const u64*const*X,u64*P){
    const u32*o=offs(n,p);const u64*xb[MAXCELLS];const u32*xo[MAXCELLS];
    FOR_CELLS(m,cw(p,k)){xb[m]=X[m];xo[m]=offs(n,cut(p,m));}
    const u64**y=yp[n].data();u64*fresh=Y[n].data();u32 total=0;
    for(const u16 q:subs[p]){
      const u32 w=sp[n-1][q];u64*s=S+o[q],*out=P+o[q];
      u32 cnt=0;
      if(n==2&&w==2){                                          // most layers are small enough for two words: keep them in registers
        V2 a=ld2(s);
        FOR_CELLS(m,cw(p,k)&~cw(q,k)){a|=ld2(xb[m]+xo[m][q]);}
        FOR_CELLS(m,cw(q,k)){const u32 z=cut(q,m);const V2 t=ld2(y[z*CORNERS+cornerNo[z*CELLS+m]]);a|=t;
          const V2 h=t&ld2(&hasCorner[(size_t)m*W]);
          for(u64 f=h[0];f;f&=f-1)a|=ld2(&above[aboveAt[__builtin_ctzll(f)*CELLS+m]]);
          for(u64 f=h[1];f;f&=f-1)a|=ld2(&above[aboveAt[(64+__builtin_ctzll(f))*CELLS+m]]);}
        const V2 in=ld2(&subMask[(size_t)q*W]);V2 got={0,0};
        for(u64 f;(f=in[0]&~a[0]);){const int b=__builtin_ctzll(f);got[0]|=1ull<<b;++cnt;a|=ld2(&parent[(size_t)b*W]);a[0]|=1ull<<b;}
        for(u64 f;(f=in[1]&~a[1]);){const int b=__builtin_ctzll(f);got[1]|=1ull<<b;++cnt;a|=ld2(&parent[(size_t)(64+b)*W]);a[1]|=1ull<<b;}
        memcpy(out,&got,16);
      }else{
      FOR_CELLS(m,cw(p,k)&~cw(q,k)){or1(s,xb[m]+xo[m][q],w);}
      if constexpr(n==2){                                      // q is the layer below the last: solve the last one now
        FOR_CELLS(m,cw(q,k)){const u32 z=cut(q,m);const u64*t=y[z*CORNERS+cornerNo[z*CELLS+m]],*h=&hasCorner[(size_t)m*W];
          for(u32 i=0,e=sp[1][z];i<e;++i){s[i]|=t[i];for(u64 f=t[i]&h[i];f;f&=f-1)or1(s,&above[aboveAt[(i*64+__builtin_ctzll(f))*CELLS+m]],w);}}
        const u64*in=&subMask[(size_t)q*W];
        for(u32 i=0;i<w;++i){u64 got=0,f=in[i]&~s[i];
          while(f){int b=__builtin_ctzll(f);got|=1ull<<b;++cnt;const u32 e=i&~1u;or1(s+e,&parent[(size_t)(i*64+b)*W+e],w-e);f=in[i]&~s[i]&~((2ull<<b)-1);}
          out[i]=got;}
      }else{
        const u64*cx[MAXCELLS];FOR_CELLS(m,cw(q,k)){const u32 z=cut(q,m);cx[m]=y[z*CORNERS+cornerNo[z*CELLS+m]];}
        if constexpr(n==3)cnt=under2(q,s,cx,out);else cnt=solve<n-1>(q,s,cx,out);
      }}
      total+=cnt;
      // Bites at m that cut this layer to q: the ones from lower layers, and now the ones from this layer too.
      FOR_CELLS(m,cw(p,k)&kw(q,k)){const u64*x=xb[m]+xo[m][q];const u64*&e=y[q*CORNERS+cornerNo[q*CELLS+m]];
        if(cnt){if(w==2){const V2 v=ld2(x)|ld2(out);memcpy(fresh,&v,16);}else cp2(fresh,x,out,w);e=fresh;fresh+=w;}else e=x;}
    }
    return total;
  }
};

struct Sieve{
  int D,T0;unsigned T;bool mirror;std::vector<Worker> ws;
  std::vector<std::vector<u32>> cnt,pre;        // numbering of the blocks
  struct Block{u8*data=nullptr;u32 bytes=0,next=~0u;};std::vector<Block> bl;std::vector<u32> order;std::vector<u64> levelAt;
  struct Bite{u32 at;int bit,no;};std::unordered_map<u32,std::vector<Bite>> watch;std::vector<std::array<int,3>> biteName;std::vector<u8> biteHit;std::vector<int> biteBox;std::vector<std::vector<u16>> turned;std::vector<u8> turnedHit; // bites to look up, and cubes that look the same turned
  std::vector<std::array<int,3>> boxSize;
  std::atomic<u64> live{0};u64 peak=0,blocks=0;FILE*out=nullptr;std::mutex outLock;
  std::array<int,3> way;                         // which side of the block that was asked for each of our LAYERS, ROWS, COLUMNS is
  std::array<int,3> named(int l,int y,int x)const{std::array<int,3> o;o[way[0]]=l;o[way[1]]=y;o[way[2]]=x;return o;}
  Sieve(int a,int b,int c,unsigned t,int d,std::array<int,3> turn):T(t),way(turn){A=a;B=b;C=c;if(a<1||b<1||c<1||t<1||t>1024)throw std::runtime_error("sizes and workers must be positive");if(b*c>MAXCELLS||a>MAXCELLS)throw std::runtime_error("a layer can have at most 1024 cells");
    D=std::max(2,std::min(d,A));if(D>MAXD)throw std::runtime_error("DEPTH must be 2 to 4");T0=std::max(0,A-D);mirror=B==C;double n=1;for(int i=1;i<=B;++i)n=n*(C+i)/i;if(n>65535)throw std::runtime_error("too many boards in a layer");tables(D);
    cnt.assign(T0+1,std::vector<u32>(N,1));pre.assign(T0+1,{});
    for(int l=1;l<=T0;++l){const bool top=l==T0;pre[l].assign(top?N:(size_t)N*N,0);for(int p=0;p<N;++p){u64 s=0;for(u16 q:subs[p]){if(!top)pre[l][(size_t)p*N+q]=s;else if(p==N-1)pre[l][q]=s;s+=cnt[l-1][q];}if(s>>32)throw std::runtime_error("too many blocks: use fewer layers or a larger DEPTH");cnt[l][p]=s;}}
    const u32 nb=cnt[T0][N-1];bl.resize(nb);
    const int LV=T0*CELLS+1;std::vector<u32> lv(nb);std::vector<u16> last(nb);levelAt.assign(LV+1,0);u16 r[MAXCELLS];u32 id=0;
    std::function<void(int,int,int,int)> go=[&](int i,int p,int s,int dir){if(i==T0){bool keep=true;if(mirror)for(int j=0;j<T0;++j)if(flipT[r[j]]!=r[j]){keep=r[j]<flipT[r[j]];break;}
        last[id]=p;lv[id]=keep?s:~0u;if(keep){++levelAt[s+1];++blocks;}++id;return;}for(u16 q:subs[p]){r[i]=q;go(i+1,q,s+sizeOf[q],0);}};
    go(0,N-1,0,0);for(int l=0;l<LV;++l)levelAt[l+1]+=levelAt[l];order.resize(blocks);{auto at=levelAt;for(u32 i=0;i<nb;++i)if(lv[i]!=~0u)order[at[lv[i]]++]=i;}
    for(int l=0;l<LV;++l)std::sort(order.begin()+levelAt[l],order.begin()+levelAt[l+1],[&](u32 x,u32 y){return last[x]!=last[y]?last[x]>last[y]:x<y;});
    // every bite of every block inside this one
    std::map<std::vector<int>,int> boardNo;for(int p=0;p<N;++p)boardNo[rowsOf[p]]=p;
    auto rect=[&](int y,int x){std::vector<int> v(B,0);std::fill(v.begin(),v.begin()+y,x);return boardNo[v];};
    for(int a1=1;a1<=A;++a1)for(int b1=1;b1<=B;++b1)for(int c1=1;c1<=C;++c1){const int f=rect(b1,c1);boxSize.push_back(named(a1,b1,c1));
      for(int i=0;i<a1;++i)FOR_CELLS(m,cw(f,k)){if(!i&&!m)continue;std::vector<u16> z(std::max(A,D),0);for(int l=0;l<a1;++l)z[l]=l<i?f:cut(f,m);
        lookFor(z,biteName.size());biteBox.push_back(boxSize.size()-1);biteName.push_back(named(i+1,m/C+1,m%C+1));}}
    biteHit.assign(biteName.size(),0);
    if(A==B&&B==C){                                            // every position that is the same after a third of a turn: grow them from nothing
      std::map<std::vector<u16>,int> seen;std::vector<std::vector<u16>> list{std::vector<u16>(std::max(A,D),0)};seen[list[0]]=1;
      std::unordered_map<u64,u16> id;for(int p=0;p<N;++p)id[cellsOf[p]]=p;
      for(size_t t=0;t<list.size();++t)for(int x=0;x<A;++x)for(int y=0;y<A;++y)for(int h=0;h<A;++h){const int c[3][3]={{h,y,x},{x,h,y},{y,x,h}};std::vector<u64> m(A);for(int l=0;l<A;++l)m[l]=cellsOf[list[t][l]];
          if(m[h]>>(y*C+x)&1)continue;
          for(auto&q:c)m[q[0]]|=1ull<<(q[1]*C+q[2]);
          bool ok=true;std::vector<u16> z(std::max(A,D),0);for(int l=0;l<A&&ok;++l){auto i=id.find(m[l]);ok=i!=id.end()&&(!l||!(m[l]&~m[l-1]));if(ok)z[l]=i->second;}
          if(ok&&!seen[z]){seen[z]=1;list.push_back(z);}}
      turnedHit.assign(list.size(),0);turned=list;for(size_t t=1;t<list.size();++t)lookFor(list[t],-(int)t);}
  }
  // When this position's block is solved, note whether it is a P-position: in biteHit[no], or turnedHit[-no].
  void lookFor(std::vector<u16> z,int no){if(mirror)for(int j=0;j<T0;++j)if(flipT[z[j]]!=z[j]){if(z[j]>flipT[z[j]])for(auto&x:z)x=flipT[x];break;}
    u32 o=0,p=T0?z[T0-1]:N-1;for(int n=D;n>1;--n){const u32 q=z[T0+D-n];if(LEAN){for(u16 v:subs[p]){if(v==q)break;o+=sp[1][v];}}else o+=offs(n,p)[q];p=q;}const int y=z[T0+D-1];watch[number(z.data())].push_back({o+(u32)(y>>6),y&63,no});}
  u32 number(const u16*r)const{u32 k=0,p=N-1;for(int i=0;i<T0;++i){k+=pre[T0-i][(i?(size_t)p*N:0)+r[i]];p=r[i];}return k;}
  void layers(u32 k,u16*r)const{u32 p=N-1;for(int i=0;i<T0;++i){const u32*o=&pre[T0-i][i?(size_t)p*N:0];auto&s=subs[p];auto it=std::upper_bound(s.begin(),s.end(),k,[&](u32 v,u16 q){return v<o[q];});p=*--it;r[i]=p;k-=o[p];}}
  // A finished block: the layers down to the last two, how many P-positions follow, then the gaps between their numbers.
  static void put(std::vector<u8>&v,u32 x){while(x>127){v.push_back(x|128);x>>=7;}v.push_back(x);}
  static inline u32 take(const u8*&p){u32 x=*p++;if(x<128)return x;x&=127;for(int s=7;;s+=7){const u32 y=*p++;x|=(y&127)<<s;if(y<128)return x;}}
  // Mark the P-positions of a finished block whose last layer is R. If flip, the block was stored as its mirror image.
  void read(const Block&b,u32 R,bool flip,u64*t)const{const u8*p=b.data,*e=p+b.bytes;const u32 F=flip?flipT[R]:R;
    while(p<e){u32 at=0,q=R,k=F;for(int n=D;n>2;--n){k=p[0]|p[1]<<8;p+=2;const u32 z=flip?flipT[k]:k;at+=offs(n,q)[z];q=z;}
      u64*d=t+at;u32 id=0;if(DIRECT){for(u32 c=take(p);c;--c){id+=take(p);d[id>>6]|=1ull<<(id&63);}continue;}
      const u32*bit=(flip?pairFlip:pairBit).data()+pairAt[k];
      for(u32 c=take(p);c;--c){id+=take(p);const u32 x=bit[id];d[x>>6]|=1ull<<(x&63);}}}
  // The same for a block two layers short, for the bite at m: its P-positions rule out endings of the block above it, and the ones that m can be added to are kept in w.L.
  void read2(const Block&b,u32 R,bool flip,u32 above,int m,Worker&w)const{const u8*p=b.data;const u32 F=flip?flipT[R]:R;const u32*o=w.two(above);const auto&list=subs[F];
    size_t j=0;u32 base=0,id=0;const u16*in=subs[list[0]].data();u32 size=DIRECT?sp[1][list[0]]*64:subs[list[0]].size();
    for(u32 c=take(p);c;--c){id+=take(p);
      while(id-base>=size){base+=size;++j;const u16 q=list[j];in=subs[q].data();size=DIRECT?sp[1][q]*64:subs[q].size();}
      u32 q=list[j],y=DIRECT?id-base:in[id-base];if(flip){q=flipT[q];y=flipT[y];}
      w.S[o[q]+(y>>6)]|=1ull<<(y&63);if(kw(q,m>>6)>>(m&63)&1)w.L[w.lowAt[q]+(size_t)cornerNo[(size_t)q*CELLS+m]*sp[1][q]+(y>>6)]|=1ull<<(y&63);}
    }
  // OUTPUT.bin: ROWS bytes for each layer from the bottom up, saying how long each row is.
  void write(Worker&w,const u16*key,u32 q,u32 y,u32 mult){for(u32 f=0;f<mult;++f){int l=0;auto layer=[&](u32 p){if(l++<A)for(int x:rowsOf[f?flipT[p]:p])w.text.push_back(x);};
      for(int i=0;i<T0;++i)layer(w.at[i]);
      for(int i=0;i<D-2;++i)layer(key[i]);
      layer(q);layer(y);}
    if(w.text.size()>1<<20)flush(w);}
  void flush(Worker&w){if(w.text.empty())return;std::lock_guard<std::mutex> g(outLock);if(fwrite(w.text.data(),1,w.text.size(),out)!=w.text.size())fail("write failed");w.text.clear();}
  template<int n>void store(Worker&w,u32 p,const u64*P,u32 size,u16*key,u32 mult){
    if constexpr(n==2){const u32*o=w.two(p);u32 last=0,c=0,base=0;w.run.clear();
      for(u16 q:subs[p]){const u64*x=P+o[q];const u32 e=sp[1][q];u32 no=0;
        for(u32 i=0;i<e;++i){const u64 in=subMask[(size_t)q*W+i];
          for(u64 f=x[i];f;f&=f-1){const int b=__builtin_ctzll(f);const u32 id=DIRECT?(o[q]+i)*64+b:base+no+__builtin_popcountll(in&((1ull<<b)-1));w.hist[size+sizeOf[q]+sizeOf[i*64+b]]+=mult;
            if(mult==1&&flipT[q]==q&&flipT[i*64+b]==i*64+b){bool same=true;for(int j=0;j<D-2;++j)same&=flipT[key[j]]==key[j];w.mirrored+=same;}
            if(out)write(w,key,q,i*64+b,mult);
            put(w.run,id-last);last=id;++c;}
          no+=__builtin_popcountll(in);}
        base+=no;}
      if(c){for(int i=0;i<D-2;++i){w.pack.push_back(key[i]);w.pack.push_back(key[i]>>8);}put(w.pack,c);w.pack.insert(w.pack.end(),w.run.begin(),w.run.end());}
    }else{const u32*o=offs(n,p);for(u16 q:subs[p]){key[D-n]=q;store<n-1>(w,q,P+o[q],size+sizeOf[q],key,mult);}}}
  // The last level at which a later block can still need this one: add as much as one bite could have removed.
  int lastUse(const u16*r)const{int best=0,sum=0;for(int i=0;i<T0;++i)sum+=sizeOf[r[i]];
    for(int i=0;i<T0;++i){const u32 lid=i?r[i-1]:N-1;FOR_CELLS(m,kw(r[i],k)&cw(lid,k)){const u32 z=cut(N-1,m);int s=sum;
        for(int l=i;l<T0;++l)if(kw(r[l],m>>6)>>(m&63)&1)for(int j=0;j<KW;++j)s+=__builtin_popcountll(cw(lid,j)&~cw(z,j)&~cw(r[l],j));
        best=std::max(best,s);}}
    return best;}
  int block(Worker&w,u32 id){u16*r=w.at,z[MAXCELLS];layers(id,r);const u32 R=T0?r[T0-1]:N-1;u64 t0=now(),t1;const u32 n=sp[D][R];
    auto need=[](Raw&v,size_t k){if(v.size()<k)v.resize(k+k/8);};need(w.S,n+8);need(w.P,n+8);memset(w.S.data(),0,n*8ull);
    const u64*X[MAXCELLS];u64*xw[MAXCELLS];if(D==2){if(w.lowAt.empty())w.lowAt.resize(N);size_t t=0;for(u16 q:subs[R]){w.lowAt[q]=t;int c=0;for(int k=0;k<KW;++k)c+=__builtin_popcountll(kw(q,k));t+=(size_t)c*sp[1][q];}need(w.L,t+8);memset(w.L.data(),0,t*8);}
    else{size_t t=0;FOR_CELLS(m,cw(R,k))t+=sp[D][cut(R,m)];need(w.X,t+8);memset(w.X.data(),0,t*8);t=0;FOR_CELLS(m,cw(R,k)){X[m]=xw[m]=w.X.data()+t;t+=sp[D][cut(R,m)];}}
    if(A==1)for(u16 q:subs[R])for(u32 i=0;i<sp[1][q];++i)w.S[w.two(R)[q]+i]=i?~0ull:~1ull; // one layer only: the second must stay empty
    if(id==0)w.S[0]|=1;                                        // the empty block is not a P-position
    for(int i=0;i<T0;++i)FOR_CELLS(m,cw(r[i],k)){
      for(int l=0;l<T0;++l)z[l]=l<i?r[l]:cut(r[l],m);
      bool flip=false;
      if(mirror)for(int j=0;j<T0;++j)if(flipT[z[j]]!=z[j]){flip=z[j]>flipT[z[j]];break;}
      if(flip)for(int j=0;j<T0;++j)z[j]=flipT[z[j]];
      const Block&b=bl[number(z)];if(!b.bytes)continue;if(D==2&&has(R,m))read2(b,flip?flipT[z[T0-1]]:z[T0-1],flip,R,m,w);else read(b,flip?flipT[z[T0-1]]:z[T0-1],flip,has(R,m)?xw[m]:w.S.data());}
    t1=now();w.ns[0]+=t1-t0;t0=t1;
    if(!w.yp[2].size()){w.hist.assign(A*CELLS+D*CELLS+1,0);for(int d=2;d<=D;++d)w.yp[d].resize((size_t)N*CORNERS);}
    if(D>2)for(int d=2;d<=D;++d){size_t t=0;for(u16 q:subs[R])for(int k=0;k<KW;++k)t+=(size_t)__builtin_popcountll(kw(q,k)&cw(R,k))*sp[d-1][q];need(w.Y[d],t+8);}
    const u32 found=D==2?w.last2(R,w.S.data(),w.P.data()):D==3?w.solve<3>(R,w.S.data(),X,w.P.data()):w.solve<4>(R,w.S.data(),X,w.P.data());
    t1=now();w.ns[1]+=t1-t0;t0=t1;
    u32 mult=1;if(mirror)for(int j=0;j<T0;++j)if(flipT[r[j]]!=r[j])mult=2;
    w.found+=(u64)found*mult;int size=0;for(int i=0;i<T0;++i)size+=sizeOf[r[i]];
    w.pack.clear();u16 key[4];if(D==2)store<2>(w,R,w.P.data(),size,key,mult);else if(D==3)store<3>(w,R,w.P.data(),size,key,mult);else store<4>(w,R,w.P.data(),size,key,mult);
    auto it=watch.find(id);if(it!=watch.end())for(auto&b:it->second)(b.no<0?turnedHit[-b.no]:biteHit[b.no])=w.P[b.at]>>b.bit&1;
    const int last=T0?lastUse(r):0;Block&b=bl[id];
    if(last>size&&w.pack.size()){b.bytes=w.pack.size();b.data=(u8*)malloc(b.bytes);if(!b.data)fail("out of memory");memcpy(b.data,w.pack.data(),b.bytes);live+=b.bytes;}
    w.ns[2]+=now()-t0;return last;
  }
  void run(){ws.resize(T);const int LV=T0*CELLS+1;std::vector<std::atomic<u32>> expire(LV+1);for(auto&e:expire)e=~0u;
    std::atomic<u64> next{0};std::atomic<unsigned> done{0};u64 end=0;std::atomic<int> gen{0};std::atomic<bool> stop{false};
    auto work=[&](unsigned t){for(u64 i;(i=next.fetch_add(1))<end;){const u32 id=order[i];const int l=block(ws[t],id);if(bl[id].bytes){u32 h=expire[l].load();do bl[id].next=h;while(!expire[l].compare_exchange_weak(h,id));}}};
    std::vector<std::thread> pool;for(unsigned t=1;t<T;++t)pool.emplace_back([&,t]{int g=0;for(;;){int spins=0;while(gen.load()==g)if(++spins>2000)std::this_thread::yield();++g;if(stop)return;work(t);done.fetch_add(1);}});
    const bool talk=getenv("CHOMP_PROGRESS");const u64 t0=now();
    for(int l=0;l<LV;++l){end=levelAt[l+1];next=levelAt[l];if(levelAt[l]==end)continue;done=0;gen.fetch_add(1);work(0);while(done.load()<T-1)std::this_thread::yield();
      peak=std::max<u64>(peak,live);
      for(u32 i=expire[l];i!=~0u;){Block&b=bl[i];free(b.data);live-=b.bytes;b.data=nullptr;b.bytes=0;i=b.next;}
      if(talk){u64 f=0;for(auto&w:ws)f+=w.found;fprintf(stderr,"level %d/%d blocks %llu/%llu live %.2f GB found %llu %.0f s\n",l,LV-1,(unsigned long long)end,(unsigned long long)blocks,live/1e9,(unsigned long long)f,(now()-t0)/1e9);}}
    stop=true;gen.fetch_add(1);for(auto&t:pool)t.join();}
};

// 3D: d is LAYERS, ROWS, COLUMNS. 2D works too, as layers of one row.
static void run(const int d[3],int workers,int depth,bool openings,const char*file,Result&R){
  std::array<int,3> w{0,1,2};
  if(!depth&&!file){                                           // no depth given: turn the block the fastest way, and pick the depth to go with it
    std::sort(w.begin(),w.end(),[&](int a,int b){return d[a]!=d[b]?d[a]<d[b]:a<b;});
    if(d[w[1]]<d[w[2]]||d[w[0]]<4)std::swap(w[0],w[1]);        // the short side and the long side make a layer, unless the two long sides are equal
    double n=1;for(int i=1;i<=d[w[1]];++i)n=n*(d[w[2]]+i)/i;depth=n<(d[w[0]]<6?200:300)?4:n<(d[w[0]]<5?500:1500)?3:2;}
  Sieve s(d[w[0]],d[w[1]],d[w[2]],workers,depth?depth:3,w);
  if(file){s.out=fopen(file,"wbx");if(!s.out)throw std::runtime_error("output exists or cannot be opened");}
  s.run();if(s.out){for(auto&k:s.ws)s.flush(k);if(fclose(s.out))throw std::runtime_error("write failed");}
  if(openings)for(size_t i=0;i<s.biteName.size();++i)if(s.biteHit[i])R.openings.push_back({s.boxSize[s.biteBox[i]],s.biteName[i]});
  u64 n=0;std::vector<u64> hist(A*CELLS+4*CELLS+1);for(auto&k:s.ws){n+=k.found;for(size_t i=0;i<k.hist.size();++i)hist[i]+=k.hist[i];}
  if(A==B&&B==C){u64 m=0,t=0;for(auto&k:s.ws)m+=k.mirrored;for(size_t i=0;i<s.turned.size();++i)if(s.turnedHit[i]){++t;auto&z=s.turned[i];bool all=true;for(int l=0;l<A;++l)all&=flipT[z[l]]==z[l];
      if(all&&openings){std::string x="symmetric ";for(int l=0;l<A;++l)for(int y:rowsOf[z[l]])x+=std::to_string(y);R.lines.push_back(x);}}
    R.kinds=(n+3*m+2*t)/6;}
  for(size_t i=0;i<hist.size();++i)R.sizes+=mix(hist[i]*1000003+i)*(hist[i]>0);
  R.found=n;R.bytes=s.peak;R.detail="\"depth\":"+std::to_string(s.D);
}
}
#undef EACH
#undef FOR_CELLS
