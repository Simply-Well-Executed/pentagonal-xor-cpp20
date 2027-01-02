/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../VECTORLONGA_R11.hpp"
#include "GLONASS_VECTORSTAR.hpp"
namespace GLONASS::VECTORSTAR_VECTORLONGA_R11 {
namespace M=::SWE::VECTORLONGA_R11;
namespace V=::GLONASS::VECTORSTAR;
struct Selection {V::STATE source{};unsigned channel{},axis[3]{};M::Operand selected{};};
// Explicitly select a three-axis projection of one channel. The fourth
// axis and all other channels remain in the source witness.
constexpr bool select(const V::STATE& s,unsigned channel,const unsigned (&axes)[3],
 M::U frame,M::U unit,Selection& out) noexcept {
 if(!V::VALID(s)||channel>=5||!frame||!unit)return false;
 Selection z{};z.source=s;z.channel=channel;
 z.selected={s.channel[channel].source,frame,unit,{{},1}};
 for(unsigned i=0;i<3;++i){
  if(axes[i]>=4)return false;
  for(unsigned j=0;j<i;++j)if(axes[j]==axes[i])return false;
  z.axis[i]=axes[i];z.selected.value.n.x[i]=s.channel[channel].value.axis[axes[i]];
 }
 if(!M::valid(z.selected))return false;
 out=z;return true;
}
struct Receipt {Selection a{},b{},c{};M::Report proof{};};
constexpr M::Status evaluate(const V::STATE& s,unsigned a,unsigned b,unsigned c,
 const unsigned (&axes)[3],M::U frame,M::U unit,M::I scale,Receipt& out) noexcept {
 Receipt z{};
 if(!select(s,a,axes,frame,unit,z.a)||!select(s,b,axes,frame,unit,z.b)||
 !select(s,c,axes,frame,unit,z.c))return M::Status::REJECTED;
 const auto r=M::evaluate(z.a.selected,z.b.selected,z.c.selected,scale,z.proof);
 if(r!=M::Status::PASS)return r;
 if(!M::audit(z.proof))return M::Status::HOLD;
 out=z;return M::Status::PASS;
}
}
