// SPDX-License-Identifier: 0BSD
#pragma once
#include "QUANTUM_DEBT_CLOCK.hpp"
namespace DEBTFIXER {
using I=long long; using U=unsigned long long;
enum class Page { defense,domestic,health,social_security,investments,income_tax,other_taxes };
enum class Executive { pending,signature,veto,law_without_signature,pocket_veto };
enum class Court { no_case,pending,stayed,upheld,invalidated };
struct Governance {bool house,senate,identical_text,house_override,senate_override;Executive president;Court review;};
constexpr bool enacted(Governance g) noexcept {
 if(!g.house||!g.senate||!g.identical_text)return false;
 return g.president==Executive::signature||g.president==Executive::law_without_signature||(g.president==Executive::veto&&g.house_override&&g.senate_override);
}
constexpr bool operative(Governance g) noexcept {return enacted(g)&&(g.review==Court::no_case||g.review==Court::pending||g.review==Court::upheld);}
struct Knob {I annual_delta;U receipt;}; // positive = deficit reduction; billion dollars
struct Input {I debt,gdp,revenue,primary_spending,interest;Knob pages[7];unsigned years;};
struct Result {I annual_deficit,debt,gdp,annual_savings;bool valid;};
constexpr bool bounded(I x) noexcept {return x>=0&&x<=1000000000LL;}
constexpr Result project(Input i) noexcept {
 if(!bounded(i.debt)||!bounded(i.gdp)||!i.gdp||!bounded(i.revenue)||!bounded(i.primary_spending)||!bounded(i.interest)||!i.years||i.years>30)return {};
 I savings=0, spending=i.primary_spending,revenue=i.revenue;
 for(unsigned p=0;p<7;++p){auto k=i.pages[p];if(k.annual_delta< -1000000000LL||k.annual_delta>1000000000LL||(!k.receipt&&k.annual_delta))return {};
 savings+=k.annual_delta;if(p<5)spending-=k.annual_delta;else revenue+=k.annual_delta;}
 if(spending<0||revenue<0)return {};
 I deficit=spending+i.interest-revenue, debt=i.debt+deficit*i.years;
 if(debt<0)return {};return {deficit,debt,i.gdp,savings,true};
}
constexpr bool fixtures() noexcept {
 Input i{40000,32000,5200,6000,1000,{},10};
 i.pages[0]={100,1};i.pages[5]={200,2};auto r=project(i);
 return r.valid&&r.annual_deficit==1500&&r.debt==55000&&r.annual_savings==300&&
 operative({true,true,true,false,false,Executive::signature,Court::no_case})&&
 !operative({true,true,true,false,false,Executive::signature,Court::stayed})&&
 operative({true,true,true,true,true,Executive::veto,Court::no_case});
}
static_assert(fixtures());
// Independent educational scenario. Fixed GDP, primary spending and interest.
// No official CRFB scoring, dynamic feedback, legislative action or native verification.
inline constexpr bool native_verified=false;
}
