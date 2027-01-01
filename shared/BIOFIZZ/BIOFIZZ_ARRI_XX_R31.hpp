/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../ARRI_REASONABLE_R31.hpp"
namespace GLONASS::BIOFIZZ::ARRI_XX_R31 {
namespace M=::SWE::ARRI_REASONABLE_R31;namespace R=M::R;
using Result=M::Result;
struct Preview {
 M::Report reasonable{};R::Candidate topaz{};R::Receipt lifecycle{};
 Result lifecycle_status=Result::HOLD;
 bool native_accepted{},publish_authorized{};
};
// Scoped read-only receiving seam; display correction is independent of exit.
// Full TOPAZ comparison still required; a non-requested D exit stays HOLD.
constexpr Result preview(const M::B::Map& m,const M::D::Snapshot& s,
 const M::T::Request& q,M::Digits v,R::Frame f,bool reverse,bool exit_requested,Preview& out) noexcept {
 Preview z{};const auto a=M::build(m,s,q,v,z.reasonable);if(a!=Result::PASS)return a;
 const auto b=R::propose(m,s,q,f,reverse,z.topaz);if(b!=Result::PASS)return b;
 z.lifecycle_status=R::verify(m,s,q,f,z.topaz,63,exit_requested,z.lifecycle);
 if(z.lifecycle_status!=(exit_requested?Result::PASS:Result::HOLD)||z.lifecycle.checked!=63)return Result::HOLD;
 out=z;return Result::PASS;
}
}
