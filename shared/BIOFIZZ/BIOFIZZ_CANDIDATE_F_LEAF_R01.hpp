/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// Exploratory isolated Candidate F leaf; no production type or ABI substitution.
namespace SWE::BIOFIZZ::CANDIDATE_F_LEAF_R01 {
using U=unsigned long long;
using W=long long;
static_assert(sizeof(U)==8&&sizeof(W)==8);
enum class Wireless:U { n=1ULL,g=2ULL,b=3ULL,a=4ULL,ac=5ULL };
struct Ratio {W n{},d{};};
struct PhaseRoute {Wireless from{},to{},derived{};bool numeric_defined{};};
constexpr bool coefficient(Wireless w,Ratio& out) noexcept {
 switch(w){
 case Wireless::n:out={1337LL,100LL};return true;
 case Wireless::g:out={1111LL,25LL};return true;
 case Wireless::b:out={4444LL,25LL};return true;
 default:return false;
 }
}
constexpr bool keysvinline(Wireless from,Wireless to,PhaseRoute& out) noexcept {
 if(from!=Wireless::n)return false;
 switch(to){
 case Wireless::g:out={from,to,Wireless::a,false};return true;
 case Wireless::b:out={from,to,Wireless::ac,false};return true;
 default:return false;
 }
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
