// SPDX-License-Identifier: 0BSD
#pragma once
#include "../PHYSICS_LAB/GOLDENFOLD_WORKLOAD.hpp"
#include "BETABEE.hpp"
namespace BANK_SIMULATOR {
using I=long long;using U=unsigned long long;
struct Knobs { I loans,deposits,reserves,securities,wholesale_funding; unsigned policy_bp,loan_spread_bp,deposit_bp,security_yield_bp,default_bp,lgd_bp; I fees,expense,puts,dividends; unsigned underwriters; };
struct Result { I equity,net_interest_n,credit_loss_n,profit_n,retained_n; U denominator; bool valid; };
constexpr bool money(I x) noexcept {return x>=0&&x<=1000000000LL;}
constexpr Result simulate(Knobs k,GOLDENFOLD_WORKLOAD::Weather w) noexcept {
 if(!money(k.loans)||!money(k.deposits)||!money(k.reserves)||!money(k.securities)||!money(k.wholesale_funding)||!money(k.fees)||!money(k.expense)||!money(k.dividends)||!GOLDENFOLD_WORKLOAD::bounded(k.puts)||!k.underwriters||k.underwriters>99)return {};
 if(k.policy_bp>10000||k.loan_spread_bp>10000||k.deposit_bp>10000||k.security_yield_bp>10000||k.default_bp>10000||k.lgd_bp>10000)return {};
 auto p=w.probability;
 // common denominator 1e8; weather probabilities must divide it exactly.
 if(!p.valid||!p.denominator||p.numerator>p.denominator||100000000ULL%p.denominator||w.damage>1000000000ULL||w.recovery>w.damage)return {};
 I equity=k.loans+k.reserves+k.securities-k.deposits-k.wholesale_funding;
 if(equity<0)return {};
 I nii=(k.loans*(k.policy_bp+k.loan_spread_bp)+k.securities*k.security_yield_bp+k.reserves*k.policy_bp-k.deposits*k.deposit_bp-k.wholesale_funding*k.policy_bp)*10000LL;
 I el=k.loans*k.default_bp*k.lgd_bp;
 I weather=static_cast<I>((w.damage-w.recovery)*p.numerator*(100000000ULL/p.denominator));
 I profit=nii-el-weather+(k.fees-k.expense+k.puts)*100000000LL;
 return {equity,nii,el,profit,profit-k.dividends*100000000LL,100000000ULL,true};
}
constexpr bool test() noexcept {
 Knobs k{100000000,80000000,10000000,0,0,400,300,200,0,200,4000,0,0,0,0,4};
 auto r=simulate(k,{0,0,{0,1,true}});
 return r.valid&&r.equity==30000000&&r.net_interest_n==580000000000000LL&&r.credit_loss_n==80000000000000LL&&r.profit_n==500000000000000LL;
}
static_assert(test());
// Annual static commercial-bank scenario; no central bank balance sheet,
// regulatory capital determination, rate recommendation or live finance.
// Policy rate proxies reserve and wholesale rates only in this toy model.
// Weather loss is direct incremental exposure, not already included in credit EL.
inline constexpr bool native_verified=false;
}
