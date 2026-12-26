// Sort raw solver output into a CHOMPP02 catalog. usage: catalog RAW NEW_CATALOG WIDTH HEIGHT
// Works on one key range at a time, so memory stays near raw_size/64 plus skew.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
typedef uint64_t u64;
static void die(const char*m){fprintf(stderr,"%s\n",m);exit(1);}
int main(int c,char**v){
  if(c!=5)die("usage: catalog RAW NEW_CATALOG WIDTH HEIGHT");
  uint32_t W=atoi(v[3]),H=atoi(v[4]);FILE*in=fopen(v[1],"rb");if(!in)die("cannot read input");
  FILE*out=fopen(v[2],"wbx");if(!out)die("output exists or cannot be opened");
  const int N=128,n=W+H,sh=n>7?n-7:0;std::vector<FILE*> part(N);std::vector<u64> b(1<<17),cnt(N);u64 total=0,mx=0;size_t got;
  std::string base=std::string(v[2])+".part";
  for(int i=0;i<N;++i)if(!(part[i]=fopen((base+std::to_string(i)).c_str(),"w+bx")))die("cannot create temporary file (check open-file limit)");
  while((got=fread(b.data(),8,b.size(),in)))for(size_t i=0;i<got;++i){u64 k=b[i];if(!k||k>>n)die("key out of range");if(fwrite(&k,8,1,part[k>>sh])!=1)die("write failed");++cnt[k>>sh];++total;mx=std::max(mx,k);}
  fwrite("CHOMPP02",8,1,out);fwrite(&total,8,1,out);fwrite(&mx,8,1,out);fwrite(&W,4,1,out);fwrite(&H,4,1,out);
  for(int i=0;i<N;++i){std::vector<u64> k(cnt[i]);rewind(part[i]);if(fread(k.data(),8,k.size(),part[i])!=k.size())die("read failed");
    std::sort(k.begin(),k.end());if(std::adjacent_find(k.begin(),k.end())!=k.end())die("duplicate key");
    for(u64 x:k)if(__builtin_popcountll(x)>(int)W||64-__builtin_clzll(x)-__builtin_popcountll(x)>(int)H)die("position outside board");
    if(fwrite(k.data(),8,k.size(),out)!=k.size())die("write failed");fclose(part[i]);remove((base+std::to_string(i)).c_str());}
  if(fclose(out))die("write failed");printf("%llu positions\n",(unsigned long long)total);}
