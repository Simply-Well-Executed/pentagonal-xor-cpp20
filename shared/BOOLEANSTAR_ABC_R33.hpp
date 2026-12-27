/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// Independent arithmetic/identity layer, reusable by BIOFIZZ and other callers.
namespace SWE::BOOLEANSTAR_ABC_R33 {
using I=long long;using U=unsigned long long;
enum class Status:unsigned {PASS,HOLD,REJECTED};
struct Ratio {I n{};U d{};};
constexpr U gcd(U a,U b) noexcept {while(b){const U t=a%b;a=b;b=t;}return a;}
constexpr Ratio reduce(I n,U d) noexcept {
 const U g=gcd(static_cast<U>(n<0?-n:n),d);
 return {n/static_cast<I>(g),d/g};
}
constexpr bool same(Ratio a,Ratio b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool positive(Ratio r) noexcept {return r.n>0&&r.n<=1000000&&r.d&&r.d<=1000000;}
enum class Family:unsigned {FAST,SLOW,STANDARD};
enum class Trig:unsigned {TAN,COS,SIN};
enum class Mode:unsigned {GOLDEN,VAMPIRE};
inline constexpr Trig mapping[3]={Trig::TAN,Trig::COS,Trig::SIN};
inline constexpr unsigned permutation[6][3]={{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};
struct Star {bool gate[5]{};unsigned passed{};};
constexpr Star star(bool a,bool b,bool c,bool d,bool e) noexcept {
 Star r{{a,b,c,d,e},0};for(bool x:r.gate)if(x)++r.passed;return r;
}
// Reduced positive fractions for a caller-bounded numerator/denominator grid.
// Ordinal is lexicographic (numerator first); no allocation.
constexpr Status fraction(unsigned bound,unsigned ordinal,Ratio& out) noexcept {
 if(!bound||bound>64)return Status::REJECTED;
 unsigned k=0;
 for(unsigned n=1;n<=bound;++n)for(unsigned d=1;d<=bound;++d)
  if(gcd(n,d)==1&&k++==ordinal){out={static_cast<I>(n),d};return Status::PASS;}
 return Status::HOLD;
}
inline constexpr Ratio pi_seed[3]={{31789,10000},{355,113},{22,7}};
struct PiArrangement {Ratio input[3]{},value[3]{};unsigned order{},reciprocal_mask{};Star evidence{};};
// Source labels FAST, SLOW, STANDARD stay attached to original input.
// Output lanes are independent arrangement choices, not a new value of pi.
constexpr Status pi_arrange(const Ratio (&in)[3],unsigned order,unsigned mask,PiArrangement& out) noexcept {
 if(order>=6||mask>=8)return Status::REJECTED;
 PiArrangement r{};r.order=order;r.reciprocal_mask=mask;
 for(unsigned j=0;j<3;++j){if(!positive(in[j]))return Status::REJECTED;r.input[j]=in[j];}
 for(unsigned j=0;j<3;++j){
  const auto a=in[permutation[order][j]];
  r.value[j]=(mask&(1u<<j))?reduce(static_cast<I>(a.d),static_cast<U>(a.n)):reduce(a.n,a.d);
 }
 bool inverse=true;for(unsigned j=0;j<3;++j){
  const auto a=in[permutation[order][j]],v=r.value[j];
  inverse=inverse&&((mask&(1u<<j))?v.n*a.n==static_cast<I>(v.d*a.d):v.n*static_cast<I>(a.d)==a.n*static_cast<I>(v.d));
 }
 r.evidence=star(true,true,true,true,inverse);
 if(r.evidence.passed!=5)return Status::HOLD;
 out=r;return Status::PASS;
}
// ln interval in units 1e-9; outward rounding and series tail.
// Range reduction x=2^k*m, 1<=m<2. 16 atanh series terms.
inline constexpr I scale=1000000000LL;
struct Interval {I lo{},hi{};};
constexpr I ceildiv(I n,I d) noexcept {return n/d+(n%d!=0);}
constexpr Interval log_unit(I n,I d) noexcept {
 const I a=(n-d)*scale,b=n+d;
 const I lo=a/b,hi=ceildiv(a,b);
 const I qlo=lo*lo/scale,qhi=ceildiv(hi*hi,scale);
 I pl=lo,ph=hi;Interval r{};
 for(I k=1;k<=31;k+=2){
  r.lo+=2*pl/k;r.hi+=ceildiv(2*ph,k);
  pl=pl*qlo/scale;ph=ceildiv(ph*qhi,scale);
 }
 r.hi+=3*ph;return r;
}
constexpr Status natural_log(Ratio x,Interval& out) noexcept {
 if(!positive(x))return Status::REJECTED;
 I n=x.n,d=static_cast<I>(x.d),k=0;
 while(n<d){n*=2;--k;}
 while(n>=2*d){d*=2;++k;}
 auto r=log_unit(n,d);const auto l2=log_unit(2,1);
 if(k>=0){r.lo+=k*l2.lo;r.hi+=k*l2.hi;}
 else {r.lo+=k*l2.hi;r.hi+=k*l2.lo;}
 out=r;return Status::PASS;
}
inline constexpr unsigned jig[3][3]={{40,32,7},{40,32,14},{24,32,40}};
struct JigChoice {Family family{};unsigned order{},a{},b{},unused{};Ratio argument{};Interval ln{};Star evidence{};};
constexpr Status jig_select(Family f,unsigned order,JigChoice& out) noexcept {
 const unsigned k=static_cast<unsigned>(f);if(k>=3||order>=6)return Status::REJECTED;
 JigChoice r{};r.family=f;r.order=order;
 r.a=jig[k][permutation[order][0]];r.b=jig[k][permutation[order][1]];r.unused=jig[k][permutation[order][2]];
 r.argument=reduce(r.a,r.b);if(natural_log(r.argument,r.ln)!=Status::PASS)return Status::HOLD;
 r.evidence=star(true,true,r.argument.d!=0,r.ln.lo<=r.ln.hi,r.argument.n*r.b==static_cast<I>(r.argument.d*r.a));
 if(r.evidence.passed!=5)return Status::HOLD;out=r;return Status::PASS;
}
struct JigArrangement {JigChoice choice[3]{};unsigned index{};};
constexpr Status jig_arrange(unsigned index,JigArrangement& out) noexcept {
 if(index>=216)return Status::REJECTED;
 JigArrangement r{};r.index=index;
 for(unsigned j=0;j<3;++j){const unsigned div=j==0?36u:j==1?6u:1u;
  if(jig_select(static_cast<Family>(j),(index/div)%6,r.choice[j])!=Status::PASS)return Status::HOLD;}
 out=r;return Status::PASS;
}
// Rational half-angle parameter t=n/d in [-1,1]; theta is in radians.
// GOLDEN=f(theta); VAMPIRE=f''(theta) (provisional meaning of "2nds").
struct TrigWitness {Ratio t{},sine{},cosine{},value{};Family family{};Mode mode{};bool negative{};};
constexpr Status trig(Family f,Mode mode,bool negative,Ratio t,TrigWitness& out) noexcept {
 const unsigned k=static_cast<unsigned>(f);if(k>=3||static_cast<unsigned>(mode)>1||!t.d||t.d>64||
 t.n<-static_cast<I>(t.d)||t.n>static_cast<I>(t.d))return Status::REJECTED;
 const I n=t.n,d=static_cast<I>(t.d),s=2*n*d,c=d*d-n*n,h=d*d+n*n;
 if(s*s+c*c!=h*h)return Status::HOLD;
 TrigWitness r{};r.t=t;r.family=f;r.mode=mode;r.negative=negative;
 r.sine=reduce(s,h);r.cosine=reduce(c,h);
 I num=0,den=1;
 if(k==0){if(!c)return Status::HOLD;
  if(mode==Mode::GOLDEN){num=s;den=c;}else{num=2*s*h*h;den=c*c*c;}}
 else {num=k==1?c:s;den=h;if(mode==Mode::VAMPIRE)num=-num;}
 if(negative)num=-num;
 r.value=reduce(num,static_cast<U>(den));out=r;return Status::PASS;
}
// Each axis has four typed states, independent of numeric equality.
// 0=GOLDEN+,1=GOLDEN-,2=VAMPIRE+,3=VAMPIRE-.
struct Address {unsigned x{},y{},z{};};
constexpr bool encode(Address a,unsigned& out) noexcept {
 if(a.x>3||a.y>3||a.z>3)return false;out=16*a.x+4*a.y+a.z;return true;
}
constexpr bool decode(unsigned index,Address& out) noexcept {
 if(index>=64)return false;out={index/16,(index/4)%4,index%4};return true;
}
struct Identity {U source{};unsigned local{};bool retired{};};
constexpr bool valid(Identity a) noexcept {return a.source&&a.local>=1&&a.local<=64&&a.retired==(a.local==64);}
struct Member {Identity id{};Address address{};TrigWitness axis[3]{};};
constexpr Status member(Identity id,const Ratio (&t)[3],Member& out) noexcept {
 if(!valid(id))return Status::REJECTED;
 Member r{};r.id=id;if(!decode(id.local-1,r.address))return Status::HOLD;
 const unsigned digit[3]={r.address.x,r.address.y,r.address.z};
 for(unsigned j=0;j<3;++j){const auto s=trig(static_cast<Family>(j),digit[j]>=2?Mode::VAMPIRE:Mode::GOLDEN,(digit[j]&1)!=0,t[j],r.axis[j]);if(s!=Status::PASS)return s;}
 out=r;return Status::PASS;
}
struct Overlay {unsigned vni{};U endpoint{};Identity inner{};};
constexpr bool encapsulate(Identity id,unsigned vni,U endpoint,Overlay& out) noexcept {
 if(!valid(id)||!vni||vni>0xffffffu||!endpoint)return false;
 out={vni,endpoint,id};return true;
}
constexpr bool decapsulate(const Overlay& a,unsigned expected_vni,U expected_endpoint,Identity& out) noexcept {
 if(!expected_vni||expected_vni>0xffffffu||!expected_endpoint||a.vni!=expected_vni||a.endpoint!=expected_endpoint||!valid(a.inner))return false;
 out=a.inner;return true;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
