/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_PROFILE_R32.hpp"
#include "../BOOLEANSTAR_STATIC_R34.hpp"
// Three role views plus finite reverse traversal. No source or mode conflation.
namespace GLONASS::BIOFIZZ::UZUMAKI_R34 {
namespace P=PROFILE_R32;namespace S=::SWE::BOOLEANSTAR_STATIC_R34;
using U=P::U;using I=P::I;
enum class Role:unsigned {CHILD,ADULT,GRAND};
enum class View:unsigned {CHILD,ADULT,GRAND,ANTI_UZUMAKI};
struct RoleSpec {Role role{};unsigned thirds{},profile_mask{};};
// bit0 ALPINE, bit1 SUPINE. Prior Jacket candidate mapping, not people.
struct Constants {
 inline static constexpr RoleSpec role[3]={{Role::CHILD,0,2},{Role::ADULT,1,1},{Role::GRAND,2,3}};
 inline static constexpr unsigned forward[3]={0,1,2},reverse[3]={2,1,0};
 inline static constexpr unsigned max_den=1024,max_tick=1000000;
};
// ALONZ WIDE64: exact computation first, bounded representation second.
static_assert(~0u==0xffffffffu && ~0ULL==0xffffffffffffffffULL);
static_assert(3ULL*Constants::max_den<=0xffffffffULL);
static_assert(static_cast<U>(Constants::max_den)*Constants::max_tick+
 static_cast<U>(Constants::max_den)-1ULL<=0xffffffffULL);
struct Clock {unsigned phase{},advance{},denominator{},end{};};
constexpr bool valid(Clock c) noexcept {
 return c.denominator&&c.denominator<=Constants::max_den&&c.phase<c.denominator&&
 c.advance&&c.advance<=c.denominator&&c.end<=Constants::max_tick;
}
struct Phase {Role role{};unsigned numerator{},denominator{},profile_mask{},source_tick{};int direction{};};
constexpr bool at(Clock c,Role role,unsigned step,bool reverse,Phase& out) noexcept {
 const unsigned k=static_cast<unsigned>(role);
 if(!valid(c)||k>=3||step>c.end)return false;
 const U tick64=reverse?static_cast<U>(c.end)-static_cast<U>(step):static_cast<U>(step);
 const U d=static_cast<U>(c.denominator);
 const U base=(static_cast<U>(c.phase)+static_cast<U>(c.advance)*tick64)%d;
 const U den64=3ULL*d;
 const U offset=static_cast<U>(Constants::role[k].thirds)*d;
 const U num64=(3ULL*base+offset)%den64;
 // valid() proves nonzero denominator and bounded tick. Check narrowing explicitly.
 if(tick64>0xffffffffULL||den64>0xffffffffULL||num64>0xffffffffULL)return false;
 out={role,static_cast<unsigned>(num64),static_cast<unsigned>(den64),
  Constants::role[k].profile_mask,static_cast<unsigned>(tick64),reverse?-1:1};return true;
}
struct Triad {Phase lane[3]{};unsigned count{};bool reverse{};};
constexpr bool triad(Clock c,unsigned step,bool reverse,Triad& out) noexcept {
 Triad t{};t.reverse=reverse;
 for(unsigned j=0;j<3;++j){
  const unsigned k=reverse?Constants::reverse[j]:Constants::forward[j];
  if(!at(c,static_cast<Role>(k),step,reverse,t.lane[j]))return false;
  ++t.count;
 }
 out=t;return true;
}
struct ContextPair {P::Context alpine{},supine{};};
// Explicit combined request overrides only its own selected feature/axis.
// Caller settings remain unchanged; labels do not authorize physical changes.
constexpr bool pair(const P::Settings& settings,P::Scope scope,P::Feature feature,P::Axis axis,ContextPair& out) noexcept {
 if(!P::valid(scope)||!P::valid(feature)||!P::valid(axis))return false;
 ContextPair r{};P::Settings local=settings;
 if(!P::set_axis(local,feature,axis,{true,false})||!P::bind(local,scope,feature,axis,r.alpine)||
 !P::set_axis(local,feature,axis,{true,true})||!P::bind(local,scope,feature,axis,r.supine))return false;
 out=r;return true;
}
struct SweepPair {P::Sweep alpine{},supine{};};
constexpr P::Status sweep(const P::Settings& settings,P::Scope scope,P::Feature feature,P::Axis axis,
 const P::SweepRequest& q,SweepPair& out) noexcept {
 P::Settings local=settings;SweepPair r{};
 if(!P::set_axis(local,feature,axis,{true,false}))return P::Status::REJECTED;
 auto st=P::plan(local,scope,feature,axis,q,r.alpine);if(st!=P::Status::PASS)return st;
 if(!P::set_axis(local,feature,axis,{true,true}))return P::Status::REJECTED;
 st=P::plan(local,scope,feature,axis,q,r.supine);if(st!=P::Status::PASS)return st;
 out=r;return P::Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
