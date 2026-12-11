// SPDX-License-Identifier: 0BSD
#pragma once
#include "SLACKLINE.hpp"
namespace GLONASS::TIMECULTURA {
namespace L=SLACKLINE;namespace R=L::R;namespace C=L::C;
using U=R::U;template<unsigned N>using Q=R::RATIONAL<N>;
inline constexpr bool RELEASE_HOLD=true;
enum class STATUS { HOLD,REJECTED,EXACT };
enum class ACTIVITY:unsigned { SLEEP,EMPLOYMENT,FAMILY,PERSONAL_CARE,DISCRETIONARY };
// Exclusive primary activity accounting, not a prescription.
// Simultaneous secondary activities require a separate observation channel.
template<unsigned N>struct ALLOCATION {
 U subject{},source{},protocol{},revision{};Q<N> hours[5]{};
};
template<unsigned N>constexpr STATUS residual(ALLOCATION<N>&a)noexcept{
 if(!a.subject||!a.source||!a.protocol||!a.revision)return STATUS::HOLD;
 Q<N>total{},day{},rest{};int cmp=0;
 if(R::make(false,24,1,day)!=R::STATE::EXACT)return STATUS::HOLD;
 for(unsigned i=0;i<4;++i){
 if(!L::nonnegative(a.hours[i]))return STATUS::REJECTED;
 if(R::sum(total,a.hours[i],total)!=R::STATE::EXACT)return STATUS::HOLD;
 }
 if(!L::compare(total,day,cmp))return STATUS::HOLD;
 if(cmp>0)return STATUS::REJECTED;
 if(R::difference(day,total,rest)!=R::STATE::EXACT)return STATUS::HOLD;
 a.hours[4]=rest;return STATUS::EXACT;
}
template<unsigned N>constexpr STATUS validate(const ALLOCATION<N>&a)noexcept{
 auto b=a;auto s=residual(b);if(s!=STATUS::EXACT)return s;
 int cmp=0;if(!L::nonnegative(a.hours[4]))return STATUS::REJECTED;
 if(!L::compare(a.hours[4],b.hours[4],cmp))return STATUS::HOLD;
 return cmp==0?STATUS::EXACT:STATUS::REJECTED;
}
template<unsigned N>constexpr STATUS sleep_reference(unsigned hours,Q<N>&fraction)noexcept{
 // Eight-hour baseline; five/six-hour sensitivity scenarios, not measured norms.
 if(hours!=5&&hours!=6&&hours!=8)return STATUS::REJECTED;
 return R::make(false,hours,24,fraction)==R::STATE::EXACT?STATUS::EXACT:STATUS::HOLD;
}
template<unsigned N>constexpr STATUS day_equivalents(const ALLOCATION<N>&a,L::PERIOD period,Q<N>(&out)[5])noexcept{
 auto s=validate(a);if(s!=STATUS::EXACT)return s;
 if(!L::valid(period)||period.protocol!=a.protocol)return STATUS::REJECTED;
 Q<N>factor{},tmp[5]{};
 if(R::make(false,L::days(period.clock),24,factor)!=R::STATE::EXACT)return STATUS::HOLD;
 for(unsigned i=0;i<5;++i)if(R::product(a.hours[i],factor,tmp[i])!=R::STATE::EXACT)return STATUS::HOLD;
 for(unsigned i=0;i<5;++i)out[i]=tmp[i];return STATUS::EXACT;
}
}
