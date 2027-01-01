/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_MATH_DYNAMIC_RAYCASINGS_R01.hpp"
#include "BIOFIZZ_MATH_CRYPTOSTAR_R01.hpp"
#include "BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp"
namespace SWE::BIOFIZZ::DYNAMIC_RAYCASINGS_R01 {
namespace M=MATH_DYNAMIC_RAYCASINGS_R01;namespace C=MATH_CRYPTOSTAR_R01;
namespace P=QUASTAR_TONAR_PROMIBARB_R02;
using U=M::U;using W=M::W;
inline constexpr U MAX_OCCLUDERS=40ULL;
struct Occluder {U source{};M::Box box{};};
struct Request {
 U sun_source{},plant_source{},p{},stride{},start{},count{};
 M::Point sun{},target{};W spacing{};
 U occluder_count{};Occluder occluders[MAX_OCCLUDERS]{};
};
struct Ray {U residue{},first_blocker{};M::Segment path{};bool visible{};};
struct Witness {
 Request source{};M::Pattern pattern{};M::Reflection reflection{};
 Ray rays[M::MAX_PRINE]{};U rays_cast{},visible{},blocked{},denominator{};
};
// Search for the next exact positive prime in this limited graphics domain.
// Preserve the signed negative associate via existing PRINE/PRIME contract.
constexpr bool next_prine(U first,P::Duplex& out) noexcept {
 if(first<2ULL||first>M::MAX_PRINE)return false;
 for(U p=first;p<=M::MAX_PRINE;++p)
  if(M::prine(p))return P::duplex(W(p),out);
 return false;
}
// CRYPTOSTAR modular multiplication checks the sample schedule with a distinct
// implementation. Public nonsecret arithmetic; no cryptographic randomness.
constexpr bool evaluate(const Request& in,Witness& out) noexcept {
 if(!in.sun_source||!in.plant_source||in.sun_source==in.plant_source||
 !M::valid(in.sun)||!M::valid(in.target)||in.sun.z<=in.target.z||
 in.spacing<1LL||in.spacing>16LL||in.occluder_count>MAX_OCCLUDERS)return false;
 Witness w{};w.source=in;
 if(!M::pattern(in.p,in.stride,in.start,in.count,w.pattern)||!P::prime(W(in.p)))return false;
 for(U i=0ULL;i<in.count;++i){
  C::Words<1ULL> residue{};
  if(!C::mulmod<1ULL>({{i}},{{in.stride}},{{in.p}},residue)||
  (residue.word[0]+in.start)%in.p!=w.pattern.pairs[i].direct)return false;
 }
 for(U i=0ULL;i<in.occluder_count;++i){
  const auto& b=in.occluders[i];
  if(!b.source||b.source==in.sun_source||b.source==in.plant_source||!M::valid(b.box))return false;
  for(U j=0ULL;j<i;++j)if(b.source==in.occluders[j].source)return false;
 }
 if(!M::reflect(W(in.stride),W(in.p-1ULL-in.stride),w.reflection))return false;
 for(U i=0ULL;i<in.p;++i){
  if(!(w.pattern.unique_mask&(1ULL<<i)))continue;
  const M::Point light{in.sun.x+(2LL*W(i)-W(in.p-1ULL))*in.spacing,in.sun.y,in.sun.z};
  if(!M::valid(light))return false;
  Ray r{};r.residue=i;r.path={light,in.target};r.visible=true;
  for(U j=0ULL;j<in.occluder_count;++j){
   M::Intersection h{};if(!M::intersect(r.path,in.occluders[j].box,h))return false;
   if(h.blocked&&r.visible){r.visible=false;r.first_blocker=in.occluders[j].source;}
  }
  w.rays[w.rays_cast++]=r;
  if(r.visible)++w.visible;else ++w.blocked;
 }
 w.denominator=w.rays_cast;
 out=w;return true;
}
inline constexpr bool PHYSICAL_LIGHT=false,CRYPTO_RANDOM=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
