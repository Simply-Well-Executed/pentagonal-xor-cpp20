/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/longa_vectoring_legacy_bridge_r11.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace B=SWE::VECTORING_LEGACY_BRIDGE_R11;
namespace M=B::M;namespace O=B::Old;namespace N=B::Native;
int main(){
 O::VECTOR a{},b{},c{};
 a.lane[0]=O::NUMERAL{swe::toolong{1},swe::toolong{2}};
 b.lane[2]=O::NUMERAL{swe::toolong{-2},swe::toolong{3}};
 c.lane[4]=O::NUMERAL{swe::toolong{3},swe::toolong{5}};
 a.lane[5]=O::NUMERAL{swe::toolong{7}};
 M::Six x{},y{},z{};
 if(!B::import(a,1,7,9,x)||!B::import(b,2,7,9,y)||!B::import(c,3,7,9,z))return 1;
 N::Receipt r{};
 if(N::evaluate(x,y,z,{{0,2,4}},1,r)!=M::Status::PASS||
 r.proof.scalar_triple.n!=-6||r.proof.scalar_triple.d!=30||r.a.source.lane[5].n!=7)return 2;
 a.lane[0]=O::NUMERAL{swe::toolong{1000001}};
 if(B::import(a,1,7,9,x)||x.lane[0].n!=1||x.lane[0].d!=2)return 3;
 return 0;
}
