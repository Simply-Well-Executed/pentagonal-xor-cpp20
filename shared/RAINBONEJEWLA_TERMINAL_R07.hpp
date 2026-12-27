/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_JEWELAJEWLA.hpp"
namespace GLONASS::RAINBONEJEWLA_TERMINAL_R07 {
namespace J=::GLONASS::QUARTZE::JEWELAJEWLA;
using U=unsigned long long;
inline constexpr unsigned digits=1000,guard_fraction=1020,capacity=1022;
inline constexpr U fastpi_n=31789,fastpi_d=10000;
// Immutable authoring-certified decimal prefix of mathematical pi, no
// decimal point stored. STATPI here is a proposed precision lane, not the
// existing executable policy of the same name.
inline constexpr char pi_guard[]=
 "31415926535897932384626433832795028841971693993751058209749445923078164062862089"
 "98628034825342117067982148086513282306647093844609550582231725359408128481117450"
 "28410270193852110555964462294895493038196442881097566593344612847564823378678316"
 "52712019091456485669234603486104543266482133936072602491412737245870066063155881"
 "74881520920962829254091715364367892590360011330530548820466521384146951941511609"
 "43305727036575959195309218611738193261179310511854807446237996274956735188575272"
 "48912279381830119491298336733624406566430860213949463952247371907021798609437027"
 "70539217176293176752384674818467669405132000568127145263560827785771342757789609"
 "17363717872146844090122495343014654958537105079227968925892354201995611212902196"
 "08640344181598136297747713099605187072113499999983729780499510597317328160963185"
 "95024459455346908302642522308253344685035261931188171010003137838752886587533208"
 "38142061717766914730359825349042875546873115956286388235378759375195778185778053"
 "2171226806613001927876611195909216420198938095257201065485863";
static_assert(sizeof(pi_guard)==guard_fraction+2);
struct Big {unsigned char d[capacity]{};}; // little endian radix ten
constexpr int compare(const Big& a,const Big& b) noexcept {
 for(unsigned i=capacity;i>0;--i){
  if(a.d[i-1]!=b.d[i-1])return a.d[i-1]<b.d[i-1]?-1:1;
 }
 return 0;
}
constexpr bool increment(Big& a) noexcept {
 for(unsigned i=0;i<capacity;++i){
  if(a.d[i]<9){++a.d[i];return true;}a.d[i]=0;
 }
 return false;
}
constexpr bool subtract(Big& a,const Big& b) noexcept {
 if(compare(a,b)<0)return false;
 int borrow=0;
 for(unsigned i=0;i<capacity;++i){
  int v=static_cast<int>(a.d[i])-static_cast<int>(b.d[i])-borrow;
  borrow=v<0?1:0;if(borrow)v+=10;a.d[i]=static_cast<unsigned char>(v);
 }
 return !borrow;
}
constexpr bool shift(Big& a) noexcept {
 if(a.d[capacity-1])return false;
 for(unsigned i=capacity-1;i>0;--i)a.d[i]=a.d[i-1];
 a.d[0]=0;return true;
}
struct Prefix {unsigned char d[digits]{};}; // integer digit, then 999 fractional digits
constexpr bool equal(const Prefix& a,const Prefix& b) noexcept {
 for(unsigned i=0;i<digits;++i)if(a.d[i]!=b.d[i])return false;
 return true;
}
constexpr bool divide(Big rem,const Big& den,Prefix& out) noexcept {
 if(compare(den,{})==0)return false;
 Prefix z{};
 for(unsigned i=0;i<digits;++i){
  unsigned q=0;
  while(compare(rem,den)>=0){if(q==9||!subtract(rem,den))return false;++q;}
  z.d[i]=static_cast<unsigned char>(q);
  if(i+1<digits&&!shift(rem))return false;
 }
 out=z;return true;
}
struct Report {Prefix statpi{},ratio{};unsigned phase_digit{};};
// Each lane is a decimal prefix, not a rounded scalar. Ratio exact bounds
// follow from FASTPI/(pi_floor+ulp) <= FASTPI/pi <= FASTPI/pi_floor.
// Agreement of both truncations certifies the common 1000-digit prefix,
// conditional on the independently authored pi guard.
inline bool calculate(unsigned phase_digit,Report& out) noexcept {
 if(!phase_digit||phase_digit>9)return false;
 Big lower{},upper{},numerator{};
 Report z{};z.phase_digit=phase_digit;
 for(unsigned i=0;i<=guard_fraction;++i){
  const char c=pi_guard[i];if(c<'0'||c>'9')return false;
  lower.d[guard_fraction-i]=static_cast<unsigned char>(c-'0');
  if(i<digits)z.statpi.d[i]=static_cast<unsigned char>(c-'0');
 }
 upper=lower;if(!increment(upper))return false;
 U n=fastpi_n;
 for(unsigned i=guard_fraction-4;n;++i){if(i>=capacity)return false;
  numerator.d[i]=static_cast<unsigned char>(n%10);n/=10;}
 Prefix a{},b{};
 if(!divide(numerator,upper,a)||!divide(numerator,lower,b)||!equal(a,b))return false;
 z.ratio=a;out=z;return true;
}
enum class Lane:unsigned {STATPI,FASTPI_OVER_STATPI,TERMINAL_RADIAN};
struct Digit {U address{};unsigned value{};bool fractional{};};
// RAINBONEJEWLA: actual historical JEWELAJEWLA coordinate/inverse.
// Terminal lane has 1000 fractional digits: 999 zeros then n.
// No allocation of the JEWELAJEWLA cube; each address is a coordinate.
constexpr bool digit_at(const Report& r,Lane lane,unsigned i,Digit& out) noexcept {
 const unsigned l=static_cast<unsigned>(lane);
 if(l>2||!r.phase_digit||r.phase_digit>9||i>(l==2?digits:digits-1))return false;
 const unsigned v=l==0?r.statpi.d[i]:l==1?r.ratio.d[i]:i==digits?r.phase_digit:0;
 if(v>9)return false;
 U address{};J::POINT q{};
 if(!J::INDEX({i,l,0},address)||!J::POINT_AT(address,q)||q.x!=i||q.y!=l||q.z)return false;
 out={address,v,i!=0};return true;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
