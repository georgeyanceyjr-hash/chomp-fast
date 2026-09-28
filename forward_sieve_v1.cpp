// Experimental bulk-range marking with source-indexed segmented Chomp sieve.
// Prior P sources mark each bounded segment in parallel. A join is mandatory
// before scanning survivors; newly discovered P sources propagate serially
// inside that segment, preserving all same-segment dependencies.
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <vector>
#include <map>
struct Sieve {
 int W,H;unsigned workers;uint64_t T[32][64]={},C[64][64]={},states,lo=0,hi=0,segment_ranks,marks=0,n_count=0;
 std::vector<uint64_t> bitmap;
 // Exact maximum extension rank determines the final segment a P source
 // can affect. Expired buckets are released before subsequent replay.
 std::map<uint64_t,std::vector<uint64_t>> buckets;
 double replay_seconds=0,discovery_seconds=0;
 uint64_t positions=0,replay_visits=0,unindexed_visits=0,peak_source_capacity=0;
 std::ofstream out;
 Sieve(int w,int h,unsigned threads,uint64_t bytes,const char* path):W(w),H(h),workers(threads),out(path,std::ios::binary){
  if(W<1||H<1||H>32||W+H>63||workers<1||workers>32||bytes<8||bytes>(1024ull<<20)||bytes%8)throw std::runtime_error("invalid bounds/workers/segment bytes");
  for(int n=0;n<64;++n){C[n][0]=C[n][n]=1;for(int k=1;k<n;++k)C[n][k]=C[n-1][k-1]+C[n-1][k];}
  for(int row=0;row<H;++row)for(int value=0;value<=W;++value)T[row][value]=C[value+H-1-row][H-row];
  states=C[W+H][H];if(states>539000000000ull)throw std::runtime_error("benchmark cap: 539 billion states (64-bit source ranks)");
  segment_ranks=bytes*8;bitmap.resize(std::min((states+63)/64,bytes/8));if(!out)throw std::runtime_error("output open failed");
 }
 uint64_t term(int row,int value)const{return T[row][value];}
 template<bool parallel> struct Context {
  Sieve& s;std::array<int,32> p{};uint64_t attempts=0;
  void unrank(uint64_t rank){int cap=s.W;for(int i=0;i<s.H;++i){while(s.term(i,cap)>rank)--cap;p[i]=cap;rank-=s.term(i,cap);}}
  uint64_t key()const {uint64_t v=0;int last=0;for(int i=s.H-1;i>=0;--i){if(!p[i])continue;int d=p[i]-last;v=((v<<d)|((1ull<<d)-1))<<1;last=p[i];}return v;}
  void mark(uint64_t first,uint64_t last){
   first=std::max(first,s.lo);last=std::min(last,s.hi-1);if(first>last)return;attempts+=last-first+1;
   while(first<=last){uint64_t local=first-s.lo;unsigned bit=local&63,count=unsigned(std::min<uint64_t>(64-bit,last-first+1));
    uint64_t mask=count==64?~0ull:((1ull<<count)-1)<<bit;auto* word=&s.bitmap[local>>6];
    if(parallel)__atomic_fetch_or(word,mask,__ATOMIC_RELAXED);else *word|=mask;
    first+=count;
   }
  }
  void extend(int row,int end,int low,int cap,uint64_t rank){
   if(row==end){if(rank>=s.lo&&rank<s.hi)mark(rank,rank);return;}
   // A zero plateau reaching the top leaves every remaining row free.
   // With k rows left, suffixes whose bottom length is low..cap occupy
   // exactly C(low+k-1,k) .. C(cap+k,k)-1 in combinatorial rank.
   // Positive plateaus generally contain gaps, so do NOT apply this there.
   if(end==s.H && p[row]==0){int k=s.H-row;mark(rank+s.C[low+k-1][k],rank+s.C[cap+k][k]-1);return;}
   uint64_t old=s.term(row,p[row]);
   // Lower and upper completions bound an entire extension branch. Prune
   // branches that cannot touch this segment; never discard an overlap.
   uint64_t minimum=rank-old+s.term(row,low),maximum=rank;
   if(minimum>=s.hi)return;
   // During discovery every extension is larger than its source, and
   // the source is already inside this segment. Only replay can be below lo.
   if constexpr(parallel){
    for(int j=row;j<end;++j)maximum+=s.term(j,cap)-s.term(j,p[j]);
    if(maximum<s.lo)return;
   }
   if(row==s.H-1){mark(rank-old+low,rank-old+cap);return;}
   for(int v=low;v<=cap;++v){uint64_t next=rank-old+s.term(row,v);if(next>=s.hi)break;extend(row+1,end,p[row],v,next);}
  }
  uint64_t last_rank(uint64_t rank)const{
   uint64_t maximum=rank;
   for(int i=0;i<s.H;++i){int cap=i?p[i-1]:s.W;if(p[i]>=cap)continue;
    uint64_t upper=rank;int j=i;
    do{upper+=s.term(j,cap)-s.term(j,p[j]);++j;}while(j<s.H&&p[j]==p[i]);
    maximum=std::max(maximum,upper);
   }
   return maximum;
  }
  uint64_t propagate(uint64_t rank){
   uint64_t farthest=rank;
   for(int i=0;i<s.H;++i){int cap=i?p[i-1]:s.W;if(p[i]>=cap)continue;int end=i+1;while(end<s.H&&p[end]==p[i])++end;
    // Reuse the plateau scan for source expiry instead of scanning it twice.
    if constexpr(!parallel){if(s.hi<s.states){uint64_t upper=rank;
     for(int j=i;j<end;++j)upper+=s.term(j,cap)-s.term(j,p[j]);
     farthest=std::max(farthest,upper);
    }}
    // A one-row plateau has no recursive suffix choices. Directly rank
    // its possible new lengths and set the corresponding bits.
    if(end==i+1 && i<s.H-1){
     uint64_t base=rank-s.term(i,p[i]);
     for(int v=p[i]+1;v<=cap;++v){uint64_t q=base+s.term(i,v);if(q>=s.hi)break;if constexpr(parallel){if(q<s.lo)continue;}
      uint64_t local=q-s.lo,mask=1ull<<(local&63);auto* word=&s.bitmap[local>>6];
      if(parallel)__atomic_fetch_or(word,mask,__ATOMIC_RELAXED);else *word|=mask;++attempts;
     }
    }else extend(i,end,p[i]+1,cap,rank);}
   return farthest;
  }
 };
 void run(){
  unsigned segments=0;
  for(lo=0;lo<states;lo=hi){hi=std::min(states,lo+segment_ranks);std::fill(bitmap.begin(),bitmap.end(),0);
   // Sources are immutable until every worker joins. Atomic OR prevents
   // lost marks when different P sources hit bits in the same word.
   auto replay_start=std::chrono::steady_clock::now();
   const uint64_t current=lo/segment_ranks;
   while(!buckets.empty()&&buckets.begin()->first<current)buckets.erase(buckets.begin());
   struct Task{const std::vector<uint64_t>* values;size_t begin,end;};std::vector<Task> tasks;
   unindexed_visits+=positions;
   for(const auto& entry:buckets){const auto& v=entry.second;replay_visits+=v.size();for(size_t j=0;j<v.size();j+=256)tasks.push_back({&v,j,std::min(j+256,v.size())});}
   std::atomic<size_t> next{0};std::vector<uint64_t> counts(workers);std::vector<std::thread> pool;
   auto replay=[&](unsigned worker){Context<true> c{*this};while(true){size_t task=next.fetch_add(1);if(task>=tasks.size())break;const auto& t=tasks[task];for(size_t j=t.begin;j<t.end;++j){uint64_t rank=(*t.values)[j];c.unrank(rank);c.propagate(rank);}}counts[worker]=c.attempts;};
   if(!tasks.empty()){if(workers==1)replay(0);else{for(unsigned t=0;t<workers;++t)pool.emplace_back(replay,t);for(auto& t:pool)t.join();}}
   for(auto n:counts)marks+=n;
   replay_seconds+=std::chrono::duration<double>(std::chrono::steady_clock::now()-replay_start).count();auto discovery_start=std::chrono::steady_clock::now();
   Context<false> c{*this};uint64_t word_count=(hi-lo+63)/64;
   for(uint64_t word=0;word<word_count;++word){uint64_t eligible=~0ull;if(lo==0&&word==0)eligible&=~1ull;
    if(word==word_count-1&&((hi-lo)&63))eligible&=(1ull<<((hi-lo)&63))-1;
    while(true){uint64_t candidates=(~bitmap[word])&eligible;if(!candidates)break;unsigned bit=__builtin_ctzll(candidates);uint64_t rank=lo+word*64+bit;
     c.unrank(rank);auto v=c.key();out.write(reinterpret_cast<const char*>(&v),8);++positions;
     // If no extension reaches a future segment, do not retain this source.
     uint64_t last=c.propagate(rank);if(hi<states && last>=hi)buckets[last/segment_ranks].push_back(rank);
     if(bit==63)break;eligible&=(~0ull)<<(bit+1);
    }
   }
   discovery_seconds+=std::chrono::duration<double>(std::chrono::steady_clock::now()-discovery_start).count();
   uint64_t capacity=0;for(const auto& entry:buckets)capacity+=entry.second.capacity()*8;peak_source_capacity=std::max(peak_source_capacity,capacity);
   marks+=c.attempts;for(uint64_t word=0;word<word_count;++word)n_count+=__builtin_popcountll(bitmap[word]);++segments;
  }
  out.close();if(!out||n_count+positions+1!=states)throw std::runtime_error("coverage/output failure");
  std::cout<<"{\"states\":"<<states<<",\"p_positions\":"<<positions<<",\"distinct_n\":"<<n_count<<",\"mark_attempts\":"<<marks<<",\"segments\":"<<segments<<",\"workers\":"<<workers<<",\"bitmap_bytes\":"<<bitmap.capacity()*8<<",\"source_capacity_bytes\":"<<peak_source_capacity<<",\"replay_visits\":"<<replay_visits<<",\"unindexed_visits\":"<<unindexed_visits<<",\"replay_seconds\":"<<replay_seconds<<",\"discovery_seconds\":"<<discovery_seconds;
 }
};
int main(int argc,char**argv){try{if(argc!=6)throw std::runtime_error("usage: segmented WIDTH HEIGHT WORKERS SEGMENT_BYTES NEW_OUTPUT.bin");auto start=std::chrono::steady_clock::now();Sieve s(std::stoi(argv[1]),std::stoi(argv[2]),std::stoul(argv[3]),std::stoull(argv[4]),argv[5]);s.run();std::cout<<",\"solver_seconds\":"<<std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count()<<"}\n";}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
