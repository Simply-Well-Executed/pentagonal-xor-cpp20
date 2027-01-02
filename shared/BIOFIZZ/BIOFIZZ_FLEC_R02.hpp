/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R01.hpp"
// Native project-local dependency only. No external library, hardware or I/O.
// R01 frozen. R02 extends the bounded 4-point transform, not general FFT.
namespace GLONASS::BIOFIZZ::FLEC_R02 {
namespace B=FLEC_R01;
using B::L;using B::U;using B::MODE;using B::CUSTODY;using B::FRAME;using B::IQ;
inline constexpr unsigned CAP=16,N=4,MAX_RATE=192000;
inline constexpr L MAX_HZ=1000000000000LL;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false,CRE_QUALIFIED=false;
enum class DOMAIN:unsigned {BASEBAND,RF_COORDINATE};
struct PROFILE {unsigned rate{};DOMAIN domain{};L carrier_Hz{};};
constexpr bool valid(PROFILE p) noexcept {
 if(!p.rate||p.rate>MAX_RATE||unsigned(p.domain)>1||p.carrier_Hz<0||p.carrier_Hz>MAX_HZ)return false;
 if(p.domain==DOMAIN::BASEBAND)return p.carrier_Hz==0;
 // Require full symmetric Nyquist interval to remain in nonnegative RF domain.
 return 2*p.carrier_Hz>=L(p.rate)&&2*p.carrier_Hz+L(p.rate)<=2*MAX_HZ;
}
constexpr bool same(PROFILE a,PROFILE b) noexcept {
 return a.rate==b.rate&&a.domain==b.domain&&a.carrier_Hz==b.carrier_Hz;
}
// Exact frequency numerator on denominator 4 Hz. A coordinate is not an occupied band.
struct Z_CL_INE {L signed_base_num{},mapped_num{},absolute_num{};};
constexpr bool zcline(PROFILE p,unsigned k,Z_CL_INE& out) noexcept {
 if(!valid(p)||k>=N)return false;
 const L index=k==3?-1:L(k);
 const L base=index*L(p.rate),mapped=4*p.carrier_Hz+base;
 out={base,mapped,mapped<0?-mapped:mapped};return true;
}
struct BAND {L lo_num{},hi_num{};}; // Half-open [lo,hi), denominator 4 Hz.
enum class GUARD:unsigned {ZERO,SEPARATED,OVERLAP};
struct GUARD_RECORD {GUARD kind{};L signed_gap_num{};};
constexpr bool valid(BAND a) noexcept {
 return a.lo_num>=0&&a.lo_num<a.hi_num&&a.hi_num<=4*MAX_HZ;
}
constexpr bool guard(BAND a,BAND b,GUARD_RECORD& out) noexcept {
 if(!valid(a)||!valid(b))return false;
 if(a.lo_num>b.lo_num){const BAND t=a;a=b;b=t;}
 const L gap=b.lo_num-a.hi_num;
 out={gap==0?GUARD::ZERO:gap>0?GUARD::SEPARATED:GUARD::OVERLAP,gap};return true;
}
struct SOURCE {CUSTODY A{};PROFILE profile{};U first_sample{};unsigned count{};FRAME frame[CAP]{};};
constexpr bool valid(const SOURCE& a) noexcept {
 if(!B::valid(a.A)||!valid(a.profile)||!a.count||a.count>CAP||a.first_sample>~U(0)-N*U(a.count))return false;
 for(unsigned t=0;t<CAP;++t)for(unsigned n=0;n<N;++n){
  const L x=a.frame[t].x[n];
  if(x<-32768||x>32767||(t>=a.count&&x))return false;
 }
 return true;
}
struct CELL {Z_CL_INE z{};IQ iq{};L magnitude_sq{};B::RAY ray{};};
struct ORGANISM {U sample_index{};CELL bin[N]{};L sum_square{},sum_magnitude_sq{};};
struct LEDGER {
 CUSTODY A{};PROFILE profile{};U first_sample{};unsigned count{};
 ORGANISM frame[CAP]{};L by_bin[N]{},time_square{},freq_square{};
};
// Denominators retained exactly, not rounded. Relative duration count*N/Fs seconds.
// Squared sample-hold integral has units PCM-count^2*s, never physical watts.
struct RATIO {L n{},d{1};};
struct CALCULUS {RATIO duration{},square_integral{},mean_square{};};
constexpr bool same(RATIO a,RATIO b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool calculus(const SOURCE& a,CALCULUS& out) noexcept {
 if(!valid(a))return false;
 L sum=0;
 for(unsigned j=0;j<a.count;++j)for(unsigned n=0;n<N;++n){const L x=a.frame[j].x[n];sum+=x*x;}
 const L count=L(a.count)*N;
 out={{count,L(a.profile.rate)},{sum,L(a.profile.rate)},{sum,count}};return true;
}
// PiPi also checks each independently supplied cell against the source and inverse.
constexpr bool analyze(MODE mode,const SOURCE& a,LEDGER& out) noexcept {
 if(!valid(a)||unsigned(mode)>1)return false;
 LEDGER t{};t.A=a.A;t.profile=a.profile;t.first_sample=a.first_sample;t.count=a.count;
 for(unsigned j=0;j<a.count;++j){
  auto& f=t.frame[j];f.sample_index=a.first_sample+U(j)*N;
  B::SPECTRUM s{};if(!B::spectrum(mode,a.frame[j],s))return false;
  for(unsigned k=0;k<N;++k){
   auto& c=f.bin[k];c.iq=s.bin[k];
   if(!zcline(a.profile,k,c.z)||!B::lambda(c.iq,c.magnitude_sq)||!B::arcarc(c.iq,c.ray))return false;
   f.sum_magnitude_sq+=c.magnitude_sq;t.by_bin[k]+=c.magnitude_sq;
   const L x=a.frame[j].x[k];f.sum_square+=x*x;
  }
  if(f.sum_magnitude_sq!=4*f.sum_square)return false;
  t.time_square+=f.sum_square;t.freq_square+=f.sum_magnitude_sq;
 }
 out=t;return true;
}
constexpr bool same(const CELL& a,const CELL& b) noexcept {
 return a.z.signed_base_num==b.z.signed_base_num&&a.z.mapped_num==b.z.mapped_num&&a.z.absolute_num==b.z.absolute_num&&
 B::same(a.iq,b.iq)&&a.magnitude_sq==b.magnitude_sq&&a.ray==b.ray;
}
constexpr bool same(const LEDGER& a,const LEDGER& b) noexcept {
 if(!B::same(a.A,b.A)||!same(a.profile,b.profile)||a.first_sample!=b.first_sample||a.count!=b.count||
 a.time_square!=b.time_square||a.freq_square!=b.freq_square)return false;
 for(unsigned k=0;k<N;++k)if(a.by_bin[k]!=b.by_bin[k])return false;
 for(unsigned j=0;j<CAP;++j){
  const auto& x=a.frame[j];const auto& y=b.frame[j];
  if(x.sample_index!=y.sample_index||x.sum_square!=y.sum_square||x.sum_magnitude_sq!=y.sum_magnitude_sq)return false;
  for(unsigned k=0;k<N;++k)if(!same(x.bin[k],y.bin[k]))return false;
 }
 return true;
}
constexpr bool pipi(const SOURCE& expected,const LEDGER& observed) noexcept {
 LEDGER g{},v{};
 if(!analyze(MODE::GOLDEN,expected,g)||!analyze(MODE::VAMPIRE,expected,v)||!same(g,v)||!same(g,observed))return false;
 for(unsigned j=0;j<expected.count;++j){
  B::SPECTRUM s{};for(unsigned k=0;k<N;++k)s.bin[k]=observed.frame[j].bin[k].iq;
  FRAME r{};if(!B::inverse(s,r))return false;
  for(unsigned n=0;n<N;++n)if(r.x[n]!=expected.frame[j].x[n])return false;
 }
 return true;
}
// Reference calculus fixture: equal-width right-endpoint Riemann sum.
// x values limited to +/- 1e6, width numerator <=1e6, at most 16 bins.
constexpr bool riemann_right(const L (&y)[CAP],unsigned n,L width_num,L width_den,RATIO& out) noexcept {
 if(!n||n>CAP||width_num<=0||width_num>1000000||width_den<=0||width_den>1000000)return false;
 L sum=0;for(unsigned i=0;i<CAP;++i){
  if(y[i]<-1000000||y[i]>1000000||(i>=n&&y[i]))return false;
  sum+=y[i];
 }
 out={sum*width_num,width_den};return true;
}
// Exact right sum of f(x)=2x^2-1 on [0,3]: 15+27/n+9/n^2.
constexpr bool polynomial_right(unsigned n,RATIO& out) noexcept {
 if(!n||n>1000000)return false;
 const L m=L(n);out={15*m*m+27*m+9,m*m};return true;
}
constexpr bool fixture() noexcept {
 SOURCE a{};a.A={1,2,3,4,5};a.profile={48001,DOMAIN::BASEBAND,0};a.first_sample=17;a.count=1;
 a.frame[0]={{4,2,-4,-2}};
 LEDGER t{};CALCULUS c{};GUARD_RECORD g{};RATIO q{};
 if(!analyze(MODE::GOLDEN,a,t)||!pipi(a,t)||t.time_square!=40||t.freq_square!=160||
 t.frame[0].bin[1].z.mapped_num!=48001||t.frame[0].bin[3].z.mapped_num!=-48001||
 t.frame[0].bin[3].z.absolute_num!=48001||t.frame[0].bin[1].magnitude_sq!=80||
 !calculus(a,c)||!same(c.duration,{4,48001})||!same(c.square_integral,{40,48001})||
 !same(c.mean_square,{40,4})||!guard({0,40},{40,80},g)||g.kind!=GUARD::ZERO)return false;
 const L y[CAP]={50,35,25};
 return riemann_right(y,3,2,1,q)&&same(q,{220,1})&&polynomial_right(3,q)&&same(q,{225,9});
}
static_assert(fixture());
static_assert(L(CAP)*N*32768LL*32768LL*4 < (1LL<<39));
static_assert(sizeof(LEDGER)<16384 && sizeof(SOURCE)<4096);
} // GLONASS::BIOFIZZ::FLEC_R02
