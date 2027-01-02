/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_MATH_GGNORE_R01.hpp"
#include "BIOFIZZ_ACTOR_QUILT_R01.hpp"
namespace SWE::BIOFIZZ::GGNORE_R01 {
namespace M=MATH_GGNORE_R01;namespace A=ACTOR_QUILT_R01;
using W=M::W;using U=M::U;
enum class Closure:U { open=0ULL,ggnore=1ULL };
struct Request {
 A::Request exchange{};
 U biofizz_source{},ggnore_source{};
 W half_side{},height{};
 Closure closure{};
};
struct FaceBinding {M::Face face{};U source{};};
struct Witness {
 Request source{};A::Witness actors{};M::Pyramid pyramid{};
 FaceBinding faces[5]{};
 bool geometric_closed{},cycle_closed{},automatic_rematch{},release_authorized{};
};
// GGNORE is explicit cycle closure, not a win, physical result, payload
// permission, approval, or deletion. No automatic replay on an open cycle either.
// Stateless witness; not a durable anti-replay ledger or global lifecycle authority.
constexpr bool evaluate(const Request& in,Witness& out) noexcept {
 if(!in.biofizz_source||!in.ggnore_source||in.biofizz_source==in.ggnore_source||
    (in.closure!=Closure::open&&in.closure!=Closure::ggnore))return false;
 for(U i=0ULL;i<3ULL;++i)
  if(in.biofizz_source==in.exchange.actor_sources[i]||in.ggnore_source==in.exchange.actor_sources[i])return false;
 for(U i=0ULL;i<4ULL;++i)
  if(in.biofizz_source==in.exchange.coordination.sources[i]||in.ggnore_source==in.exchange.coordination.sources[i])return false;
 Witness w{};w.source=in;
 if(!M::build(in.half_side,in.height,w.pyramid)||!M::closed_topology(w.pyramid)||
    !A::evaluate(in.exchange,w.actors))return false;
 w.faces[0]={M::Face::biofizz,in.biofizz_source};
 w.faces[1]={M::Face::buf33,w.actors.buf33.source};
 w.faces[2]={M::Face::vec9a,w.actors.vec9a.source};
 w.faces[3]={M::Face::sixndy,w.actors.sixndy.source};
 w.faces[4]={M::Face::ggnore,in.ggnore_source};
 w.geometric_closed=true;w.cycle_closed=in.closure==Closure::ggnore;
 out=w;return true;
}
inline constexpr bool PHYSICAL_RF_VERIFIED=false,RELEASE_AUTHORIZED=false,
 DURABLE_REPLAY_GUARD=false,NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
