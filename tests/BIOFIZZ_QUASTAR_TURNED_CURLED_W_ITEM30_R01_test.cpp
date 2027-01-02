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
using U=M::U;
static_assert(sizeof(U)==8);
constexpr U MAX=~0ULL,W_LITERAL=0x57ULL;
// One code point of documentary notation, not a confirmed coefficient identity.
// No coefficient value, formula, unit assignment or computation exists here.
enum class Basis:U { inventory=1ULL,unconfirmed=2ULL };
enum class Word:U { unspecified=0ULL,turned=1ULL,curled=2ULL };
enum class Comparison:U { none=0ULL,turn_angle=1ULL,curvature=2ULL,torsion=3ULL,
 winding_count=4ULL,electric_current=5ULL,power=6ULL,angular_frequency=7ULL };
enum class Dimension:U { unknown=0ULL,dimensionless=1ULL,inverse_length=2ULL,
 current=3ULL,power=4ULL,inverse_time=5ULL };
enum class Notation:U { absent=0ULL,inventory_literal=1ULL,unconfirmed_missing=2ULL,
 unconfirmed_scalar=3ULL };
struct Report {U cycle{},protocol{},notation_source{},comparison_source{},scalar{};
 Basis basis{};Word word{};Comparison comparison{};};
struct Witness {
 Report original{};Notation notation{};Dimension comparison_dimension{};
 bool coefficient_symbol_confirmed{},coefficient_dimension_confirmed{},
 coefficient_value_available{},formula_available{},mechanism_verified{};
};
constexpr bool eq30(const Report& a,const Report& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.notation_source==b.notation_source&&
 a.comparison_source==b.comparison_source&&a.scalar==b.scalar&&a.basis==b.basis&&
 a.word==b.word&&a.comparison==b.comparison;
}
constexpr bool eq30(const Witness& a,const Witness& b) noexcept {
 return eq30(a.original,b.original)&&a.notation==b.notation&&
 a.comparison_dimension==b.comparison_dimension&&
 a.coefficient_symbol_confirmed==b.coefficient_symbol_confirmed&&
 a.coefficient_dimension_confirmed==b.coefficient_dimension_confirmed&&
 a.coefficient_value_available==b.coefficient_value_available&&
 a.formula_available==b.formula_available&&a.mechanism_verified==b.mechanism_verified;
}
constexpr bool scalar30(U c) noexcept {
 return c<=0x10ffffULL&&(c<0xd800ULL||c>0xdfffULL);
}
constexpr bool project30(const Report& r,Witness& out) noexcept {
 if(!r.cycle||!r.protocol||!r.notation_source||!r.comparison_source||
 r.notation_source==r.comparison_source||static_cast<U>(r.word)>2ULL||
 static_cast<U>(r.comparison)>7ULL)return false;
 Witness w{};w.original=r;
 if(r.basis==Basis::inventory){
  if(r.scalar!=W_LITERAL)return false;
  w.notation=Notation::inventory_literal;
 }else if(r.basis==Basis::unconfirmed){
  if(!scalar30(r.scalar))return false;
  w.notation=r.scalar?Notation::unconfirmed_scalar:Notation::unconfirmed_missing;
 }else return false;
 // Dimensions describe ONLY the comparison quantity, never the unresolved W.
 switch(r.comparison){
 case Comparison::none:break;
 case Comparison::turn_angle:case Comparison::winding_count:
  w.comparison_dimension=Dimension::dimensionless;break;
 case Comparison::curvature:case Comparison::torsion:
  w.comparison_dimension=Dimension::inverse_length;break;
 case Comparison::electric_current:w.comparison_dimension=Dimension::current;break;
 case Comparison::power:w.comparison_dimension=Dimension::power;break;
 case Comparison::angular_frequency:w.comparison_dimension=Dimension::inverse_time;break;
 }
 out=w;return true;
}
constexpr Report base30(U cp,U b,U t,U c,U p) noexcept {
 Report r{11ULL,12ULL,13ULL,14ULL,cp,static_cast<Basis>(b),
 static_cast<Word>(t),static_cast<Comparison>(c)};
 if(p==1ULL){r.cycle=MAX;r.protocol=MAX-1ULL;r.notation_source=MAX-2ULL;r.comparison_source=MAX-3ULL;}
 else if(p==2ULL){r.cycle=r.notation_source;r.protocol=r.comparison_source;}
 else if(p==3ULL)r.cycle=0ULL;
 else if(p==4ULL)r.protocol=0ULL;
 else if(p==5ULL)r.notation_source=0ULL;
 else if(p==6ULL)r.comparison_source=0ULL;
 else if(p==7ULL)r.comparison_source=r.notation_source;
 return r;
}
constexpr Witness seed30(U k) noexcept {
 if(!k)return {};
 if(k==1ULL)return {base30(0x57ULL,1ULL,1ULL,2ULL,0ULL),Notation::inventory_literal,
 Dimension::inverse_length,false,false,false,false,false};
 return {base30(MAX,MAX,MAX,MAX,5ULL),Notation::inventory_literal,
 Dimension::power,true,true,true,true,true};
}
// Literal comparison table, independently enumerated; never interprets W.
constexpr Dimension dimensions[]={Dimension::unknown,Dimension::dimensionless,
 Dimension::inverse_length,Dimension::inverse_length,Dimension::dimensionless,
 Dimension::current,Dimension::power,Dimension::inverse_time};
constexpr Witness oracle30(const Report& r) noexcept {
 return {r,r.basis==Basis::inventory?Notation::inventory_literal:
 r.scalar?Notation::unconfirmed_scalar:Notation::unconfirmed_missing,
 dimensions[static_cast<U>(r.comparison)],false,false,false,false,false};
}
constexpr bool challenge30(const Report& r,U k,bool ok) noexcept {
 const auto original=r;const auto prior=seed30(k);auto w=prior;
 if(project30(r,w)!=ok||!eq30(r,original))return false;
 return ok?eq30(w,oracle30(r)):eq30(w,prior);
}
constexpr bool flags30() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED;
}
static_assert(flags30());
static_assert(challenge30(base30(0x57ULL,1ULL,2ULL,7ULL,0ULL),2ULL,true));
static_assert(challenge30(base30(0x3c9ULL,1ULL,2ULL,7ULL,0ULL),2ULL,false));
static_assert(challenge30(base30(0x3c9ULL,2ULL,2ULL,7ULL,0ULL),2ULL,true));
static_assert(challenge30(base30(0ULL,2ULL,0ULL,0ULL,0ULL),2ULL,true));
static_assert(challenge30(base30(0xd800ULL,2ULL,0ULL,0ULL,0ULL),2ULL,false));
struct ScalarCase {U cp;bool valid;};
constexpr ScalarCase symbols[]={
 {0ULL,true},{0x57ULL,true},{0x77ULL,true},{0x3a9ULL,true},{0x3c9ULL,true},
 {0x2126ULL,true},{0xff37ULL,true},{0x1d416ULL,true},{0xd7ffULL,true},
 {0xd800ULL,false},{0xdfffULL,false},{0xe000ULL,true},{0x10ffffULL,true},
 {0x110000ULL,false},{MAX,false}
};
bool matrix30() noexcept {
 constexpr U bases[]={0ULL,1ULL,2ULL,3ULL,MAX};
 constexpr U words[]={0ULL,1ULL,2ULL,3ULL,4ULL,MAX};
 constexpr U comparisons[]={0ULL,1ULL,2ULL,3ULL,4ULL,5ULL,6ULL,7ULL,8ULL,MAX};
 U calls=0ULL,yes=0ULL,inventory=0ULL,missing=0ULL,reported=0ULL;
 for(const auto sc:symbols)for(U b:bases)for(U t:words)for(U c:comparisons)
 for(U p=0ULL;p<8ULL;++p)for(U k=0ULL;k<3ULL;++k){
  const bool ok=p<3ULL&&t<3ULL&&c<8ULL&&
   ((b==1ULL&&sc.cp==0x57ULL)||(b==2ULL&&sc.valid));
  const auto r=base30(sc.cp,b,t,c,p);
  if(!challenge30(r,k,ok))return false;++calls;
  if(ok){++yes;if(b==1ULL)++inventory;else if(!sc.cp)++missing;else ++reported;}
 }
 return calls==108000ULL&&yes==2592ULL&&inventory==216ULL&&
 missing==216ULL&&reported==2160ULL;
}
// Change the comparison while retaining exact notation and word. Matching
// dimensions do not equate curvature and torsion, angle and winding count,
// or the W symbol with any of those quantities.
bool independence30() noexcept {
 U calls=0ULL;
 for(U b=1ULL;b<=2ULL;++b)for(U t=0ULL;t<3ULL;++t)for(U p=0ULL;p<3ULL;++p){
  auto w=seed30(2ULL);
  for(U c=0ULL;c<8ULL;++c){
   const auto r=base30(0x57ULL,b,t,c,p);
   if(!project30(r,w)||!eq30(w,oracle30(r)))return false;++calls;
  }
 }
 return calls==144ULL;
}
bool transitions30() noexcept {
 U calls=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U k=0ULL;k<3ULL;++k){
  auto w=seed30(k);const auto literal=base30(0x57ULL,1ULL,1ULL,0ULL,p);
  if(!project30(literal,w)||!eq30(w,oracle30(literal)))return false;++calls;
  const auto prior=w;auto bad=literal;bad.scalar=0x3c9ULL;
  if(project30(bad,w)||!eq30(w,prior))return false;++calls;
  const auto alt=base30(0x3c9ULL,2ULL,2ULL,7ULL,p);
  if(!project30(alt,w)||!eq30(w,oracle30(alt)))return false;++calls;
  const auto unknown=base30(0ULL,2ULL,0ULL,0ULL,p);
  if(!project30(unknown,w)||!eq30(w,oracle30(unknown)))return false;++calls;
  auto invalid=unknown;invalid.scalar=0xdfffULL;const auto held=w;
  if(project30(invalid,w)||!eq30(w,held))return false;++calls;
  if(!project30(literal,w)||!eq30(w,prior))return false;++calls;
 }
 return calls==54ULL;
}
}
int main(){
 if(!flags30())return 1;
 if(!matrix30())return 2;
 if(!independence30())return 3;
 if(!transitions30())return 4;
 return flags30()?0:5;
}
