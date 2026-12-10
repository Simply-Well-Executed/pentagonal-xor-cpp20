/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_COOKING11_KITCHEN.hpp"
namespace GLONASS::COOKING11::FUSION_ROUTE {
namespace K=::GLONASS::COOKING11::KITCHEN;
namespace B=::BIGBANG_TEMPORAL;
namespace L=::LIKEGETSLIKE;
struct INPUT {K::BINDING binding{};B::Route route{};L::Photon launch{};L::Return observed{};
 unsigned budget{};K::WITNESS evidence{};};
constexpr K::STATUS VERIFY(const INPUT& x) noexcept {
 if(!K::VALID(x.binding)||!B::valid_route(x.route)||!x.budget||
 x.launch.id!=x.route.witness_id||x.launch.left!=x.route.left.ancestry||
 x.launch.right!=x.route.right.ancestry||x.launch.expected_and!=(x.launch.left&x.launch.right)||
 x.launch.level!=23||x.launch.port!=L::Port::local_right)return K::STATUS::REJECTED;
 if(x.evidence==K::WITNESS::MISSING)return K::STATUS::HOLD;
 if(x.evidence!=K::WITNESS::VERIFIED)return K::STATUS::REJECTED;
 return L::composition(x.route,x.launch,x.observed,x.budget)?K::STATUS::PASS:K::STATUS::REJECTED;
}
constexpr bool FIXTURES() noexcept {
 INPUT x{{1,1,1,1},B::forward,L::probe,L::simulate(L::probe,true,true,0),2,K::WITNESS::VERIFIED};
 if(VERIFY(x)!=K::STATUS::PASS)return false;
 x.evidence=K::WITNESS::MISSING;if(VERIFY(x)!=K::STATUS::HOLD)return false;
 x.launch.right=32;if(VERIFY(x)!=K::STATUS::REJECTED)return false;
 x.launch=L::probe;x.evidence=K::WITNESS::VERIFIED;x.observed.returned=false;
 return VERIFY(x)==K::STATUS::REJECTED;
}
static_assert(FIXTURES());
inline constexpr bool RELEASE_HOLD=true;
}
