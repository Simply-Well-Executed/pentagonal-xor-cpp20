/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../BOOLEANSTAR_ABC_R33.hpp"
#include "BIOFIZZ_ARRI_XX_R32.hpp"
namespace GLONASS::BIOFIZZ::ARRI_XX_R33 {
namespace C=::SWE::BOOLEANSTAR_ABC_R33;namespace X=ARRI_XX_R32;namespace P=X::P;namespace M=X::M;namespace R=X::R;
using Result=X::Result;
struct Request {C::Ratio pi[3]{},half_angle[3]{};unsigned pi_order{},reciprocal_mask{},jig_index{};};
struct Preview {X::Preview baseline{};Request request{};C::PiArrangement pi{};C::JigArrangement jig{};
 C::Member member[64]{};unsigned active{},retired{},custody{};bool native_accepted{},publish_authorized{};};
constexpr Result status(C::Status s) noexcept {return s==C::Status::PASS?Result::PASS:s==C::Status::HOLD?Result::HOLD:Result::REJECTED;}
constexpr Result preview(const M::B::Map& m,const M::D::Snapshot& s,const M::T::Request& q,M::Digits v,R::Frame f,
 bool reverse,bool exit_requested,const P::Settings& settings,P::Scope scope,const Request& req,Preview& out) noexcept {
 Preview z{};const auto a=X::preview(m,s,q,v,f,reverse,exit_requested,settings,scope,z.baseline);if(a!=Result::PASS)return a;
 auto b=C::pi_arrange(req.pi,req.pi_order,req.reciprocal_mask,z.pi);if(b!=C::Status::PASS)return status(b);
 b=C::jig_arrange(req.jig_index,z.jig);if(b!=C::Status::PASS)return status(b);
 if(z.baseline.count!=63||z.baseline.baseline.lifecycle.custody!=64)return Result::HOLD;
 for(unsigned j=0;j<64;++j){
  if(j<63&&(z.baseline.mark[j].id!=j+1||z.baseline.mark[j].source!=scope.source))return Result::HOLD;
  b=C::member({scope.source,j+1,j==63},req.half_angle,z.member[j]);if(b!=C::Status::PASS)return status(b);
 }
 z.request=req;z.active=63;z.retired=1;z.custody=64;out=z;return Result::PASS;
}
}
