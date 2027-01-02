/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_SOLDAT_TRENDING_R08.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace T=GLONASS::BIOFIZZ::SOLDAT_TRENDING_R08;
namespace X=T::X;namespace H=T::H;
constexpr X::Frame input[2]={{{5,7,9,1,4,8,2,3,6}},{{1,5,9,2,3,6,4,7,8}}};
constexpr unsigned counts[2][4]={{1,7,47,90},{0,8,40,97}};
constexpr bool fixture(unsigned block){
 T::Scan scan{};if(!T::scan(input[block],scan))return false;
 if(scan.first!=(block==0?93u:T::no_match))return false;
 for(unsigned i=0;i<4;++i)if(scan.count[i]!=counts[block][i])return false;
 for(unsigned k=0;k<=144;++k){
  const auto& s=scan.frame[k];if(!T::audit(s))return false;
  const int d=s.evidence.source.lane[3],j=s.evidence.source.lane[8];
  const unsigned m=(d<5?1u:0u)|(j!=9?2u:0u);
  if(s.hot!=m)return false;
  if(((s.active>>3)&1u)!=((m&1u)?0u:1u))return false;
  if(((s.active>>8)&1u)!=((m&2u)?0u:1u))return false;
  if(((s.active>>9)&1u)!=(m?0u:1u))return false;
 }
 if(!X::same(scan.frame[144].evidence.source,input[block]))return false;
 auto bad=scan.frame[0];bad.hot^=1u;if(T::audit(bad))return false;
 bad=scan.frame[0];bad.active^=1u;return !T::audit(bad);
}
static_assert(T::direction(1,2,3)==T::Direction::rising);
static_assert(T::direction(3,2,1)==T::Direction::falling);
static_assert(T::direction(1,1,1)==T::Direction::flat);
static_assert(T::direction(1,3,2)==T::Direction::mixed);
static_assert(T::direction(1,1,2)==T::Direction::mixed);
static_assert(fixture(0));static_assert(fixture(1));
int main(){return fixture(0)&&fixture(1)?0:1;}
