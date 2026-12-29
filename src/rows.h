// Boards with few rows, however long.
// Rows from the longest: r1 >= r2 >= ... >= rH. Once r2..rH are fixed, at most one r1 makes a P-position; call it F(r2..rH).
// F is the first number from r2 up that no bite above row 1 rules out. Z(i) = the values ruled out by bites in row i: F of the same rows with row i, and any longer row after it, cut to x.
// The Z(i) grow by one value each time row i grows by one, so they are kept and added to, never worked out again.
// D[i][j] keeps Z(i) while rows i..j are all equal; it is indexed by the rows after j. When row i first equals row i+1, D[i][i] starts as a copy of D[i][i+1].
// Only values from r2 up are ever looked at in Z(2), so its sets leave out the words below their own first row: that saves most of the memory.
// A bite in row 1 that also cuts row 2 leaves r1 = r2 = x. If that is a P-position, no longer r2 can ever have one: the rows after are shut.
// Three rows have their own version, light enough for 100,000 columns.
#pragma once
#include "common.h"
namespace rows{
template<int H>struct Rows{
  bool hashed;int N,T;size_t W;                               // hashed: small enough for the same hash of the whole set that the sieve gives
  std::vector<std::vector<u64>> binom;       // binom[m][s]: how many ways to pick m rows, longest first, all shorter than s
  std::vector<u64> base[H+1];                                 // D[2][j]: where the sets whose first row is s begin, less the words they leave out
  std::vector<u64> D2[H+1],D3[H+1];std::vector<u8> shut[H+1]; // D[2][j], D[3][j] for all; shut[j] goes with D[2][j]
  struct Worker{std::vector<u64> D[H+1][H+1];u64 found=0,hash=0;};std::vector<Worker> ws;
  std::vector<std::vector<u64>> open;                         // open[(rows-1)*N + columns-1]: winning bites, row*2^32+column
  std::mutex*lock;
  std::unique_ptr<std::atomic<int>[]> done;
  Rows(int n,int t,std::mutex*l):hashed(n+H<=63),N(n),T(t),W((n+64)/64),lock(l){
    binom.assign(H+1,std::vector<u64>(N+2,0));for(int s=0;s<=N+1;s++)binom[0][s]=0;for(int m=1;m<=H;m++)for(int s=1;s<=N+1;s++)binom[m][s]=binom[m][s-1]+(m==1?1:binom[m-1][s]);   // rows of s-1 and then m-1 rows no longer
    for(int j=2;j<=H;j++){const int m=H-j;u64 at=0;if(m)for(int s=0;s<=N;s++){base[j].push_back(at);at+=(m>1?binom[m-1][s+1]:1)*(W-(s>>6));}else at=W;D2[j].assign(at,0);shut[j].assign(sets(H-j),0);if(j>2)D3[j].assign(sets(H-j)*W,0);}
    ws.resize(T);for(auto&w:ws)for(int i=4;i<=H;i++)for(int j=i;j<=H;j++)w.D[i][j].assign(sets(H-j)*W,0);
    open.resize((size_t)H*N);done.reset(new std::atomic<int>[N+2]);}
  u64 sets(int m)const{return m?binom[m][N+1]:1;}
  u64 bytes()const{u64 b=0;for(int j=2;j<=H;j++)b+=D2[j].size()*8+shut[j].size()+D3[j].size()*8;return b;}
  // the set for rows i..j equal, with the rows after j as in r; o is their number. Words below its first row must not be touched.
  u64*set(Worker&w,int i,int j,u64 o,int first){if(j==H)return i==2?D2[H].data():i==3?D3[H].data():w.D[i][H].data();
    if(i>2)return(i==3?D3[j].data():w.D[i][j].data())+o*W;
    const int q=first>>6;return D2[j].data()+base[j][first]+(o-binom[H-j][first])*(W-q)-q;}
  void note(const int*r,int a){                               // a P-position a,r2..rH that is a bitten rectangle?
    int k=1;while(k<H&&r[k+1]==a)k++;                         // rows of full length
    if(k==H)return;                                           // a whole rectangle: only the 1 x 1
    const int x=r[k+1];for(int h=k+1;h<=H;h++){if(r[h]!=x)return;bool z=true;for(int g=h+1;g<=H;g++)z&=r[g]==0;if(z){std::lock_guard<std::mutex> g(*lock);open[(size_t)(h-1)*N+a-1].push_back((u64)(k+1)<<32|(x+1));}}
  }
  // the last row runs from lo to hi-1 with r2..r(H-1) fixed
  void run(Worker&w,int*r,int lo,int hi){
    const int b=r[2],d=r[H-1];int top[H+1];bool init=false;u64 at[H+1][H+1];
    for(int i=2;i<H;i++){int k=i;while(k<H-1&&r[k+1]==r[i])k++;top[i]=k;init|=k>i&&i>2;
      for(int j=i;j<=k;j++){u64 o=0;for(int g=j+1;g<H;g++)o+=binom[H-g+1][r[g]];at[i][j]=o;}}
    u64*U=w.D[H][H].data();if(H==3)U=D3[3].data();
    // where each set is when the last row is 0, and how far apart they are from one last row to the next
    u64*p0[H+1][H+1];size_t step[H+1][H+1];
    for(int i=2;i<H;i++)for(int j=i;j<=top[i];j++){const bool cutoff=i==2&&j<H-1;step[i][j]=cutoff?W-(r[j+1]>>6):W;
      p0[i][j]=cutoff?D2[j].data()+base[j][r[j+1]]+(at[i][j]-binom[H-j][r[j+1]])*step[i][j]-(r[j+1]>>6):i==2?nullptr:(i==3?D3[j].data():w.D[i][j].data())+at[i][j]*W;}
    auto get=[&](int i,int j,int e)->u64*{return p0[i][j]?p0[i][j]+e*step[i][j]:set(w,2,j,e,e);};   // rows 2 to H-1 all equal: the set starts at the last row
    const u8*s2=shut[top[2]].data()+at[2][top[2]];
    for(int e=lo;e<hi;e++){r[H]=e;const bool eq=e==d;
      bool closed;int t2=top[2];if(eq&&t2==H-1)t2=H;
      closed=t2==H?shut[H][0]:s2[e];
      if(!init&&!eq&&closed&&t2==2)continue;                  // nothing to do here
      const u64*z[H+1];int tk[H+1];
      for(int i=2;i<H;i++){int k=top[i];const u64*p;if(eq&&k==H-1)k=H;p=k==H?set(w,i,H,0,0):get(i,k,e);
        tk[i]=k;z[i]=p;
        if(k>i&&!(i==2&&closed))for(int j=i;j<k;j++){const size_t q0=r[i]>>6;std::memcpy(get(i,j,e)+q0,p+q0,(W-q0)*8);}
        if(i==2&&k>i)for(int j=i;j<k;j++)shut[j][at[i][j]+e]=closed;}
      if(closed)continue;
      const int from=b?b:1;size_t q=from>>6;u64 f=~0ull<<(from&63);int a=0;
      for(;q<W;q++,f=~0ull){u64 o=U[q];for(int i=2;i<H;i++)o|=z[i][q];f&=~o;if(f){a=q*64+__builtin_ctzll(f);break;}}
      if(!a||a>N)continue;
      w.found++;if(hashed){u64 k=0;int c=0;for(int i=H;i>=1;i--){const int v=i>1?r[i]:a;k=(k<<(v-c)|((1ull<<(v-c))-1))<<1;c=v;}w.hash+=mix(k);}const size_t g=a>>6;const u64 m=1ull<<(a&63);U[g]|=m;
      for(int i=2;i<H;i++)for(int j=i;j<=tk[i];j++)(j==H?set(w,i,H,0,0):get(i,j,e))[g]|=m;
      if(a==b)for(int j=2;j<=tk[2];j++)shut[j][j==H?0:at[2][j]+e]=1;
      if(e==0||eq||d==a)note(r,a);
    }}
  static void clear(std::vector<u64>&v,size_t n){std::memset(v.data(),0,n*8);}
  void loop(Worker&w,int*r,int g){                            // choose row g, for g from 5 to H-1
    if constexpr(H>4){if(g==H){clear(w.D[H][H],W);run(w,r,0,r[H-1]+1);return;}
      clear(w.D[g][H],W);for(int v=0;v<=r[g-1];v++){r[g]=v;loop(w,r,g+1);}}}
  void row(Worker&w,int b,int c){                             // everything with r2 = b, r3 = c
    int r[H+2]={0,0,b,c};auto wait=[&](int d){if(c)while(done[c-1].load(std::memory_order_acquire)<std::min(d,c))std::this_thread::yield();};
    clear(w.D[4][H],W);
    if constexpr(H==4){for(int d=0;d<=c;){int e=std::min(d+256,c+1);wait(e);run(w,r,d,e);done[c].store(e,std::memory_order_release);d=e;}}
    else for(int d=0;d<=c;d++){wait(d+1);r[4]=d;loop(w,r,5);done[c].store(d+1,std::memory_order_release);}}
  u64 solve(){std::atomic<int> turn{-1},left{0};
    auto work=[&](int t){for(int b=0;b<=N;b++){while(turn.load(std::memory_order_acquire)<b)std::this_thread::yield();
        for(int c=t;c<=b;c+=T)row(ws[t],b,c);
        if(left.fetch_sub(1,std::memory_order_acq_rel)==1)start(b+1,turn,left);}};
    start(0,turn,left);std::vector<std::thread> th;for(int t=1;t<T;t++)th.emplace_back(work,t);work(0);for(auto&x:th)x.join();
    u64 n=0;for(auto&w:ws)n+=w.found;return n;}
  void start(int b,std::atomic<int>&turn,std::atomic<int>&left){if(b>N)return;for(int c=0;c<=b;c++)done[c].store(0,std::memory_order_relaxed);clear(D3[H],W);left.store(T);turn.store(b,std::memory_order_release);}
};

// how much memory H rows up to N columns take
static double need(int H,int N){const int m=H-2;double s=0,c=1;       // c: ways to pick the rows after the first one, none longer than f
  if(m<1)return 0;if(H==3)return N*(double)N*3/64;
  for(int f=0;f<=N;f++){c=1;for(int i=1;i<m;i++)c=c*(f+i)/i;s+=c*((((N+64)/64)-(f>>6))*8+1);}
  double d=1;for(int i=1;i<m;i++)d=d*(N+i)/i;return s+d*((N+64)/64)*8+(1<<20);}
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
  throw std::runtime_error("the rows method takes up to 10 rows");}
}
