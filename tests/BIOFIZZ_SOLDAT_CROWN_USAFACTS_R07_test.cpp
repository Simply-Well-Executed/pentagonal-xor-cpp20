/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_SOLDAT_CROWN_USAFACTS_R07.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace R=GLONASS::BIOFIZZ::SOLDAT_CROWN_USAFACTS_R07;
namespace H=R::H;namespace X=R::X;
// USAFacts The American Dream at 250, p.34, BLS 2024.
// Row-major category; bottom, middle, top income quintiles.
constexpr R::Values source[2]={{ {14563,24093,44033,5105,11657,25378,5498,9097,16989} },
 {{711,6248,27279,3445,5676,9771,5723,10127,26891}}};
constexpr int expected[2][13]={{5,7,9,1,4,8,2,3,6,5,-3,5,-4},{1,5,9,2,3,6,4,7,8,6,-1,6,-3}};
constexpr bool fixture(unsigned block){
 R::Encoded e{};if(!R::encode(source[block],e))return false;
 X::Frame frame=e.frame;
 for(unsigned k=0;k<=144;++k){
  H::Receipt stamp{};X::Frame recovered{};R::Values decoded{};
  if(!H::press(frame,stamp)||!H::audit(stamp)||!H::unpress(stamp,recovered)||!X::same(recovered,frame))return false;
  if(!R::decode(e.key,recovered,decoded))return false;
  for(unsigned i=0;i<9;++i){
   const int r=frame.lane[i],mag=r<0?-r:r;bool found=false;
   for(unsigned j=0;j<9;++j)if(e.frame.lane[j]==mag){
    if(decoded.usd[i]!=(r<0?-source[block].usd[j]:source[block].usd[j]))return false;
    found=true;
   }
   if(!found)return false;
  }
  if(k==0)for(unsigned i=0;i<13;++i)if(stamp.slot[i]!=expected[block][i])return false;
  if(k==144){if(!R::same(decoded,source[block])||!X::same(frame,e.frame))return false;}
  else if(!X::turn(frame,k%9))return false;
 }
 for(unsigned k=144;k>0;--k)if(!X::turn(frame,(k-1)%9,true))return false;
 if(!X::same(frame,e.frame))return false;
 auto bad=source[block];bad.usd[1]=bad.usd[0];const auto previous=e;
 return !R::encode(bad,e)&&R::same(e.key,previous.key)&&X::same(e.frame,previous.frame);
}
static_assert(fixture(0));
static_assert(fixture(1));
int main(){return fixture(0)&&fixture(1)?0:1;}
