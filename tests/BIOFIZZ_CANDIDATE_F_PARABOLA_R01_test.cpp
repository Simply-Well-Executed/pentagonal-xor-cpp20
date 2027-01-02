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
#include "../shared/BIOFIZZ/BIOFIZZ_CANDIDATE_F_PARABOLA_R01.hpp"
namespace {
namespace M=SWE::BIOFIZZ::CANDIDATE_F_PARABOLA_R01;
using U=M::U;using W=M::W;
constexpr bool f6() noexcept {
 U yes=0ULL;
 for(U a=1ULL;a<=9ULL;++a)for(U b=0ULL;b<=9ULL;++b)for(U d=1ULL;d<=9ULL;++d){
  const U n=10ULL*a+b;
  const bool expected=n%d==0ULL&&n/d==a+b;
  U q=777ULL;
  if(M::digit_sum_divide(a,b,d,q)!=expected)return false;
  if(expected){++yes;if(q!=n/d)return false;}
  else if(q!=777ULL)return false;
 }
 U q=777ULL;
 return yes==14ULL&&!M::digit_sum_divide(0ULL,4ULL,4ULL,q)&&
 !M::digit_sum_divide(10ULL,4ULL,4ULL,q)&&!M::digit_sum_divide(2ULL,10ULL,4ULL,q)&&
 !M::digit_sum_divide(2ULL,4ULL,0ULL,q)&&!M::digit_sum_divide(2ULL,4ULL,10ULL,q)&&q==777ULL;
}
constexpr bool f7() noexcept {
 constexpr U cp[7]={0x03C1ULL,0x03BCULL,0x03C9ULL,0x0394ULL,0x46ULL,0x76ULL,0x03BBULL};
 for(U i=0ULL;i<7ULL;++i){M::Meaning m{};if(!M::quiz_symbol(cp[i],m)||U(m)!=i+1ULL)return false;}
 M::Meaning m=M::Meaning::density;
 return !M::quiz_symbol(0ULL,m)&&!M::quiz_symbol(0x03A9ULL,m)&&
 !M::quiz_symbol(~0ULL,m)&&m==M::Meaning::density;
}
constexpr bool f8() noexcept {
 constexpr U expected[9]={1ULL,2ULL,9ULL,64ULL,625ULL,7776ULL,117649ULL,2097152ULL,43046721ULL};
 M::PowerWitness w{};
 for(U x=1ULL;x<=9ULL;++x){
  if(!M::self_power(x,w)||w.x!=x||w.power!=expected[x-1ULL]||w.rhs!=9ULL||w.root!=(x==3ULL))return false;
 }
 return !M::self_power(0ULL,w)&&!M::self_power(10ULL,w)&&w.x==9ULL&&
 w.power==43046721ULL&&w.rhs==9ULL&&!w.root;
}
constexpr bool f9() noexcept {
 constexpr W square[15]={49LL,36LL,25LL,16LL,9LL,4LL,1LL,0LL,1LL,4LL,9LL,16LL,25LL,36LL,49LL};
 M::EnergyWitness w{};
 for(W k=1LL;k<=5LL;++k)for(W d=-7LL;d<=7LL;++d){
  if(!M::spring(k,d,w)||w.stiffness!=k||w.displacement!=d||w.twice_energy!=k*square[d+7LL])return false;
 }
 if(!M::spring(1000000LL,-1000000LL,w)||w.twice_energy!=1000000000000000000LL)return false;
 return !M::spring(0LL,1LL,w)&&!M::spring(1000001LL,1LL,w)&&
 !M::spring(1LL,-1000001LL,w)&&!M::spring(1LL,1000001LL,w)&&
 w.stiffness==1000000LL&&w.displacement==-1000000LL&&w.twice_energy==1000000000000000000LL;
}
constexpr bool f10() noexcept {
 M::DigitWitness w{};
 for(U d=1ULL;d<=20ULL;++d)for(U r=0ULL;r<d;++r)for(U b=0ULL;b<=9ULL;++b){
  U n=10ULL*r+b,q=0ULL;
  while(n>=d){n-=d;++q;}
  if(!M::division_step(d,r,b,w)||w.divisor!=d||w.prior_remainder!=r||
     w.digit!=b||w.quotient_digit!=q||w.remainder!=n)return false;
 }
 U q=0ULL,r=0ULL;constexpr U digits[3]={6ULL,3ULL,3ULL};
 for(U i=0ULL;i<3ULL;++i){
  if(!M::division_step(3ULL,r,digits[i],w))return false;
  q=10ULL*q+w.quotient_digit;r=w.remainder;
 }
 if(q!=211ULL||r!=0ULL)return false;
 if(!M::division_step(1000000000ULL,999999999ULL,9ULL,w)||w.quotient_digit!=9ULL||w.remainder!=999999999ULL)return false;
 return !M::division_step(0ULL,0ULL,0ULL,w)&&!M::division_step(1000000001ULL,0ULL,0ULL,w)&&
 !M::division_step(3ULL,3ULL,0ULL,w)&&!M::division_step(3ULL,0ULL,10ULL,w)&&
 w.divisor==1000000000ULL&&w.prior_remainder==999999999ULL&&w.digit==9ULL&&w.quotient_digit==9ULL&&w.remainder==999999999ULL;
}
constexpr bool geometry(W first) noexcept {
 if(first<0LL||first>14LL)return false;
 constexpr W y[15]={49LL,36LL,25LL,16LL,9LL,4LL,1LL,0LL,1LL,4LL,9LL,16LL,25LL,36LL,49LL};
 M::Point p{};
 W sum=0LL;
 for(W i=0LL;i<15LL;++i){
  const W x=1LL+(first+i)%15LL;
  if(!M::unfold(x,p)||p.slot!=x||p.centered!=x-8LL||
     p.ordinate!=y[x-1LL]||p.ordinate!=x*x-16LL*x+64LL)return false;
  sum+=p.ordinate;
 }
 if(!M::unfold(8LL,p)||p.ordinate!=0LL)return false;
 return sum==280LL&&!M::unfold(0LL,p)&&!M::unfold(16LL,p)&&
 !M::unfold(-1LL,p)&&p.slot==8LL&&p.centered==0LL&&p.ordinate==0LL;
}
static_assert(f6()&&f7()&&f8()&&f9()&&f10()&&geometry(0LL));
static_assert(M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED);
}
int main(){
 volatile W start=0LL;
 return f6()&&f7()&&f8()&&f9()&&f10()&&geometry(start%15LL)?0:1;
}
