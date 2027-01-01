/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp"
namespace {
namespace M=SWE::BIOFIZZ::QUASTAR_TONAR_PROMIBARB_R02;
using W=M::W;using U=M::U;
constexpr W HI=9223372036854775807LL,LO=-HI-1LL;
constexpr U MAX=~0ULL;
static_assert(sizeof(W)==8&&sizeof(U)==8&&W(-1LL)<W(0LL));
static_assert(80LL<=HI/1000000LL);
// ITEM19 LAB-only author representation, not a production or wire API.
// Profile identity does not share the Wireless enum's namespace.
enum class Profile:U { morse=1ULL,nato=2ULL,combined=3ULL };
enum class Unit:U { mhz=1ULL,hz=2ULL };
struct Report {U cycle{},protocol{},source{};Profile profile{};Unit unit{};W raw{};};
struct Witness {Report original{};W label_hz{};bool available{},physical_verified{};};
constexpr bool equal19(const Report& a,const Report& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.source==b.source&&
 a.profile==b.profile&&a.unit==b.unit&&a.raw==b.raw;
}
constexpr bool equal19(const Witness& a,const Witness& b) noexcept {
 return equal19(a.original,b.original)&&a.label_hz==b.label_hz&&
 a.available==b.available&&a.physical_verified==b.physical_verified;
}
// Candidate metadata checker. No RF parameters, coding, or throughput output.
// Canonical input MHz only; Hz is derived notation, not an accepted input.
constexpr bool project19(const Report& in,Witness& out) noexcept {
 if(!in.cycle||!in.protocol||!in.source||in.unit!=Unit::mhz)return false;
 W expected=0LL;
 switch(in.profile){
 case Profile::morse:expected=20LL;break;
 case Profile::nato:expected=40LL;break;
 case Profile::combined:expected=80LL;break;
 default:return false;
 }
 if(in.raw!=expected)return false;
 out={in,in.raw*1000000LL,true,false};
 return true;
}
// Independent literal authority derived from inventory ITEM19.
struct Row {U id;W mhz,hz;};
constexpr Row rows[]={{1ULL,20LL,20000000LL},{2ULL,40LL,40000000LL},{3ULL,80LL,80000000LL}};
static_assert(rows[0].mhz+rows[1].mhz!=rows[2].mhz);
constexpr bool flags19() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::XP_SETTINGS_VERIFIED&&
 !M::T::KEYSVINLINE_NUMERIC_DEFINED&&!M::T::TONAR_NUMERIC_DEFINED;
}
constexpr Report base19(U id,W raw,Unit u,U pattern) noexcept {
 Report r{11ULL,12ULL,13ULL,static_cast<Profile>(id),u,raw};
 if(pattern==1ULL){r.cycle=MAX;r.protocol=MAX-1ULL;r.source=MAX-2ULL;}
 else if(pattern==2ULL){r.cycle=0ULL;}
 else if(pattern==3ULL){r.protocol=0ULL;}
 else if(pattern==4ULL){r.source=0ULL;}
 else if(pattern==5ULL){r.cycle=13ULL;r.protocol=13ULL;} // local namespaces only
 return r;
}
constexpr Witness seed19(U k) noexcept {
 if(!k)return {};
 if(k==1ULL)return {base19(3ULL,80LL,Unit::mhz,0ULL),80000000LL,true,false};
 return {base19(MAX,LO,Unit::hz,4ULL),HI,true,true}; // stale malformed sentinel
}
constexpr bool challenge19(const Report& r,U k,bool ok,W hz) noexcept {
 const auto original=r;const auto prior=seed19(k);auto out=prior;
 if(project19(r,out)!=ok||!equal19(r,original))return false;
 if(!ok)return equal19(out,prior);
 return equal19(out,Witness{r,hz,true,false});
}
static_assert(challenge19(base19(1ULL,20LL,Unit::mhz,0ULL),0ULL,true,20000000LL));
static_assert(challenge19(base19(2ULL,40LL,Unit::mhz,1ULL),2ULL,true,40000000LL));
static_assert(challenge19(base19(3ULL,80LL,Unit::mhz,5ULL),1ULL,true,80000000LL));
static_assert(challenge19(base19(3ULL,60LL,Unit::mhz,0ULL),1ULL,false,0LL));
static_assert(challenge19(base19(1ULL,20000000LL,Unit::hz,0ULL),2ULL,false,0LL));
static_assert(flags19());
bool matrix19() noexcept {
 constexpr U profiles[]={0ULL,1ULL,2ULL,3ULL,4ULL,5ULL,MAX};
 constexpr W values[]={LO,-1LL,0LL,19LL,20LL,21LL,39LL,40LL,41LL,60LL,79LL,80LL,81LL,
  20000000LL,40000000LL,80000000LL,HI};
 constexpr U units[]={0ULL,1ULL,2ULL,3ULL,MAX};
 U calls=0ULL,yes=0ULL,no=0ULL;
 for(U id:profiles)for(W raw:values)for(U unit:units)
 for(U pattern=0ULL;pattern<6ULL;++pattern)for(U k=0ULL;k<3ULL;++k){
  bool ok=false;W hz=0LL;
  if(unit==1ULL&&(pattern==0ULL||pattern==1ULL||pattern==5ULL))
   for(const auto row:rows)if(row.id==id&&row.mhz==raw){ok=true;hz=row.hz;}
  if(!challenge19(base19(id,raw,static_cast<Unit>(unit),pattern),k,ok,hz))return false;
  ++calls;if(ok)++yes;else ++no;
 }
 return calls==10710ULL&&yes==27ULL&&no==10683ULL;
}
// All ordered profile transitions, including identity, with an intervening
// mismatched value. Rejection retains the previous source and label.
bool sequence19() noexcept {
 U calls=0ULL;
 for(const auto first:rows)for(const auto second:rows){
  auto out=seed19(2ULL);
  const auto a=base19(first.id,first.mhz,Unit::mhz,0ULL);
  const auto b=base19(second.id,second.mhz,Unit::mhz,1ULL);
  if(!project19(a,out)||!equal19(out,Witness{a,first.hz,true,false}))return false;
  ++calls;
  auto bad=b;bad.raw=60LL;const auto prior=out;
  if(project19(bad,out)||!equal19(out,prior))return false;
  ++calls;
  if(!project19(b,out)||!equal19(out,Witness{b,second.hz,true,false}))return false;
  ++calls;
 }
 return calls==27ULL;
}
}
int main(){
 if(!flags19())return 1;
 if(!matrix19())return 2;
 if(!sequence19())return 3;
 return flags19()?0:4;
}
