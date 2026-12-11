// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::economics::INFINITI_RATIONAL {
using U=unsigned long long;
using W=unsigned int;
static_assert(sizeof(W)==4&&sizeof(U)==8);
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
enum class STATE { EXACT,LIMIT,HOLD,UNDEFINED };
enum class KIND { FINITE,NEGATIVE_INFINITY,POSITIVE_INFINITY };
// Capacity is a caller-selected template parameter, not an economic bound.
// No allocations, standard library, floating point or machine signed overflow.
template<unsigned N> struct NAT {
 static_assert(N>0&&N<=0x07ffffffU);
 W limb[N]{};
};
template<unsigned N> constexpr NAT<N> one() noexcept {
 NAT<N> a{};a.limb[0]=1;return a;
}
template<unsigned N> constexpr bool import(U v,NAT<N>& out) noexcept {
 if constexpr(N==1)if(v>>32)return false;
 NAT<N> a{};a.limb[0]=static_cast<W>(v);
 if constexpr(N>1)a.limb[1]=static_cast<W>(v>>32);
 out=a;return true;
}
template<unsigned N> constexpr bool zero(const NAT<N>& a) noexcept {
 for(unsigned i=0;i<N;++i)if(a.limb[i])return false;return true;
}
template<unsigned N> constexpr int cmp(const NAT<N>& a,const NAT<N>& b) noexcept {
 for(unsigned i=N;i>0;--i)if(a.limb[i-1]!=b.limb[i-1])
  return a.limb[i-1]<b.limb[i-1]?-1:1;
 return 0;
}
template<unsigned N> constexpr bool add(const NAT<N>& a,const NAT<N>& b,NAT<N>& out) noexcept {
 NAT<N> r{};U carry=0;
 for(unsigned i=0;i<N;++i){U v=U(a.limb[i])+b.limb[i]+carry;r.limb[i]=static_cast<W>(v);carry=v>>32;}
 if(carry)return false;out=r;return true;
}
template<unsigned N> constexpr bool sub(const NAT<N>& a,const NAT<N>& b,NAT<N>& out) noexcept {
 if(cmp(a,b)<0)return false;
 NAT<N> r{};U borrow=0;
 for(unsigned i=0;i<N;++i){U v=U(b.limb[i])+borrow;U x=a.limb[i];
  r.limb[i]=static_cast<W>(x-v);borrow=x<v;}
 out=r;return true;
}
template<unsigned N> constexpr bool mul(const NAT<N>& a,const NAT<N>& b,NAT<N>& out) noexcept {
 NAT<N> r{};
 for(unsigned i=0;i<N;++i){
  if(!a.limb[i])continue;U carry=0;
  for(unsigned j=0;j<N-i;++j){
   U v=U(a.limb[i])*b.limb[j]+r.limb[i+j]+carry;
   r.limb[i+j]=static_cast<W>(v);carry=v>>32;
  }
  if(carry)return false;
  for(unsigned j=N-i;j<N;++j)if(b.limb[j])return false;
 }
 out=r;return true;
}
template<unsigned N> constexpr bool shl(const NAT<N>& a,NAT<N>& out) noexcept {
 if(a.limb[N-1]&0x80000000U)return false;
 NAT<N> r{};W carry=0;
 for(unsigned i=0;i<N;++i){r.limb[i]=(a.limb[i]<<1)|carry;carry=a.limb[i]>>31;}
 out=r;return true;
}
template<unsigned N> constexpr NAT<N> shr(const NAT<N>& a) noexcept {
 NAT<N> r{};W carry=0;
 for(unsigned i=N;i>0;--i){r.limb[i-1]=(a.limb[i-1]>>1)|carry;carry=a.limb[i-1]<<31;}
 return r;
}
// Shift divisor without overflowing; quotient and remainder committed together.
template<unsigned N> constexpr bool divmod(const NAT<N>& a,const NAT<N>& b,NAT<N>& q,NAT<N>& rem) noexcept {
 if(zero(b)||&q==&rem)return false;
 NAT<N> r=a,t=b,k{};unsigned shift=0;
 if(cmp(r,t)>=0){
  NAT<N> next{};
  while(shl(t,next)&&cmp(next,r)<=0){t=next;++shift;}
  for(;;){
   if(cmp(r,t)>=0){if(!sub(r,t,r))return false;k.limb[shift/32]|=W(1)<<(shift%32);}
   if(!shift)break;--shift;t=shr(t);
  }
 }
 q=k;rem=r;return true;
}
template<unsigned N> constexpr NAT<N> gcd(NAT<N> a,NAT<N> b) noexcept {
 while(!zero(b)){NAT<N> q{},r{};if(!divmod(a,b,q,r))return {};a=b;b=r;}return a;
}
template<unsigned N> struct RATIONAL {
 KIND kind{KIND::FINITE};bool negative{};NAT<N> numerator{};NAT<N> denominator=one<N>();
};
template<unsigned N> constexpr bool valid(const RATIONAL<N>& x) noexcept {
 if(x.kind==KIND::FINITE)return !zero(x.denominator)&&(!zero(x.numerator)||!x.negative);
 if(x.kind!=KIND::NEGATIVE_INFINITY&&x.kind!=KIND::POSITIVE_INFINITY)return false;
 return !x.negative&&zero(x.numerator)&&cmp(x.denominator,one<N>())==0;
}
template<unsigned N> constexpr bool negative(const RATIONAL<N>& x) noexcept {
 return x.kind==KIND::NEGATIVE_INFINITY||(x.kind==KIND::FINITE&&x.negative);
}
template<unsigned N> constexpr RATIONAL<N> infinity(bool neg) noexcept {
 RATIONAL<N> r{};r.kind=neg?KIND::NEGATIVE_INFINITY:KIND::POSITIVE_INFINITY;return r;
}
template<unsigned N> constexpr STATE normalize(RATIONAL<N>& x) noexcept {
 if(!valid(x))return STATE::UNDEFINED;
 if(x.kind!=KIND::FINITE)return STATE::LIMIT;
 if(zero(x.numerator)){x={};return STATE::EXACT;}
 auto g=gcd(x.numerator,x.denominator);NAT<N> n{},d{},r{};
 if(!divmod(x.numerator,g,n,r)||!zero(r)||!divmod(x.denominator,g,d,r)||!zero(r))return STATE::HOLD;
 x.numerator=n;x.denominator=d;return STATE::EXACT;
}
template<unsigned N> constexpr STATE make(bool neg,U n,U d,RATIONAL<N>& out) noexcept {
 if(!d)return STATE::UNDEFINED;RATIONAL<N> r{};
 if(!import(n,r.numerator)||!import(d,r.denominator))return STATE::HOLD;
 r.negative=neg&&n!=0;auto s=normalize(r);if(s==STATE::EXACT)out=r;return s;
}
template<unsigned N> constexpr RATIONAL<N> negate(RATIONAL<N> x) noexcept {
 if(x.kind==KIND::NEGATIVE_INFINITY)return infinity<N>(false);
 if(x.kind==KIND::POSITIVE_INFINITY)return infinity<N>(true);
 if(!zero(x.numerator))x.negative=!x.negative;return x;
}
template<unsigned N> constexpr STATE sum(const RATIONAL<N>& a,const RATIONAL<N>& b,RATIONAL<N>& out) noexcept {
 if(!valid(a)||!valid(b))return STATE::UNDEFINED;
 if(a.kind!=KIND::FINITE||b.kind!=KIND::FINITE){
  if(a.kind!=KIND::FINITE&&b.kind!=KIND::FINITE&&a.kind!=b.kind)return STATE::UNDEFINED;
  out=a.kind!=KIND::FINITE?a:b;return STATE::LIMIT;
 }
 RATIONAL<N> r{};NAT<N> x{},y{},g=gcd(a.denominator,b.denominator),ad{},bd{},rem{};
 if(!divmod(a.denominator,g,ad,rem)||!zero(rem)||!divmod(b.denominator,g,bd,rem)||!zero(rem)||
 !mul(a.numerator,bd,x)||!mul(b.numerator,ad,y)||!mul(ad,b.denominator,r.denominator))return STATE::HOLD;
 if(a.negative==b.negative){if(!add(x,y,r.numerator))return STATE::HOLD;r.negative=a.negative;}
 else if(cmp(x,y)>=0){if(!sub(x,y,r.numerator))return STATE::HOLD;r.negative=a.negative;}
 else {if(!sub(y,x,r.numerator))return STATE::HOLD;r.negative=b.negative;}
 if(zero(r.numerator))r.negative=false;
 auto s=normalize(r);if(s==STATE::EXACT)out=r;return s;
}
template<unsigned N> constexpr STATE difference(const RATIONAL<N>& a,const RATIONAL<N>& b,RATIONAL<N>& out) noexcept {
 if(!valid(b))return STATE::UNDEFINED;return sum(a,negate(b),out);
}
template<unsigned N> constexpr STATE product(const RATIONAL<N>& a,const RATIONAL<N>& b,RATIONAL<N>& out) noexcept {
 if(!valid(a)||!valid(b))return STATE::UNDEFINED;
 if(a.kind!=KIND::FINITE||b.kind!=KIND::FINITE){
  if((a.kind==KIND::FINITE&&zero(a.numerator))||(b.kind==KIND::FINITE&&zero(b.numerator)))return STATE::UNDEFINED;
  out=infinity<N>(negative(a)!=negative(b));return STATE::LIMIT;
 }
 RATIONAL<N> r{};auto g=gcd(a.numerator,b.denominator),h=gcd(b.numerator,a.denominator);
 NAT<N> an{},ad{},bn{},bd{},rem{};
 if(!divmod(a.numerator,g,an,rem)||!zero(rem)||!divmod(b.denominator,g,bd,rem)||!zero(rem)||
 !divmod(b.numerator,h,bn,rem)||!zero(rem)||!divmod(a.denominator,h,ad,rem)||!zero(rem)||
 !mul(an,bn,r.numerator)||!mul(ad,bd,r.denominator))return STATE::HOLD;
 r.negative=!zero(r.numerator)&&(a.negative!=b.negative);
 auto s=normalize(r);if(s==STATE::EXACT)out=r;return s;
}
template<unsigned N> constexpr STATE quotient(const RATIONAL<N>& a,const RATIONAL<N>& b,RATIONAL<N>& out) noexcept {
 if(!valid(a)||!valid(b))return STATE::UNDEFINED;
 if(b.kind!=KIND::FINITE){
  if(a.kind!=KIND::FINITE)return STATE::UNDEFINED;out={};return STATE::EXACT;
 }
 if(zero(b.numerator))return STATE::UNDEFINED;
 RATIONAL<N> reciprocal{KIND::FINITE,b.negative,b.denominator,b.numerator};
 return product(a,reciprocal,out);
}
// Transactional widening/narrowing: nonzero discarded limbs cause HOLD.
template<unsigned A,unsigned B> constexpr STATE resize(const RATIONAL<A>& x,RATIONAL<B>& out) noexcept {
 if(!valid(x))return STATE::UNDEFINED;
 if(x.kind!=KIND::FINITE){out=infinity<B>(negative(x));return STATE::LIMIT;}
 RATIONAL<B> r{};r.negative=x.negative;
 for(unsigned i=0;i<B;++i){r.numerator.limb[i]=i<A?x.numerator.limb[i]:0;r.denominator.limb[i]=i<A?x.denominator.limb[i]:0;}
 for(unsigned i=B;i<A;++i)if(x.numerator.limb[i]||x.denominator.limb[i])return STATE::HOLD;
 out=r;return STATE::EXACT;
}
// Accounting admission is intentionally stricter than mathematical limits.
template<unsigned N> constexpr bool accounting(const RATIONAL<N>& x) noexcept {
 return valid(x)&&x.kind==KIND::FINITE;
}
template<unsigned N> constexpr STATE balance(const RATIONAL<N>& assets,const RATIONAL<N>& liabilities,RATIONAL<N>& out) noexcept {
 if(!accounting(assets)||!accounting(liabilities))return STATE::UNDEFINED;
 return difference(assets,liabilities,out);
}
}
