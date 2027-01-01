/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_SOLDAT_TRENDING_R08.hpp"
namespace GLONASS::BIOFIZZ::SOLDAT_XXX_R09 {
namespace T=SOLDAT_TRENDING_R08;namespace H=T::H;namespace X=T::X;
// XXX is a project-local three-gate diagnostic, not statistical validation.
enum class Class { hot, trendy, sexy };
constexpr bool classify(const T::Sift& s,Class& out) noexcept {
 if(!T::audit(s))return false;
 Class c=Class::hot;
 if(s.hot==0){
  c=Class::sexy;
  for(unsigned k=0;k<13;++k)if(s.evidence.slot[k]<0)c=Class::trendy;
 }
 out=c;return true;
}
// Unit-neutral exact rank adapter. Source units remain caller-owned.
struct Values {int lane[9]{};};
struct Encoded {Values key{};X::Frame frame{};};
constexpr bool encode(const Values& v,Encoded& out) noexcept {
 Encoded e{};
 for(unsigned i=0;i<9;++i){
  if(v.lane[i]<=0)return false;
  unsigned rank=1;
  for(unsigned j=0;j<9;++j){
   if(i!=j&&v.lane[i]==v.lane[j])return false;
   if(v.lane[j]<v.lane[i])++rank;
  }
  e.key.lane[rank-1]=v.lane[i];e.frame.lane[i]=static_cast<int>(rank);
 }
 if(!X::valid(e.frame))return false;
 out=e;return true;
}
constexpr bool decode(const Encoded& e,const X::Frame& f,Values& out) noexcept {
 if(!X::valid(f)||!X::valid(e.frame)||e.key.lane[0]<=0)return false;
 for(unsigned k=1;k<9;++k)if(e.key.lane[k]<=e.key.lane[k-1])return false;
 Values v{};
 for(unsigned k=0;k<9;++k){
  const int r=f.lane[k];v.lane[k]=r<0?-e.key.lane[-r-1]:e.key.lane[r-1];
 }
 out=v;return true;
}
struct Summary {unsigned hot{},trendy{},sexy{},first_trendy{145},first_sexy{145};};
constexpr bool scan(const X::Frame& input,Summary& out) noexcept {
 if(!X::valid(input))return false;
 Summary s{};auto f=input;
 for(unsigned k=0;k<=144;++k){
  H::Receipt r{};T::Sift sift{};Class c{};
  if(!H::press(f,r)||!T::sift(r,sift)||!classify(sift,c))return false;
  if(c==Class::hot)++s.hot;
  else {
   // first_trendy counts all R08 passes, including the stricter SEXY subset.
   if(s.first_trendy==145)s.first_trendy=k;
   if(c==Class::sexy){++s.sexy;if(s.first_sexy==145)s.first_sexy=k;}
   else ++s.trendy;
  }
  if(k<144&&!X::turn(f,k%9))return false;
 }
 if(!X::same(f,input))return false;
 out=s;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
