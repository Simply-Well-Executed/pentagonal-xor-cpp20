/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../FLOMOTION_TERMINAL_R08.hpp"
#include "BIOFIZZ_INERTIA_XX_R06.hpp"
namespace GLONASS::BIOFIZZ::TERMINAL_XX_R08 {
namespace T=::GLONASS::FLOMOTION_TERMINAL_R08;
namespace B=INERTIA_XX_R06;
using Status=T::Status;
struct Preview {B::Preview prior{};T::Report terminal{};};
inline Status preview(const T::Request& terminal,const B::N::Input& inertia,
 const B::B::E::Input& exchange,const B::X::Request& request,
 const B::R::ZCLINE::Frame& a,const B::R::ZCLINE::Frame& b,B::R::PiPiPi::Layout layout,
 T::U x,T::U y,const B::Geometry::Box& before,const B::Geometry::Box& after,Preview& out) noexcept {
 Preview z{};
 const auto s=B::preview(inertia,exchange,request,a,b,layout,x,y,before,after,z.prior);
 if(s!=Status::PASS)return s;
 const auto t=T::forecast(z.prior.inertia,terminal,z.terminal);
 if(t!=Status::PASS)return t;
 out=z;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
