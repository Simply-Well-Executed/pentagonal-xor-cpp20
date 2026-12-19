// SPDX-License-Identifier: 0BSD
#pragma once
#include "KINGCHARLES.hpp"
#include "../../../shared/BIOMIZZ_QSTAR_FUSION.hpp"
namespace KINGCHARLES::QSTAR {
namespace F=::GLONASS::BIOMIZZ_QSTAR_FUSION;
namespace R=F::R;
template<unsigned N>using Q=F::Q<N>;
using U=R::U;
enum class STATUS { EXACT,HOLD,UNDEFINED };
enum class SECTOR { HOUSEHOLD,BUSINESS,BANKING,CREDIT,EQUITY,GOVERNMENT,INFRASTRUCTURE,INSURANCE,FX };
template<unsigned N>struct SCENARIO {U record{},source{};unsigned month{};SECTOR sector{};Q<N> capital{},numerator{},denominator{};};
template<unsigned N>struct RECEIPT {SCENARIO<N> input{};F::RECEIPT<N> exposure{};Q<N> remaining{};};
// Month is a caller-supplied scenario coordinate, not an authenticated ANNUM date.
// No transfer, market order, lending decision or real forecast is executed.
template<unsigned N>constexpr STATUS allocate(const SCENARIO<N>& s,RECEIPT<N>& out) noexcept {
 if(!s.record||!s.source||s.month>12||static_cast<unsigned>(s.sector)>8||
 !R::accounting(s.numerator)||s.numerator.negative)return STATUS::UNDEFINED;
 RECEIPT<N> r{};r.input=s;
 auto st=F::evaluate(s.capital,s.numerator,s.denominator,2,r.exposure);
 if(st!=F::STATUS::EXACT)return st==F::STATUS::UNDEFINED?STATUS::UNDEFINED:STATUS::HOLD;
 if(R::difference(s.capital,r.exposure.scaled,r.remaining)!=R::STATE::EXACT)return STATUS::HOLD;
 if(r.remaining.negative)return STATUS::HOLD;
 out=r;return STATUS::EXACT;
}
constexpr bool regression() noexcept {
 bool ok=true;SCENARIO<4> s{};s.record=1;s.source=1;s.month=1;s.sector=SECTOR::CREDIT;
 ok=ok&&R::make(false,50000000,1,s.capital)==R::STATE::EXACT&&
 R::make(false,20,1,s.numerator)==R::STATE::EXACT&&R::make(false,200,1,s.denominator)==R::STATE::EXACT;
 RECEIPT<4> r{};ok=ok&&allocate(s,r)==STATUS::EXACT&&F::F::equal(r.remaining,49500000,1);
 s.month=13;ok=ok&&allocate(s,r)==STATUS::UNDEFINED&&r.input.month==1;
 s.month=1;ok=ok&&R::make(false,201,1,s.numerator)==R::STATE::EXACT&&allocate(s,r)==STATUS::HOLD;
 return ok;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
