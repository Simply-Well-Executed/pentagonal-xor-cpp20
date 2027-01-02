/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../ARRI_HEDGEHOG_R28.hpp"
namespace GLONASS::BIOFIZZ::ARRI_XX_R28 {
namespace H=::SWE::ARRI_HEDGEHOG_R28;
struct Preview {H::Report working{};bool native_accepted{},publish_authorized{};};
// Read-only candidate receiving seam. Does not publish to live BIOFIZZ.
constexpr H::Result preview(const H::B::Map& m,const H::D::Snapshot& s,H::R::Fraction f,H::A::Request a,Preview& out) noexcept {
 Preview z{};const auto status=H::run(m,s,f,a,z.working);
 if(status!=H::Result::PASS)return status;
 out=z;return H::Result::PASS;
}
}
