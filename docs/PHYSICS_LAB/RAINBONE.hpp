// SPDX-License-Identifier: 0BSD
#pragma once
#include "VERTEX_SENSITIVITY.hpp"
#include "../FEDRESERVEWIFIHOTSPOT/BRITISH_SUGAR.hpp"
namespace RAINBONE {
using U=unsigned long long;using I=long long;
enum class Field:unsigned { temperature_mK,dewpoint_mK,wind_u_mm_s,wind_v_mm_s,gust_mm_s,pressure_Pa,humidity_bp,rain_um,cloud_bp };
struct Member { U source,cycle,location,member; unsigned day; I value[9]; bool present[9]; };
struct VEC96969696969NA { Member days[7][9]; unsigned counts[7]; };
struct Range { I sum,low,high; unsigned count; bool valid; };
constexpr bool bounded(I x) noexcept {return x>=-1000000000LL&&x<=1000000000LL;}
constexpr Range range(const VEC96969696969NA& v,unsigned day,Field field) noexcept {
 unsigned f=static_cast<unsigned>(field);if(day>=7||f>=9||!v.counts[day]||v.counts[day]>9)return {};
 Range r{};const auto& first=v.days[day][0];
 for(unsigned i=0;i<v.counts[day];++i){const auto& a=v.days[day][i];
 if(!a.source||!a.cycle||!a.location||!a.member||a.day!=day+1||a.cycle!=first.cycle||a.location!=first.location)return {};
 for(unsigned j=0;j<i;++j)if(a.source==v.days[day][j].source&&a.member==v.days[day][j].member)return {};
 if(!a.present[f]||!bounded(a.value[f]))continue;
 I x=a.value[f];if(!r.count||x<r.low)r.low=x;if(!r.count||x>r.high)r.high=x;r.sum+=x;++r.count;
 }r.valid=r.count>=2&&r.count==v.counts[day];return r;
}
struct Score { U squared_error_sum,count; bool valid; }; // Brier denominator count*10000^2
constexpr bool score(Score& s,unsigned probability_bp,bool occurred) noexcept {
 if(probability_bp>10000||s.count>=1000000)return false;
 I e=static_cast<I>(probability_bp)-(occurred?10000:0);
 s.squared_error_sum+=static_cast<U>(e*e);++s.count;s.valid=true;return true;
}
constexpr bool prefer(Score candidate,Score baseline) noexcept {
 // identical verification cases required by caller; no causal independence claim
 return candidate.valid&&baseline.valid&&candidate.count&&candidate.count==baseline.count&&candidate.squared_error_sum<baseline.squared_error_sum;
}
struct Sensitivity { VERTEX_SENSITIVITY::Rational logistic,tent; bool valid; };
constexpr Sensitivity probe(VERTEX_SENSITIVITY::Rational x) noexcept {
 auto a=VERTEX_SENSITIVITY::logistic4(x),b=VERTEX_SENSITIVITY::tent1(x);return {a,b,a.valid&&b.valid};
}
// Educational strategic scenario only, never a meteorological probability.
constexpr auto decision_demo(BRITISH_SUGAR::Choice a,BRITISH_SUGAR::Choice b,unsigned scenario) noexcept {return BRITISH_SUGAR::evaluate(a,b,scenario);}
constexpr bool fixtures() noexcept {
 VEC96969696969NA v{};v.counts[0]=2;
 v.days[0][0]={1,1,1,1,1,{280000},{true}};
 v.days[0][1]={2,1,1,1,1,{282000},{true}};
 auto r=range(v,0,Field::temperature_mK);
 if(!r.valid||r.sum!=562000||r.low!=280000||r.high!=282000||r.count!=2||range(v,1,Field::temperature_mK).valid)return false;
 Score a{},b{};if(!score(a,8000,true)||!score(b,5000,true)||!prefer(a,b))return false;
 return probe({1,4,true}).valid&&!probe({2,1,true}).valid;
}
static_assert(fixtures());
inline constexpr bool live_ingestion=false,day7_skill_verified=false;
}
