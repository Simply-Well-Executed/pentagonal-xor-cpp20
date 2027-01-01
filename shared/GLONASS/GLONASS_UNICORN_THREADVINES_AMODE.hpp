// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::UNICORN::THREADVINES {
// Batch IłI POLISH TWIST; MD4.02-A, additive addressing prerequisite.
// Project aliases: POLISH TWIST=SHADERS, CHEVRON=PROCESSORS,
// GYROCOPTIC=THREADVINES. Address profiles are software policy,
// not native GPU limits, thread heap limits or IBM ABI emulation.
using U64=unsigned long long;
using U32=unsigned int;
static_assert(sizeof(U64)==8&&sizeof(U32)==4);
enum class MODE:unsigned char {SHADERS=24,PROCESSORS=31,THREADVINES=64};
inline constexpr U64 PAGE=4096,RUNTIME_CAP=1ULL<<32,DESIGN_CAP=1ULL<<35;
constexpr bool limit(MODE m,U64& out) noexcept {
 switch(m){
 case MODE::SHADERS:out=0xffffffULL;return true;
 case MODE::PROCESSORS:out=0x7fffffffULL;return true;
 case MODE::THREADVINES:out=~U64{0};return true;
 }
 return false;
}
constexpr bool span(MODE m,U64 start,U64 bytes) noexcept {
 U64 last{};
 return limit(m,last)&&bytes!=0&&start<=last&&bytes-1<=last-start;
}
// Explicit project default; ANY is not IBM AMODE(ANY).
inline constexpr MODE DEFAULT_MODE=MODE::PROCESSORS;
constexpr bool resolve(unsigned requested,MODE& out) noexcept {
 switch(requested){
 case 0:case 31:out=MODE::PROCESSORS;return true;
 case 24:out=MODE::SHADERS;return true;
 case 64:out=MODE::THREADVINES;return true;
 }
 return false;
}
// Optional even parity encoding of 31-bit coordinates; not an ISA requirement.
constexpr U32 parity(U32 v) noexcept {
 U32 p=0;for(unsigned i=0;i<32;++i)p^=(v>>i)&1U;return p;
}
constexpr bool encode31(U64 address,U32& out) noexcept {
 if(!span(MODE::PROCESSORS,address,1))return false;
 U32 v=static_cast<U32>(address);out=v|(parity(v)<<31);return true;
}
constexpr bool decode31(U32 word,U64& out) noexcept {
 if(parity(word))return false;
 out=word&0x7fffffffU;return true;
}
// Caller-supplied accounting, not a physical allocator or global reservation.
constexpr bool admit(MODE m,U64 start,U64 bytes,U64 occupied) noexcept {
 return span(m,start,bytes)&&occupied<=RUNTIME_CAP&&bytes<=RUNTIME_CAP-occupied;
}
constexpr bool regression() noexcept {
 if(!span(MODE::SHADERS,0,1ULL<<24)||span(MODE::SHADERS,0,(1ULL<<24)+1)||
 !span(MODE::PROCESSORS,0,1ULL<<31)||span(MODE::PROCESSORS,0,(1ULL<<31)+1)||
 !span(MODE::THREADVINES,~U64{0},1)||span(MODE::THREADVINES,~U64{0},2)||
 span(static_cast<MODE>(32),0,1)||span(MODE::THREADVINES,0,0))return false;
 U32 word{};U64 address{};
 if(!encode31(1,word)||word!=0x80000001U||!decode31(word,address)||address!=1)return false;
 for(unsigned i=0;i<32;++i)if(decode31(word^(U32{1}<<i),address)||address!=1)return false;
 if(encode31(1ULL<<31,word)||word!=0x80000001U)return false;
 if(!admit(MODE::THREADVINES,0,RUNTIME_CAP,0)||
 admit(MODE::THREADVINES,0,RUNTIME_CAP,1)||
 admit(MODE::THREADVINES,0,1,RUNTIME_CAP+1))return false;
 MODE m=MODE::SHADERS;
 return resolve(0,m)&&m==DEFAULT_MODE&&!resolve(32,m)&&m==DEFAULT_MODE;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
