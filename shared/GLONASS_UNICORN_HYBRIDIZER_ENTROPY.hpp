// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_HYBRIDIZER_SHORTCODE.hpp"
namespace GLONASS::UNICORN::HYBRIDIZER::ENTROPY {
namespace S=SHORTCODE;
// Reproducible noncryptographic pseudorandom permutation, not physical
// entropy. Unsigned modular arithmetic is intentional, not fixed-point
// overflow or truncation. Six low counter bits identify a logical bus;
// upper 58 bits identify an absolute sample. Width changes do not remap
// existing bus IDs. Fixed seed gives disjoint input domains per bus.
static_assert(sizeof(U)==8);
inline constexpr U LIMIT=1ULL<<58;
inline constexpr U STEP=0x9e3779b97f4a7c15ULL;
constexpr U mix(U x) noexcept {
 x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
 x=(x^(x>>27))*0x94d049bb133111ebULL;
 return x^(x>>31);
}
struct CHECKPOINT {U seed{},sample{};unsigned bus{};};
constexpr bool valid(const CHECKPOINT& c) noexcept {
 return c.bus<64&&c.sample<=LIMIT;
}
constexpr bool at(U seed,unsigned bus,U sample,U& out) noexcept {
 if(bus>=64||sample>=LIMIT)return false;
 out=mix(seed+STEP*((sample<<6)|U(bus))+STEP);return true;
}
constexpr bool next(CHECKPOINT& c,U& out) noexcept {
 if(!valid(c)||!at(c.seed,c.bus,c.sample,out))return false;
 ++c.sample;return true;
}
constexpr bool advance(CHECKPOINT& c,U count) noexcept {
 if(!valid(c)||count>LIMIT-c.sample)return false;
 c.sample+=count;return true;
}
constexpr bool rewind(CHECKPOINT& c,U count) noexcept {
 if(!valid(c)||count>c.sample)return false;
 c.sample-=count;return true;
}
// 18-byte canonical checkpoint: version, bus, seed, next sample.
// This is reversible serialization, not authentication or durable WAL.
struct WIRE {unsigned char data[18]{};};
constexpr bool serialize(const CHECKPOINT& c,WIRE& out) noexcept {
 if(!valid(c))return false;
 WIRE w{};w.data[0]=1;w.data[1]=static_cast<unsigned char>(c.bus);
 for(unsigned i=0;i<8;++i){
  w.data[2+i]=static_cast<unsigned char>(c.seed>>(8*i));
  w.data[10+i]=static_cast<unsigned char>(c.sample>>(8*i));
 }
 out=w;return true;
}
constexpr bool deserialize(const unsigned char* bytes,unsigned n,CHECKPOINT& out) noexcept {
 if(!bytes||n!=18||bytes[0]!=1)return false;
 CHECKPOINT c{};c.bus=bytes[1];
 for(unsigned i=0;i<8;++i){
  c.seed|=U(bytes[2+i])<<(8*i);
  c.sample|=U(bytes[10+i])<<(8*i);
 }
 if(!valid(c))return false;
 out=c;return true;
}
// Stateless SHORTCODE 08 reference adapter. A logical sequence selects
// sample sequence-1; admission/replay remains BRIDGE's responsibility.
// No automatic advancement from wall time, thread identity or scheduling.
constexpr bool execute(const S::ROUTE& route,unsigned width,
 const S::CAPABILITY& cap,const CUSTODY& custody,U seed,U& out) noexcept {
 if(route.request.op!=S::OP::ENTROPY||route.engine!=S::ENGINE::CPU)return false;
 S::ROUTE expected{};
 if(!S::calculate(route.request,width,cap,custody,route.custody.path,expected)||
 expected.engine!=route.engine||expected.custody.partition!=route.custody.partition||
 expected.custody.generation!=route.custody.generation||!custody.permits(route.custody))return false;
 return at(seed,route.request.bus,route.request.sequence-1,out);
}
constexpr bool regression() noexcept {
 U a{},b{},v{};
 if(!at(0,0,0,a)||a!=0xe220a8397b1dcdafULL)return false;
 CHECKPOINT c{123,0,63},d{};
 if(!next(c,a)||!next(c,b)||a==b||!rewind(c,2)||!next(c,v)||v!=a)return false;
 WIRE w{};if(!serialize(c,w)||!deserialize(w.data,18,d)||
 d.seed!=c.seed||d.bus!=c.bus||d.sample!=c.sample||!next(d,v)||v!=b)return false;
 if(deserialize(w.data,17,d)||d.sample!=2||rewind(d,3))return false;
 if(!advance(d,LIMIT-2)||next(d,v)||advance(d,1)||d.sample!=LIMIT)return false;
 if(!rewind(d,1)||!next(d,v)||d.sample!=LIMIT)return false;
 // Reverse visit order produces exactly the same indexed stream values.
 U values[64]{};
 for(unsigned i=0;i<64;++i)if(!at(42,i,17,values[i]))return false;
 for(unsigned i=64;i>0;--i){
  if(!at(42,i-1,17,v)||v!=values[i-1])return false;
  for(unsigned j=0;j<i-1;++j)if(v==values[j])return false;
 }
 CUSTODY custody;S::ROUTE r{};S::CAPABILITY cap{true,true};
 if(!S::calculate({S::OP::ENTROPY,7,1,18,1},8,cap,custody,PATH::SOUTH,r)||
 !execute(r,8,cap,custody,42,v)||v!=values[7]||
 !execute(r,64,cap,custody,42,v)||v!=values[7])return false;
 if(!custody.transfer({1,PATH::SOUTH,PATH::NORTH,1,true,true})||
 execute(r,8,cap,custody,42,v)||v!=values[7])return false;
 return !at(42,64,0,v)&&!at(42,0,LIMIT,v);
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,STATISTICAL_QUALIFIED=false,
 CRYPTOGRAPHIC=false,RELEASE_HOLD=true;
}
