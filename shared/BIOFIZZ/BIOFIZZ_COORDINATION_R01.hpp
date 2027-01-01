/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_MATH_COORDINATION_R01.hpp"
#include "BIOFIZZ_OMEGA_BRIDGE_R01.hpp"
// COORDINATION: teaching shorthand hides SHADOW, never its evidence.
namespace SWE::BIOFIZZ::COORDINATION_R01 {
namespace M=MATH_COORDINATION_R01;namespace O=M::O;namespace B=OMEGA_BRIDGE_R01;
using W=M::W;using U=M::U;
enum class Stage:U {cast=1ULL,target=2ULL,shadow=3ULL,catch_stage=4ULL};
enum class Teaching:U {throw_stage=1ULL,bounce=2ULL,catch_stage=3ULL};
struct JigLayout {M::Triangle triangle{};W x{},y{};M::HalfAngle shadow{};};
// Chosen anchors -1,0,1; spin is independent of the JIG's internal angle.
constexpr bool jig_layout(M::Jig jig,W known,M::Direction angle,W spin_quarts,JigLayout& out) noexcept {
 JigLayout w{};
 if(!M::triangle(jig,known,angle,w.triangle)||!M::half_angle(spin_quarts,w.shadow))return false;
 w.x=W(U(jig))-2LL;w.y=w.x*w.x;out=w;return true;
}
struct Request {
 U throw_endpoint{},catch_endpoint{},target_endpoint{};
 U sources[4]{}; // independent stage record identities, in fixed order
 M::PTZ cast{};W distance_m{},aperture_m{};M::Ratio mirror_slope{};
 W listen_open_ns{},listen_close_ns{};bool listening{};
};
struct Witness {
 Request source{};M::Projection cast{};M::Reflection shadow{};
 Stage stages[4]{Stage::cast,Stage::target,Stage::shadow,Stage::catch_stage};
 Teaching teaching[3]{Teaching::throw_stage,Teaching::bounce,Teaching::catch_stage};
 bool self_loop{},in_time{},geometric_catch{},modeled_catch{};
};
// One ideal planar reflection along world +Z. PTZ must cover the mirror point.
// The listening window compares exact vacuum flight time in nanoseconds.
// A valid MISS is retained; a malformed request leaves output unchanged.
// No physical CAST/CATCH, observed signal, clock, receiver or payload authority.
constexpr bool loopback(const Request& in,Witness& out) noexcept {
 if(!in.throw_endpoint||!in.catch_endpoint||!in.target_endpoint||
    in.throw_endpoint!=in.catch_endpoint||in.throw_endpoint==in.target_endpoint||
    in.listen_open_ns<0LL||in.listen_close_ns<in.listen_open_ns||in.listen_close_ns>1000000LL)return false;
 for(U i=0ULL;i<4ULL;++i){
  if(!in.sources[i])return false;
  for(U j=0ULL;j<i;++j)if(in.sources[i]==in.sources[j])return false;
 }
 Witness w{};w.source=in;w.self_loop=true;
 if(!M::project(in.cast,{0LL,0LL,in.distance_m},w.cast)||
    !M::reflect(in.distance_m,in.aperture_m,in.mirror_slope,w.shadow))return false;
 const auto t=w.shadow.roundtrip_seconds;
 const W ns_n=t.n*1000000000LL;
 w.in_time=in.listen_open_ns*t.d<=ns_n&&ns_n<=in.listen_close_ns*t.d;
 w.geometric_catch=w.cast.covered&&w.shadow.spatial_catch;
 w.modeled_catch=w.geometric_catch&&w.in_time&&in.listening;
 out=w;return true;
}
inline constexpr bool PHYSICAL_CAST=false,PHYSICAL_CATCH=false,PAYLOAD_AUTHORIZED=false,
 NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
