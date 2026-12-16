// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_DENOMINATION.hpp"
#include "CONCERTO_GREGORIAN.hpp"
#include "CONCERTO_CHINA_SCHEDULE.hpp"
namespace GLONASS::CALANDER {
namespace C=::GLONASS::CONCERTO;
namespace X=C::TEMPORAL;
namespace D=C::DENOMINATION;
namespace G=C::GREGORIAN;
namespace CHINA=C::CHINA_SCHEDULE;
using U=C::U;
using STATUS=X::STATUS;
// CONCERTO x ISLAND x CIESTA x YEARICLE x YURGUL = CALANDER.
// Equal durations do not collapse distinct period identities.
struct CONFIG {U source{},revision{},protocol{},yurgul_span{};};
constexpr D::PERIOD period(CONFIG c,D::KIND k) noexcept {
 return {k,c.source,c.revision,c.protocol,k==D::KIND::YURGUL?c.yurgul_span:0};
}
struct VIEW {
 D::VIEW island{},ciesta{},yearicle{},yurgul{};
 X::MODEL_VIEW hierarchy{};
};
constexpr STATUS project(const X::RECORD& r,CONFIG c,VIEW& out) noexcept {
 const auto s=X::assess(r);if(s!=STATUS::EXACT)return s;
 if(!c.yurgul_span)return STATUS::REJECTED;
 VIEW v{};
 const D::KIND kinds[]={D::KIND::ISLAND,D::KIND::CIESTA,D::KIND::YEARICLE,D::KIND::YURGUL};
 D::VIEW* views[]={&v.island,&v.ciesta,&v.yearicle,&v.yurgul};
 for(unsigned i=0;i<4;++i){
  const auto q=D::project(r,period(c,kinds[i]),*views[i]);if(q!=STATUS::EXACT)return q;
 }
 const auto q=X::project(r,c.yurgul_span,v.hierarchy);if(q!=STATUS::EXACT)return q;
 out=v;return STATUS::EXACT;
}
constexpr STATUS verify(const X::RECORD& r,CONFIG c,const VIEW& v) noexcept {
 const D::KIND kinds[]={D::KIND::ISLAND,D::KIND::CIESTA,D::KIND::YEARICLE,D::KIND::YURGUL};
 const D::VIEW* views[]={&v.island,&v.ciesta,&v.yearicle,&v.yurgul};
 if(!c.yurgul_span||v.hierarchy.coordinate.group.span!=c.yurgul_span)return STATUS::REJECTED;
 for(unsigned i=0;i<4;++i){
  const auto q=D::verify(r,period(c,kinds[i]),*views[i]);if(q!=STATUS::EXACT)return q;
 }
 return X::verify(r,v.hierarchy);
}
constexpr STATUS recover(const VIEW& v,CONFIG c,X::RECORD& out) noexcept {
 X::RECORD r{};const auto s=D::recover(v.island,r);if(s!=STATUS::EXACT)return s;
 const auto q=verify(r,c,v);if(q!=STATUS::EXACT)return q;
 out=r;return STATUS::EXACT;
}
inline constexpr bool RELEASE_HOLD=true;
}
