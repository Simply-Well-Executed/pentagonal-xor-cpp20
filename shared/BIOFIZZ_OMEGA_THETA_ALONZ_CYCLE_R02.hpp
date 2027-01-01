/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_OMEGA_THETA_LAB_R01.hpp"
namespace SWE::BIOFIZZ::OMEGA_THETA_ALONZ_CYCLE_R02 {
namespace R=OMEGA_THETA_LAB_R01;
using W=R::W;
using Ratio=R::Ratio;
inline constexpr W MAX_CYCLE=1000000000LL;
inline constexpr W MAX_OBS_N=1000000000LL, MAX_OBS_D=1000000LL;
enum class Stage:W { arc_initial=1LL,phase_peek=2LL,climax_next=3LL };
// Model numbers have requested mA display intent only; no SI conversion inferred.
struct ModelCurrent { Ratio value{}; };
// Actual observation is supplied by caller, never derived from model numbers.
// A source ID is a reference, not authentication or proof of calibration.
struct Observation { bool present{}; W cycle{},source_id{}; Ratio milliamp{}; };
struct Input { W cycle{},m{},x{},b{}; Observation total{}; };
struct Carry { bool available{}; W from_cycle{},to_cycle{}; ModelCurrent candidate{}; };
struct Cycle {
 W cycle{},voltage_role_mx{},amperual_role_mx{},phase_role_b_squared{};
 W D_total_ohmage_model{},omega_total_resistance_model{};
 ModelCurrent arc{},phase{},climax{};
 Observation theta_total{};
 Carry next{};
 bool valid{};
};
constexpr bool observation_valid(const Observation& o,W cycle) noexcept {
 if(!o.present)return o.cycle==0LL&&o.source_id==0LL&&o.milliamp.n==0LL&&o.milliamp.d==0LL;
 return o.cycle==cycle&&o.source_id>0LL&&o.milliamp.n>=-MAX_OBS_N&&
  o.milliamp.n<=MAX_OBS_N&&o.milliamp.d>=1LL&&o.milliamp.d<=MAX_OBS_D;
}
constexpr bool evaluate(const Input& in,Cycle& out) noexcept {
 if(in.cycle<1LL||in.cycle>MAX_CYCLE||!observation_valid(in.total,in.cycle))return false;
 R::Witness w{};
 if(!R::evaluate(in.m,in.x,in.b,R::Profile::reciprocal_unit_inverse_square,w))return false;
 Cycle c{};
 c.cycle=in.cycle;c.voltage_role_mx=w.mx_left;c.amperual_role_mx=w.mx_right;
 c.phase_role_b_squared=w.b_squared;c.D_total_ohmage_model=w.base;
 c.omega_total_resistance_model=w.passive;
 c.arc={w.active_grouped};c.phase={w.active_literal};c.climax={w.rhs_literal};
 c.theta_total=in.total;
 // Only an exact, available model witness may be proposed to the next cycle.
 // No hardware action, no automatic feedback, no implicit use as a new input.
 if(c.climax.value.d>0LL&&in.cycle<MAX_CYCLE)
  c.next={true,in.cycle,in.cycle+1LL,c.climax};
 c.valid=true;out=c;return true;
}
constexpr bool select(const Cycle& c,Stage s,ModelCurrent& out) noexcept {
 if(!c.valid)return false;
 ModelCurrent v{};
 switch(s){
 case Stage::arc_initial:v=c.arc;break;
 case Stage::phase_peek:v=c.phase;break;
 case Stage::climax_next:v=c.climax;break;
 default:return false;
 }
 if(v.value.d<=0LL)return false;
 out=v;return true;
}
inline constexpr bool PHYSICAL_QUALIFIED=false,NATIVE_QUALIFIED=false,
 INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
