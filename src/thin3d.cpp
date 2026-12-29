// thin3d.cpp: 3D Chomp on long thin blocks: A x B stacks of cubes, each up to N tall (N up to 126).
// Once every stack but the corner one is fixed, at most one height of the corner stack is a P-position. F holds that height.
// F is filled in runs: r = every stack except the corner (0,0) and its neighbor (1,0); v = the height of (1,0), so one run is all v for one r.
// Bites that miss the neighbor turn a whole run into another whole run, so each bite is one pass over a run.
// Runs are grouped by the stacks (2,0),(3,0).. and column 1. Groups with the same number of cubes don't need each other, so they run in parallel.
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <thread>
#include <string>
#include <vector>
typedef uint8_t u8;typedef uint32_t u32;typedef uint64_t u64;using V=std::vector<int>;
static int A,B,N,G;                                          // G = A-2: stacks of column 0 that belong to the group
static std::vector<V> col;static std::map<V,int> colId;static int M;       // every column: A heights, never rising; smallest first
static std::vector<u8> in;                                   // in[p*M+q]: column q fits beside column p
static std::vector<std::vector<u64>> off,cnt;                // numbering of columns k.. inside column k-1
static std::vector<u32> cutC;                                // cutC[(p*A+x)*(N+1)+z]: column p with rows x.. cut to z
static u32 cut(int p,int x,int z){return cutC[((size_t)p*A+x)*(N+1)+z];}
struct Grp{V top;int c1,lo,sum;u64 at,runs;};static std::vector<Grp> grp;static std::map<V,int> topId;static std::vector<V> tops;static std::vector<int> grpOf;  // top number * M + column 1
static std::vector<u8> F;static const u8 NONE=255;
static int cutTop(int t,int x,int z){V w=tops[t];for(int i=std::max(x-2,0);i<G;i++)w[i]=std::min(w[i],z);return topId[w];}
static std::vector<int> cutT;                                // the same as a table: [(t*(A)+x)*(N+1)+z]
struct Work{std::vector<u64> m0,m1;std::vector<u8> shut;};
static void solve(int gi,Work&w){const Grp&g=grp[gi];const int L=N-g.lo+1,t=topId[g.top];std::vector<int> c(B,0);c[1]=g.c1;u64 at=g.at;
  auto run=[&](const std::vector<int>&c){                    // one r: columns c[1..B-1] and the tops
    std::fill(w.m0.begin(),w.m0.begin()+L,0);std::fill(w.m1.begin(),w.m1.begin()+L,0);std::fill(w.shut.begin(),w.shut.begin()+L,0);u64 k0=0,k1=0;
    // the run of r after cutting rows x.. of columns y.. to z (y=0 also cuts the tops); returns where v=0 would be
    auto where=[&](int x,int y,int z)->const u8*{int nt=y==0&&G?cutT[((size_t)t*A+x)*(N+1)+z]:t,p=y<=1?cut(c[1],x,z):c[1];const Grp&h=grp[grpOf[(size_t)nt*M+p]];u64 o=0;int q=p;
      for(int k=2;k<B;k++){const int s=k>=y?cut(c[k],x,z):c[k];o+=off[k][(size_t)q*M+s];q=s;}return F.data()+h.at+o*(N-h.lo+1)-h.lo;};
    auto mark=[&](const u8*f){for(int i=0;i<L;i++){const u32 p=f[g.lo+i];w.m0[i]|=p<64?1ull<<p:0;w.m1[i]|=p>=64&&p<128?1ull<<(p-64):0;}};
    for(int y=1;y<B;y++)for(int x=0;x<A;x++)for(int z=0;z<col[c[y]][x];z++)mark(where(x,y,z));
    for(int x=2;x<A;x++)for(int z=0;z<tops[t][x-2];z++)mark(where(x,0,z));
    for(int z=0;z<g.lo;z++){const u32 p=where(1,0,z)[z];if(p<64)k0|=1ull<<p;else if(p<128)k1|=1ull<<(p-64);}   // bites at the neighbor below its lowest height here
    int m=col[c[1]][0];for(int h:tops[t])m=std::max(m,h);int from=L;
    for(int z=1;z<m;z++){const u8*f=where(0,0,z);if(f[z]==z)from=std::min(from,std::max(0,z-g.lo));for(int v=g.lo;v<z&&v<=N;v++)w.shut[v-g.lo]|=f[v]==z;}   // bites at the corner
    u8*out=F.data()+at;
    for(int i=0;i<L;i++){const int v=g.lo+i;u32 p=NONE;
      if(i<from&&!w.shut[i]){int s=std::max({m,v,1});const u64 a=w.m0[i]|k0,b=w.m1[i]|k1;u64 f=s<64?~a&(~0ull<<s):0;if(f)p=__builtin_ctzll(f);else{f=~b&(s>64?~0ull<<(s-64):~0ull);p=f?64+__builtin_ctzll(f):NONE;}if(p>(u32)N)p=NONE;}
      out[i]=p;if(p<64)k0|=1ull<<p;else if(p<128)k1|=1ull<<(p-64);if((int)p==v)from=std::min(from,i+1);}
    at+=L;};
  auto go=[&](auto&&self,int k)->void{if(k==B){run(c);return;}for(int q=0;q<M;q++)if(in[(size_t)c[k-1]*M+q]){c[k]=q;self(self,k+1);}};go(go,2);}
int main(int ac,char**av){if(ac<5){fprintf(stderr,"usage: %s A B N WORKERS [size]\n",av[0]);return 2;}
  A=atoi(av[1]);B=atoi(av[2]);N=atoi(av[3]);G=A-2;const int T=atoi(av[4]);if(A<2||B<2||N>126)return 2;auto t0=std::chrono::steady_clock::now();
  V r(A);auto gen=[&](auto&&s,int i,int m)->void{if(i==A){col.push_back(r);return;}for(int x=0;x<=m;x++){r[i]=x;s(s,i+1,x);}};gen(gen,0,N);
  auto sum=[](const V&v){int s=0;for(int x:v)s+=x;return s;};std::stable_sort(col.begin(),col.end(),[&](auto&a,auto&b){return sum(a)<sum(b);});M=col.size();for(int i=0;i<M;i++)colId[col[i]]=i;
  if(B>2)in.assign((size_t)M*M,0);for(int p=0;p<M&&B>2;p++)for(int q=0;q<M;q++){bool ok=true;for(int i=0;i<A;i++)ok&=col[q][i]<=col[p][i];in[(size_t)p*M+q]=ok;}
  cutC.resize((size_t)M*A*(N+1));for(int p=0;p<M;p++)for(int x=0;x<A;x++)for(int z=0;z<=N;z++){V w=col[p];for(int i=x;i<A;i++)w[i]=std::min(w[i],z);cutC[((size_t)p*A+x)*(N+1)+z]=colId[w];}
  cnt.assign(B+1,std::vector<u64>(M,1));off.resize(B);for(int k=B-1;k>=2;k--){off[k].assign((size_t)M*M,0);for(int p=0;p<M;p++){u64 s=0;for(int q=0;q<M;q++)if(in[(size_t)p*M+q]){off[k][(size_t)p*M+q]=s;s+=cnt[k+1][q];}cnt[k][p]=s;}}
  V tp(G);auto gt=[&](auto&&s,int i,int m)->void{if(i==G){topId[tp]=tops.size();tops.push_back(tp);return;}for(int x=0;x<=m;x++){tp[i]=x;s(s,i+1,x);}};gt(gt,0,N);
  cutT.assign(tops.size()*A*(N+1),0);if(G)for(size_t t=0;t<tops.size();t++)for(int x=0;x<A;x++)for(int z=0;z<=N;z++)cutT[(t*A+x)*(N+1)+z]=cutTop(t,x,z);
  grpOf.assign(tops.size()*M,-1);u64 at=0,runs=0;
  for(size_t t=0;t<tops.size();t++)for(int q=0;q<M;q++){bool ok=true;for(int i=0;i<G;i++)ok&=col[q][i+2]<=tops[t][i];if(!ok)continue;int lo=std::max(col[q][1],G?tops[t][0]:0);u64 n=B>2?cnt[2][q]:1;grpOf[t*M+q]=grp.size();grp.push_back({tops[t],q,lo,sum(tops[t])+sum(col[q]),at,n});at+=n*(N-lo+1);runs+=n;}
  fprintf(stderr,"%dx%dx%d columns %d groups %zu runs %llu table %.2f GB\n",A,B,N,M,grp.size(),(unsigned long long)runs,at/1e9);if(ac>5)return 0;
  F.resize(at);std::vector<int> ord(grp.size());for(size_t i=0;i<ord.size();i++)ord[i]=i;std::stable_sort(ord.begin(),ord.end(),[&](int a,int b){return grp[a].sum!=grp[b].sum?grp[a].sum<grp[b].sum:grp[a].runs>grp[b].runs;});
  std::vector<Work> W(T);for(auto&w:W){w.m0.resize(N+1);w.m1.resize(N+1);w.shut.resize(N+1);}
  for(size_t i=0;i<ord.size();){size_t j=i;u64 n=0;while(j<ord.size()&&grp[ord[j]].sum==grp[ord[i]].sum)n+=grp[ord[j++]].runs;std::atomic<size_t> nx{i};auto f=[&](int k){for(size_t q;(q=nx++)<j;)solve(ord[q],W[k]);};
    if(n<2000||T==1)f(0);else{std::vector<std::thread> th;for(int k=0;k<T;k++)th.emplace_back(f,k);for(auto&x:th)x.join();}i=j;}
  // every block inside: a x b stacks, h tall, in the form bites come in elsewhere: LAYERSxROWSxCOLUMNS (layer,row,column), with stacks as rows and columns
  auto P=[&](const std::vector<V>&H){V top;for(int i=2;i<A;i++)top.push_back(H[i][0]);std::vector<int> c(B);for(int y=1;y<B;y++){V w(A);for(int x=0;x<A;x++)w[x]=H[x][y];c[y]=colId[w];}
    const Grp&g=grp[grpOf[(size_t)topId[top]*M+c[1]]];u64 o=0;for(int k=2;k<B;k++)o+=off[k][(size_t)c[k-1]*M+c[k]];return F[g.at+o*(N-g.lo+1)+H[1][0]-g.lo]==H[0][0];};
  for(int h=1;h<=N;h++)for(int a=1;a<=A;a++)for(int b=1;b<=B;b++){if(a*b*h==1)continue;std::string s;for(int z=0;z<h;z++)for(int x=0;x<a;x++)for(int y=0;y<b;y++){if(!x&&!y&&!z)continue;std::vector<V> H(A,V(B,0));for(int i=0;i<a;i++)for(int j=0;j<b;j++)H[i][j]=i>=x&&j>=y?z:h;
      if(P(H)){char t[64];snprintf(t,64," (%d,%d,%d)",z+1,x+1,y+1);s+=t;}}printf("%dx%dx%d%s\n",h,a,b,s.c_str());}
  u64 n=0,h=0;std::vector<u64> per(N+1,0);for(u8 x:F)if(x!=NONE)per[x]++;for(int i=0;i<=N;i++){n+=per[i];h=(h^per[i])*0x9e3779b97f4a7c15ull;h^=h>>29;}
  printf("{\"block\":\"%dx%dx%d\",\"workers\":%d,\"depth\":1,\"p_positions\":%llu,\"sizes_hash\":\"%016llx\",\"peak_store_bytes\":%llu,\"seconds\":%.3f}\n",N,A,B,T,(unsigned long long)n,(unsigned long long)h,(unsigned long long)at,std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count());}
