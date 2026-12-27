/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_SOLDAT_XXX_R09.hpp"
namespace GLONASS::BIOFIZZ::TRENDING_XX_R10 {
namespace R=SOLDAT_XXX_R09;namespace T=R::T;namespace H=R::H;namespace X=R::X;
enum class Unit : unsigned { usd=1,tenth_percentage_point=2 };
enum class Axis : unsigned { income_quintile=1,adult_income_quintile=2 };
enum class Status { PASS,HOLD,REJECTED };
struct Request {
 unsigned long long source{},generation{};
 Unit unit{};Axis axis{};
 R::Values observations{};
 unsigned address{};
};
constexpr bool scope(const Request& q) noexcept {
 return q.source!=0&&q.generation!=0&&q.address<X::addresses&&
 ((q.unit==Unit::usd&&q.axis==Axis::income_quintile)||
 (q.unit==Unit::tenth_percentage_point&&q.axis==Axis::adult_income_quintile));
}
struct Station {
 T::Sift sift{};R::Class classification{};
 unsigned origin[9]{};int observed[9]{};
};
struct Preview {
 Request input{};R::Encoded encoded{};
 X::Foil foil{};X::Address address{};
 Station station[145]{};
 T::Direction row[3]{};R::Summary summary{};
 // PASS means structural preview only; these cannot authorize publication.
 bool native_accepted{},publish_authorized{},statistical_validated{};
};
static_assert(sizeof(Preview)<65536);
constexpr bool same_request(const Request& a,const Request& b) noexcept {
 if(a.source!=b.source||a.generation!=b.generation||a.unit!=b.unit||a.axis!=b.axis||a.address!=b.address)return false;
 for(unsigned i=0;i<9;++i)if(a.observations.lane[i]!=b.observations.lane[i])return false;
 return true;
}
constexpr unsigned magnitude(int rank) noexcept {return static_cast<unsigned>(rank<0?-rank:rank);}
constexpr bool station(const Request& q,const R::Encoded& e,const X::Frame& f,Station& out) noexcept {
 Station s{};H::Receipt r{};R::Values signed_values{};
 if(!H::press(f,r)||!T::sift(r,s.sift)||!R::classify(s.sift,s.classification)||!R::decode(e,f,signed_values))return false;
 for(unsigned i=0;i<9;++i){
  bool found=false;
  for(unsigned j=0;j<9;++j)if(magnitude(f.lane[i])==magnitude(e.frame.lane[j])){
   s.origin[i]=j;s.observed[i]=q.observations.lane[j];found=true;
   if(signed_values.lane[i]!=(f.lane[i]<0?-s.observed[i]:s.observed[i]))return false;
  }
  if(!found)return false;
 }
 out=s;return true;
}
constexpr void count(R::Summary& s,R::Class c,unsigned k) noexcept {
 if(c==R::Class::hot){++s.hot;return;}
 if(s.first_trendy==145)s.first_trendy=k;
 if(c==R::Class::trendy)++s.trendy;
 else {++s.sexy;if(s.first_sexy==145)s.first_sexy=k;}
}
constexpr bool same_summary(const R::Summary& a,const R::Summary& b) noexcept {
 return a.hot==b.hot&&a.trendy==b.trendy&&a.sexy==b.sexy&&a.first_trendy==b.first_trendy&&a.first_sexy==b.first_sexy;
}
constexpr bool audit(const Request& q,const Preview& z) noexcept {
 if(!scope(q)||!same_request(q,z.input)||z.native_accepted||z.publish_authorized||z.statistical_validated||
 !X::audit(z.foil)||!X::audit(q.address,z.address))return false;
 R::Encoded expected{};if(!R::encode(q.observations,expected)||!X::same(expected.frame,z.encoded.frame))return false;
 for(unsigned i=0;i<9;++i)if(expected.key.lane[i]!=z.encoded.key.lane[i])return false;
 for(unsigned i=0;i<3;++i){
  const auto* v=q.observations.lane+3*i;
  if(z.row[i]!=T::direction(v[0],v[1],v[2]))return false;
 }
 R::Summary summary{};auto f=expected.frame;
 for(unsigned k=0;k<=144;++k){
  const auto& s=z.station[k];const auto& r=s.sift.evidence;
  if(!X::same(f,r.source)||!T::audit(s.sift))return false;
  // Direct algebraic oracle for the frozen R08/R09 gate.
  const unsigned mask=(f.lane[3]<5?1u:0u)|(f.lane[8]!=9?2u:0u);
  if(s.sift.hot!=mask)return false;
  bool all=true;for(unsigned j=0;j<13;++j)if(r.slot[j]<0)all=false;
  const auto cls=mask?R::Class::hot:all?R::Class::sexy:R::Class::trendy;
  if(s.classification!=cls)return false;
  count(summary,cls,k);
  unsigned seen=0;
  for(unsigned i=0;i<9;++i){
   const unsigned j=s.origin[i];if(j>=9||(seen&(1u<<j)))return false;
   seen|=1u<<j;
   if(s.observed[i]!=q.observations.lane[j]||magnitude(f.lane[i])!=magnitude(expected.frame.lane[j]))return false;
  }
  if(seen!=511)return false;
  if(k<144&&!X::turn(f,k%9))return false;
 }
 if(!X::same(f,expected.frame)||!same_summary(summary,z.summary))return false;
 for(unsigned k=144;k>0;--k){
  if(!X::turn(f,(k-1)%9,true)||!X::same(f,z.station[k-1].sift.evidence.source))return false;
 }
 return true;
}
// Read-only BIOFIZZ XX receiving seam, staged and audited before returning.
constexpr Status preview(const Request& q,Preview& out) noexcept {
 if(!scope(q))return Status::REJECTED;
 Preview z{};z.input=q;
 if(!R::encode(q.observations,z.encoded))return Status::HOLD;
 z.foil=X::expand();if(!X::unrank(q.address,z.address))return Status::HOLD;
 for(unsigned i=0;i<3;++i){
  const auto* v=q.observations.lane+3*i;
  z.row[i]=T::direction(v[0],v[1],v[2]);
 }
 auto f=z.encoded.frame;
 for(unsigned k=0;k<=144;++k){
  if(!station(q,z.encoded,f,z.station[k]))return Status::HOLD;
  count(z.summary,z.station[k].classification,k);
  if(k<144&&!X::turn(f,k%9))return Status::HOLD;
 }
 if(!audit(q,z))return Status::HOLD;
 out=z;return Status::PASS;
}
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
