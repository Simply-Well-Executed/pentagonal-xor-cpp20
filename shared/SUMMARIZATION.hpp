// SPDX-License-Identifier: 0BSD
#pragma once
#include "SUMSTAR.hpp"
namespace GLONASS::SUMMARIZATION {
namespace S=SUMSTAR;
struct RECORD {S::CONTEXT context{};unsigned witnessed{},passed{},rejected{};};
template<class V> constexpr bool derive(const S::CONTEXT&c,const S::WITNESS* w,unsigned n,const V&v,RECORD&out)noexcept {
 if(n>4||(!w&&n))return false;
 for(unsigned i=0;i<n;++i)if(static_cast<unsigned>(w[i].face)>=4)return false;
 // Structural rejection and witnessed failure are distinguished explicitly.
 unsigned mask=0,pass=0,fail=0;
 for(unsigned i=0;i<n;++i){
  const auto&x=w[i];if(!S::valid(x)||!S::same(c,x.context)||!v.verify(x))return false;
  unsigned bit=1u<<static_cast<unsigned>(x.face);if(mask&bit)return false;
  for(unsigned j=0;j<i;++j)if(x.source==w[j].source||x.sequence==w[j].sequence)return false;
  mask|=bit;if(x.state==S::STATE::PASS)pass|=bit;else fail|=bit;
 }
 if(!S::valid(c))return false;out={c,mask,pass,fail};return true;
}
constexpr bool same(const RECORD&a,const RECORD&b)noexcept {
 return S::same(a.context,b.context)&&a.witnessed==b.witnessed&&a.passed==b.passed&&a.rejected==b.rejected;
}
}
