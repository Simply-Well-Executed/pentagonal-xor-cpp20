/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../ARRI_TPS_R29.hpp"
#include "BIOFIZZ_ARRI_XX_R28.hpp"
namespace GLONASS::BIOFIZZ::ARRI_XX_R29 {
namespace T=::SWE::ARRI_TPS_R29;namespace H=::SWE::ARRI_HEDGEHOG_R28;
using Result=T::Result;
struct Receipt {
 H::Report history{};T::Active active{};
 bool shadow_retired{},shadow_required{},native_accepted{},publish_authorized{};
 unsigned historical_identities{},active_identities{},retired_identities{};
};
// TPS (TEST PILOT SCHOOL): explicit dependency handoff, not a next physical
// law. Build independent active output and compare to both historical levels.
constexpr Result preview(const T::B::Map& m,const T::D::Snapshot& s,H::R::Fraction f,
 const T::Request& in,Receipt& out) noexcept {
 Receipt r{};
 const auto a=T::build(m,s,in,r.active);if(a!=Result::PASS)return a;
 const auto h=H::run(m,s,f,in.family[0],r.history);if(h!=Result::PASS)return h;
 if(r.history.covered!=64||r.history.count!=63||!f.d)return Result::HOLD;
 const auto& old=r.history.peacock.history.prior.compact.projection;
 for(unsigned j=0;j<63;++j){
  const auto& n=r.active.node[j];const auto& q=r.history.hedgehog[j];
  if(n.id!=q.source.local||n.source!=q.source.source||
   q.normalized.x!=n.point.x*static_cast<T::I>(f.d)||
   q.normalized.y!=n.point.y*static_cast<T::I>(f.d)||
   r.active.compact.node[n.id].owner!=old.node[n.id].owner||
   r.active.compact.node[n.id].snr_known!=old.node[n.id].snr_known||
   r.active.compact.node[n.id].snr_mdb!=old.node[n.id].snr_mdb)return Result::HOLD;
 }
 r.shadow_retired=true;r.historical_identities=64;r.active_identities=63;r.retired_identities=1;
 out=r;return Result::PASS;
}
}
