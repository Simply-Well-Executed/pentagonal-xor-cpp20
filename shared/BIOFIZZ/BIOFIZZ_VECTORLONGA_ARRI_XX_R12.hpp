/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../VECTORLONGA_ARRI_R12.hpp"
#include "BIOFIZZ_VECTORLONGA_XX_R11.hpp"
namespace GLONASS::BIOFIZZ::VECTORLONGA_ARRI_XX_R12 {
namespace M=::SWE::VECTORLONGA_ARRI_R12;
namespace B=VECTORLONGA_XX_R11;
struct Report {B::Report source{};M::Cancellation cancellation{};M::Status cancellation_status=M::Status::HOLD;};
// No change to transport authority, current ZED, or TPS next-law state.
// A noncancellable vector is valid algebra, with unfinished workings.
constexpr B::Status project(const B::Request& in,const B::B::B::Preview& prior,Report& out) noexcept {
 Report z{};
 const auto s=B::project(in,prior,z.source);if(s!=B::Status::PASS)return s;
 z.cancellation_status=M::cancel_AB(z.source.algebra,z.cancellation);
 if(z.cancellation_status==M::Status::REJECTED)return B::Status::HOLD;
 out=z;return B::Status::PASS;
}
}
