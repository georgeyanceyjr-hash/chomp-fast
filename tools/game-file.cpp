// Sorted CHOMPP02 catalog -> game file. Keeps one of each mirror pair, stores gaps as varints in blocks of 1024, with an index.
// usage: gpack catalog.bin|- out.game [depth.raw]   (depth.raw: sorted records of u64 key, u8 depth)
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>
typedef uint64_t u64;typedef uint32_t u32;typedef uint8_t u8;
static u64 rev(u64 x){x=__builtin_bswap64(x);x=(x>>4&0x0f0f0f0f0f0f0f0full)|(x&0x0f0f0f0f0f0f0f0full)<<4;x=(x>>2&0x3333333333333333ull)|(x&0x3333333333333333ull)<<2;return (x>>1&0x5555555555555555ull)|(x&0x5555555555555555ull)<<1;}
static u64 mir(u64 k){int L=64-__builtin_clzll(k);return rev(~k&((1ull<<L)-1))>>(64-L);}
#define DIE(m) (fprintf(stderr,"%s\n",m),exit(1))
int main(int c,char**v){
  FILE*f=strcmp(v[1],"-")?fopen(v[1],"rb"):stdin,*o=fopen(v[2],"wb"),*d=c>3?fopen(v[3],"rb"):0;if(!f||!o||(c>3&&!d))DIE("open");
  char m[8];u64 n,mx;u32 W,H;if(fread(m,8,1,f)!=1||memcmp(m,"CHOMPP02",8)||fread(&n,8,1,f)!=1||fread(&mx,8,1,f)!=1||fread(&W,4,1,f)!=1||fread(&H,4,1,f)!=1||W!=H)DIE("header");
  const u32 B=1024;std::vector<u64> first,off;std::vector<u8> g,dep;u64 kept=0,self=0,last=0,pos=32,seen=0;
  char zero[32]={};fwrite(zero,32,1,o);auto flush=[&]{if(g.empty())return;g.insert(g.end(),dep.begin(),dep.end());if(fwrite(g.data(),1,g.size(),o)!=g.size())DIE("write");pos+=g.size();g.clear();dep.clear();};
  std::vector<u64> b(1<<16);size_t r;
  while((r=fread(b.data(),8,b.size(),f)))for(size_t i=0;i<r;++i){u64 k=b[i];++seen;u8 dd=0;if(d){u64 q;if(fread(&q,8,1,d)!=1||fread(&dd,1,1,d)!=1||q!=k||dd&1)DIE("depth mismatch");}
    u64 q=mir(k);if(k>q)continue;self+=k==q;
    if(kept%B==0){flush();first.push_back(k);off.push_back(pos);}
    else{u64 x=k-last;while(x>127){g.push_back(x&127|128);x>>=7;}g.push_back(x);}
    if(d)dep.push_back(dd/2);last=k;++kept;}
  flush();if(seen!=n||2*kept-self!=n)DIE("count: the set is not its own mirror image");
  off.push_back(pos);u64 ix=pos;for(u64 k:first)fwrite(&k,8,1,o);for(u64 k:off)fwrite(&k,8,1,o);
  rewind(o);u32 fl=d?1:0;fwrite("CHOMPG01",8,1,o);fwrite(&ix,8,1,o);fwrite(&kept,8,1,o);fwrite(&W,4,1,o);fwrite(&fl,4,1,o);if(fclose(o))DIE("write");
  fprintf(stderr,"%u: %llu kept of %llu, index at %llu\n",W,(unsigned long long)kept,(unsigned long long)n,(unsigned long long)ix);}
