/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_DISTORTION_R01.hpp"
// MOSFETTING is the local project name. This lot models diode rectification,
// not a MOSFET switching circuit. Offline synthetic inputs only.
namespace GLONASS::BIOFIZZ::MOSFETTING_R01 {
namespace D=DISTORTION_R01;
namespace B=D::B;
using D::L;using D::A_SEED;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false,HARDWARE=false;
enum class TOPOLOGY:unsigned {HALF,CENTER_TAP,BRIDGE};
enum class SIGN:unsigned {ZERO,POSITIVE,NEGATIVE};
struct PROFILE {
 A_SEED A{};TOPOLOGY topology{};L peak_mV{},resistance_ohm{},drop_mV{},frequency_Hz{};
};
constexpr bool valid(PROFILE p) noexcept {
 return D::O::valid(p.A)&&unsigned(p.topology)<=2&&p.peak_mV>=1&&p.peak_mV<=24000&&
 p.resistance_ohm>=1&&p.resistance_ohm<=1000000&&p.drop_mV>=0&&p.drop_mV<=2000&&
 p.frequency_Hz>=1&&p.frequency_Hz<=1000;
}
constexpr bool same(PROFILE a,PROFILE b) noexcept {
 return D::O::T::P::same(a.A,b.A)&&a.topology==b.topology&&a.peak_mV==b.peak_mV&&
 a.resistance_ohm==b.resistance_ohm&&a.drop_mV==b.drop_mV&&a.frequency_Hz==b.frequency_Hz;
}
constexpr L magnitude(L x) noexcept {return x<0?-x:x;} // bounded inputs
constexpr unsigned series(TOPOLOGY t) noexcept {return t==TOPOLOGY::BRIDGE?2u:1u;}
// Diode bit 0=D1, bit 1=D2, bit 2=D3, bit 3=D4.
// Bridge numbering follows the supplied illustration: D1/D3 positive,
// D2/D4 negative. Center-tap numbering is local D1/D2.
struct SAMPLE {
 PROFILE profile{};SIGN sign{};unsigned path{};
 L output_mV{},residual_mV{},source_current_num{},load_current_num{};
 L source_power_num{},load_power_num{},diode_power_num{};
};
constexpr bool same(const SAMPLE& a,const SAMPLE& b) noexcept {
 return same(a.profile,b.profile)&&a.sign==b.sign&&a.path==b.path&&
 a.output_mV==b.output_mV&&a.residual_mV==b.residual_mV&&
 a.source_current_num==b.source_current_num&&a.load_current_num==b.load_current_num&&
 a.source_power_num==b.source_power_num&&a.load_power_num==b.load_power_num&&
 a.diode_power_num==b.diode_power_num;
}
// Input is instantaneous signed secondary voltage. For center tap this is
// one half-winding relative to tap; source current is a signed equivalent
// reference, not the actual current of both separate transformer windings.
// Currents: numerator / R in mA. Powers: numerator / R in microwatts.
constexpr bool rectify(B::MODE mode,PROFILE p,L input_mV,SAMPLE& out) noexcept {
 if(!valid(p)||unsigned(mode)>1||input_mV<-p.peak_mV||input_mV>p.peak_mV)return false;
 SAMPLE s{};s.profile=p;
 s.sign=input_mV<0?SIGN::NEGATIVE:input_mV>0?SIGN::POSITIVE:SIGN::ZERO;
 const L a=magnitude(input_mV),threshold=L(series(p.topology))*p.drop_mV;
 L candidate=0;
 if(mode==B::MODE::GOLDEN){
  const L positive=input_mV>0?input_mV:0,negative=input_mV<0?-input_mV:0;
  candidate=positive+(p.topology==TOPOLOGY::HALF?0:negative);
 }else candidate=p.topology==TOPOLOGY::HALF?(input_mV>0?input_mV:0):a;
 s.output_mV=candidate>threshold?candidate-threshold:0;
 s.residual_mV=a-s.output_mV;
 if(s.output_mV){
  s.path=p.topology==TOPOLOGY::BRIDGE?(input_mV>0?5u:10u):(input_mV>0?1u:2u);
 }
 s.load_current_num=s.output_mV;
 s.source_current_num=input_mV<0?-s.output_mV:s.output_mV;
 s.source_power_num=input_mV*s.source_current_num;
 s.load_power_num=s.output_mV*s.output_mV;
 s.diode_power_num=threshold*s.output_mV;
 if(s.source_power_num!=s.load_power_num+s.diode_power_num)return false;
 out=s;return true;
}
// Preserve branch and magnitude discarded by rectification or blocking.
// Recover from sample alone plus expected profile, then recalculate both modes.
constexpr bool reconstruct(PROFILE p,const SAMPLE& s,L& out) noexcept {
 if(!valid(p)||!same(p,s.profile)||unsigned(s.sign)>2||
    s.output_mV<0||s.output_mV>p.peak_mV||s.residual_mV<0||s.residual_mV>p.peak_mV)return false;
 const L a=s.output_mV+s.residual_mV;
 if(a>p.peak_mV||(s.sign==SIGN::ZERO)!=(a==0))return false;
 const L x=s.sign==SIGN::NEGATIVE?-a:a;
 SAMPLE g{},v{};
 if(!rectify(B::MODE::GOLDEN,p,x,g)||!rectify(B::MODE::VAMPIRE,p,x,v)||!same(g,v)||!same(g,s))return false;
 out=x;return true;
}
constexpr bool pipi(PROFILE p,L expected,const SAMPLE& observed) noexcept {
 L x=0;return reconstruct(p,observed,x)&&x==expected;
}
// Continuous ideal sinusoid only (zero diode drop, resistive load).
// mean voltage = mean_pi_num / pi in mV.
// mean-square voltage = square_num / square_den in mV^2.
// RMS ripple factor squared = pi^2 / ripple_pi_den - 1.
// DC power fraction = efficiency_num / pi^2; not physical loss efficiency.
// First even-harmonic amplitude/DC=2/3 for full-wave (not RMS ripple).
struct STATISTICS {
 L mean_pi_num{},square_num{},square_den{},ripple_pi_den{},efficiency_num{};
 L diode_mean_pi_num{},diode_square_num{},diode_square_den{},piv_mV{},output_Hz{};
 L harmonic_num{},harmonic_den{};
};
constexpr bool ideal(PROFILE p,STATISTICS& out) noexcept {
 if(!valid(p)||p.drop_mV!=0)return false;
 const bool full=p.topology!=TOPOLOGY::HALF;
 const L a=p.peak_mV;
 out={full?2*a:a,a*a,full?2:4,full?8:4,full?8:4,
 a,a*a,4,p.topology==TOPOLOGY::CENTER_TAP?2*a:a,
 full?2*p.frequency_Hz:p.frequency_Hz,full?2:0,full?3:0};
 return true;
}
// Outward rational DC mean enclosure from 3.141592 < pi < 3.141593.
// No rounded pi treated as exact. Bounds in mV, positive denominator.
struct RATIO {L n{},d=1;};
struct INTERVAL {RATIO lo{},hi{};};
constexpr bool dc_bounds(PROFILE p,INTERVAL& out) noexcept {
 STATISTICS s{};if(!ideal(p,s))return false;
 out={{s.mean_pi_num*1000000,3141593},{s.mean_pi_num*1000000,3141592}};
 return true;
}
// Ideal bridge sign witness can be derived from separately observed input;
// actual previous NMOS contract remains separate, no synchronous hardware.
constexpr bool fixture() noexcept {
 constexpr A_SEED a{1,2,3,4,5};
 PROFILE p{a,TOPOLOGY::BRIDGE,12000,1000,0,50};
 SAMPLE g{},v{};L x=99;
 if(!rectify(B::MODE::GOLDEN,p,12000,g)||!rectify(B::MODE::VAMPIRE,p,-12000,v)||
    g.path!=5||v.path!=10||g.output_mV!=12000||v.output_mV!=12000||
    g.source_current_num!=12000||v.source_current_num!=-12000||
    !pipi(p,-12000,v)||!reconstruct(p,v,x)||x!=-12000)return false;
 auto bad=v;bad.path=5;if(reconstruct(p,bad,x)||x!=-12000)return false;
 STATISTICS s{};if(!ideal(p,s)||s.mean_pi_num!=24000||s.output_Hz!=100||
    s.piv_mV!=12000||s.harmonic_num!=2||s.ripple_pi_den!=8)return false;
 p.drop_mV=700;
 if(!rectify(B::MODE::GOLDEN,p,-12000,v)||v.output_mV!=10600||
    v.residual_mV!=1400||v.diode_power_num!=14840000||!pipi(p,-12000,v)||ideal(p,s))return false;
 p.topology=TOPOLOGY::HALF;
 return rectify(B::MODE::VAMPIRE,p,-12000,v)&&v.output_mV==0&&v.residual_mV==12000&&
  !v.path&&pipi(p,-12000,v);
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::MOSFETTING_R01
