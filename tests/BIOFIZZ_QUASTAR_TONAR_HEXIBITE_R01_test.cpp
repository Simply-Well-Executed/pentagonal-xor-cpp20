/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_TONAR_HEXIBITE_R01.hpp"
namespace {
namespace T=SWE::BIOFIZZ::QUASTAR_TONAR_HEXIBITE_R01;
using U=T::U;using W=T::W;using F=T::Wireless;
constexpr bool controls() noexcept {
 T::Ratio r{};
 if(!T::coefficient(F::n,r)||r.n!=1337LL||r.d!=100LL||
    !T::coefficient(F::g,r)||r.n!=1111LL||!T::coefficient(F::b,r)||r.n!=4444LL||
    T::coefficient(F::ac,r)||r.n!=4444LL)return false;
 T::PhaseRoute route{};
 if(!T::keysvinline(F::n,F::g,route)||route.derived!=F::a||route.numeric_defined||
    !T::keysvinline(F::n,F::b,route)||route.derived!=F::ac||
    T::keysvinline(F::g,F::n,route)||route.derived!=F::ac)return false;
 auto t=T::tandem();
 if(t.sum!=8888ULL||t.product!=19749136ULL||t.xor_value||
    t.mathematical_power.base!=4444ULL||t.mathematical_power.exponent!=4444ULL)return false;
 W d=0LL;
 if(!T::crest(25LL,d)||d!=50LL||T::crest(4611686018427387904LL,d)||d!=50LL)return false;
 T::Payload p{1ULL,2ULL,3ULL,{10ULL,0ULL,15ULL}};
 T::Frame f{};T::Payload back{};
 if(!T::encode(p,f)||f.total_units!=39ULL||
    !T::decode(f,back)||back.symbols[0]!=10ULL||back.symbols[1]!=0ULL||back.symbols[2]!=15ULL)return false;
 f.words[0].duration[0]=2ULL;
 if(T::decode(f,back)||back.symbols[0]!=10ULL)return false;
 if(!T::encode(p,f))return false;
 ++f.total_units;if(T::decode(f,back))return false;
 if(!T::encode(p,f))return false;
 f.words[3].duration[4]=1ULL;if(T::decode(f,back))return false;
 p.symbols[3]=1ULL;if(T::encode(p,f))return false;
 return true;
}
static_assert(controls());
constexpr T::RFInput passive() noexcept {
 return {2ULL,3ULL,4ULL,5ULL,T::Mode::passive,T::Supply::none,T::Ground::bonding_reported,
  T::ESD::none_reported,{1000LL,10ULL},{0LL,11ULL},{800LL,12ULL},
  {50LL,13ULL},{100LL,14ULL},{50LL,15ULL}};
}
constexpr bool energy() noexcept {
 auto in=passive();T::RFReport r{};
 if(!T::rf(in,r)||!r.balances||r.output_over_signal.n!=800LL||r.ac_declared||
    r.disposition!=T::Disposition::review)return false;
 in.output.microjoules=1100LL;
 if(!T::rf(in,r)||r.unaccounted_uj!=-300LL||r.disposition!=T::Disposition::hold)return false;
 in.mode=T::Mode::powered;in.supply=T::Supply::battery_converted_ac;in.auxiliary.microjoules=300LL;
 if(!T::rf(in,r)||!r.balances||!r.ac_declared||r.total_input_uj!=1300LL)return false;
 in.esd=T::ESD::event_reported;
 if(!T::rf(in,r)||r.disposition!=T::Disposition::stop)return false;
 in.auxiliary.source=in.incident.source;
 if(T::rf(in,r)||r.disposition!=T::Disposition::stop)return false;
 T::LogicResult b{};
 return T::bridge({2ULL,31ULL,32ULL,T::Logic::one,T::Logic::zero},b)&&b==T::LogicResult::different;
}
static_assert(energy());
}
int main(){
 if(!T::RELEASE_HOLD||T::NATIVE_QUALIFIED||T::MGO_PHYSICALLY_VERIFIED||
 T::KEYSVINLINE_NUMERIC_DEFINED||T::TONAR_NUMERIC_DEFINED||T::HEXIBITE_WIDTH_DEFINED||
 T::RF_RANGE_QUALIFIED||T::RIBOSOME_RF_GAIN_VERIFIED||T::INDEPENDENT_PENCE)return 30;
 if(!controls()||!energy())return 1;
 for(U a=0ULL;a<16ULL;++a)for(U b=0ULL;b<16ULL;++b){
  T::Payload p{1ULL,2ULL,2ULL,{a,b}},q{};T::Frame f{};
  if(!T::encode(p,f)||!T::decode(f,q)||q.symbols[0]!=a||q.symbols[1]!=b)return 2;
 }
 T::Payload p{1ULL,2ULL,T::CAPACITY,{}};T::Frame f{};T::Payload q{};
 if(!T::encode(p,f)||!T::decode(f,q)||f.total_units!=701ULL)return 3;
 T::Request in{};in.payload=p;in.from=F::n;in.to=F::b;in.logic={2ULL,31ULL,32ULL,T::Logic::zero,T::Logic::zero};in.energy=passive();
 T::Witness w{};
 if(!T::evaluate(in,w)||w.route.derived!=F::ac||w.logic!=T::LogicResult::matching||!w.energy.balances)return 4;
 in.energy.cycle=3ULL;
 return !T::evaluate(in,w)&&w.source.energy.cycle==2ULL?0:5;
}
