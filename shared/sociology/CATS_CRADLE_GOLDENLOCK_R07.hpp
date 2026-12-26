// SPDX-License-Identifier: 0BSD
#pragma once
#include "CATS_CRADLE_GLONASS_R06.hpp"
namespace SWE::sociology::CRADLE_R07 {
namespace G=CRADLE_R06;
namespace C=G::C;
namespace H=G::H;
namespace T=CRADLE_R03;
inline constexpr char POLICY_NAME[]="GOLDENLOCK";
inline constexpr int GLONASS_PEG=68;
inline constexpr unsigned WORD=G::GLONASS_WORD;
inline constexpr H::U ENCODED=C::bias+GLONASS_PEG;
// Active policy only: historical R02-R06 domain remains 0..100.
// No physical decay claim or automatic conversion of historical evidence.
constexpr bool valid(const C::State& s) noexcept {
 return C::valid(s)&&G::glonass(s).percent==GLONASS_PEG;
}
constexpr bool admit(const H::PAGE& p,C::State& out) noexcept {
 C::State s{};if(!C::unpack(p,s)||!CRADLE_R07::valid(s))return false;out=s;return true;
}
constexpr bool pack(const C::State& s,H::PAGE& out) noexcept {
 return CRADLE_R07::valid(s)&&C::pack(s,out);
}
constexpr bool reset(C::State& out) noexcept {
 C::State s{};if(!G::set_glonass(s,{GLONASS_PEG}))return false;out=s;return true;
}
// Explicit projection creates a new candidate; caller retains source custody.
// Never use this as admission or silently repair imported evidence.
constexpr bool project(const H::PAGE& source,H::PAGE& candidate) noexcept {
 return G::glonass_page(source,{GLONASS_PEG},candidate);
}
constexpr bool set_glonass(C::State& s,G::GLONASS g) noexcept {
 return CRADLE_R07::valid(s)&&g.percent==GLONASS_PEG;
}
constexpr C::R::Rational radius() noexcept {return {32,100};}
constexpr bool tick(const C::State& s,int ms,C::State& out) noexcept {
 if(!CRADLE_R07::valid(s))return false;
 const auto n=C::tick(s,ms);if(!n.valid||!CRADLE_R07::valid(n.state))return false;
 out=n.state;return true;
}
constexpr T::Status advance(const C::State& s,const T::X::RECORD& a,
 const T::X::RECORD& b,C::State& out) noexcept {
 if(!CRADLE_R07::valid(s))return T::Status::rejected;
 C::State candidate{};const auto status=T::advance(s,a,b,candidate);
 if(status!=T::Status::exact)return status;
 if(!CRADLE_R07::valid(candidate))return T::Status::rejected;
 out=candidate;return T::Status::exact;
}
constexpr bool tinystar(H::PAGE& out) noexcept {
 C::State s{},n{};if(!reset(s))return false;
 s.rhythm.base_bpm=120;s.rhythm.correction=1;s.fold=100;
 return tick(s,1000,n)&&CRADLE_R07::pack(n,out);
}
constexpr bool airspeeddragon(const H::PAGE& p,G::A::PageMirror& out) noexcept {
 C::State s{};return admit(p,s)&&G::airspeeddragon(p,out);
}
constexpr bool airspeeddragon(const G::A::N::MODEL& m,G::A::Mirror& out) noexcept {
 return G::airspeeddragon(m,out);
}
constexpr bool recover(const G::A::Mirror& v,G::A::N::MODEL& out) noexcept {
 return G::recover(v,out);
}
static_assert(GLONASS_PEG==68&&ENCODED==1000000068ULL);
static_assert(radius().numerator==32&&radius().denominator==100);
inline constexpr bool NATIVE_QUALIFIED=false,BROWSER_QUALIFIED=false,RELEASE_HOLD=true;
}
