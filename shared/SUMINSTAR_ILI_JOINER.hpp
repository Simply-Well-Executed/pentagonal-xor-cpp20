// SPDX-License-Identifier: 0BSD
#pragma once
#include "SUMINSTAR.hpp"
#include "ILI_JOINER.hpp"
namespace GLONASS::SUMINSTAR::JOINER {
namespace J=::GLONASS::ILI_JOINER;
template<unsigned N> class INDEX {
 static_assert(N>0&&N<=4096);
 J::EVENT rows[N]{};unsigned count_{};bool sealed=false;
public:
 constexpr bool load(const J::EVENT* e,unsigned count) noexcept {
  if(sealed||!e||!count||count>N)return false;
  for(unsigned i=0;i<count;++i){
   if(!J::valid(e[i]))return false;
   for(unsigned j=0;j<i;++j)if(e[i].id==e[j].id&&e[i].revision==e[j].revision)return false;
  }
  for(unsigned i=0;i<count;++i){
   unsigned j=i;
   while(j&&(rows[j-1].id>e[i].id||(rows[j-1].id==e[i].id&&rows[j-1].revision>e[i].revision))){
    rows[j]=rows[j-1];--j;
   }
   rows[j]=e[i];
  }
  count_=count;sealed=true;return true;
 }
 constexpr unsigned size() const noexcept{return count_;}
 constexpr bool get(unsigned i,J::EVENT& out) const noexcept {
  if(!sealed||i>=count_)return false;out=rows[i];return true;
 }
 constexpr bool find(J::U id,J::U revision,J::EVENT& out) const noexcept {
  unsigned lo=0,hi=count_;
  while(lo<hi){unsigned m=lo+(hi-lo)/2;const auto& e=rows[m];
   if(e.id<id||(e.id==id&&e.revision<revision))lo=m+1;else hi=m;
  }
  if(lo>=count_||rows[lo].id!=id||rows[lo].revision!=revision)return false;
  out=rows[lo];return true;
 }
};
inline constexpr bool RELEASE_HOLD=true;
}
