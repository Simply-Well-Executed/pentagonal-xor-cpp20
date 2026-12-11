// SPDX-License-Identifier: 0BSD
#pragma once
#include "RULER.hpp"
namespace SWE::physical_sciences::BANDING {
using U=REDUX::U;
using Q=REDUX::Ratio;
namespace R=RULER;
enum class STATE { HOLD, BELOW, WITHIN, ABOVE, INVALID };
constexpr bool valid(Q q) noexcept {return q.status==REDUX::Status::ok&&q.denominator&&(!q.negative||q.numerator);}
 // Continued fraction comparison: no cross-product overflow.
constexpr int magnitude(U a,U b,U c,U d) noexcept {
 int sign=1;
 for(;;){
  U x=a/b,y=c/d;
  if(x!=y)return x<y?-sign:sign;
  U r=a%b,s=c%d;
  if(!r||!s)return r==s?0:!r?-sign:sign;
  a=b;b=r;c=d;d=s;sign=-sign;
 }
}
constexpr int compare(Q a,Q b) noexcept {
 if(!valid(a)||!valid(b))return 2;
 if(a.negative!=b.negative)return a.negative?-1:1;
 int n=magnitude(a.numerator,a.denominator,b.numerator,b.denominator);
 return a.negative?-n:n;
}
struct BAND {Q lower{},upper{};U reference{},protocol{},quantity{};};
struct RECEIPT {R::VALUE observed{};BAND band{};U quantity{};STATE state=STATE::HOLD;};
constexpr RECEIPT classify(R::VALUE v,BAND b,U quantity) noexcept {
 RECEIPT r{v,b,quantity};
 if(!R::VALID(v)||!b.reference||!b.protocol||!b.quantity||!quantity)return r;
 if(v.protocol_id!=b.protocol||quantity!=b.quantity||
 compare(b.lower,b.upper)>0){r.state=STATE::INVALID;return r;}
 int l=compare(v.exact,b.lower),h=compare(v.exact,b.upper);
 if(l==2||h==2){r.state=STATE::INVALID;return r;}
 r.state=l<0?STATE::BELOW:h>0?STATE::ABOVE:STATE::WITHIN;return r;
}
constexpr RECEIPT radial(Q ratio,U source,U protocol) noexcept {
 R::VALUE v{ratio,R::UNIT::RATIO,{},R::KIND::CALCULATED,source,protocol,0,0};
 return classify(v,{REDUX::fraction(1,1),REDUX::fraction(1,1),source,protocol,1},1);
}
static_assert(compare(REDUX::fraction(~U(0),~U(0)-1),REDUX::fraction(1,1))==1);
static_assert(radial(REDUX::fraction(9,10),1,1).state==STATE::BELOW);
static_assert(radial(REDUX::fraction(1,1),1,1).state==STATE::WITHIN);
static_assert(radial(REDUX::fraction(11,10),1,1).state==STATE::ABOVE);
}
