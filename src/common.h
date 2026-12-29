// What the methods share.
#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <tuple>
#include <unordered_map>
#include <vector>
#if defined(__AVX512F__)
#include <immintrin.h>
#elif defined(__ARM_NEON)
#include <arm_neon.h>
#endif
typedef uint64_t u64;typedef uint32_t u32;typedef uint16_t u16;typedef uint8_t u8;
static inline u64 now(){return std::chrono::steady_clock::now().time_since_epoch().count();}
static inline u64 mix(u64 x){x^=x>>30;x*=0xbf58476d1ce4e5b9ull;x^=x>>27;x*=0x94d049bb133111ebull;return x^x>>31;}
[[noreturn]] static void fail(const char*m){fprintf(stderr,"%s\n",m);exit(1);}
struct Opening{std::array<int,3> box,bite;};     // a winning first bite, and the board it is on. 2D: width, height, 1 and column, row, 1
struct Result{
  std::vector<Opening> openings;std::vector<std::string> lines;std::string detail;
  u64 found=0,kinds=0,bytes=0;                   // P-positions; the same without turned copies (cubes only); most memory held by finished work
  int workers=0;                                 // how many it used, if memory allowed fewer than it was given
  u64 hash=0,sizes=0;bool hasHash=false;         // 2D: a hash of the whole set, whatever method found it. 3D: a hash of how many there are of each size
};
