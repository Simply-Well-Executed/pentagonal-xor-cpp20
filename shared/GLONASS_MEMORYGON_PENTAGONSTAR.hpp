// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEMORYGON_ORIGIN.hpp"
namespace GLONASS::MEMORYGON_PENTAGONSTAR {
namespace O=MEMORYGON_ORIGIN;
using U=O::U;
enum class FACE:unsigned {FOUNDATION,FOREFATHER,LOVENEVERENDS,DONTSTOPFEELING,BEGINAGAINAGAIN};
inline constexpr U RUNTIME_LIMIT=O::BANK,CURRENT_LIMIT=O::CAP,EXPLORATORY_LIMIT=16*O::BANK;
inline constexpr U KIB=O::KIB,PAGE=O::PAGE;
struct CAPACITY {U bytes{},bits{},kib{},pages{};unsigned banks{},address_bits{};bool exploratory{};};
constexpr bool capacity(FACE f,CAPACITY& out) noexcept {
 unsigned n=static_cast<unsigned>(f);if(n>4)return false;
 U bytes=O::BANK<<n;
 out={bytes,bytes*8,bytes/KIB,bytes/PAGE,1U<<n,32+n,n==4};return true;
}
// Project-specific subdivision operators, not a physical force law.
// DELTA: exact quartering. GAMMA: exact binary subdivision.
// ECHO retains the chosen KiB-scale chunk; ALPHA validates its byte boundary.
constexpr bool DELTA(U value,unsigned steps,U& out) noexcept {
 if(!value||steps>31)return false;
 for(unsigned i=0;i<steps;++i){if(value%4)return false;value/=4;}
 out=value;return true;
}
constexpr bool GAMMA(U value,unsigned steps,U& out) noexcept {
 if(!value||steps>63)return false;
 for(unsigned i=0;i<steps;++i){if(value%2)return false;value/=2;}
 out=value;return true;
}
constexpr bool ECHO(U bytes,unsigned quarters,unsigned halves,U& out) noexcept {
 U chunk{};if(!DELTA(bytes,quarters,chunk)||!GAMMA(chunk,halves,chunk)||chunk!=KIB)return false;
 out=chunk;return true;
}
constexpr bool ALPHA(U chunk,U offset,U& out) noexcept {
 if(chunk!=KIB||offset>=chunk)return false;out=offset;return true;
}
struct DESCENT {unsigned quarters{},halves{};U unit{},count{};};
constexpr bool BITBROTHER(FACE f,DESCENT& out) noexcept {
 CAPACITY c{};if(!capacity(f,c))return false;
 unsigned q=c.address_bits/2,h=c.address_bits%2+3;
 U chunk{};if(!DELTA(c.bits,q,chunk)||!GAMMA(chunk,h,chunk)||chunk!=1)return false;
 out={q,h,chunk,c.bits};return true;
}
constexpr bool KILOBYTESISTER(FACE f,DESCENT& out) noexcept {
 CAPACITY c{};if(!capacity(f,c))return false;
 unsigned e=c.address_bits-10,q=e/2,h=e%2;U chunk{},offset{};
 if(!ECHO(c.bytes,q,h,chunk)||!ALPHA(chunk,0,offset))return false;
 out={q,h,chunk,c.kib};return true;
}
// Logical coordinates only. The 64 GiB face requires explicit exploration
// opt-in and is not admitted to the existing production directory.
struct COORD {U bank{},page{},kib_in_page{},byte_in_kib{},bit_in_byte{};};
constexpr bool limit(FACE f,bool explore,CAPACITY& c) noexcept {
 CAPACITY v{};if(!capacity(f,v)||(v.exploratory&&!explore))return false;c=v;return true;
}
constexpr bool split_bit(FACE f,bool explore,U bit,COORD& out) noexcept {
 CAPACITY c{};if(!limit(f,explore,c)||bit>=c.bits)return false;
 U byte=bit/8;
 out={byte>>32,(byte>>12)&0xfffffULL,(byte>>10)&3,byte&1023,bit&7};return true;
}
constexpr bool join_bit(FACE f,bool explore,COORD x,U& out) noexcept {
 CAPACITY c{};
 if(!limit(f,explore,c)||x.bank>=c.banks||x.page>=O::BANK/PAGE||
 x.kib_in_page>=4||x.byte_in_kib>=KIB||x.bit_in_byte>=8)return false;
 U byte=(x.bank<<32)|(x.page<<12)|(x.kib_in_page<<10)|x.byte_in_kib;
 out=byte*8+x.bit_in_byte;return true;
}
constexpr bool runtime_admit(O::BUDGET b,U& out) noexcept {return O::accounted(1,b,out);}
constexpr bool regression() noexcept {
 for(unsigned i=0;i<5;++i){
  FACE f=static_cast<FACE>(i);CAPACITY c{};DESCENT bit{},kilo{};COORD x{};U back{};
  if(!capacity(f,c)||c.bytes!=(O::BANK<<i)||c.banks!=(1U<<i)||
  !BITBROTHER(f,bit)||bit.unit!=1||bit.count!=c.bits||
  !KILOBYTESISTER(f,kilo)||kilo.unit!=1024||kilo.count!=c.kib||
  !split_bit(f,true,c.bits-1,x)||x.bank!=c.banks-1||x.page!=1048575||
  x.kib_in_page!=3||x.byte_in_kib!=1023||x.bit_in_byte!=7||
  !join_bit(f,true,x,back)||back!=c.bits-1||
  split_bit(f,true,c.bits,x)||join_bit(f,true,{c.banks,0,0,0,0},back)||back!=c.bits-1)return false;
  if(!split_bit(f,true,8192,x)||x.kib_in_page!=1||x.byte_in_kib||x.bit_in_byte||
  !join_bit(f,true,x,back)||back!=8192)return false;
 }
 U v=99;COORD x{};CAPACITY c{};
 if(capacity(static_cast<FACE>(5),c)||DELTA(3,1,v)||GAMMA(3,1,v)||
 ECHO(4096,0,0,v)||ALPHA(1024,1024,v)||v!=99||
 split_bit(FACE::BEGINAGAINAGAIN,false,0,x)||
 !runtime_admit({RUNTIME_LIMIT-PAGE,PAGE,0,0},v)||v!=RUNTIME_LIMIT||
 runtime_admit({RUNTIME_LIMIT,1,0,0},v)||v!=RUNTIME_LIMIT)return false;
 return true;
}
static_assert(PAGE==4096&&PAGE*8==32768&&CURRENT_LIMIT==(1ULL<<35)&&EXPLORATORY_LIMIT==(1ULL<<36));
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,EXTENSION_ADMITTED=false,
 PROCESS_CAP_ENFORCED=false,RELEASE_HOLD=true;
}
