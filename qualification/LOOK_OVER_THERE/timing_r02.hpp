// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_CALCI_FIVEFOLD.hpp"
#include "GLONASS_MEASUREMENT_TOPOLOGY_R01.hpp"
namespace LOOK_OVER_THERE_TIMING {
namespace C=::BOOLEANSTAR::CALCI;
namespace J=::GLONASS::MEASUREMENT_TOPOLOGY;
using U=C::U;using I=C::I;
inline constexpr unsigned BLOCKS=9,REPEATS=3,MODES=3,COUNT=81,CALLS=1000000;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
enum class STATUS {HOLD,INVALID,EXACT};
struct RUN {
 U campaign{},source{},frequency{},start{},end{},result{};
 unsigned block{},repeat{},position{},mode{},linker{},calls{};
 bool complete{};
};
// Three cyclic orders within each block; each mode occupies each position once.
constexpr unsigned mode_at(unsigned b,unsigned r,unsigned p) noexcept {return (b+r+p)%3;}
constexpr U expected_result() noexcept {
 U x=17;for(unsigned i=0;i<CALLS;++i)x=x*33ULL+17ULL;return x;
}
struct FRACTION {I n{};U d{1};};
constexpr FRACTION reduce(I n,U d) noexcept {
 if(!d)return {0,0};
 U g=C::gcd(C::mag(n),d);
 if(g>9223372036854775807ULL)return {0,0};
 return {n/I(g),d/g};
}
struct SERIES {
 J::VIEW<27> tick_distribution{};
 FRACTION mean_seconds{},sample_variance_ticks{},block_mean_sample_variance_ticks{};
 C::Q bounded_mean_ticks{C::bad()};
};
struct REPORT {U campaign{},frequency{};unsigned linker{};SERIES contrast[2]{};STATUS state{STATUS::HOLD};};
// One campaign and one linker setting only. No cross-frequency pooling.
// Contrast 0 selective-direct; 1 forwarding-direct, signed elapsed tick differences.
constexpr STATUS analyze(const RUN (&runs)[COUNT],U campaign,unsigned linker,REPORT& out) noexcept {
 if(!campaign||linker>1)return STATUS::INVALID;
 U frequency=0;bool missing=false;const U expected=expected_result();
 for(unsigned i=0;i<COUNT;++i){
  const auto& q=runs[i];unsigned b=i/9,r=(i/3)%3,p=i%3;
  if(!q.complete){missing=true;continue;}
  if(q.campaign!=campaign||!q.source||!q.frequency||q.frequency>9223372036854775807ULL||
   q.start>q.end||q.end>9223372036854775807ULL||q.block!=b||q.repeat!=r||
   q.position!=p||q.mode!=mode_at(b,r,p)||q.linker!=linker||q.calls!=CALLS||
   q.result!=expected)return STATUS::INVALID;
  if(frequency&&frequency!=q.frequency)return STATUS::INVALID;
  frequency=q.frequency;
  for(unsigned k=0;k<i;++k)if(runs[k].complete&&runs[k].source==q.source)return STATUS::INVALID;
  // Chronological QPC intervals, same boot/clock domain required externally.
  for(unsigned k=0;k<i;++k)if(runs[k].complete&&runs[k].end>q.start)return STATUS::INVALID;
 }
 if(missing)return STATUS::HOLD;
 REPORT report{};report.campaign=campaign;report.frequency=frequency;report.linker=linker;
 for(unsigned c=0;c<2;++c){
  J::S::ROW rows[27]{};
  for(unsigned k=0;k<27;++k){
   U t[3]{};
   for(unsigned p=0;p<3;++p){const auto& q=runs[3*k+p];t[q.mode]=q.end-q.start;}
   U a=t[c+1],b=t[0],m=a>=b?a-b:b-a;
   if(m>1000000ULL)return STATUS::HOLD;
   rows[k]={I(k+1),a>=b?I(m):-I(m),I(k+1)};
  }
  auto& s=report.contrast[c];
  if(J::build(rows,s.tick_distribution)!=J::STATUS::EXACT)return STATUS::HOLD;
  const auto& a=s.tick_distribution.distribution.arithmetic;
  // Retain exact wide fractions; CALCI bounded conversion is optional.
  if(frequency>~U(0)/27)return STATUS::HOLD;
  s.mean_seconds=reduce(a.S,27*frequency);
  s.sample_variance_ticks=reduce(a.C,U(a.sample_den));
  // Nine block means retain repeat clustering; sum then scale variance by 1/9.
  I sums[9]{};
  for(unsigned k=0;k<27;++k)sums[k/3]+=rows[k].value;
  const auto block=::JEWLIESTLONSTAR::DORSEL(sums);
  if(!block.qualified)return STATUS::HOLD;
  s.block_mean_sample_variance_ticks=reduce(block.C,U(block.sample_den)*9);
  s.bounded_mean_ticks=C::make(a.S,27);
  if(!s.mean_seconds.d||!s.sample_variance_ticks.d||!s.block_mean_sample_variance_ticks.d)return STATUS::HOLD;
 }
 report.state=STATUS::EXACT;out=report;return STATUS::EXACT;
}
}
