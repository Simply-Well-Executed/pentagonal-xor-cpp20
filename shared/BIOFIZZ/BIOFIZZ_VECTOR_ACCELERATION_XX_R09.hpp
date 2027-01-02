/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../FLOMOTION_ACCELERATION_R09.hpp"
#include "BIOFIZZ_TERMINAL_XX_R08.hpp"
namespace GLONASS::BIOFIZZ::VECTOR_ACCELERATION_XX_R09 {
// User-defined aliases within this version; not historical type replacement.
namespace VELULARI=::GLONASS::FLOMOTION_VELULARI_R09;
namespace VEVFA=VELULARI;
namespace VECTOR=VELULARI;
namespace ACCELERATION=::GLONASS::FLOMOTION_ACCELERATION_R09;
namespace V=VECTOR;
namespace A=ACCELERATION;
namespace B=TERMINAL_XX_R08;
using Status=V::Status;
struct Preview {B::Preview prior{};V::Report vector{};A::Report acceleration{};};
// Recompute source instruments and the historical pi witness once.
// VECTOR supplies the trajectory; ACCELERATION independently audits it.
inline Status preview(const V::Request& model,const B::B::N::Input& inertia,
 const B::B::B::E::Input& exchange,const B::B::X::Request& request,
 const B::B::R::ZCLINE::Frame& a,const B::B::R::ZCLINE::Frame& b,B::B::R::PiPiPi::Layout layout,
 V::U x,V::U y,const B::B::Geometry::Box& before,const B::B::Geometry::Box& after,Preview& out) noexcept {
 if(!model.cartesian||model.query_ms>V::H||!model.phase_digit||model.phase_digit>9)return Status::REJECTED;
 Preview z{};
 const auto s=B::preview({model.query_ms,model.phase_digit},inertia,exchange,request,a,b,layout,x,y,before,after,z.prior);
 if(s!=Status::PASS)return s;
 const auto v=V::build(z.prior.prior.inertia,model,z.prior.terminal.supine,z.vector);
 if(v!=Status::PASS)return v;
 const auto q=A::audit(z.prior.prior.inertia,z.vector,z.prior.terminal,z.acceleration);
 if(q!=Status::PASS)return q;
 out=z;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
