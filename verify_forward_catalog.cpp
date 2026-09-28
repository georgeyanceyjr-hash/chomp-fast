// Exact bounded-memory validation. Sort temporary chunks, then merge directly
// against the saved numerically sorted CHOMPP02 reference. Preserve raw output.
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <memory>
#include <queue>
#include <stdexcept>
#include <vector>
struct Item{uint64_t value;size_t stream;bool operator>(const Item& b)const{return value>b.value;}};
int main(int argc,char**argv){try{
 if(argc!=7)throw std::runtime_error("usage: verify RAW REFERENCE TEMP_DIR WIDTH HEIGHT CHUNK_RECORDS");
 unsigned W=std::stoul(argv[4]),H=std::stoul(argv[5]);size_t chunk=std::stoull(argv[6]);if(!chunk||chunk>16777216)throw std::runtime_error("chunk limit");
 std::ifstream ref(argv[2],std::ios::binary|std::ios::ate);auto size=ref.tellg();ref.seekg(0);char header[32];ref.read(header,32);uint64_t count,maxv;uint32_t rw,rh;memcpy(&count,header+8,8);memcpy(&maxv,header+16,8);memcpy(&rw,header+24,4);memcpy(&rh,header+28,4);
 if(!ref||memcmp(header,"CHOMPP02",8)||rw!=W||rh!=H||size!=std::streamoff(32+8*count))throw std::runtime_error("reference header/size");
 std::ifstream raw(argv[1],std::ios::binary|std::ios::ate);if(raw.tellg()!=std::streamoff(count*8))throw std::runtime_error("raw size");raw.seekg(0);
 std::filesystem::path dir=argv[3];if(!std::filesystem::create_directory(dir))throw std::runtime_error("temporary directory exists");
 std::vector<std::filesystem::path> paths;
 {std::vector<uint64_t> values(chunk);uint64_t remaining=count;while(remaining){size_t n=std::min<uint64_t>(remaining,chunk);raw.read((char*)values.data(),n*8);if(!raw)throw std::runtime_error("raw read");std::sort(values.begin(),values.begin()+n);
 auto path=dir/(std::to_string(paths.size())+".bin");std::ofstream f(path,std::ios::binary);f.write((char*)values.data(),n*8);f.close();if(!f)throw std::runtime_error("chunk write");paths.push_back(path);remaining-=n;
 }}raw.close();
 std::vector<std::unique_ptr<std::ifstream>> streams;std::priority_queue<Item,std::vector<Item>,std::greater<Item>> heap;
 for(auto& path:paths){streams.emplace_back(new std::ifstream(path,std::ios::binary));uint64_t v;streams.back()->read((char*)&v,8);if(!*streams.back())throw std::runtime_error("chunk read");heap.push({v,streams.size()-1});}
 std::vector<uint64_t> expected(65536);uint64_t seen=0,previous=0;
 while(seen<count){size_t n=std::min<uint64_t>(expected.size(),count-seen);ref.read((char*)expected.data(),n*8);if(!ref)throw std::runtime_error("reference read");
 for(size_t i=0;i<n;++i){if(heap.empty())throw std::runtime_error("merge short");auto t=heap.top();heap.pop();auto v=t.value;if(v!=expected[i]||v<=previous||!v||(v&1))throw std::runtime_error("catalog mismatch/order/duplicate");unsigned width=__builtin_popcountll(v),height=64-__builtin_clzll(v)-width;if(width>W||height>H)throw std::runtime_error("bounds");previous=v;++seen;
 uint64_t next;streams[t.stream]->read((char*)&next,8);if(*streams[t.stream])heap.push({next,t.stream});else if(!streams[t.stream]->eof()||streams[t.stream]->gcount())throw std::runtime_error("truncated chunk");
 }}if(!heap.empty()||previous!=maxv)throw std::runtime_error("merge length/max mismatch");streams.clear();
 // Only verified temporary chunks created by this invocation are removed.
 for(auto& path:paths)std::filesystem::remove(path);std::filesystem::remove(dir);
 std::cout<<"{\"passed\":true,\"positions\":"<<seen<<",\"exact_reference_match\":true,\"bounds_order_uniqueness\":true,\"method\":\"bounded-memory external merge\"}\n";
}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
