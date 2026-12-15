// SPDX-License-Identifier: 0BSD
#include "../shared/SILVERLINE_MPEGf.hpp"
namespace M=GLONASS::SILVERLINE::MPEG;
constexpr bool fixture(){
 const M::STATION stations[]={M::STATION::D07,M::STATION::D08,M::STATION::D09};
 const M::COMPONENT components[]={M::COMPONENT::MPEGi,M::COMPONENT::MPEGb,M::COMPONENT::MPEGp};
 for(unsigned j=0;j<3;++j){
  M::COMPONENT c{};M::STATION s{};
  if(!M::identify(stations[j],c)||c!=components[j]||
     !M::station(c,s)||s!=stations[j])return false;
 }
 auto c=M::COMPONENT::MPEGi;auto s=M::STATION::D07;
 if(M::identify(static_cast<M::STATION>(0),c)||c!=M::COMPONENT::MPEGi||
 M::station(static_cast<M::COMPONENT>(0),s)||s!=M::STATION::D07)return false;
 M::MPEGf::BINDING b{};b.hierarchy.pr=451;
 return b.hierarchy.pr==451&&M::MPEGp::N==35&&M::RELEASE_HOLD;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
