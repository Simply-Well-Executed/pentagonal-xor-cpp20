// SPDX-License-Identifier: 0BSD
#pragma once
namespace REAL_ESTATE_MARKETS {
using U=unsigned long long;using I=long long;
struct Property {U value,rent_month,annual_cost,existing_debt,closing_cost;unsigned vacancy_bp,ltv_bp,dscr_bp,rate_bp,months;};
struct Rational {U n,d;bool valid;};
// All money in cents. Debt service supplied as a separately qualified annual
// quote, or computed using the explicit rounded-cent amortization contract below.
struct Payment {U cents;bool valid;};
constexpr U round_odd(U n,U d) noexcept {U q=n/d,r=n%d;return q+(r>d-r||(r==d-r&&!(q&1ULL)));}
constexpr bool amortizes(U principal,unsigned bp,unsigned months,U payment) noexcept {
 if(principal>1000000000ULL||bp>2000||!months||months>360||payment>2000000000ULL)return false;
 for(unsigned m=0;m<months&&principal;++m){U interest=round_odd(principal*bp,120000);U due=principal+interest;if(payment>=due)return true;if(payment<=interest)return false;principal=due-payment;}return !principal;
}
constexpr Payment payment(U principal,unsigned bp,unsigned months) noexcept {
 if(principal>1000000000ULL||bp>2000||!months||months>360)return {};
 U lo=0,hi=2000000000ULL;while(lo<hi){U mid=lo+(hi-lo)/2;if(amortizes(principal,bp,months,mid))hi=mid;else lo=mid+1;}return {lo,true};
}
struct Result {I noi_n,cashflow_n,refinance_cash,equity;U denominator,loan,payment_month;bool valid;};
constexpr Result simulate(Property p) noexcept {
 if(!p.value||p.value>1000000000ULL||p.rent_month>100000000ULL||p.annual_cost>1000000000ULL||p.existing_debt>1000000000ULL||p.closing_cost>1000000000ULL||p.vacancy_bp>10000||p.ltv_bp>10000||p.dscr_bp<10000||p.dscr_bp>50000||p.rate_bp>2000||!p.months||p.months>360)return {};
 I noi=static_cast<I>(p.rent_month*12*(10000-p.vacancy_bp))-static_cast<I>(p.annual_cost*10000);
 // Integer-cent loan sizing intentionally floors the LTV ceiling; no hidden rounding.
 U lo=0,hi=p.value*p.ltv_bp/10000;
 if(noi<=0)hi=0;
 while(lo<hi){U mid=lo+(hi-lo+1)/2;auto m=payment(mid,p.rate_bp,p.months);
 if(m.valid&&m.cents*12*p.dscr_bp<=static_cast<U>(noi))lo=mid;else hi=mid-1;}
 auto m=payment(lo,p.rate_bp,p.months);
 return {noi,noi-static_cast<I>(m.cents*12*10000),static_cast<I>(lo)-static_cast<I>(p.existing_debt)-static_cast<I>(p.closing_cost),static_cast<I>(p.value-lo),10000,lo,m.cents,true};
}
inline constexpr Property screenshot{49630000,305000,0,0,0,0,7500,11500,554,360};
static_assert(payment(120000,0,12).cents==10000);
static_assert(round_odd(5,2)==3&&round_odd(7,2)==3);
static_assert(simulate(screenshot).valid);
static_assert(simulate(screenshot).loan<=37222500);
static_assert(!simulate({}).valid);
// Screenshot rent/value only; zero operating costs and mortgage rate equal to
// annotated Treasury target are synthetic fixture assumptions, not market quotes.
// Mortgage pricing requires a distinct spread. Native build pending.
enum class Market { HBCU,Ivy,UC };
struct Vintage {Market market;unsigned year;Property property;bool present;};
struct Ladder {Vintage rows[3][10];};
inline constexpr unsigned window_limit=9; // ten vintages processed in two lots, 9+1
inline constexpr bool macro_policy_active=false,live_transactions=false,native_verified=false;
}
