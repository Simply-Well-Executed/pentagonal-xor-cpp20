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
constexpr U MAX=~0ULL,MIN_MAG=9223372036854775808ULL;
static_assert(sizeof(W)==8&&sizeof(U)==8&&W(-1LL)<W(0LL));
static_assert(MIN_MAG==U(HI)+1ULL);
// Test-local signed scalar witness; not a Qubyte width, packing or geometry API.
enum class Kind:U { missing=0ULL,upper=1ULL,lower=2ULL,centrix=3ULL,norp_null=4ULL };
struct Report {U cycle{},protocol{},reference_source{},observation_source{};Kind kind{};W q{};};
struct Witness {
 Report original{};U magnitude{};bool numeric_available{};
 Kind reflected_kind{};W reflected_q{};bool reflection_available{};
};
constexpr bool eq23(const Report& a,const Report& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.reference_source==b.reference_source&&
 a.observation_source==b.observation_source&&a.kind==b.kind&&a.q==b.q;
}
constexpr bool eq23(const Witness& a,const Witness& b) noexcept {
 return eq23(a.original,b.original)&&a.magnitude==b.magnitude&&
 a.numeric_available==b.numeric_available&&a.reflected_kind==b.reflected_kind&&
 a.reflected_q==b.reflected_q&&a.reflection_available==b.reflection_available;
}
// Preserve signed original. Conversion only after making a nonnegative
// signed quantity. q+1 is safe for negative q, including LO.
constexpr U magnitude23(W q) noexcept {
 return q<0LL?U(-(q+1LL))+1ULL:U(q);
}
constexpr bool project23(const Report& in,Witness& out) noexcept {
 if(!in.cycle||!in.protocol||!in.reference_source||!in.observation_source||
    in.reference_source==in.observation_source)return false;
 switch(in.kind){
 case Kind::upper:if(in.q<=0LL)return false;break;
 case Kind::lower:if(in.q>=0LL)return false;break;
 case Kind::centrix:case Kind::norp_null:if(in.q!=0LL)return false;break;
 default:return false;
 }
 Witness w{};w.original=in;
 if(in.kind!=Kind::norp_null){
  w.numeric_available=true;w.magnitude=magnitude23(in.q);
  if(in.q!=LO){
   w.reflection_available=true;w.reflected_q=-in.q;
   w.reflected_kind=in.kind==Kind::upper?Kind::lower:
    in.kind==Kind::lower?Kind::upper:Kind::centrix;
  }
 }
 // Unavailable reflection is a tagged absence, not zero reflection.
 out=w;return true;
}
constexpr Report base23(Kind kind,W q,U p) noexcept {
 Report r{11ULL,12ULL,13ULL,14ULL,kind,q};
 if(p==1ULL){r.cycle=MAX;r.protocol=MAX-1ULL;r.reference_source=MAX-2ULL;r.observation_source=MAX-3ULL;}
 else if(p==2ULL){r.cycle=r.reference_source;r.protocol=r.observation_source;}
 else if(p==3ULL)r.cycle=0ULL;
 else if(p==4ULL)r.protocol=0ULL;
 else if(p==5ULL)r.reference_source=0ULL;
 else if(p==6ULL)r.observation_source=0ULL;
 else if(p==7ULL)r.observation_source=r.reference_source;
 return r;
}
constexpr Witness seed23(U k) noexcept {
 if(!k)return {};
 if(k==1ULL)return {base23(Kind::upper,7LL,1ULL),7ULL,true,Kind::lower,-7LL,true};
 return {base23(static_cast<Kind>(MAX),LO,5ULL),MAX,true,Kind::norp_null,HI,true};
}
// Independent literal oracle: special-case minimum instead of q+1 trick.
// Only the valid cases enter this oracle.
constexpr Witness oracle23(const Report& r) noexcept {
 if(r.kind==Kind::norp_null)return {r,0ULL,false,Kind::missing,0LL,false};
 if(r.q==LO)return {r,MIN_MAG,true,Kind::missing,0LL,false};
 if(r.q==0LL)return {r,0ULL,true,Kind::centrix,0LL,true};
 if(r.q>0LL)return {r,U(r.q),true,Kind::lower,-r.q,true};
 return {r,U(-r.q),true,Kind::upper,-r.q,true};
}
constexpr bool challenge23(const Report& r,U k,bool ok) noexcept {
 const auto original=r;const auto prior=seed23(k);auto out=prior;
 if(project23(r,out)!=ok||!eq23(r,original))return false;
 return ok?eq23(out,oracle23(r)):eq23(out,prior);
}
constexpr bool flags23() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED&&!M::T::HEXIBITE_WIDTH_DEFINED;
}
static_assert(challenge23(base23(Kind::lower,LO,0ULL),2ULL,true));
static_assert(challenge23(base23(Kind::upper,HI,1ULL),0ULL,true));
static_assert(challenge23(base23(Kind::centrix,0LL,2ULL),1ULL,true));
static_assert(challenge23(base23(Kind::norp_null,0LL,2ULL),1ULL,true));
static_assert(challenge23(base23(Kind::lower,0LL,0ULL),2ULL,false));
static_assert(flags23());
constexpr W values[]={LO,LO+1LL,LO+2LL,-4294967296LL,-2147483649LL,-2147483648LL,
 -32LL,-1LL,0LL,1LL,32LL,2147483647LL,2147483648LL,4294967296LL,HI-1LL,HI};
bool matrix23() noexcept {
 constexpr U tags[]={0ULL,1ULL,2ULL,3ULL,4ULL,5ULL,4294967297ULL,MAX};
 U calls=0ULL,yes=0ULL,no=0ULL,numeric=0ULL,reflect=0ULL,nulls=0ULL,min=0ULL;
 for(U tag:tags)for(W q:values)for(U p=0ULL;p<8ULL;++p)for(U k=0ULL;k<3ULL;++k){
  const bool ok=p<3ULL&&((tag==1ULL&&q>0LL)||(tag==2ULL&&q<0LL)||
   ((tag==3ULL||tag==4ULL)&&q==0LL));
  const auto r=base23(static_cast<Kind>(tag),q,p);
  if(!challenge23(r,k,ok))return false;
  ++calls;
  if(ok){++yes;if(tag==4ULL)++nulls;else {++numeric;if(q==LO)++min;else ++reflect;}}
  else ++no;
 }
 return calls==3072ULL&&yes==153ULL&&no==2919ULL&&numeric==144ULL&&
 reflect==135ULL&&nulls==9ULL&&min==9ULL;
}
// Reflect the scalar twice when representable; generated records are
// derived candidates on the same provenance, never new observations.
bool roundtrip23() noexcept {
 U calls=0ULL,roundtrips=0ULL;
 for(W q:values)for(U p=0ULL;p<3ULL;++p){
  const auto r=base23(q<0LL?Kind::lower:q>0LL?Kind::upper:Kind::centrix,q,p);
  auto w=seed23(2ULL);
  if(!project23(r,w)||!eq23(w,oracle23(r)))return false;++calls;
  if(q==LO){if(w.reflection_available||w.magnitude!=MIN_MAG)return false;continue;}
  if(!w.reflection_available)return false;
  auto reflected=r;reflected.kind=w.reflected_kind;reflected.q=w.reflected_q;
  Witness second{};
  if(!project23(reflected,second)||!eq23(second,oracle23(reflected)))return false;++calls;
  if(!second.reflection_available||second.reflected_kind!=r.kind||
     second.reflected_q!=r.q||second.magnitude!=w.magnitude)return false;
  auto restored=reflected;restored.kind=second.reflected_kind;restored.q=second.reflected_q;
  if(!eq23(restored,r))return false;++roundtrips;
 }
 return calls==93ULL&&roundtrips==45ULL;
}
// Explicit valid zero -> rejected malformed -> NORP NULL -> MIN -> valid upper.
// Witness availability must be reset on successful nonnumeric replacement.
bool sequence23() noexcept {
 U calls=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U k=0ULL;k<3ULL;++k){
  auto w=seed23(k);const auto zero=base23(Kind::centrix,0LL,p);
  if(!project23(zero,w)||!eq23(w,oracle23(zero)))return false;++calls;
  auto bad=zero;bad.kind=Kind::norp_null;bad.q=1LL;const auto prior=w;
  if(project23(bad,w)||!eq23(w,prior))return false;++calls;
  const auto null=base23(Kind::norp_null,0LL,p);
  if(!project23(null,w)||!eq23(w,oracle23(null)))return false;++calls;
  const auto minimum=base23(Kind::lower,LO,p);
  if(!project23(minimum,w)||!eq23(w,oracle23(minimum)))return false;++calls;
  const auto upper=base23(Kind::upper,HI,p);
  if(!project23(upper,w)||!eq23(w,oracle23(upper)))return false;++calls;
 }
 return calls==45ULL;
}
}
int main(){
 if(!flags23())return 1;
 if(!matrix23())return 2;
 if(!roundtrip23())return 3;
 if(!sequence23())return 4;
 return flags23()?0:5;
}
