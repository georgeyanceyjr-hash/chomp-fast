// The chomp-fast solver: every P-position of a Chomp board, and every winning first bite of every board inside it. 2D and 3D, any shape.
//
// There is more than one method, because no single one is fastest everywhere:
//   block    Block Sieve: 2D boards that are not too long, width + height up to 71 (sieve.h)
//   gap      Gap Sieve: 2D boards with few rows, however long (gap.h)
//   stack    Stack Sieve: 3D, and 2D boards too long for Block Sieve with too many rows for the memory that Gap Sieve needs (stack.h)
// Give it a size and it picks.
#include "common.h"
#include "sieve.h"
#include "gap.h"
#include "stack.h"
#ifdef __APPLE__
#include <sys/sysctl.h>
#endif
#include <unistd.h>

static const char*HELP=
"usage: chomp SIZE [options]        SIZE is like 24x24, 100000x3 or 6x6x6\n"
"  --openings          list every winning first bite of every board that fits inside\n"
"  --out FILE          write every P-position to a new file\n"
"  --workers N         cores to use (default: all, or just the fast ones for 4 or 5 rows on a Mac)\n"
"  --method NAME       block, gap or stack, instead of the one it would pick\n"
"  --memory GB         how much memory it may use (default: 3/4 of what there is)\n"
"  --scratch FILE      Block Sieve: where finished work goes when it doesn't fit in memory\n"
"  --scratch2 GB FILE  Block Sieve: put the first GB in the first file and the rest in this one\n"
"  --block N           Block Sieve: 12 to 40 symbols are solved at a time\n"
"  --depth N           Stack Sieve: 2 to 4 layers are solved at a time; also keeps the block the way you typed it\n";

// a Mac has fast and slow cores: how many are fast (elsewhere, all of them)
static int fastCores(){
#ifdef __APPLE__
  int n=0;size_t z=sizeof n;if(!sysctlbyname("hw.perflevel0.logicalcpu",&n,&z,nullptr,0)&&n>0)return n;
#endif
  return 1<<20;}
int main(int c,char**v){try{
  std::vector<int> d;int i=1,workers=0,block=0,depth=0;double memory=0;bool openings=false;const char*file=nullptr,*scratch=nullptr,*second=nullptr;double first=0;std::string method;bool old=false;
  auto number=[&](const char*s){char*e;const double x=strtod(s,&e);if(e==s||*e||!(x>0))throw std::runtime_error(std::string("not a number: ")+s);return x;};
  auto next=[&]{if(++i>=c)throw std::runtime_error(std::string(v[i-1])+" needs a value");return v[i];};
  if(c<2||!strcmp(v[1],"--help")||!strcmp(v[1],"-h")){fputs(HELP,c<2?stderr:stdout);return c<2?2:0;}
  if(strchr(v[1],'x')){const char*p=v[1];for(;;){char*e;const long n=strtol(p,&e,10);if(e==p||n<1||n>1000000)throw std::runtime_error("SIZE should look like 24x24 or 6x6x6");d.push_back(n);if(!*e)break;if(*e!='x')throw std::runtime_error("SIZE should look like 24x24 or 6x6x6");p=e+1;}
    for(i=2;i<c;++i){const std::string a=v[i];
      if(a=="--openings")openings=true;else if(a=="--out")file=next();else if(a=="--workers")workers=number(next());else if(a=="--method"){method=next();if(method=="sieve")method="block";else if(method=="rows")method="gap";else if(method=="layers")method="stack";}else if(a=="--memory")memory=number(next());
      else if(a=="--scratch")scratch=next();else if(a=="--scratch2"){first=number(next());second=next();}else if(a=="--block")block=number(next());else if(a=="--depth")depth=number(next());
      else throw std::runtime_error("unknown option "+a);}
  }else{                                                       // the way it was typed up to version 14: WIDTH HEIGHT WORKERS [FILE|openings|-] [BLOCK] [GB SCRATCH [GB2 SCRATCH2]]
    old=true;if(c<4){fputs(HELP,stderr);return 2;}d={(int)number(v[1]),(int)number(v[2])};workers=number(v[3]);if(c>4){if(!strcmp(v[4],"openings"))openings=true;else if(strcmp(v[4],"-"))file=v[4];}
    if(c>5)block=number(v[5]);if(c>7){memory=number(v[6]);scratch=v[7];}if(c>9){first=number(v[8]);second=v[9];}}
  if(d.size()<2||d.size()>3)throw std::runtime_error("SIZE has two or three sides");
  const bool all=!workers;if(all)workers=std::max(1u,std::thread::hardware_concurrency());if(workers<1||workers>1024)throw std::runtime_error("workers: 1 to 1024");
  const double ram=(double)sysconf(_SC_PHYS_PAGES)*sysconf(_SC_PAGESIZE)/1e9;const double most=(memory?memory:ram*.75)*1e9;
  const bool flat=d.size()==2;const int W=flat?std::max(d[0],d[1]):0,H=flat?std::min(d[0],d[1]):0;
  if(method.empty()){
    if(!flat)method="stack";
    else if(old||file||scratch||block)method="block";
    else if(W+H>(H<8?0:H==8?46:55)&&H<=10&&gap::need(H,W,workers)<most)method="gap";   // where Gap Sieve gets faster than Block Sieve, by timing both
    else if(W+H<=63||(W+H<=71&&H>5&&sieve::fit(W,H,workers,(memory?memory:ram*.6)*1e9).first))method="block";
    else method="stack";}
  if(all&&method=="gap"&&(H==4||H==5))workers=std::min(workers,fastCores());   // with so few rows, the fast cores would only wait for the slow ones
  Result R;const u64 t0=now();
  if(method=="block"){if(!flat)throw std::runtime_error("Block Sieve is for 2D");sieve::Options o;o.block=block;o.memory=memory?memory:ram*.6;o.scratch=scratch;o.second=second;o.first=first;o.file=file;o.openings=openings;
    if(file||old)sieve::run(d[0],d[1],workers,o,R);else sieve::run(W,H,workers,o,R);}
  else if(method=="gap"){if(!flat||file)throw std::runtime_error("Gap Sieve counts 2D boards and lists their winning bites; it can't write a file");
    const double need=gap::need(H,W,workers);if(need>most)throw std::runtime_error("Gap Sieve would need "+std::to_string((int)(need/1e9)+1)+" GB");gap::run(H,W,workers,openings,R);}
  else if(method=="stack"){const int f[3]={H,1,W},*x=flat?f:d.data();if(flat&&file)throw std::runtime_error("use Block Sieve to write a file");
    const int dd=flat&&!depth?(W<=110&&H>5?4:3):depth;stack::run(x,workers,flat?std::min(dd,std::max(2,H)):dd,openings,file,R);
    if(flat)for(auto&o:R.openings){o.box={o.box[2],o.box[0],1};o.bite={o.bite[2],o.bite[0],1};}}
  else throw std::runtime_error("no method called "+method);
  const double sec=(now()-t0)/1e9;
  if(openings){
    if(flat)R.openings.erase(std::remove_if(R.openings.begin(),R.openings.end(),[](const Opening&o){return o.box[0]==1||o.box[1]==1;}),R.openings.end());   // one row: always (2,1)
    if(flat&&d[0]<d[1]&&!file&&!old)for(auto&o:R.openings){std::swap(o.box[0],o.box[1]);std::swap(o.bite[0],o.bite[1]);}   // it was solved on its side
    if(flat)std::sort(R.openings.begin(),R.openings.end(),[](const Opening&x,const Opening&y){return std::tie(x.box[1],x.box[0],x.bite[1],x.bite[0])<std::tie(y.box[1],y.box[0],y.bite[1],y.bite[0]);});
    else std::stable_sort(R.openings.begin(),R.openings.end(),[](const Opening&x,const Opening&y){return std::tie(x.box,x.bite)<std::tie(y.box,y.bite);});
    for(size_t k=0;k<R.openings.size();++k){const auto&o=R.openings[k];
      if(!k||o.box!=R.openings[k-1].box){if(k)puts("");printf("%dx%d",o.box[0],o.box[1]);if(!flat)printf("x%d",o.box[2]);}
      printf(flat?" (%d,%d)":" (%d,%d,%d)",o.bite[0],o.bite[1],o.bite[2]);}
    if(!R.openings.empty())puts("");for(auto&l:R.lines)puts(l.c_str());}
  if(flat)printf("{\"width\":%d,\"height\":%d,",d[0],d[1]);else printf("{\"block\":\"%dx%dx%d\",",d[0],d[1],d[2]);
  printf("\"method\":\"%s\",\"workers\":%d,%s%s\"p_positions\":%llu,",method.c_str(),R.workers?R.workers:workers,R.detail.c_str(),R.detail.empty()?"":",",(unsigned long long)R.found);
  if(R.kinds)printf("\"without_turned_copies\":%llu,",(unsigned long long)R.kinds);
  if(R.hasHash)printf("\"set_hash\":\"%016llx\",",(unsigned long long)R.hash);
  if(!flat)printf("\"sizes_hash\":\"%016llx\",",(unsigned long long)R.sizes);
  printf("\"peak_store_bytes\":%llu,\"seconds\":%.3f}\n",(unsigned long long)R.bytes,sec);
}catch(const std::bad_alloc&){fprintf(stderr,"out of memory\n");return 1;}catch(const std::exception&e){fprintf(stderr,"%s\n",e.what());return 1;}}
