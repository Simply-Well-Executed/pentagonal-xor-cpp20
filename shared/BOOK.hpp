// SPDX-License-Identifier: 0BSD
#pragma once
#include "COMPARTMENT.hpp"
#include "DIMEPIECE.hpp"
namespace GLONASS::BOOK {
namespace P=::GLONASS::PARTITION::OBJECTS;
namespace T=::GLONASS::TIMETHARVING;
namespace D=::GLONASS::DIMEPIECE;
namespace C=::GLONASS::COMPARTMENT;
using U=T::U;
enum class LEVEL { NONE,TIMETHARVING,DIMEPIECE };
enum class STATUS { HOLD,READY,CONTRADICTED };
struct PAGE {
 U member{};
 C::KEY datum{}; // Legacy field spelling; canonical designation COMPARTMENT.
 LEVEL level{};
 T::STAMP stamp{};
 D::RECORD evidence{};
};
template<unsigned N> struct OBJECT {
 P::OBJECT<N> group{};
 PAGE pages[N+1]{};
 U count{},ledger{};
};
constexpr bool same_stamp(const T::STAMP& a,const T::STAMP& b) noexcept {
 return a.present&&b.present&&T::same(a.key,b.key)&&a.protocol==b.protocol&&
 a.clock_source==b.clock_source&&a.clock.seconds==b.clock.seconds&&
 a.clock.femtoseconds==b.clock.femtoseconds;
}
template<unsigned N> constexpr bool open(const P::OBJECT<N>& group,U ledger,OBJECT<N>& out) noexcept {
 if(!P::valid(group)||!ledger)return false;
 OBJECT<N> b{};b.group=group;b.ledger=ledger;out=b;return true;
}
// Each page binds to an original member, not the page's presentation order.
// Optional timestamps never substitute for required custody or accounting evidence.
// No mutation on failure; a DIMEPIECE must pass all ten checks.
template<unsigned N> constexpr STATUS append(OBJECT<N>& b,LEVEL level,C::KEY key,
 T::POLICY policy,T::FOLD fold,const T::WITNESS (&w)[7],const T::T::CLOCK* clock,
 const D::RECORD* evidence,const D::H::Byte* bytes,U extent,bool payload_available,
 const D::H::Digest* independent_seal) noexcept {
 if(!P::valid(b.group)||!b.ledger||b.count>N||unsigned(level)>unsigned(LEVEL::DIMEPIECE))
  return STATUS::CONTRADICTED;
 const unsigned i=static_cast<unsigned>(b.count);
 if(!T::valid(key)||key.catalog!=b.group.key.catalog||key.object!=b.group.key.object||
    key.revision!=b.group.key.revision||key.datum!=b.group.member[i]||
    extent!=b.group.map.part[i].length)return STATUS::CONTRADICTED;
 PAGE page{};page.member=b.group.member[i];page.datum=key;page.level=level;
 if(level!=LEVEL::NONE){
  const auto h=T::harvest(policy,true,key,fold,w,clock);
  if(h.status==T::STATUS::CONTRADICTED)return STATUS::CONTRADICTED;
  if(h.status!=T::STATUS::READY)return STATUS::HOLD;
  page.stamp=h.stamp;
 }
 if(level==LEVEL::DIMEPIECE){
  if(!evidence)return STATUS::HOLD;
  if(!same_stamp(page.stamp,evidence->stamp)||evidence->ledger!=b.ledger||
     evidence->extent!=extent)return STATUS::CONTRADICTED;
  const D::RECORD* prior=nullptr;
  for(unsigned j=0;j<i;++j)if(b.pages[j].level==LEVEL::DIMEPIECE)prior=&b.pages[j].evidence;
  T::WITNESS folded[7]{};
  if(!T::fold(fold,w,folded))return STATUS::CONTRADICTED;
  const auto r=D::inspect(*evidence,prior,bytes,extent,payload_available,independent_seal,folded);
  if(r.state==D::STATUS::CONTRADICTED)return STATUS::CONTRADICTED;
  if(r.state!=D::STATUS::INTEGRITY_READY)return STATUS::HOLD;
  page.evidence=*evidence;
 }else if(evidence)return STATUS::CONTRADICTED;
 b.pages[i]=page;++b.count;return STATUS::READY;
}
// Completion means all member pages recorded, not scientific validation,
// financial accuracy, legal admissibility or durable storage.
template<unsigned N> constexpr bool complete(const OBJECT<N>& b) noexcept {
 return P::valid(b.group)&&b.ledger&&b.count==N+1;
}
inline constexpr bool DURABLE=false,RELEASE_HOLD=true;
}
