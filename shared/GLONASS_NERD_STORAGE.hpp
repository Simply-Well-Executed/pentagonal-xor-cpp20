// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEMORYGON_TETRIS.hpp"
namespace GLONASS::NERD_STORAGE {
namespace T=MEMORYGON_TETRIS;
using U=T::U;
inline constexpr bool NATIVE_QUALIFIED=false,MEASURED=false,RELEASE_HOLD=true;
struct RATIO {U numerator{},denominator{};};
constexpr U gcd(U a,U b) noexcept {while(b){U r=a%b;a=b;b=r;}return a;}
constexpr bool ratio(U n,U d,RATIO& out) noexcept {
 if(!d)return false;
 const U g=gcd(n,d);out={n/g,d/g};return true;
}
// Uniform-phase hypothetical rotation model, not measured device latency.
constexpr bool rotational(unsigned rpm,RATIO& period,RATIO& mean) noexcept {
 if(!rpm||&period==&mean)return false;
 RATIO p{},m{};if(!ratio(60,rpm,p)||!ratio(30,rpm,m))return false;
 period=p;mean=m;return true;
}
// Explicit SSD profile; only the rotational term is zero.
constexpr RATIO solid_state_rotation() noexcept {return {0,1};}
enum class RESIDENCY:unsigned {UNKNOWN,RESIDENT,SOFT_FAULT,HARD_FAULT};
enum class IO:unsigned {UNKNOWN,NONE_OBSERVED,FILE_READ,FILE_WRITE,FILE_READ_WRITE};
struct OBSERVATION {
 U source{},clock{},begin{},end{},frequency{},bytes{};
 RESIDENCY residency{};IO file_io{};
};
// Residency/fault evidence and file I/O are independent dimensions.
// A label is not a measured trace; UNKNOWN cannot qualify.
constexpr bool valid(OBSERVATION o) noexcept {
 return o.source&&o.clock&&o.frequency&&o.end>o.begin&&o.bytes&&
 unsigned(o.residency)>=1&&unsigned(o.residency)<=3&&
 unsigned(o.file_io)>=1&&unsigned(o.file_io)<=4;
}
struct RATE_FACTORS {U bytes{},frequency{},ticks{};};
constexpr bool rate(OBSERVATION o,RATE_FACTORS& out) noexcept {
 if(!valid(o))return false;
 out={o.bytes,o.frequency,o.end-o.begin};return true;
}
// Identical payload identities and clock are caller contracts; no speed claim.
constexpr bool paired(OBSERVATION a,OBSERVATION b,RATIO& out) noexcept {
 if(!valid(a)||!valid(b)||a.source!=b.source||a.clock!=b.clock||
 a.frequency!=b.frequency||a.bytes!=b.bytes||a.residency!=b.residency||
 a.file_io!=b.file_io)return false;
 return ratio(a.end-a.begin,b.end-b.begin,out);
}
// Page placement only within a bank; byte offsets and canonical page remain separate.
constexpr bool place(U page,unsigned alpha,U& out) noexcept {
 if(page>=1048576)return false;
 unsigned slot{};
 if(!T::ycombo({T::VERSION,alpha,unsigned((page/256)%256),unsigned(page%256),T::OP::STAGGER},slot))return false;
 out=(page/256)*256+slot;return true;
}
constexpr bool unplace(U placed,unsigned alpha,U& out) noexcept {
 if(placed>=1048576)return false;
 unsigned sector{};
 if(!T::ycombo({T::VERSION,alpha,unsigned((placed/256)%256),unsigned(placed%256),T::OP::UNSTAGGER},sector))return false;
 out=(placed/256)*256+sector;return true;
}
constexpr bool regression() noexcept {
 RATIO p{},m{},s{99,99};U x=99,y{};
 if(!rotational(4200,p,m)||p.numerator!=1||p.denominator!=70||m.numerator!=1||m.denominator!=140||
 !rotational(5400,p,m)||m.denominator!=180||!rotational(7200,p,m)||m.denominator!=240||
 !rotational(10000,p,m)||m.numerator!=3||m.denominator!=1000||
 rotational(0,p,m)||rotational(4200,p,p)||solid_state_rotation().numerator)return false;
 const U pages[]={0,255,256,257,65535,65536,1048575};
 for(U page:pages){if(!place(page,0,x)||x!=page||!place(page,1,x)||!unplace(x,1,y)||y!=page)return false;}
 x=99;if(place(1048576,1,x)||place(0,256,x)||unplace(1048576,1,x)||x!=99)return false;
 OBSERVATION a{1,2,10,130,1000,4096,RESIDENCY::RESIDENT,IO::NONE_OBSERVED};
 auto b=a;b.end=90;RATE_FACTORS f{};
 if(!rate(a,f)||f.bytes!=4096||f.ticks!=120||!paired(a,b,s)||s.numerator!=3||s.denominator!=2)return false;
 b.residency=RESIDENCY::HARD_FAULT;if(paired(a,b,s))return false;
 b=a;b.file_io=IO::UNKNOWN;if(valid(b)||rate(b,f))return false;
 b=a;b.clock=3;if(paired(a,b,s))return false;
 return true;
}
static_assert(regression());
}
