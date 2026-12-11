// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_LIFECYCLE_MANIFEST.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::MANIFEST_FAULTS {
namespace A=LIFECYCLE_MANIFEST;namespace Q=A::Q;namespace V=A::V;
namespace T=A::T;namespace J=A::J;namespace M=A::M;namespace K=A::K;
using STATUS=A::STATUS;
// All individual bit faults in the MEMORYGON transformed payload for
// each block of a selected exact canonical transaction.
constexpr bool transport(const V::WIRE& w,U source,U revision) noexcept {
 J::EVIDENCE evidence{};for(auto& x:evidence.lane)x=J::WITNESS::VERIFIED;
 const unsigned count=(w.size+63)/64;
 for(unsigned i=0;i<count;++i){
  M::FRAME f{};if(!Q::fold_block(w,source,revision,i,f))return false;
  for(unsigned byte=0;byte<113;++byte)for(unsigned bit=0;bit<8;++bit){
   auto bad=f;bad.r_prime.data[byte]^=static_cast<unsigned char>(1u<<bit);
   if(M::VERIFY(Q::record(w,source,revision,i,true),
      Q::record(w,source,revision,i,false),bad,evidence)!=J::STATUS::REJECTED)return false;
  }
 }
 return true;
}
constexpr bool fixtures() noexcept {
 GENOME g{{1,2,3,4},10,VERSION,0,{}},empty=g;CELL c{};
 if(!FEARYMID::decode(1,c)||!append(g,g.axis,10,c))return false;
 T::SNAPSHOT a{g,{7,1,{1,2,3},Q::L::LINK_KIND::SYMBOLIC}},z=a;z.genome=empty;
 T::HEAD root{8,0,0,a};V::ENTRY e{};
 T::REQUEST r{T::OP::OBLITERATION,8,1,11,0,a,z};
 if(!V::prepare(root,{r,0},{},e.primary))return false;
 e.witness=e.primary;e.archive=e.primary;e.primary_custody=1;
 e.witness_custody=2;e.archive_custody=3;e.fresh=true;
 e.trace={1,2,3,4,5,6,7,8,9};
 U last=0;
 if(Q::check_entry(root,e,e.primary,true,last)!=STATUS::MODEL_ACK)return false;
 for(unsigned i=0;i<e.archive.size;++i){
  auto cut=e;cut.archive.size=i;
  if(Q::check_entry(root,cut,e.primary,true,last)!=STATUS::REJECTED)return false;
  for(unsigned bit=0;bit<8;++bit){
   auto bad=e;bad.archive.bytes[i]^=static_cast<unsigned char>(1u<<bit);
   if(Q::check_entry(root,bad,e.primary,true,last)!=STATUS::REJECTED)return false;
  }
 }
 if(!transport(e.primary,2,1))return false;
 // All pairwise swaps and single omitted stages in this nine-stage trace.
 for(unsigned i=0;i<9;++i){
  for(unsigned j=i;j<9;++j){
   U ids[]{1,2,3,4,5,6,7,8,9};
   if(i==j)ids[i]=0;else{U x=ids[i];ids[i]=ids[j];ids[j]=x;}
   V::TRACE t{ids[0],ids[1],ids[2],ids[3],ids[4],ids[5],ids[6],ids[7],ids[8]};
   U mark=0;if(A::chronology(mark,t,true,{})||mark)return false;
  }
 }
 auto b=a;b.binding.target.object=9;++b.binding.revision;
 r={T::OP::SYMBOLIC_LINK_EXCHANGE,8,1,11,0,a,b};
 V::WIRE link{};if(!V::prepare(root,{r,0},{},link)||!transport(link,2,1))return false;
 // Every bit of each serialized binding, checked against the exact
 // canonical reference; structurally legal alternate targets still reject.
 const unsigned starts[]{V::HEADER+T::HEADER,
 V::HEADER+T::HEADER+T::BINDING_BYTES+V2::HEADER+g.count};
 for(unsigned start:starts)for(unsigned i=0;i<T::BINDING_BYTES;++i)
  for(unsigned bit=0;bit<8;++bit){
   auto bad=link;bad.bytes[start+i]^=static_cast<unsigned char>(1u<<bit);
   if(V::compare(bad,link)!=A::C::STATE::REJECTED)return false;
  }
 return true;
}
// Callable fixtures only. No claim of exhaustive multi-fault combinations.
}
