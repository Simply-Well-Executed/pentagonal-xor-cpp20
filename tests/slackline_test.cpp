// SPDX-License-Identifier: 0BSD
#include "../shared/SLACKLINE.hpp"
namespace {
namespace S=GLONASS::SLACKLINE;
using S::CLOCK;using S::STATUS;
template<unsigned N> constexpr bool eq(const S::Q<N>&x,bool neg,S::U n,S::U d)noexcept{
 S::Q<N> y{};return S::R::make(neg,n,d,y)==S::R::STATE::EXACT&&x.kind==y.kind&&x.negative==y.negative&&
 S::R::cmp(x.numerator,y.numerator)==0&&S::R::cmp(x.denominator,y.denominator)==0;
}
struct VERIFY{bool consent{};template<class D,class R> constexpr bool verify(const D&,const R&)const noexcept{return consent;}};
constexpr bool fixtures()noexcept{
 S::DEBT<4> d{};d.original={CLOCK::GREGORIAN,1,7};d.proposed={CLOCK::CIESTA,2,7};
 d.obligation=1;d.revision=1;d.currency=1;
 if(S::R::make(false,100000,1,d.principal)!=S::R::STATE::EXACT)return false;
 auto r=S::reserialize(d);
 if(r.status!=STATUS::PROPOSED||!eq(r.principal,false,100000,1)||!eq(r.original_daily,false,100000,365)||
 !eq(r.proposed_daily,false,100000,384)||!eq(r.slack_days,false,19,1)||!eq(r.relative_relief,false,19,384))return false;
 if(S::authorize(d,VERIFY{}).status!=STATUS::PROPOSED||S::authorize(d,VERIFY{true}).status!=STATUS::AUTHORIZED)return false;
 d.proposed={CLOCK::COMPRESSED,2,7};r=S::reserialize(d);
 if(r.status!=STATUS::PROPOSED||!eq(r.slack_days,true,305,1)||!eq(r.relative_relief,true,305,60))return false;
 d.proposed.protocol=8;if(S::reserialize(d).status!=STATUS::REJECTED)return false;
 S::WORK<4>w{};w.period={CLOCK::COMPRESSED,1,7};w.workers=2;w.rest_days=10;w.source=3;
 if(S::R::make(false,800,1,w.required_hours)!=S::R::STATE::EXACT||S::R::make(false,8,1,w.hours_per_worker_day)!=S::R::STATE::EXACT)return false;
 auto a=S::workload(w);if(a.status!=STATUS::FEASIBLE||!eq(a.available_hours,false,800,1)||!eq(a.slack_hours,false,0,1))return false;
 w.rest_days=11;a=S::workload(w);if(a.status!=STATUS::INFEASIBLE||!eq(a.slack_hours,true,16,1))return false;
 w.rest_days=61;if(S::workload(w).status!=STATUS::REJECTED)return false;
 S::C::T::CLOCK t{};return S::elapsed({CLOCK::ISLAND,1,7},t)&&t.seconds==768ULL*86400&&
 S::days(CLOCK::GREGORIAN)/S::days(CLOCK::COMPRESSED)==6&&S::days(CLOCK::GREGORIAN)%S::days(CLOCK::COMPRESSED)==5;
}
static_assert(fixtures());
static_assert(S::RELEASE_HOLD);
}
int main(){return fixtures()?0:1;}
