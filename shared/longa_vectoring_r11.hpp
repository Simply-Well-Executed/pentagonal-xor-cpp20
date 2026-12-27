/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "VECTORLONGA_R11.hpp"
// Native exact successor seam. Original six-lane arithmetic and LONGAS
// pairing/packing remain in longa_vectoring.hpp, unchanged.
namespace SWE::VECTORING_R11 {
namespace M=::SWE::VECTORLONGA_R11;
struct Receipt {M::Selection a{},b{},c{};M::Report proof{};};
constexpr M::Status evaluate(const M::Six& a,const M::Six& b,const M::Six& c,
 M::Mapping map,M::I scale,Receipt& out) noexcept {
 Receipt z{};
 if(!M::select(a,map,z.a)||!M::select(b,map,z.b)||!M::select(c,map,z.c))return M::Status::REJECTED;
 const auto s=M::evaluate(z.a.selected,z.b.selected,z.c.selected,scale,z.proof);
 if(s!=M::Status::PASS)return s;
 if(!M::audit(z.proof))return M::Status::HOLD;
 out=z;return M::Status::PASS;
}
}
