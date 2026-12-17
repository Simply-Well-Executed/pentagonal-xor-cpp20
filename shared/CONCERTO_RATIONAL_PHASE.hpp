// SPDX-License-Identifier: 0BSD
#pragma once
#include "CALANDER.hpp"
namespace GLONASS::CONCERTO::RATIONAL_PHASE {
namespace X=TEMPORAL;
namespace D=DENOMINATION;
using STATUS=X::STATUS;
template<unsigned N>using Q=R::RATIONAL<N>;
struct PERIOD {CONCERTO::PERIOD reference{};U revision{};};
constexpr bool valid(const PERIOD& p) noexcept {
 return p.revision&&CONCERTO::valid(p.reference);
}
constexpr bool same(const PERIOD& a,const PERIOD& b) noexcept {
 const auto x=a.reference,y=b.reference;
 return a.revision==b.revision&&x.domain==y.domain&&x.source==y.source&&
 x.protocol==y.protocol&&x.numerator_seconds==y.numerator_seconds&&
 x.denominator==y.denominator&&x.approximate==y.approximate;
}
template<unsigned N> constexpr bool canonical(const Q<N>& q) noexcept {
 if(!R::accounting(q)||q.negative)return false;
 auto v=q;
 return R::normalize(v)==R::STATE::EXACT&&
 R::cmp(v.numerator,q.numerator)==0&&R::cmp(v.denominator,q.denominator)==0;
}
template<unsigned N> constexpr bool narrow(const R::NAT<N>& n,U& out) noexcept {
 for(unsigned i=2;i<N;++i)if(n.limb[i])return false;
 U value=n.limb[0];
 if constexpr(N>1)value|=U(n.limb[1])<<32;
 out=value;return true;
}
template<unsigned N> struct VIEW {
 X::IDENTITY identity{};
 X::BASIS basis{};
 PERIOD period{};
 CONCERTO::PHASE<N> phase{};
};
template<unsigned N> constexpr STATUS project(const X::RECORD& r,const PERIOD& p,VIEW<N>& out) noexcept {
 const auto s=X::assess(r);if(s!=STATUS::EXACT)return s;
 if(!valid(p))return STATUS::REJECTED;
 if(p.reference.protocol!=r.basis.protocol)return STATUS::INCOMPARABLE;
 VIEW<N> v{r.identity,r.basis,p,{}};
 const auto q=CONCERTO::project(r.elapsed,p.reference,v.phase);
 if(q!=CONCERTO::STATUS::EXACT)return q==CONCERTO::STATUS::HOLD?STATUS::HOLD:STATUS::REJECTED;
 out=v;return STATUS::EXACT;
}
template<unsigned N> constexpr STATUS recover(const VIEW<N>& v,X::RECORD& out) noexcept {
 if(!X::valid(v.identity)||!X::valid(v.basis)||!valid(v.period))return STATUS::REJECTED;
 const auto p=v.period.reference;const auto& f=v.phase;
 if(p.protocol!=v.basis.protocol)return STATUS::INCOMPARABLE;
 if(f.domain!=p.domain||f.source!=p.source||f.protocol!=p.protocol||
 f.approximate!=p.approximate||!canonical(f.fraction)||
 R::cmp(f.fraction.numerator,f.fraction.denominator)>=0)return STATUS::REJECTED;
 Q<N> cycles{},whole{},duration{},elapsed{};
 whole.numerator=f.cycle;
 if(R::sum(whole,f.fraction,cycles)!=R::STATE::EXACT||
 R::make(false,p.numerator_seconds,p.denominator,duration)!=R::STATE::EXACT||
 R::product(cycles,duration,elapsed)!=R::STATE::EXACT)return STATUS::HOLD;
 R::NAT<N> seconds{},rem{};
 if(!R::divmod(elapsed.numerator,elapsed.denominator,seconds,rem))return STATUS::HOLD;
 U sec=0,fs=0;if(!narrow(seconds,sec))return STATUS::HOLD;
 Q<N> residual{},unit{},scaled{};
 residual.numerator=rem;residual.denominator=elapsed.denominator;
 if(R::make(false,T::FS_PER_SECOND,1,unit)!=R::STATE::EXACT||
 R::product(residual,unit,scaled)!=R::STATE::EXACT)return STATUS::HOLD;
 // A fractional femtosecond has no canonical clock coordinate. Never round.
 if(R::cmp(scaled.denominator,R::one<N>())!=0||!narrow(scaled.numerator,fs)||
 fs>=T::FS_PER_SECOND)return STATUS::REJECTED;
 out={v.identity,v.basis,{sec,fs},true};return STATUS::EXACT;
}
template<unsigned N> constexpr STATUS verify(const X::RECORD& r,const PERIOD& p,const VIEW<N>& v) noexcept {
 const auto s=X::assess(r);if(s!=STATUS::EXACT)return s;
 if(!same(p,v.period)||!X::same(r.identity,v.identity))return STATUS::REJECTED;
 X::RECORD back{};const auto q=recover(v,back);if(q!=STATUS::EXACT)return q;
 return X::same(r.basis,back.basis)&&X::same(r.elapsed,back.elapsed)?STATUS::EXACT:STATUS::REJECTED;
}
template<unsigned N> constexpr STATUS to_denomination(const VIEW<N>& v,const PERIOD& expected,
 const D::PERIOD& target,D::VIEW& out) noexcept {
 if(!same(v.period,expected))return STATUS::REJECTED;
 X::RECORD r{};const auto s=recover(v,r);if(s!=STATUS::EXACT)return s;
 return D::project(r,target,out);
}
template<unsigned N> constexpr STATUS from_denomination(const D::VIEW& v,const D::PERIOD& expected,
 const PERIOD& target,VIEW<N>& out) noexcept {
 if(!D::same(v.period,expected))return STATUS::REJECTED;
 X::RECORD r{};const auto s=D::recover(v,r);if(s!=STATUS::EXACT)return s;
 return project(r,target,out);
}
inline constexpr bool RELEASE_HOLD=true;
}
