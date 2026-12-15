// SPDX-License-Identifier: 0BSD
#pragma once
#include "PARTITION_N_PLUS_ONE.hpp"
namespace GLONASS::PARTITION::OBJECTS {
namespace P=N_PLUS_ONE;
using U=::GLONASS::PARTITION::U;
struct KEY {U catalog{},object{},revision{};};
constexpr bool valid(KEY k) noexcept{return k.catalog&&k.object&&k.revision;}
constexpr bool same(KEY a,KEY b) noexcept{return a.catalog==b.catalog&&a.object==b.object&&a.revision==b.revision;}
template<unsigned N> struct OBJECT {
 KEY key{};
 P::MAP<N> map{};
 U member[N+1]{};
 bool ready=false;
};
template<unsigned N> constexpr bool valid(const OBJECT<N>& o) noexcept {
 if(!o.ready||!valid(o.key)||!P::valid(o.map))return false;
 for(unsigned i=0;i<=N;++i){
  if(!o.member[i])return false;
  for(unsigned j=0;j<i;++j)if(o.member[i]==o.member[j])return false;
 }
 return true;
}
template<unsigned N> constexpr bool group(KEY key,const U (&members)[N+1],
 const U (&lengths)[N+1],OBJECT<N>& out) noexcept {
 OBJECT<N> o{};o.key=key;
 if(!P::build<N>(lengths,o.map))return false;
 for(unsigned i=0;i<=N;++i)o.member[i]=members[i];
 o.ready=true;if(!valid(o))return false;out=o;return true;
}
struct LOCATION {KEY object{};U member{};ADDRESS address{};};
template<unsigned N> constexpr bool route(const OBJECT<N>& o,U index,LOCATION& out) noexcept {
 ADDRESS a{};if(!valid(o)||!P::route(o.map,index,a))return false;
 out={o.key,o.member[a.part],a};return true;
}
template<unsigned N> constexpr bool restore(const OBJECT<N>& o,const LOCATION& l,U& out) noexcept {
 return valid(o)&&same(o.key,l.object)&&l.address.part<=N&&
 o.member[l.address.part]==l.member&&P::restore(o.map,l.address,out);
}
// Group membership does not overwrite source identities or confer qualification.
inline constexpr bool RELEASE_HOLD=true;
}
