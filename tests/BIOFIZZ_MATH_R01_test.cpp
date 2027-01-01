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
#include "../shared/BIOFIZZ/BIOFIZZ_MATH_R01.hpp"
namespace {
namespace M=SWE::BIOFIZZ::MATH_R01;
using U=M::U;using W=M::W;
constexpr bool f11(U first) noexcept {
 if(first>=9ULL)return false;
 constexpr U a[9]={0ULL,1ULL,5ULL,99ULL,100ULL,206ULL,705ULL,909ULL,999ULL};
 for(U i=0ULL;i<9ULL;++i)for(U j=0ULL;j<9ULL;++j){
  const U x=a[(first+i)%9ULL],y=a[j];M::Product p{};
  if(!M::multiply3(x,y,p)||p.a!=x||p.b!=y||p.value!=x*y)return false;
  if(x==705ULL&&y==206ULL&&p.value!=145230ULL)return false;
 }
 M::Product p{17ULL,19ULL,323ULL};
 return !M::multiply3(1000ULL,1ULL,p)&&p.a==17ULL&&p.b==19ULL&&p.value==323ULL&&
 !M::multiply3(1ULL,~0ULL,p)&&p.a==17ULL&&p.b==19ULL&&p.value==323ULL;
}
constexpr bool same(M::Circle a,M::Circle b) noexcept {
 return a.x==b.x&&a.y==b.y&&a.radius==b.radius&&a.sum_squares==b.sum_squares&&
 a.radius_squared==b.radius_squared&&a.on_circle==b.on_circle;
}
constexpr bool f12() noexcept {
 constexpr W sq[11]={25LL,16LL,9LL,4LL,1LL,0LL,1LL,4LL,9LL,16LL,25LL};
 M::Circle c{};U hits=0ULL;
 for(W r=1LL;r<=5LL;++r)for(W x=-5LL;x<=5LL;++x)for(W y=-5LL;y<=5LL;++y){
  const W ax=x<0LL?-x:x,ay=y<0LL?-y:y;
  const bool expected=(ax==r&&ay==0LL)||(ay==r&&ax==0LL)||
    (r==5LL&&((ax==3LL&&ay==4LL)||(ax==4LL&&ay==3LL)));
  if(!M::circle(x,y,r,c)||c.x!=x||c.y!=y||c.radius!=r||
   c.sum_squares!=sq[x+5LL]+sq[y+5LL]||c.radius_squared!=sq[r+5LL]||
   c.on_circle!=expected)return false;
  if(expected)++hits;
 }
 const auto seed=c;
 return hits==28ULL&&!M::circle(0LL,0LL,0LL,c)&&same(c,seed)&&
 !M::circle(0LL,0LL,1000001LL,c)&&same(c,seed)&&
 !M::circle(-1000001LL,0LL,1LL,c)&&same(c,seed)&&
 !M::circle(0LL,1000001LL,1LL,c)&&same(c,seed);
}
constexpr bool same(M::Root a,M::Root b) noexcept {
 return a.radicand==b.radicand&&a.degree==b.degree&&a.floor==b.floor&&
 a.remainder==b.remainder&&a.exact==b.exact;
}
constexpr bool root_case(U n,U d,U expected,U residual) noexcept {
 M::Root w{};
 return M::root(n,d,w)&&w.radicand==n&&w.degree==d&&w.floor==expected&&
 w.remainder==residual&&w.exact==(residual==0ULL);
}
constexpr bool f13_small(U d) noexcept {
 U f=0ULL,p=0ULL;
 for(U n=0ULL;n<=256ULL;++n){
  const U next=f+1ULL;
  const U np=d==2ULL?next*next:next*next*next;
  if(np==n){f=next;p=np;}
  if(!root_case(n,d,f,n-p))return false;
 }
 return true;
}
constexpr bool f13_edges() noexcept {
 if(!root_case(81ULL,2ULL,9ULL,0ULL)||!root_case(2025ULL,2ULL,45ULL,0ULL)||
 !root_case(64ULL,2ULL,8ULL,0ULL)||!root_case(25ULL,2ULL,5ULL,0ULL)||
 !root_case(343ULL,3ULL,7ULL,0ULL)||!root_case(4096ULL,3ULL,16ULL,0ULL)||
 !root_case(M::RADICAND_MAX,2ULL,1000000000ULL,0ULL)||
 !root_case(M::RADICAND_MAX,3ULL,1000000ULL,0ULL)||
 !root_case(M::RADICAND_MAX-1ULL,2ULL,999999999ULL,1999999998ULL)||
 !root_case(M::RADICAND_MAX-1ULL,3ULL,999999ULL,2999997000000ULL))return false;
 M::Root w{81ULL,2ULL,9ULL,0ULL,true};const auto seed=w;
 return !M::root(81ULL,0ULL,w)&&same(w,seed)&&!M::root(81ULL,4ULL,w)&&same(w,seed)&&
 !M::root(M::RADICAND_MAX+1ULL,2ULL,w)&&same(w,seed);
}
constexpr bool division_case(U n) noexcept {
 const auto w=M::divide5(n);
 return w.dividend==n&&w.quotient==n/5ULL&&w.remainder==n%5ULL&&
 w.remainder<5ULL&&5ULL*w.quotient+w.remainder==n;
}
constexpr bool f14() noexcept {
 for(U n=0ULL;n<=999ULL;++n)if(!division_case(n))return false;
 constexpr U top=~0ULL;
 return division_case(top)&&division_case(top-1ULL)&&division_case(top-4ULL);
}
static_assert(f11(0ULL));
static_assert(f12());
static_assert(f13_small(2ULL));
static_assert(f13_small(3ULL));
static_assert(f13_edges());
static_assert(f14());
static_assert(M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED);
}
int main(){
 volatile U start=0ULL;
 return f11(start%9ULL)&&f12()&&f13_small(2ULL)&&f13_small(3ULL)&&f13_edges()&&f14()?0:1;
}
