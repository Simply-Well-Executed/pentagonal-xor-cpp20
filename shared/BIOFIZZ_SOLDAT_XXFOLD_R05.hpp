/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::BIOFIZZ::SOLDAT_XXFOLD_R05 {
inline constexpr unsigned dimensions=9, radix=9, addresses=387420489, quarter_turns=144;
inline constexpr char alphabet[]="ABCDEFGHJ"; // I reserved; no imaginary arithmetic here.
inline constexpr unsigned powers[10]={1,9,81,729,6561,59049,531441,4782969,43046721,387420489};
struct Decimal {unsigned digit[9]{};};
struct Division {Decimal input{},quotient{};unsigned remainder[9]{};};
struct Address {Division step[9]{};unsigned coordinate[9]{};};
constexpr bool same(const Decimal& a,const Decimal& b) noexcept {
 for(unsigned j=0;j<9;++j)if(a.digit[j]!=b.digit[j])return false;
 return true;
}
// Each decimal column retains the remainder. No scalar quotient shortcut.
constexpr bool divide(const Decimal& input,Division& out) noexcept {
 Division s{};s.input=input;unsigned carry=0;
 for(unsigned j=0;j<9;++j){
  if(input.digit[j]>9)return false;
  unsigned t=carry*10+input.digit[j],q=0;
  while(t>=radix){t-=radix;++q;}
  s.quotient.digit[j]=q;s.remainder[j]=t;carry=t;
 }
 out=s;return true;
}
constexpr bool rank(const unsigned (&coordinate)[9],unsigned& out) noexcept {
 unsigned r=0;
 for(unsigned j=0;j<9;++j){if(coordinate[j]>=radix)return false;r=r*radix+coordinate[j];}
 out=r;return true;
}
constexpr bool unrank(unsigned r,Address& out) noexcept {
 if(r>=addresses)return false;
 Decimal d{};
 // Decimal digit extraction, not base-nine division.
 for(unsigned j=9;j>0;--j){d.digit[j-1]=r%10;r/=10;}
 Address a{};
 for(unsigned k=0;k<9;++k){
  if(!divide(d,a.step[k]))return false;
  a.coordinate[8-k]=a.step[k].remainder[8];d=a.step[k].quotient;
 }
 const Decimal zero{};if(!same(d,zero))return false;
 out=a;return true;
}
constexpr bool audit(unsigned r,const Address& a) noexcept {
 unsigned recovered=0;if(!rank(a.coordinate,recovered)||recovered!=r)return false;
 Address b{};if(!unrank(r,b))return false;
 for(unsigned k=0;k<9;++k){
  if(!same(a.step[k].input,b.step[k].input)||!same(a.step[k].quotient,b.step[k].quotient))return false;
  for(unsigned j=0;j<9;++j)if(a.step[k].remainder[j]!=b.step[k].remainder[j])return false;
 }
 return true;
}
// Ordered formal words in S^9. Subtract one disjoint prefix block at a time:
// S^9 / S^8 = S, using the specific common right factor, not general division.
// Scalar evaluation requires S != 0. No dense expansion is allocated.
struct Foil {unsigned residual[10]{};unsigned first[9]{},count[9]{},quotient[9]{};};
constexpr Foil expand() noexcept {
 Foil f{};f.residual[0]=addresses;
 for(unsigned k=0;k<9;++k){
  f.first[k]=k*powers[8];f.count[k]=powers[8];f.quotient[k]=1;
  f.residual[k+1]=f.residual[k]-f.count[k];
 }
 return f;
}
constexpr bool audit(const Foil& f) noexcept {
 const auto a=expand();
 for(unsigned k=0;k<10;++k)if(f.residual[k]!=a.residual[k])return false;
 for(unsigned k=0;k<9;++k)if(f.first[k]!=a.first[k]||f.count[k]!=a.count[k]||f.quotient[k]!=1)return false;
 return true;
}
struct Frame {int lane[9]{};};
constexpr bool same(const Frame& a,const Frame& b) noexcept {
 for(unsigned j=0;j<9;++j)if(a.lane[j]!=b.lane[j])return false;
 return true;
}
constexpr bool valid(const Frame& f) noexcept {
 unsigned seen=0;
 for(unsigned j=0;j<9;++j){
  int x=f.lane[j];if(x==0||x<-9||x>9)return false;
  if(x<0)x=-x;
  const unsigned bit=1u<<static_cast<unsigned>(x-1);
  if(seen&bit)return false;
  seen|=bit;
 }
 return seen==511;
}
constexpr bool positive(const Frame& f) noexcept {
 for(unsigned j=0;j<9;++j)if(f.lane[j]<=0)return false;
 return true;
}
constexpr unsigned norm2(const Frame& f) noexcept {
 if(!valid(f))return 0;
 unsigned v=0;for(unsigned j=0;j<9;++j)v+=static_cast<unsigned>(f.lane[j]*f.lane[j]);return v;
}
constexpr int determinant(const Frame& f) noexcept {
 if(!valid(f))return 0;
 int d=1;
 for(unsigned i=0;i<9;++i){
  const int x=f.lane[i];if(x<0)d=-d;
  for(unsigned j=i+1;j<9;++j){
   const int y=f.lane[j];if((x<0?-x:x)>(y<0?-y:y))d=-d;
  }
 }
 return d;
}
constexpr bool turn(Frame& f,unsigned plane,bool reverse=false) noexcept {
 if(plane>=9||!valid(f))return false;
 const unsigned j=(plane+1)%9;const int a=f.lane[plane],b=f.lane[j];
 f.lane[plane]=reverse?b:-b;f.lane[j]=reverse?-a:a;return true;
}
struct Trace {Frame frame[145]{};unsigned first_positive{},first_restore{},positive_count{};};
constexpr bool build(Trace& out) noexcept {
 Trace t{};t.frame[0]={{1,2,3,4,5,6,7,8,9}};
 for(unsigned k=0;k<quarter_turns;++k){
  auto f=t.frame[k];if(!turn(f,k%9)||norm2(f)!=285||determinant(f)!=1)return false;
  t.frame[k+1]=f;
  if(positive(f)){if(!t.first_positive)t.first_positive=k+1;++t.positive_count;}
  if(same(f,t.frame[0])&&!t.first_restore)t.first_restore=k+1;
 }
 out=t;return true;
}
constexpr bool audit(const Trace& t) noexcept {
 Trace q{};if(!build(q)||t.first_positive!=16||t.first_restore!=144||t.positive_count!=9)return false;
 if(t.first_positive!=q.first_positive||t.first_restore!=q.first_restore||t.positive_count!=q.positive_count)return false;
 for(unsigned k=0;k<=quarter_turns;++k)if(!same(t.frame[k],q.frame[k]))return false;
 auto f=t.frame[quarter_turns];
 for(unsigned k=quarter_turns;k>0;--k){if(!turn(f,(k-1)%9,true)||!same(f,t.frame[k-1]))return false;}
 return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
