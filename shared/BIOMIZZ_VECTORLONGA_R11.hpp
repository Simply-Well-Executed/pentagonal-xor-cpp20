/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "VECTORLONGA_R11.hpp"
#include "BIOMIZZ_JEWELS_LONGAS_TINGZ.hpp"
namespace GLONASS::BIOMIZZ_VECTORLONGA_R11 {
namespace M=::SWE::VECTORLONGA_R11;
namespace J=::GLONASS::BIOMIZZ_JEWELS_LONGAS_TINGZ;
namespace Q=J::R;
// Explicit geometric projection of three finite JEWEL values. Does not
// alter or debit the BIOMIZZ account, LONGA ledger or TINGZ clock.
template<unsigned N>struct Input {M::U source{},frame{};J::JEWEL<N> axis[3]{};};
template<unsigned N>struct Selection {Input<N> source{};M::Selection bounded{};};
template<unsigned N>constexpr bool scalar(const J::Q<N>& q,M::Scalar& out) noexcept {
 static_assert(N>=1&&N<=64);
 if(!Q::accounting(q))return false;
 for(unsigned i=1;i<N;++i)if(q.numerator.limb[i]||q.denominator.limb[i])return false;
 const auto n=q.numerator.limb[0],d=q.denominator.limb[0];
 if(n>static_cast<M::U>(M::limit)||!d||d>static_cast<M::U>(M::limit))return false;
 out={q.negative?-static_cast<M::I>(n):static_cast<M::I>(n),d};return true;
}
template<unsigned N>constexpr bool select(const Input<N>& in,Selection<N>& out) noexcept {
 if(!in.source||!in.frame||!in.axis[0].unit)return false;
 M::Six s{in.source,in.frame,in.axis[0].unit,{}};
 for(unsigned i=0;i<6;++i)s.lane[i].d=1;
 for(unsigned i=0;i<3;++i){
  const auto& j=in.axis[i];
  if(!j.record||!j.source||j.unit!=s.unit||!scalar(j.value,s.lane[i]))return false;
 }
 Selection<N> z{};z.source=in;
 if(!M::select(s,{{0,1,2}},z.bounded))return false;
 out=z;return true;
}
template<unsigned N>struct Receipt {Selection<N> a{},b{},c{};M::Report proof{};};
template<unsigned N>constexpr M::Status evaluate(const Input<N>& a,const Input<N>& b,const Input<N>& c,
 M::I scale,Receipt<N>& out) noexcept {
 Receipt<N> z{};
 if(!select(a,z.a)||!select(b,z.b)||!select(c,z.c))return M::Status::REJECTED;
 const auto s=M::evaluate(z.a.bounded.selected,z.b.bounded.selected,z.c.bounded.selected,scale,z.proof);
 if(s!=M::Status::PASS)return s;
 if(!M::audit(z.proof))return M::Status::HOLD;
 out=z;return M::Status::PASS;
}
}
