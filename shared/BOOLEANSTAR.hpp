/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "PENTASTAR.hpp"
#include "XAND.hpp"

namespace swe::geometry::booleanstar {
// Static means compile-time construction and verification, not physical immobility.
// A and B select radial extension of the outer and inner vertex groups.
// The original star remains immutable. A collapsed projection is not a valid
// nondegenerate star and does not claim to preserve physical edge lengths.
struct GEOMETRY {
 bool A{},B{};
 constexpr unsigned state() const noexcept {return (unsigned(A)<<1u)|unsigned(B);}
 constexpr GEOMETRY unfold() const noexcept {return {!B,A};}
 constexpr GEOMETRY fold() const noexcept {return {B,!A};}
};
struct VIEW {
 pentastar::Star source{};
 pentastar::Polar projected[11]{};
 GEOMETRY switches{};
 bool valid{};
 bool nondegenerate{};
};
constexpr VIEW project(const pentastar::Star& source,GEOMETRY g) noexcept {
 VIEW v{};
 if(!pentastar::incidence(source))return v;
 v.source=source;v.switches=g;v.valid=true;v.nondegenerate=g.A&&g.B;
 for(unsigned i=0;i<11;++i){
  v.projected[i]=source.v[i];
  if(i&&!(i%2u?g.A:g.B))v.projected[i].radius=0;
 }
 return v;
}
// All 16 binary Boolean functions use the same four-bit truth table.
// Bit index is 2*A+B, with input order 00,01,10,11.
enum class OP : unsigned char {
 FALSE_VALUE=0,NOR=1,B_NOT_A=2,NOT_A=3,A_NOT_B=4,NOT_B=5,
 XOR=6,NAND=7,AND=8,XNOR=9,B_VALUE=10,A_IMPLIES_B=11,
 A_VALUE=12,B_IMPLIES_A=13,OR=14,TRUE_VALUE=15,
 XAND=16,NOP=17,XORP=18,QUARAN=19,QUARAM=20,QUAREN=21
};
enum class STATUS : unsigned char {HOLD,READY,INVALID};
struct RESULT {STATUS status{};bool value{};};
constexpr RESULT evaluate(OP op,bool a,bool b) noexcept {
 const unsigned m=static_cast<unsigned>(op);
 if(m<=15u)return {STATUS::READY,((m>>((unsigned(a)<<1u)|unsigned(b)))&1u)!=0};
 if(op==OP::XAND)return {STATUS::READY,SWE::XAND::XAND(a,b)};
 if(op==OP::NOP)return {STATUS::READY,a};
 // Undefined custom policies and the governance-only token never compute a value.
 if(m<=static_cast<unsigned>(OP::QUAREN))return {};
 return {STATUS::INVALID,false};
}
// A missing operand is not false. Explicit NOP preserves the accumulator.
// For ordinary operators, a present right operand is required even when
// short-circuit evaluation would make its value irrelevant.
struct STEP {OP op{};bool operand{};bool present{};};
struct TRACE {
 bool initial{};
 bool before[9]{},after[9]{};
 unsigned completed{};
 RESULT result{};
};
constexpr TRACE chain(bool initial,const STEP* steps,unsigned count) noexcept {
 TRACE t{};t.initial=initial;
 if(count>9u||(!steps&&count)){t.result.status=STATUS::INVALID;return t;}
 t.result={STATUS::READY,initial};
 for(unsigned i=0;i<count;++i){
  t.before[i]=t.result.value;
  if(!steps[i].present&&steps[i].op!=OP::NOP){t.result={};return t;}
  t.result=evaluate(steps[i].op,t.result.value,steps[i].operand);
  if(t.result.status!=STATUS::READY)return t;
  t.after[i]=t.result.value;++t.completed;
 }
 return t;
}
// Coordinate endpoint semantics from NETWORK_PRIME VISTA::POWER:
// level zero is RAW; every positive level complements the two-bit coordinate.
// This is an independent local reference, not VISTA::WALK or an execution count.
constexpr GEOMETRY vista_endpoint(GEOMETRY g,unsigned level) noexcept {
 return level?GEOMETRY{!g.A,!g.B}:g;
}
constexpr bool verify() noexcept {
 for(unsigned q=0;q<4;++q){
  GEOMETRY g{bool(q&2u),bool(q&1u)};
  if(g.fold().unfold().state()!=q||g.unfold().fold().state()!=q||
     g.unfold().unfold().unfold().unfold().state()!=q)return false;
  if(vista_endpoint(g,0).state()!=q||vista_endpoint(g,23).state()!=(q^3u))return false;
  for(unsigned m=0;m<16;++m){
   const auto r=evaluate(static_cast<OP>(m),g.A,g.B);
   if(r.status!=STATUS::READY||r.value!=bool((m>>q)&1u))return false;
  }
  if(evaluate(OP::XAND,g.A,g.B).value!=(g.A==g.B))return false;
 }
 return true;
}
static_assert(verify());
inline constexpr auto STATIC_SOURCE=pentastar::build(1000000,999999);
static_assert(project(STATIC_SOURCE,{true,true}).nondegenerate);
static_assert(!project(STATIC_SOURCE,{false,false}).nondegenerate);
}
