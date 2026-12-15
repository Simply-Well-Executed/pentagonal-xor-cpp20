// SPDX-License-Identifier: 0BSD
#pragma once
#include "ALLISEE_BLOB.hpp"
#include "PRINTEXAS_QEASER_DRIVER.hpp"
#include "PRINTEXAS_PDFX_CANONICAL_STREAM.hpp"
#include "MPEGd.hpp"
namespace GLONASS::ALLISEE::ODBD {
namespace A=::GLONASS::ALLISEE;
namespace P=::PRINTEXAS::QEASER_DRIVER;
namespace X=::PRINTEXAS::PDFX::CANONICAL_STREAM;
namespace M=::GLONASS::MPEGd;
using U=A::U;
inline constexpr U PROTOCOL=0x4f44424400000001ULL;
enum class STATUS { HOLD,READY,INVALID,BUSY,CONTRADICTED };
enum class FORMAT { PDF,XHTML,MPEGd,PDFX,DRIVER };
struct FOLD {A::FRAME source{};A::PANEL lane[6]{};bool admitted=false,ready=false;};
// Local exact panel permutation: XY swaps QUIS and LOCUS, carrying admission;
// XX reverses the six panel positions. Not the mod32 QAEASER phase transform.
constexpr bool fold(const A::FRAME& f,const A::S::ROW& row,U snapshot,U revision,
 A::T::CLOCK clock,U source,const A::BLOB_VIEW& blob,const A::S::I::WITNESS (&w)[7],FOLD& out) noexcept {
 if(!A::verify(f,row,snapshot,revision,clock,source)||A::admit(blob,w)!=A::STATUS::READY)return false;
 FOLD x{};x.source=f;x.admitted=true;
 unsigned xy[6]={4,1,2,3,0,5};
 for(unsigned i=0;i<6;++i)x.lane[5-i]=f.face[xy[i]];
 x.ready=true;out=x;return true;
}
constexpr bool verify(const FOLD& f,const A::FRAME& expected) noexcept {
 if(!f.ready||!f.admitted||!expected.ready||
 !A::verify(f.source,expected.source,expected.snapshot,expected.revision,expected.clock,expected.clock_source)||
 !A::verify(expected,expected.source,expected.snapshot,expected.revision,expected.clock,expected.clock_source))return false;
 unsigned xy[6]={4,1,2,3,0,5};
 for(unsigned i=0;i<6;++i){const auto& a=f.lane[5-i];const auto& b=expected.face[xy[i]];
  if(a.count!=b.count)return false;for(unsigned j=0;j<3;++j)if(a.lane[j]!=b.lane[j])return false;}
 return true;
}
// N+1: N required matching copies plus one spare; single serialized owner.
// No leader election, network, real durability, or split-brain claim.
struct REQUEST {U session{},epoch{},sequence{},snapshot{},revision{},object{};FORMAT format{};};
constexpr bool valid(REQUEST r) noexcept {
 return r.session&&r.epoch&&r.sequence&&r.snapshot&&r.revision&&r.object&&unsigned(r.format)<5;
}
constexpr bool same(REQUEST a,REQUEST b) noexcept {
 return a.session==b.session&&a.epoch==b.epoch&&a.sequence==b.sequence&&
 a.snapshot==b.snapshot&&a.revision==b.revision&&a.object==b.object&&a.format==b.format;
}
struct REPLICA {U node{};REQUEST request{};bool available=false;};
template<unsigned N> constexpr STATUS reconcile(const REQUEST& expected,const REPLICA (&r)[N+1]) noexcept {
 static_assert(N>=1&&N<=8);
 if(!valid(expected))return STATUS::INVALID;
 unsigned count=0;
 for(unsigned i=0;i<N+1;++i){
  if(!r[i].node)return STATUS::INVALID;
  for(unsigned j=0;j<i;++j)if(r[i].node==r[j].node)return STATUS::INVALID;
  if(!r[i].available)continue;
  if(!same(expected,r[i].request))return STATUS::CONTRADICTED;
  ++count;
 }
 return count>=N?STATUS::READY:STATUS::HOLD;
}
struct ODBDa {REQUEST request{};};
struct ODBDc {REQUEST request{};bool ready=false;};
template<unsigned N> constexpr STATUS connect(const ODBDa& a,const REPLICA (&r)[N+1],ODBDc& out) noexcept {
 auto s=reconcile<N>(a.request,r);if(s==STATUS::READY)out={a.request,true};return s;
}
// Native driver boundary: existing virtual PDF queue embedded, no bypass.
// Other formats are explicit routes requiring their own validated conversion.
template<unsigned N> class SERVICE {
 P::PRINT_COORDINATOR queue_;
 U session_,epoch_,last_{};
public:
 constexpr SERVICE(P::D::ENDPOINT ep,U session,U epoch) noexcept:queue_(ep),session_(session),epoch_(epoch){}
 SERVICE(const SERVICE&)=delete;SERVICE& operator=(const SERVICE&)=delete;
 constexpr P::PIPE_ACCOUNT account() const noexcept{return queue_.account();}
 constexpr STATUS enqueue(const ODBDa& a,const REPLICA (&replicas)[N+1],
 const qeaser::receipt& receipt,const char* pdf,unsigned long capacity,unsigned lane) noexcept {
  ODBDc c{};auto status=connect<N>(a,replicas,c);if(status!=STATUS::READY)return status;
  const auto r=c.request;
  if(r.session!=session_||r.epoch!=epoch_||r.sequence<=last_)return STATUS::CONTRADICTED;
  if(r.format!=FORMAT::PDF)return STATUS::HOLD;
  const auto result=queue_.enqueue(receipt,pdf,capacity,r.sequence,r.object,lane);
  if(result==P::D::STATE::ACCEPTED){last_=r.sequence;return STATUS::READY;}
  if(result==P::D::STATE::BUSY)return STATUS::BUSY;
  if(result==P::D::STATE::CONTRADICTED)return STATUS::CONTRADICTED;
  return result==P::D::STATE::INVALID?STATUS::INVALID:STATUS::HOLD;
 }
 // No physical dispatch, native installation or spooler acknowledgment.
};
inline constexpr bool RELEASE_HOLD=true;
}
