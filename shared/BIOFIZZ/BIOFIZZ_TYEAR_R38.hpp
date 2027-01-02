// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_TYEAR_R37.hpp"
#include "../ARRI_RATIONAL_D_R30.hpp"
#include "../../include/NUTMEG_TALON_SAPPHIRE.hpp"
namespace GLONASS::BIOFIZZ::TYEAR_R38 {
namespace T=TYEAR;namespace R=::SWE::ARRI_RATIONAL_D_R30;
namespace S=::pxor::nutmeg::talon_sapphire;
using T::Ratio;using T::Status;using T::Op;
constexpr bool same(Ratio a,R::Rational b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr Status square(Ratio x,Ratio& out) noexcept {return T::arithmetic(Op::MUL,x,x,out);}
constexpr Status numeric(const R::Witness& w) noexcept {
 Ratio x{},y{},z{},xx{},yy{},zz{},xy{},zy{},xyz{};
 auto s=T::admit(w.delta.x,1024,x);if(s!=Status::PASS)return s;
 s=T::admit(w.delta.y,1024,y);if(s!=Status::PASS)return s;
 s=T::admit(w.delta.z,1024,z);if(s!=Status::PASS)return s;
 if(!same(x,w.x)||!same(y,w.y)||!same(z,w.z))return Status::REJECTED;
 s=square(x,xx);if(s!=Status::PASS)return s;
 s=square(y,yy);if(s!=Status::PASS)return s;
 s=square(z,zz);if(s!=Status::PASS)return s;
 s=T::arithmetic(Op::ADD,xx,yy,xy);if(s!=Status::PASS)return s;
 s=T::arithmetic(Op::ADD,zz,yy,zy);if(s!=Status::PASS)return s;
 s=T::arithmetic(Op::ADD,xy,zz,xyz);if(s!=Status::PASS)return s;
 return same(xy,w.xy2)&&same(zy,w.zy2)&&same(xyz,w.xyz2)?Status::PASS:Status::REJECTED;
}
// Historical proof remains authority. TYEAR independently audits exactly
// the authorized budget of numeric witnesses; no new exit or publication rule.
constexpr R::Result topaz_verify(const R::B::Map& m,const R::D::Snapshot& snap,const R::T::Request& q,
 R::Frame frame,const R::Candidate& c,unsigned budget,bool exit_requested,R::Receipt& out) noexcept {
 Ratio admitted{};if(T::admit_unsigned(budget,admitted)!=Status::PASS||budget>63)return R::Result::REJECTED;
 R::Receipt r{};const auto s=R::verify(m,snap,q,frame,c,budget,exit_requested,r);
 if(s==R::Result::REJECTED)return s;
 if(r.checked!=budget||r.active!=63||!R::same(r.frame,frame))return R::Result::HOLD;
 for(unsigned i=0;i<budget;++i){
  const auto n=numeric(c.node[c.reverse?62-i:i]);
  if(n!=Status::PASS)return n==Status::REJECTED?R::Result::REJECTED:R::Result::HOLD;
 }
 // Preserve historical diagnostic receipt on incomplete comparison.
 out=r;return s;
}
// Packed bytes, generation and identity are not arithmetic operands.
// Only the numeric proof budget is routed; the original proof controls status.
constexpr S::Receipt sapphire_prove(const S::L::Gate& expected,const S::L::Bus& observed,unsigned budget) noexcept {
 Ratio admitted{};if(T::admit_unsigned(budget,admitted)!=Status::PASS)return {S::State::HOLD,0};
 return S::prove(expected.data(),32,observed.data(),32,static_cast<unsigned>(admitted.n));
}
constexpr S::Status sapphire_step(const S::L::Gate& expected,const S::L::Bus& observed,unsigned permit,S::L::Bus& out) noexcept {
 Ratio admitted{};if(T::admit_unsigned(permit,admitted)!=Status::PASS)return S::Status::HOLD;
 return S::step(expected.data(),32,observed.data(),32,static_cast<unsigned>(admitted.n),out.data(),32);
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
