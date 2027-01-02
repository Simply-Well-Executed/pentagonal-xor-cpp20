/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../VECTORLONGA_R11.hpp"
#include "BIOFIZZ_TPS_ZED_R10.hpp"
namespace GLONASS::BIOFIZZ::VECTORLONGA_XX_R11 {
namespace M=::SWE::VECTORLONGA_R11;
namespace B=TPS_ZED_R10;
using Status=B::Status;
struct Request {B::Request prior{};M::U origin_source{},reference_source{},third_source{},unit{};B::N::Vec third_mm_s{};};
struct Report {Request request{};B::Report prior{};B::Zed vector_zed{};M::Report algebra{};};
// Use the existing VECTOR neighborhood and its original operands;
// third vector is explicit. No change to ring owner, TPS or clocks.
constexpr Status project(const Request& in,const B::B::Preview& source,Report& out) noexcept {
 if(!in.origin_source||!in.reference_source||!in.third_source||!in.unit||
 !B::N::bounded(in.third_mm_s,B::N::velocity_max))return Status::REJECTED;
 Report z{};z.request=in;
 const auto r=B::project(in.prior,source,z.prior);if(r!=Status::PASS)return r;
 const auto& old=z.prior.vector.algebra;const auto frame=z.prior.vector.zed.frame.cartesian;
 const auto& k=z.prior.vector.zed.frame;
 if(in.origin_source!=k.source)return Status::REJECTED;
 M::Operand a{in.origin_source,frame,in.unit,{{{old.left.x[0],old.left.x[1],old.left.x[2]}},1}};
 M::Operand b{in.reference_source,frame,in.unit,{{{old.right.x[0],old.right.x[1],old.right.x[2]}},1}};
 M::Operand c{in.third_source,frame,in.unit,{{{in.third_mm_s.x[0],in.third_mm_s.x[1],in.third_mm_s.x[2]}},1}};
 if(M::evaluate(a,b,c,old.scale,z.algebra)!=M::Status::PASS||!M::audit(z.algebra))return Status::HOLD;
 if(z.algebra.dot_ab.n!=old.dot||z.algebra.dot_ab.d!=1)return Status::HOLD;
 for(unsigned i=0;i<3;++i)if(z.algebra.cross_ab.n.x[i]!=old.cross.x[i]||
 z.algebra.sum.n.x[i]!=old.sum.x[i]||z.algebra.difference.n.x[i]!=old.difference.x[i]||
 z.algebra.scaled.n.x[i]!=old.scaled.x[i])return Status::HOLD;
 z.vector_zed=z.prior.vector.zed;out=z;return Status::PASS;
}
struct Preview {B::B::Preview source{};Report current{};};
inline Status preview(const Request& in,const B::B::B::B::N::Input& inertia,
 const B::B::B::B::B::E::Input& exchange,const B::B::B::B::X::Request& thermal,
 const B::B::B::B::R::ZCLINE::Frame& a,const B::B::B::B::R::ZCLINE::Frame& b,
 B::B::B::B::R::PiPiPi::Layout layout,B::U x,B::U y,
 const B::B::B::B::Geometry::Box& before,const B::B::B::B::Geometry::Box& after,Preview& out) noexcept {
 Preview z{};
 const auto s=B::B::preview(in.prior.motion,inertia,exchange,thermal,a,b,layout,x,y,before,after,z.source);
 if(s!=Status::PASS)return s;
 const auto r=project(in,z.source,z.current);if(r!=Status::PASS)return r;
 out=z;return Status::PASS;
}
}
