/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_COOKING11_KITCHEN.hpp"
namespace GLONASS::COOKING11::LONGAS {
namespace K=::GLONASS::COOKING11::KITCHEN;
using U=K::U;
struct RATIO {U n{},d{1};};
constexpr U GCD(U a,U b) noexcept {while(b){U r=a%b;a=b;b=r;}return a;}
struct RESULT {RATIO value{};K::STATUS status{K::STATUS::REJECTED};};
constexpr RESULT TRANSFER(RATIO quantity,RATIO fraction) noexcept {
 if(!quantity.d||!fraction.d||fraction.n>fraction.d)return {};
 U a=quantity.n,b=quantity.d,c=fraction.n,d=fraction.d;
 U g=GCD(a,b);a/=g;b/=g;g=GCD(c,d);c/=g;d/=g;
 g=GCD(a,d);a/=g;d/=g;g=GCD(c,b);c/=g;b/=g;
 if((c&&a>~U{0}/c)||b>~U{0}/d)return {};
 return {{a*c,b*d},K::STATUS::PASS};
}
// Local exact bounded adapter, not full existing LONGA arbitrary precision.
// Canonical toolong_ratio currently imports STL; transitive use remains HOLD.
static_assert(TRANSFER({23,3},{3,7}).value.n==23);
static_assert(TRANSFER({23,3},{3,7}).value.d==7);
static_assert(TRANSFER({1,0},{1,2}).status==K::STATUS::REJECTED);
static_assert(TRANSFER({~U{0},1},{1,1}).value.n==~U{0});
inline constexpr bool RELEASE_HOLD=true;
}
