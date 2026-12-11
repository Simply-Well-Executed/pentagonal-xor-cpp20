// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO.hpp"
namespace GLONASS::SLACKLINE {
namespace C=CONCERTO;
namespace R=C::R;
using U=R::U;
template<unsigned N> using Q=R::RATIONAL<N>;
inline constexpr bool RELEASE_HOLD=true;
enum class CLOCK { ISLAND,CIESTA,GREGORIAN,COMPRESSED };
enum class STATUS { HOLD,REJECTED,FEASIBLE,INFEASIBLE,PROPOSED,AUTHORIZED };
constexpr U days(CLOCK c)noexcept{
 switch(c){case CLOCK::ISLAND:return 768;case CLOCK::CIESTA:return 384;
 case CLOCK::GREGORIAN:return 365;case CLOCK::COMPRESSED:return 60;}return 0;
}
static_assert(days(CLOCK::CIESTA)==YEARICLE::DAYS);
static_assert(days(CLOCK::ISLAND)==2*YEARICLE::DAYS);
// Contractual durations only. No national, cultural or astronomical claims.
// Conventional 86400-second modeled days, not civil calendar date arithmetic.
struct PERIOD {CLOCK clock{};U source{},protocol{};};
constexpr bool valid(PERIOD p)noexcept{return days(p.clock)&&p.source&&p.protocol;}
constexpr bool elapsed(PERIOD p,C::T::CLOCK&out)noexcept{
 if(!valid(p))return false;out={days(p.clock)*QUARTERPHASE::DAY_SECONDS,0};return true;
}
template<unsigned N> constexpr bool nonnegative(const Q<N>&q)noexcept{return R::accounting(q)&&!q.negative;}
template<unsigned N> constexpr bool positive(const Q<N>&q)noexcept{return nonnegative(q)&&!R::zero(q.numerator);}
template<unsigned N> constexpr bool compare(const Q<N>&a,const Q<N>&b,int&out)noexcept{
 if(!nonnegative(a)||!nonnegative(b))return false;
 Q<2*N>x{},y{};R::NAT<2*N>l{},r{};
 if(R::resize(a,x)!=R::STATE::EXACT||R::resize(b,y)!=R::STATE::EXACT||
 !R::mul(x.numerator,y.denominator,l)||!R::mul(y.numerator,x.denominator,r))return false;
 out=R::cmp(l,r);return true;
}
// Work measured in person-hours; daily capacity is hours per worker.
// Rest/nonworking days are explicitly deducted, never assumed available.
template<unsigned N> struct WORK {
 PERIOD period{};U workers{},rest_days{},source{};
 Q<N> required_hours{},hours_per_worker_day{};
};
template<unsigned N> struct WORK_REPORT {
 STATUS status{STATUS::HOLD};Q<N> available_hours{},required_hours{},slack_hours{};
};
template<unsigned N> constexpr WORK_REPORT<N> workload(const WORK<N>&w)noexcept{
 WORK_REPORT<N> r{};
 if(!valid(w.period)||!w.source||!w.workers||w.rest_days>days(w.period.clock)||
 !nonnegative(w.required_hours)||!nonnegative(w.hours_per_worker_day)){
 r.status=STATUS::REJECTED;return r;}
 Q<N> count{},workdays{},capacity{},maxday{};int cmp=0;
 if(R::make(false,24,1,maxday)!=R::STATE::EXACT||!compare(w.hours_per_worker_day,maxday,cmp))return r;
 if(cmp>0){r.status=STATUS::REJECTED;return r;}
 if(R::make(false,w.workers,1,count)!=R::STATE::EXACT||
 R::make(false,days(w.period.clock)-w.rest_days,1,workdays)!=R::STATE::EXACT||
 R::product(count,workdays,capacity)!=R::STATE::EXACT||
 R::product(capacity,w.hours_per_worker_day,r.available_hours)!=R::STATE::EXACT||
 R::difference(r.available_hours,w.required_hours,r.slack_hours)!=R::STATE::EXACT||
 !compare(r.available_hours,w.required_hours,cmp))return {};
 r.required_hours=w.required_hours;r.status=cmp>=0?STATUS::FEASIBLE:STATUS::INFEASIBLE;return r;
}
// Principal-only schedule; currency units and original balance preserved.
// No interest, fee, forgiveness, payment execution or legal authorization.
template<unsigned N> struct DEBT {
 PERIOD original{},proposed{};U obligation{},revision{},currency{};
 Q<N> principal{};
};
template<unsigned N> struct DEBT_REPORT {
 STATUS status{STATUS::HOLD};Q<N> principal{},original_daily{},proposed_daily{},daily_relief{},relative_relief{},slack_days{};
};
template<unsigned N> constexpr DEBT_REPORT<N> reserialize(const DEBT<N>&d)noexcept{
 DEBT_REPORT<N> r{};
 if(!valid(d.original)||!valid(d.proposed)||d.original.protocol!=d.proposed.protocol||
 !d.obligation||!d.revision||!d.currency||!nonnegative(d.principal)){r.status=STATUS::REJECTED;return r;}
 Q<N>a{},b{},check{};
 if(R::make(false,days(d.original.clock),1,a)!=R::STATE::EXACT||
 R::make(false,days(d.proposed.clock),1,b)!=R::STATE::EXACT||
 R::quotient(d.principal,a,r.original_daily)!=R::STATE::EXACT||
 R::quotient(d.principal,b,r.proposed_daily)!=R::STATE::EXACT||
 R::difference(r.original_daily,r.proposed_daily,r.daily_relief)!=R::STATE::EXACT||
 R::difference(b,a,r.slack_days)!=R::STATE::EXACT||
 R::quotient(r.slack_days,b,r.relative_relief)!=R::STATE::EXACT||
 R::product(r.proposed_daily,b,check)!=R::STATE::EXACT)return {};
 int cmp=0;if(!compare(check,d.principal,cmp)||cmp)return {};
 r.principal=d.principal;r.status=STATUS::PROPOSED;return r;
}
// Authorization is external and must bind the exact proposal; a calculated
// schedule is not itself authorization. No financial mutation occurs here.
template<unsigned N,class V> constexpr DEBT_REPORT<N> authorize(const DEBT<N>&d,const V&v)noexcept{
 auto r=reserialize(d);if(r.status!=STATUS::PROPOSED)return r;
 if(v.verify(d,r))r.status=STATUS::AUTHORIZED;return r;
}
}
