/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_ALI_R35.hpp"
#include "BIOFIZZ_ARRI_XX_R34.hpp"
namespace GLONASS::BIOFIZZ::ARRI_XX_R35 {
namespace A=ALI_R35;namespace X=ARRI_XX_R34;namespace P=X::P;namespace M=X::M;namespace R=X::R;namespace C=X::C;
using Result=X::Result;
struct Request {A::Request clocks{};unsigned step{};A::View view=A::View::ALI;A::Arena arena{};C::Ratio from{},to{};};
struct Preview {X::Preview baseline{};A::ALI ali{};A::Integral integral{};A::Power power{};
 A::Location location[64]{};unsigned count{};bool native_accepted{},publish_authorized{};};
constexpr Result preview(const M::B::Map& m,const M::D::Snapshot& s,const M::T::Request& q,M::Digits v,R::Frame f,
 bool reverse,bool exit_requested,const P::Settings& settings,P::Scope scope,const X::X::Request& base,
 X::Z::Clock historical,unsigned historical_step,const Request& req,Preview& out) noexcept {
 if(!A::valid(req.arena)||req.arena.source!=scope.source)return Result::REJECTED;
 Preview r{};
 auto st=A::evaluate(scope.source,req.clocks,req.step,req.view,r.ali);if(st!=C::Status::PASS)return X::X::status(st);
 st=A::integrate(req.from,req.to,r.integral);if(st!=C::Status::PASS)return X::X::status(st);
 const auto a=X::preview(m,s,q,v,f,reverse,exit_requested,settings,scope,base,historical,historical_step,r.baseline);
 if(a!=Result::PASS)return a;
 r.power=A::Static::power;
 for(unsigned i=0;i<64;++i){
  const auto id=r.baseline.baseline.member[i].id;C::Identity back{};
  if(id.local!=i+1||!A::locate(req.arena,id,r.location[i])||!A::recover(req.arena,r.location[i].address,back)||
   back.source!=id.source||back.local!=id.local||back.retired!=id.retired)return Result::HOLD;
  ++r.count;
 }
 out=r;return Result::PASS;
}
}
