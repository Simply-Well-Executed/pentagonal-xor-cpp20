// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOMIZZ_CAPO_VARIANCE.hpp"
// Pnueli, Siegel, Singerman, Translation Validation (TACAS 1998):
// https://dblp.org/rec/conf/tacas/PnueliSS98.html
// NIST measures of scale: https://itl.nist.gov/div898/handbook/eda/section3/eda356.htm
// Bounded output comparison is not a proof of universal program equivalence.
namespace GLONASS::BIOMIZZ_FACSIMILE {
namespace V=::GLONASS::BIOMIZZ_CAPO_VARIANCE;
namespace R=V::R;
using U=R::U;
enum class STATUS { EXACT, DIFFERENT, HOLD, UNDEFINED };
inline constexpr float VARIANCE_FLOOR=0.0F;
inline constexpr U MAX_BYTES=4096,MAX_OBSERVATIONS=4096;
struct OBJECT {U record{},scope{},route{};const unsigned char* bytes{};U size{};};
struct WITNESS {U original{},facsimile{},original_route{},facsimile_route{},scope{},different_bytes{},compared{};};
constexpr STATUS compare(const OBJECT& a,const OBJECT& b,WITNESS& out) noexcept {
 if(!a.record||!b.record||a.record==b.record||!a.scope||a.scope!=b.scope||
 !a.route||!b.route||(!a.bytes&&a.size)||(!b.bytes&&b.size))return STATUS::UNDEFINED;
 if(a.size>MAX_BYTES||b.size>MAX_BYTES)return STATUS::HOLD;
 U n=a.size<b.size?a.size:b.size;
 WITNESS w{a.record,b.record,a.route,b.route,a.scope,
 a.size>b.size?a.size-b.size:b.size-a.size,n};
 for(U i=0;i<n;++i)if(a.bytes[i]!=b.bytes[i])++w.different_bytes;
 out=w;return w.different_bytes?STATUS::DIFFERENT:STATUS::EXACT;
}
template<unsigned N>struct OBSERVED {R::RATIONAL<N> mean{},variance{};U count{};};
// Population variance of the supplied finite corpus, not inferred future
// timing variance. Canonical zero is 0/1. No epsilon or smoothing.
template<unsigned N>constexpr STATUS variance(const U* values,U count,OBSERVED<N>& out) noexcept {
 if(!values||!count)return STATUS::UNDEFINED;
 if(count>MAX_OBSERVATIONS)return STATUS::HOLD;
 OBSERVED<N> z{};z.count=count;
 bool identical=true;
 for(U i=1;i<count;++i)identical=identical&&(values[i]==values[0]);
 if(identical){
  if(R::make(false,values[0],1,z.mean)!=R::STATE::EXACT)return STATUS::HOLD;
  out=z;return STATUS::EXACT;
 }
 R::RATIONAL<N> sum{},x{},ss{};
 for(U i=0;i<count;++i){
  if(R::make(false,values[i],1,x)!=R::STATE::EXACT||R::sum(sum,x,sum)!=R::STATE::EXACT)return STATUS::HOLD;
 }
 if(!V::scaled(sum,1,count,z.mean))return STATUS::HOLD;
 for(U i=0;i<count;++i){
  if(R::make(false,values[i],1,x)!=R::STATE::EXACT||!V::square_add(x,z.mean,ss))return STATUS::HOLD;
 }
 if(!V::scaled(ss,1,count,z.variance))return STATUS::HOLD;
 out=z;return STATUS::EXACT;
}
constexpr bool regression() noexcept {
 bool ok=true;unsigned char a[]={0x55,0,0xff},b[]={0x55,0,0xff};
 OBJECT x{1,1,1,a,3},y{2,1,2,b,3};WITNESS w{};
 ok=ok&&compare(x,y,w)==STATUS::EXACT&&w.different_bytes==0&&w.original!=w.facsimile;
 b[1]=1;ok=ok&&compare(x,y,w)==STATUS::DIFFERENT&&w.different_bytes==1;
 y.size=2;ok=ok&&compare(x,y,w)==STATUS::DIFFERENT&&w.different_bytes==2;
 U same[]={18,18,18,18};OBSERVED<2> z{};
 ok=ok&&variance(same,4,z)==STATUS::EXACT&&R::zero(z.variance.numerator)&&
 R::cmp(z.variance.denominator,R::one<2>())==0;
 U varied[]={17,18,18,19};
 ok=ok&&variance(varied,4,z)==STATUS::EXACT&&::GLONASS::FLAWLESS::equal(z.variance,1,2);
 U tiny[]={0,0,0,1};
 ok=ok&&variance(tiny,4,z)==STATUS::EXACT&&::GLONASS::FLAWLESS::equal(z.variance,3,16);
 return ok;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
