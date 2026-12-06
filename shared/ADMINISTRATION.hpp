/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "NOSTRODOMAS_INTERVAL.hpp"
namespace SWE::ADMINISTRATION {
using U64=unsigned long long;
namespace NI=::SWE::NOSTRODOMAS::INTERVAL;
namespace EQ=::swe::mathematical_models::EQUILIBIRIUM::POLICY;
inline constexpr unsigned DIMENSIONS=5;
static_assert(EQ::ordinary(DIMENSIONS));
enum class STATE:unsigned char {INVALID,HOLD,EXACT};
struct BOUNDS {U64 lower,upper;STATE state;bool bounded;};
struct CLOCK {U64 filed,observed,deadline,resolved,deadline_authority,resolution_receipt;bool deadline_established,resolution_established;};
struct DELAY {U64 elapsed,overdue;bool elapsed_valid;STATE deadline_state;};
constexpr DELAY INSPECT_CLOCK(CLOCK x) noexcept {
 if(x.observed<x.filed||(x.resolution_established&&!x.resolution_receipt))return {};
 const U64 stop=x.resolution_established?x.resolved:x.observed;
 if(stop<x.filed||stop>x.observed)return {};
 if(!x.deadline_established||!x.deadline_authority)return {stop-x.filed,0,true,STATE::HOLD};
 if(x.deadline<x.filed)return {};
 return {stop-x.filed,stop>x.deadline?stop-x.deadline:0,true,STATE::EXACT};
}
// Caller qualifies same entitlement, currency, due period and net settled payments.
struct ACCOUNT {U64 entitlement,received,award_receipt,payment_receipt;bool entitlement_established,payment_history_complete;};
struct BALANCE {BOUNDS outstanding;U64 observed_excess;bool excess_known;};
constexpr BALANCE RECONCILE(ACCOUNT x) noexcept {
 if(!x.entitlement_established||!x.award_receipt)return {{0,0,STATE::HOLD,false},0,false};
 if(!x.payment_receipt)return {{0,x.entitlement,STATE::HOLD,true},0,false};
 const U64 remaining=x.entitlement>x.received?x.entitlement-x.received:0;
 const U64 excess=x.received>x.entitlement?x.received-x.entitlement:0;
 return {{x.payment_history_complete?remaining:0,remaining,x.payment_history_complete?STATE::EXACT:STATE::HOLD,true},excess,true};
}
// Administrative-only uncompensated intervals; other categories are rejected, not silently removed.
constexpr BOUNDS LABOR(const NI::DAY& d) noexcept {
 if(d.count>NI::CAPACITY)return {};
 for(unsigned i=0;i<d.count;++i)if(d.records[i].category!=NI::CATEGORY::ADMINISTRATION)return {};
 const auto r=NI::inspect(d);if(r.state==NI::STATE::INVALID)return {};
 const bool complete=d.coverage[2]==NI::COVERAGE::COMPLETE;
 return {r.compulsory_lower,complete?r.compulsory_lower:d.time,complete?STATE::EXACT:STATE::HOLD,true};
}
struct RATIO {U64 numerator,denominator;STATE state;};
constexpr U64 gcd(U64 a,U64 b) noexcept {while(b){const U64 r=a%b;a=b;b=r;}return a;}
constexpr RATIO VALUATION(U64 ticks,U64 rate,U64 per) noexcept {
 if(!per)return {};
 // Reduce before multiplication; retain exact rational value.
 const U64 a=gcd(ticks,per);ticks/=a;per/=a;
 const U64 b=gcd(rate,per);rate/=b;per/=b;
 if(rate&&ticks>(~U64{0})/rate)return {0,0,STATE::HOLD};
 return {ticks*rate,per,STATE::EXACT};
}
constexpr bool A01() noexcept {auto r=INSPECT_CLOCK({0,120,30,0,1,0,true,false});return r.elapsed_valid&&r.elapsed==120&&r.overdue==90&&r.deadline_state==STATE::EXACT;}
constexpr bool A02() noexcept {auto r=INSPECT_CLOCK({0,120,30,60,1,2,true,true});return r.elapsed==60&&r.overdue==30&&!INSPECT_CLOCK({0,120,30,60,1,0,true,true}).elapsed_valid;}
constexpr bool A03() noexcept {auto r=INSPECT_CLOCK({0,120,0,0,0,0,false,false});return r.elapsed_valid&&r.elapsed==120&&r.deadline_state==STATE::HOLD;}
constexpr bool A04() noexcept {return !INSPECT_CLOCK({100,20,0,0,0,0,false,false}).elapsed_valid&&!INSPECT_CLOCK({20,100,10,0,1,0,true,false}).elapsed_valid;}
constexpr bool A05() noexcept {auto r=RECONCILE({300,100,1,2,true,true});return r.outstanding.state==STATE::EXACT&&r.outstanding.lower==200&&r.outstanding.upper==200&&r.outstanding.bounded;}
constexpr bool A06() noexcept {auto r=RECONCILE({300,100,1,2,true,false});auto z=RECONCILE({300,0,1,0,true,true});return r.outstanding.state==STATE::HOLD&&r.outstanding.lower==0&&r.outstanding.upper==200&&z.outstanding.state==STATE::HOLD&&z.outstanding.upper==300;}
constexpr bool A07() noexcept {auto r=RECONCILE({300,0,0,0,false,false});return r.outstanding.state==STATE::HOLD&&!r.outstanding.bounded&&!r.excess_known;}
constexpr bool A08() noexcept {auto r=VALUATION(90,300,60);auto d=NI::fixture(false);d.coverage[2]=NI::COVERAGE::COMPLETE;d.count=2;d.records[0]={1,5,1,NI::CATEGORY::ADMINISTRATION};d.records[1]={3,7,2,NI::CATEGORY::ADMINISTRATION};auto l=LABOR(d);return r.state==STATE::EXACT&&r.numerator==450&&r.denominator==1&&l.state==STATE::EXACT&&l.lower==6&&l.upper==6;}
constexpr bool A09() noexcept {constexpr U64 m=~U64{0};auto r=VALUATION(m,2,2);return VALUATION(m,2,1).state==STATE::HOLD&&r.state==STATE::EXACT&&r.numerator==m&&r.denominator==1&&VALUATION(1,1,0).state==STATE::INVALID;}
static_assert(A01());static_assert(A02());static_assert(A03());
static_assert(A04());static_assert(A05());static_assert(A06());
static_assert(A07());static_assert(A08());static_assert(A09());
inline constexpr bool DELAY_EQUALS_ACTIVE_LABOR=false,REQUEST_EQUALS_ESTABLISHED_ENTITLEMENT=false,MISSING_PAYMENT_EVIDENCE_EQUALS_ZERO=false,LABOR_VALUATION_ESTABLISHES_LEGAL_DEBT=false,AUTOMATIC_RELEASE=false;
}
