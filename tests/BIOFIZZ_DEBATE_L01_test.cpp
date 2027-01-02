/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_DEBATE_L01.hpp"
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32)
#error Native Windows MSVC only
#endif
#if !defined(_M_IX86) && !defined(_M_X64)
#error Explicit Win32 or AMD64 target required
#endif
namespace D=GLONASS::BIOFIZZ::DEBATE_L01;
using P=D::Presence;using K=D::Kind;using S=D::OrbitStatus;
constexpr bool equal(const char* a,const char* b) noexcept {
 for(D::U i=0ULL;i<12ULL;++i){if(a[i]!=b[i])return false;if(a[i]=='\0')return true;}
 return false;
}
constexpr bool tokens() noexcept {
 struct Row { D::Token t; K k; const char* label; };
 constexpr Row rows[]={
 {{},K::missing,"ABSENT"},
 {{P::present,1,{'0'}},K::zero,"0"},
 {{P::present,1,{'1'}},K::one,"1"},
 {{P::present,4,{'N','U','L','L'}},K::null_operand,"NULL"},
 {{P::present,0,{}},K::invalid,"BAD_REQUEST"},
 {{P::present,1,{'2'}},K::invalid,"BAD_REQUEST"},
 {{P::present,2,{'-','1'}},K::invalid,"BAD_REQUEST"},
 {{P::present,2,{'0','0'}},K::invalid,"BAD_REQUEST"},
 {{P::present,2,{'0',' '}},K::invalid,"BAD_REQUEST"},
 {{P::present,2,{'0','\0'}},K::invalid,"BAD_REQUEST"},
 {{P::present,4,{'n','u','l','l'}},K::invalid,"BAD_REQUEST"},
 {{P::present,5,{'N','U','L','L'}},K::invalid,"BAD_REQUEST"},
 {{P::missing,1,{'0'}},K::invalid,"BAD_REQUEST"},
 {{static_cast<P>(99ULL),0,{}},K::invalid,"BAD_REQUEST"},
 {{P::present,1,{'0','X','Y','Z'}},K::zero,"0"}
 };
 for(const auto& r:rows){
  const auto k=D::decode(r.t);if(k!=r.k||!equal(D::display(k),r.label))return false;
  D::U v=77ULL;const bool yes=D::numeric(k,v);
  if(r.k==K::zero){if(!yes||v!=0ULL)return false;}
  else if(r.k==K::one){if(!yes||v!=1ULL)return false;}
  else if(yes||v!=77ULL)return false;
 }
 return true;
}
constexpr bool orbit_grid() noexcept {
 constexpr D::W expected[3][3]={{1,0,1},{0,-1,0},{1,0,1}};
 for(D::W u=1LL;u<=3LL;++u)for(D::W v=-1LL;v<=1LL;++v){
  D::W r=99LL;const auto s=D::orbit({P::present,u,v},r);
  if(r!=expected[u-1LL][v+1LL]||s!=(r==0LL?S::exact:S::discrepancy))return false;
 }
 D::W r=99LL;
 if(D::orbit({P::missing,2LL,0LL},r)!=S::missing||r!=99LL)return false;
 if(D::orbit({P::present,0LL,0LL},r)!=S::invalid||r!=99LL)return false;
 if(D::orbit({P::present,2LL,2LL},r)!=S::invalid||r!=99LL)return false;
 if(D::orbit({static_cast<P>(99ULL),2LL,0LL},r)!=S::invalid||r!=99LL)return false;
 return true;
}
static_assert(tokens());static_assert(orbit_grid());
int main(){return tokens()&&orbit_grid()?0:1;}
