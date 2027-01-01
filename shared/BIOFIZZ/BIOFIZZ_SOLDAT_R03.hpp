/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_SOLDAT_R02.hpp"
namespace GLONASS::BIOFIZZ::SOLDAT_R03 {
namespace P=SOLDAT_R02;namespace S=SOLDAT_R01;
using S::Normal;using S::Status;
inline constexpr unsigned revolutions=48,quarters=192;
enum class Axis:unsigned { X,Y,Z };
struct DivisionStep {unsigned digit{},partial{},quotient{},remainder{};};
struct Division {DivisionStep step[5]{};unsigned count{},quotient{},remainder{};};
// Decimal long division, no modulo/parity shortcut. Fixed fixture bounds.
constexpr bool divide(const unsigned* digits,unsigned count,unsigned divisor,Division& out) noexcept {
 if(!digits||!count||count>5||!divisor||divisor>360)return false;
 Division d{};d.count=count;
 for(unsigned i=0;i<count;++i){
  if(digits[i]>9)return false;
  unsigned r=d.remainder*10+digits[i],q=0;const unsigned partial=r;
  while(r>=divisor){r-=divisor;++q;}
  d.step[i]={digits[i],partial,q,r};d.quotient=d.quotient*10+q;d.remainder=r;
 }
 out=d;return true;
}
struct Frame {Normal x{1,0,0},y{0,1,0},z{0,0,1};};
constexpr bool same(Frame a,Frame b) noexcept {
 return S::same(a.x,b.x)&&S::same(a.y,b.y)&&S::same(a.z,b.z);
}
constexpr Normal turn(Normal p,Axis a) noexcept {
 return a==Axis::X?Normal{p.x,-p.z,p.y}:
 a==Axis::Y?Normal{p.z,p.y,-p.x}:Normal{-p.y,p.x,p.z};
}
constexpr Frame turn(Frame f,Axis a) noexcept {return {turn(f.x,a),turn(f.y,a),turn(f.z,a)};}
constexpr Normal corner(Frame f) noexcept {
 return {f.x.x+f.y.x+f.z.x,f.x.y+f.y.y+f.z.y,f.x.z+f.y.z+f.z.z};
}
struct Witness {Frame station[quarters+1]{};Axis axis[quarters]{};unsigned completed{};Division groups{},degrees{};};
constexpr bool build(Witness& out) noexcept {
 Witness w{};const unsigned a[]={4,8},b[]={1,7,2,8,0};
 if(!divide(a,2,3,w.groups)||w.groups.quotient!=16||w.groups.remainder||
 !divide(b,5,360,w.degrees)||w.degrees.quotient!=48||w.degrees.remainder)return false;
 unsigned j=0;
 for(unsigned group=0;group<w.groups.quotient;++group){
  for(unsigned k=0;k<3;++k){
   const auto ax=static_cast<Axis>(k);
   for(unsigned q=0;q<4;++q){
    w.axis[j]=ax;w.station[j+1]=turn(w.station[j],ax);++j;
   }
  }
 }
 w.completed=j;out=w;return true;
}
constexpr bool same_division(const Division& a,const Division& b) noexcept {
 if(a.count!=b.count||a.quotient!=b.quotient||a.remainder!=b.remainder)return false;
 for(unsigned i=0;i<5;++i){
  const auto x=a.step[i],y=b.step[i];
  if(x.digit!=y.digit||x.partial!=y.partial||x.quotient!=y.quotient||x.remainder!=y.remainder)return false;
 }
 return true;
}
constexpr bool audit(const Witness& w) noexcept {
 if(w.completed!=quarters)return false;
 Witness expected{};if(!build(expected)||!same_division(w.groups,expected.groups)||
 !same_division(w.degrees,expected.degrees))return false;
 for(unsigned i=0;i<=quarters;++i){
  if(!same(w.station[i],expected.station[i]))return false;
  if(i<quarters&&w.axis[i]!=expected.axis[i])return false;
 }
 return S::same(corner(w.station[quarters]),{1,1,1})&&
 S::same(w.station[quarters].z,{0,0,1});
}
// Completion gate is protocol-defined, not a claim of first geometric return.
// All full revolutions individually restore orientation. No operand sign changes.
template<unsigned N> class Bridge {
 P::Bridge<N> prior_;Witness witness_{};bool ready_{};
public:
 explicit constexpr Bridge(S::A::Scope scope,const Witness& w) noexcept:
 prior_(scope),witness_(w),ready_(audit(w)){}
 constexpr S::A::Outcome execute(const P::Request<N>& r,P::Value<N>& out) noexcept {
  if(!ready_)return {Status::HOLD,S::A::Admission::SCOPE_REJECTED};
  return prior_.execute(r,out);
 }
 constexpr bool inspect(S::Summary& out)const noexcept{return ready_&&audit(witness_)&&prior_.audit(out);}
 constexpr unsigned size()const noexcept{return prior_.size();}
};
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
