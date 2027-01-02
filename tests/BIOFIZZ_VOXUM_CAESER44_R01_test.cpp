/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
    (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_VOXUM_CAESER44_R01.hpp"
namespace {
using namespace SWE::BIOFIZZ::VOXUM_CAESER44_R01;
constexpr Frame sample() noexcept {
 Frame x{};x.ground={42ULL,0x1234ULL,false};
 for(U i=0ULL;i<10ULL;++i){
  x.finger[i].role=static_cast<Role>(i);
  x.finger[i].source=100ULL+i;x.finger[i].present=i!=7ULL;
  for(U k=0ULL;k<9ULL;++k)x.finger[i].payload.lane[k]=16ULL*i+k;
 }
 return x;
}
constexpr bool one(U steps,U reference_steps) noexcept {
 const Frame x=sample();Frame r{},z{};
 // Same-author independent-form oracle: repeated one-position moves.
 U ids[10]={0,5,6,1,2,7,8,3,4,9};
 for(U s=0ULL;s<reference_steps;++s){
  const U first=ids[0];
  for(U i=0ULL;i<9ULL;++i)ids[i]=ids[i+1ULL];
  ids[9]=first;
 }
 if(!roll(x,steps,r)||!(r.ground==x.ground))return false;
 for(U i=0ULL;i<10ULL;++i)if(!(r.finger[i]==x.finger[ids[i]]))return false;
 return unroll(r,steps,z)&&z==x;
}
constexpr bool regression() noexcept {
 for(U n=0ULL;n<=44ULL;++n)if(!one(n,n))return false;
 if(!one(~U{0},5ULL))return false;
 const Frame x=sample();Frame r{},z{};
 constexpr U expected[10]={2,7,8,3,4,9,0,5,6,1};
 if(!caeser44(x,r))return false;
 for(U i=0ULL;i<10ULL;++i)if(static_cast<U>(r.finger[i].role)!=expected[i])return false;
 if(!uncaeser44(r,z)||!(z==x))return false;
 for(U i=0ULL;i<10ULL;++i){
  Frame bad=x;bad.finger[i].role=static_cast<Role>(10ULL);z=x;
  if(caeser44(bad,z)||!(z==x))return false;
  bad=r;bad.finger[i].role=static_cast<Role>(10ULL);
  if(uncaeser44(bad,z)||!(z==x))return false;
 }
 z=x;if(!caeser44(z,z)||!(z==r)||!uncaeser44(z,z)||!(z==x))return false;
 z=x;z.ground={42ULL,0ULL,true};Frame p{},q{};
 return caeser44(z,p)&&uncaeser44(p,q)&&q==z&&p.ground.present;
}
static_assert(regression());
}
int main(){return regression()?0:1;}
