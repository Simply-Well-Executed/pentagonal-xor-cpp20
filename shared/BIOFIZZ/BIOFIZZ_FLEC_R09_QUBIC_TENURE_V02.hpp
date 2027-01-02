/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../THAILONGA.hpp"
#include "../GLONASS/GLONASS_GRIDMAPPING.hpp"
#include "../TOOTIFRUITIRUBIJEWELA.hpp"
#include "BIOFIZZ_FLEC_R06_MATH.hpp"
// Candidate logical occupancy and nested analytical grid. No physical optical writer.
namespace GLONASS::BIOFIZZ::FLEC_R09::QUBIC_TENURE_V02 {
namespace H=FLEC_R06;
namespace N=::GLONASS::GRIDMAPPING;
namespace F=::GLONASS::TOOTIFRUITIRUBIJEWELA;
using H::U;
inline constexpr U LIMIT=4294967296ULL;
inline constexpr unsigned CELLS=1750, VOLUMES=12;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false,PAR_RECOVERY=false;
// PAR and FILLER are one extent, never double-counted. No bytes synthesized.
using THAILONGA=::SWE::THAILONGA<U,U>; // left payload, right PAR/FILLER
struct OCCUPANCY {U capacity{};THAILONGA extent{};};
constexpr bool occupy(U capacity,U payload,OCCUPANCY& out) noexcept {
 if(!capacity||capacity>LIMIT||payload>capacity)return false;
 out={capacity,{payload,capacity-payload}};return true;
}
constexpr bool valid(const OCCUPANCY& w) noexcept {
 return w.capacity&&w.capacity<=LIMIT&&w.extent.left<=w.capacity&&
        w.extent.right==w.capacity-w.extent.left;
}
struct NATO_NATO {unsigned outer{},inner{},address{};};
constexpr bool grid(unsigned x,unsigned y,unsigned sub_x,unsigned sub_y,NATO_NATO& out) noexcept {
 unsigned a=0,b=0;
 if(!N::G(x,y,a)||!N::G(sub_x,sub_y,b))return false;
 out={a,b,CELLS*a+b};return true;
}
constexpr bool unfold(unsigned address,NATO_NATO& out) noexcept {
 if(address>=CELLS*CELLS)return false;
 out={address/CELLS,address%CELLS,address};return true;
}
// Source income scenarios, not property prices, market forecasts or geographic coordinates.
// Gain is a separate display witness on coverage, never a change to original classification.
struct RAINBOW {NATO_NATO grid{};U required{},benchmark{};H::Q coverage{},gain{},gained{};unsigned band{};F::RGB color{};};
constexpr bool rainbow(unsigned column,unsigned row,U required,U benchmark,H::Q gain,RAINBOW& out) noexcept {
 if(!required||required>1000000000ULL||!benchmark||benchmark>1000000000ULL||
    !H::valid(gain)||!gain.n)return false;
 const auto g=F::gravity(static_cast<F::I>(required),static_cast<F::I>(benchmark));
 if(!g.valid)return false;
 RAINBOW w{};w.required=required;w.benchmark=benchmark;w.gain=gain;w.band=g.band;
 if(!grid(column,row,F::income_band(static_cast<F::I>(required)),w.band,w.grid)||
    !F::color(w.band,w.color)||!H::make(benchmark,required,w.coverage)||
    !H::mul(w.coverage,gain,w.gained))return false;
 out=w;return true;
}
constexpr bool fixture() noexcept {
 OCCUPANCY w{};NATO_NATO n{};RAINBOW r{};
 if(!occupy(32768,15360,w)||!valid(w)||w.extent.right!=17408||
    !occupy(32768,32768,w)||w.extent.right||
    !occupy(32768,0,w)||w.extent.right!=32768||occupy(32768,32769,w))return false;
 if(!grid(49,34,49,34,n)||n.address!=3062499||
    !unfold(n.address,n)||n.outer!=1749||n.inner!=1749||unfold(3062500,n))return false;
 return rainbow(1,5,250000,102159,{5,1},r)&&r.band==1&&
    H::same(r.coverage,{102159,250000})&&H::same(r.gained,{102159,50000})&&
    r.grid.outer==251&&r.grid.inner==52&&r.grid.address==439302&&RELEASE_HOLD&&!PAR_RECOVERY;
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::FLEC_R09::QUBIC_TENURE_V02
