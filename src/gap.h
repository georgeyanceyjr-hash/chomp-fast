// Gap Sieve: boards with few rows, however long.
// Rows from the longest: r1 >= r2 >= ... >= rH. Once r2..rH are fixed, at most one r1 makes a P-position; call it F(r2..rH).
// F is the first number from r2 up that no bite above row 1 rules out. Z(i) = the values ruled out by bites in row i: F of the same rows with row i, and any longer row after it, cut to x.
// The Z(i) grow by one value each time row i grows by one, so they are kept and added to, never worked out again.
// D[i][j] keeps Z(i) while rows i..j are all equal; it is indexed by the rows after j. When row i first equals row i+1, D[i][i] starts as a copy of D[i][i+1].
// Only values from r2 up are ever looked at, and r2 only grows. So every set leaves out the bytes below r2, and drops more of them as r2 grows.
// The sets for rows longer than r2 don't exist yet. At the worst moment that leaves only a small part of what keeping everything would take.
// Sets lie side by side, a whole number of bytes each. They are read 8 bytes at a time, so a read can run into the next set; those bits stand for lengths past the board and are never used.
// A bite in row 1 that also cuts row 2 leaves r1 = r2 = x. If that is a P-position, no longer r2 can ever have one: the rows after are shut. One bit for each set in Z(2) says so, packed together so that up to 64 shut sets are skipped at a time.
// Three rows have their own version, light enough for 100,000 columns.
#pragma once
#include "common.h"
namespace gap{
template<int H>struct Rows{
  bool hashed;int N,T;                                        // hashed: small enough for the same hash of the whole set that the sieve gives
  size_t L,G,Q=0;                                             // bytes in a whole set (values 0 to N), how many go at a time, and how many every set leaves out for now
  std::vector<std::vector<u64>> binom;       // binom[m][s]: how many ways to pick m rows, longest first, all shorter than s
  std::vector<u8> D2[H+1],D3[H+1];                            // D[2][j], D[3][j] for all
  std::vector<u64> shut[H+1];                                 // one bit for each set in D[2][j]
  struct Worker{std::vector<u8> D[H+1][H+1],Y;u64 found=0,hash=0;};std::vector<Worker> ws;
  std::vector<std::vector<u64>> open;                         // open[(rows-1)*N + columns-1]: winning bites, row*2^32+column
  std::mutex*lock;
  std::unique_ptr<std::atomic<int>[]> done;std::atomic<int> nextRow{0};
  Rows(int n,int t,std::mutex*l):hashed(n+H<=63),N(n),T(t),L((n+8)/8),G(step(n)),lock(l){
    binom.assign(H+1,std::vector<u64>(N+2,0));for(int s=0;s<=N+1;s++)binom[0][s]=0;for(int m=1;m<=H;m++)for(int s=1;s<=N+1;s++)binom[m][s]=binom[m][s-1]+(m==1?1:binom[m-1][s]);   // rows of s-1 and then m-1 rows no longer
    for(int j=2;j<=H;j++){D2[j].assign(room(H-j),0);shut[j].assign(sets(H-j,N)/64+1,0);if(j>2)D3[j].assign(room(H-j),0);}
    ws.resize(T);for(auto&w:ws)for(int i=4;i<=H;i++)for(int j=i;j<=H;j++)w.D[i][j].assign(room(H-j),0);
    for(auto&w:ws)w.Y.assign((N+2)*std::min(L,BULK)+64,0);
    open.resize((size_t)H*N);done.reset(new std::atomic<int>[N+2]);}
  static constexpr size_t BULK=64;                            // sets of up to this many bytes are looked at a whole run at a time
  static size_t step(int n){return n<500?1:n<1000?2:n<2000?4:8;}
  u64 sets(int m,int top)const{return m?binom[m][top+1]:1;}   // ways to pick m rows, none longer than top
  u64 room(int m)const{u64 b=L;if(m)for(size_t q=0;q<L;q+=G)b=std::max(b,sets(m,std::min<size_t>(N,(q+G)*8-1))*(L-q));return b+8;}
  u64 bytes()const{u64 b=0;for(int j=2;j<=H;j++)b+=D2[j].size()+D3[j].size()+shut[j].size()*8;return b;}
  // the set for rows i..j equal, with the rows after j as in r; o is their number. The bytes below r2 must not be touched.
  u8*set(Worker&w,int i,int j,u64 o){return(i==2?D2[j]:i==3?D3[j]:w.D[i][j]).data()+o*(L-Q)-Q;}
  bool isShut(int j,u64 o)const{return __atomic_load_n(&shut[j][o>>6],__ATOMIC_RELAXED)>>(o&63)&1;}
  void close(int j,u64 o){__atomic_fetch_or(&shut[j][o>>6],1ull<<(o&63),__ATOMIC_RELAXED);}
  static u64 get8(const u8*p){u64 v;std::memcpy(&v,p,8);return v;}
  void note(const int*r,int a){                               // a P-position a,r2..rH that is a bitten rectangle?
    int k=1;while(k<H&&r[k+1]==a)k++;                         // rows of full length
    if(k==H)return;                                           // a whole rectangle: only the 1 x 1
    const int x=r[k+1];for(int h=k+1;h<=H;h++){if(r[h]!=x)return;bool z=true;for(int g=h+1;g<=H;g++)z&=r[g]==0;if(z){std::lock_guard<std::mutex> g(*lock);open[(size_t)(h-1)*N+a-1].push_back((u64)(k+1)<<32|(x+1));}}
  }
  void mark(Worker&w,const int*r,int a,u8*U){                 // a, r2..rH is a P-position: count it, and no later last row can have a
    w.found++;U[a>>3]|=1<<(a&7);if(hashed){u64 k=0;int c=0;for(int i=H;i>=1;i--){const int v=i>1?r[i]:a;k=(k<<(v-c)|((1ull<<(v-c))-1))<<1;c=v;}w.hash+=mix(k);}}
  // the last row runs from lo to hi-1 with r2..r(H-1) fixed
  void run(Worker&w,int*r,int lo,int hi){
    const int b=r[2],d=r[H-1];int top[H+1];bool init=false;u64 at[H+1];     // top[i]: the last row as long as row i; at[j]: the number of the set for rows up to j when the last row is 0
    top[H-1]=H-1;at[H-1]=0;for(int i=H-2;i>=2;i--){top[i]=r[i]==r[i+1]?top[i+1]:i;init|=top[i]>i&&i>2;at[i]=at[i+1]+binom[H-i][r[i+1]];}
    u8*U=H==3?set(w,3,3,0):set(w,H,H,0);
    u8*p0[H+1][H+1];const size_t apart=L-Q,first=b>>3,size=L-first;      // where each set is when the last row is 0, and how far apart they are from one last row to the next
    for(int i=2;i<H;i++)for(int j=i;j<=top[i];j++)p0[i][j]=set(w,i,j,at[j]);
    auto get=[&](int i,int j,int e){return p0[i][j]+e*apart;};
    const bool bulk=apart<=BULK;int e=lo;
    if(bulk&&lo<std::min(hi,d)){                              // for one last row after another, the sets lie side by side: join them all in one go
      const int end=std::min(hi,d);const size_t n=(end-lo)*apart;
      for(int i=2;i<H;i++)for(int j=i;j<top[i];j++)std::memcpy(p0[i][j]+lo*apart+Q,p0[i][top[i]]+lo*apart+Q,n);
      u8*Y=w.Y.data();const u8*x=p0[2][top[2]]+lo*apart+Q,*y=p0[3][top[3]]+lo*apart+Q;for(size_t t=0;t<n;t++)Y[t]=x[t]|y[t];
      for(int i=4;i<H;i++){const u8*x=p0[i][top[i]]+lo*apart+Q;for(size_t t=0;t<n;t++)Y[t]|=x[t];}
      const size_t skip=first-Q;const u64 low=~0ull<<(b?b&7:1);const bool one=size<=8;const u64 all=N+1-(int)first*8>=64?~0ull:(1ull<<(N+1-first*8))-1;
      u64 used=get8(U+first);const u64 want=one?low&all:low;
      for(const u8*g=Y+skip;e<end;e++,g+=apart){size_t q=first;u64 f=~(get8(g)|used)&want;
        if(!f){if(one)continue;while(!f&&(q+=8)<L)f=~(get8(g+(q-first))|get8(U+q));if(!f)continue;}
        const int a=q*8+__builtin_ctzll(f);if(a>N)continue;
        r[H]=e;mark(w,r,a,U);if(a<(int)first*8+64)used|=1ull<<(a-first*8);const size_t v=a>>3;const u8 m=1<<(a&7);
        for(int i=2;i<H;i++)for(int j=i;j<=top[i];j++)get(i,j,e)[v]|=m;
        if(a==b)for(int j=2;j<=top[2];j++)std::memset(get(2,j,e)+first,255,size);
        if(e==0||d==a)note(r,a);}}
    for(;e<hi;e++){r[H]=e;const bool eq=e==d;
      const bool whole=eq&&top[2]==H-1,closed=!bulk&&isShut(whole?H:top[2],whole?0:at[top[2]]+e);
      if(!init&&!eq&&closed&&top[2]==2){                      // nothing to do here, nor for the shut sets right after it
        const u64 o=at[2]+e;e+=std::min(std::min(hi,d)-e,__builtin_ctzll(~(__atomic_load_n(&shut[2][o>>6],__ATOMIC_RELAXED)>>(o&63))))-1;continue;}
      const u8*z[H+1];int tk[H+1];
      for(int i=2;i<H;i++){int k=top[i];if(eq&&k==H-1)k=H;const u8*p=k==H?set(w,i,H,0):get(i,k,e);
        tk[i]=k;z[i]=p;if(k>i)for(int j=i;j<k;j++)std::memcpy(get(i,j,e)+first,p+first,size);
        if(i==2&&closed)for(int j=i;j<k;j++)close(j,at[j]+e);}
      if(closed)continue;
      size_t q=first;u64 f=~0ull<<(b?b&7:1);int a=0;
      auto taken=[&](size_t q){u64 o=get8(U+q);for(int i=2;i<H;i++)o|=get8(z[i]+q);return o;};
      if(!(f&=~taken(q))){q+=8;                               // nothing among the first 64 values: look at 256 at a time
        while(q+32<=L&&(taken(q)&taken(q+8)&taken(q+16)&taken(q+24))==~0ull)q+=32;
        while(q<L&&!(f=~taken(q)))q+=8;}
      if(f)a=q*8+__builtin_ctzll(f);
      if(!a||a>N)continue;
      mark(w,r,a,U);const size_t g=a>>3;const u8 m=1<<(a&7);
      for(int i=2;i<H;i++)for(int j=i;j<=tk[i];j++)(j==H?set(w,i,H,0):get(i,j,e))[g]|=m;
      if(a==b)for(int j=2;j<=tk[2];j++){close(j,j==H?0:at[j]+e);std::memset((j==H?set(w,2,H,0):get(2,j,e))+first,255,size);}
      if(e==0||eq||d==a)note(r,a);
    }}
  void clear(Worker&w,int i){std::memset(set(w,i,H,0)+Q,0,L-Q);}   // the set for rows i..H all equal
  void loop(Worker&w,int*r,int g){                            // choose row g, for g from 5 to H-1
    if constexpr(H>4){if(g==H){clear(w,H);run(w,r,0,r[H-1]+1);return;}
      clear(w,g);for(int v=0;v<=r[g-1];v++){r[g]=v;loop(w,r,g+1);}}}
  void row(Worker&w,int b,int c){                             // everything with r2 = b, r3 = c
    int r[H+2]={0,0,b,c};auto wait=[&](int d){if(c)while(done[c-1].load(std::memory_order_acquire)<std::min(d,c))std::this_thread::yield();};
    clear(w,4);
    if constexpr(H==4){for(int d=0;d<=c;){int e=std::min(d+256,c+1);wait(e);run(w,r,d,e);done[c].store(e,std::memory_order_release);d=e;}}
    else for(int d=0;d<=c;d++){wait(d+1);r[4]=d;loop(w,r,5);done[c].store(d+1,std::memory_order_release);}}
  u64 solve(){std::atomic<int> turn{-1},left{0};
    auto work=[&](int t){for(int b=0;b<=N;b++){while(turn.load(std::memory_order_acquire)<b)std::this_thread::yield();
        for(int c;(c=nextRow.fetch_add(1))<=b;)row(ws[t],b,c);
        if(left.fetch_sub(1,std::memory_order_acq_rel)==1)start(b+1,turn,left);}};
    start(0,turn,left);std::vector<std::thread> th;for(int t=1;t<T;t++)th.emplace_back(work,t);work(0);for(auto&x:th)x.join();
    u64 n=0;for(auto&w:ws)n+=w.found;return n;}
  void drop(int b){                                           // r2 is about to reach b: every set leaves out G more bytes
    const size_t old=L-Q,now=old-G;Q+=G;
    for(int j=2;j<=H;j++){u8*p=D2[j].data();const u64 n=sets(H-j,b-1);u64 o=0;for(;o<n&&o<64;o++)std::memmove(p+o*now,p+o*old+G,now);
      for(;o<n;o++){u8*to=p+o*now;const u8*from=p+o*old+G;for(size_t k=0;k<now;k+=8){const u64 v=get8(from+k);std::memcpy(to+k,&v,8);}}}}
  void start(int b,std::atomic<int>&turn,std::atomic<int>&left){if(b>N)return;if(b&&b%(8*G)==0)drop(b);for(int c=0;c<=b;c++)done[c].store(0,std::memory_order_relaxed);clear(ws[0],3);left.store(T);nextRow.store(0,std::memory_order_relaxed);turn.store(b,std::memory_order_release);}
};

// how much memory H rows up to N columns take
static double need(int H,int N,int T){if(H<3)return 0;if(H==3)return N*(double)N*3/64;
  const int L=(N+8)/8,G=Rows<4>::step(N);auto room=[&](int m){double s=L;for(int q=0;q<L;q+=G){double c=1;for(int i=1;i<=m;i++)c=c*(std::min(N,(q+G)*8-1)+i)/i;s=std::max(s,c*(L-q));}return s;};
  double s=1<<20;for(int j=2;j<=H;j++){double c=1;for(int i=1;i<=H-j;i++)c=c*(N+i)/i;s+=room(H-j)*(j>2?2:1)+c/8;}for(int i=4;i<=H;i++)for(int j=i;j<=H;j++)s+=T*room(H-j);return s;}
template<int H>static void solve(int N,int T,bool openings,Result&R){std::mutex l;auto s=std::make_unique<Rows<H>>(N,T,&l);R.found=s->solve();R.bytes=s->bytes();
  if((R.hasHash=s->hashed))for(auto&w:s->ws)R.hash+=w.hash;
  if(openings)for(int h=1;h<=H;h++)for(int w=1;w<=N;w++){if(h==1){if(w>1)R.openings.push_back({{w,1,1},{2,1,1}});continue;}
    for(u64 x:s->open[(size_t)(h-1)*N+w-1])R.openings.push_back({{w,h,1},{(int)(u32)x,(int)(x>>32),1}});}}
// up to 3 rows. f(q,r) is the top row p that makes (p,q,r) a P-position (Brouwer and others, 2005).
static void three(int H,int n,bool openings,Result&R){const u32 N=n,V=2*N+256;const bool hashed=n+H<=63;
  std::vector<u64> off(N+2,0);for(u32 q=0;q<=N;q++)off[q+1]=off[q]+(H<3?2:(q*3/4+192)/64+2);   // column q holds the values q, q+1, ...
  std::vector<u64> C(off[N+1],0),D(V/64+4,0),S(V/64+4,0);std::vector<u32> used;
  auto put=[&](int p,int col,int y){if(openings&&p>0&&p<=n)R.openings.push_back({{p,3,1},{col,y,1}});};
  if(openings)for(int w=1;w<=n;w++){if(w>1)R.openings.push_back({{w,1,1},{2,1,1}});if(H>1)R.openings.push_back({{w,2,1},{w,2,1}});}
  if(H==1){R.found=1;R.hash=mix(2);R.hasHash=hashed;return;}
  for(u32 r=0;r<=(H==3?N:0);r++){used.clear();
    for(u32 q=r;q<=N;q++){u64*K=&C[off[q]];const u32 w=q>>6,s=q&63;u32 p=0;if(q==0)K[0]|=1;    // 0 is not allowed
      for(u32 i=0;;i++){                                       // smallest value from q up that is free in the row and in the column
        if(off[q]+i+1>=off[q+1])throw std::runtime_error("internal error: column too narrow");
        const u64 a=D[w+i]|S[w+i],b=D[w+i+1]|S[w+i+1],x=(s?(a>>s)|(b<<(64-s)):a)|K[i];
        if(~x){p=q+64*i+__builtin_ctzll(~x);break;}}
      K[(p-q)>>6]|=1ull<<((p-q)&63);S[p>>6]|=1ull<<(p&63);used.push_back(p>>6);
      if(p<=N){R.found++;if(hashed){u64 k=0;u32 c=0;for(u32 v:{r,q,p}){k=(k<<(v-c)|((1ull<<(v-c))-1))<<1;c=v;}R.hash+=mix(k);}}
      if(q==r){D[p>>6]|=1ull<<(p&63);if(H==3)put(p,q+1,2);}
      if(p==q){if(H==3&&(q>r||r==0))put(q,r+1,3);break;}}
    for(u32 x:used)S[x]=0;}
  R.hasHash=hashed;R.bytes=off[N+1]*8;}
static void run(int H,int N,int T,bool openings,Result&R){
  switch(H){case 1:case 2:case 3:return three(H,N,openings,R);case 4:return solve<4>(N,T,openings,R);case 5:return solve<5>(N,T,openings,R);case 6:return solve<6>(N,T,openings,R);
    case 7:return solve<7>(N,T,openings,R);case 8:return solve<8>(N,T,openings,R);case 9:return solve<9>(N,T,openings,R);case 10:return solve<10>(N,T,openings,R);}
  throw std::runtime_error("Gap Sieve takes up to 10 rows");}
}
