// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_FART_DREAM_STAGE.hpp"
namespace PRINTEXAS::FART_DREAM_OUTPUT {
namespace F=FART_RX;namespace X=RX_DREAM;namespace D=X::D;namespace C=X::C;
namespace M=MEMORY_ADMISSION;
using U=F::U64;
struct RECEIPT {X::PAGE page{};F::FILE_WITNESS rgb{};U photon{},ordinal{},completion{};};
using VERIFY_COMPLETE=bool (*)(const RECEIPT&,void*) noexcept;
using AUTHORIZE_OUTPUT=bool (*)(const X::PAGE&,const wchar_t*,void*) noexcept;
inline bool same_page(const X::PAGE& a,const X::PAGE& b) noexcept {
 return a.acquisition==b.acquisition&&a.revision==b.revision&&a.protocol==b.protocol&&
 a.calibration==b.calibration&&a.width==b.width&&a.height==b.height;
}
// Own the actual inherited destination. Append only, bounded extent.
// No external access to STORAGE, no synthesized reservation or credit.
// One page of volatile staging; acceptance is not durable completion.
// Failure revokes the spool, never retries a partially written block.
inline constexpr unsigned SPOOL_BLOCK=4096;
template<class SINK>struct BLOCK_BUFFER {
 unsigned char bytes[SPOOL_BLOCK]{};unsigned used{};U count{},persisted{};bool failed{};
 bool flush(SINK& sink) noexcept {
  if(failed)return false;
  if(!used)return true;
  if(!sink.write(bytes,used)){failed=true;return false;}
  persisted+=used;used=0;return true;
 }
 bool accept(SINK& sink,U offset,unsigned char value) noexcept {
  if(failed||offset!=count||count==~U{0})return false;
  if(used==SPOOL_BLOCK&&!flush(sink))return false;
  bytes[used++]=value;++count;return true;
 }
};
class OUTPUT {
 struct STORAGE {
  F::BOUNDED_STREAM* stream{};BLOCK_BUFFER<STORAGE> block{};
  bool write(const unsigned char* bytes,unsigned count) noexcept {
   ULONG n=0;return stream&&stream->Write(bytes,count,&n)==S_OK&&n==count;
  }
  bool WRITE_BYTE(U offset,unsigned char value) noexcept {
   return stream&&block.accept(*this,offset,value);
  }
 };
 M::BUDGET::LEASE lease_{};STORAGE storage_{};
 X::DESTINATION<STORAGE> destination_{{},storage_};
 wchar_t path_[F::ID_CAP]{};
 bool attempted_{},ready_{};
 void close() noexcept {
  ready_=false;if(storage_.stream){storage_.stream->abandon();storage_.stream->Release();storage_.stream=nullptr;}
  lease_.release();
 }
public:
 OUTPUT()=default;OUTPUT(const OUTPUT&)=delete;OUTPUT& operator=(const OUTPUT&)=delete;
 ~OUTPUT(){close();}
 bool open(M::BUDGET& budget,const X::PAGE& page,const wchar_t* path,
 AUTHORIZE_OUTPUT authorize,void* context) noexcept {
  if(attempted_)return false;attempted_=true;
  U bytes=X::BYTES(page);
  if(!authorize||!F::local_path(path)||!bytes||bytes>F::STREAM_LIMIT||
   !budget.reserve(sizeof(OUTPUT)+65536,lease_)||!authorize(page,path,context)){close();return false;}
  if(F::BOUNDED_STREAM::create(path,bytes,&storage_.stream)!=S_OK||!storage_.stream){close();return false;}
  for(unsigned i=0;path[i];++i)path_[i]=path[i];
  destination_.original=page;ready_=true;return true;
 }
 template<unsigned N,unsigned K>
 D::STATE transmit(D::SESSION<N>& session,const D::R::POOL<K>& pool,const D::CREDIT& credit) noexcept {
  if(!ready_)return D::STATE::HOLD;
  const auto state=D::TRANSMIT(session,pool,credit,destination_);
  if(storage_.block.failed||destination_.contradiction||session.state==D::STATE::IO_FAILURE){
   close();return D::STATE::IO_FAILURE;
  }
  return state;
 }
 template<unsigned N,unsigned K>
 bool finish(const D::SESSION<N>& session,const D::R::POOL<K>& pool,U completion,
 VERIFY_COMPLETE verify,void* context,RECEIPT& out) noexcept {
  C::COUNTER expected{};const auto& page=destination_.original;const auto& signal=session.original;
  if(!ready_||!verify||!completion||session.state!=D::STATE::COMPLETE||!D::INTEGRITY(session)||
   !destination_.COMPLETE()||storage_.block.count!=X::BYTES(page)||!expected.ADD(storage_.block.count)||
   !C::SAME(expected,session.accepted)||signal.source_receipt!=page.acquisition||
   signal.revision!=page.revision||signal.protocol!=page.protocol)return false;
  const auto* entry=D::ENTRY(pool,session.current,D::R::PHASE::RELEASED);
  if(!entry||entry->completion_receipt!=completion||!session.photon||!session.ordinal)return false;
  RECEIPT candidate{page,{},session.photon,session.ordinal,completion};
  ready_=false;
  const bool ok=storage_.block.flush(storage_)&&storage_.block.persisted==storage_.block.count&&
   storage_.stream->seal_original(candidate.rgb)==S_OK&&candidate.rgb.length==storage_.block.count;
  if(!ok)storage_.stream->abandon();
  storage_.stream->Release();storage_.stream=nullptr;
  const bool observed=ok&&F::observe_original(path_,F::STREAM_LIMIT,candidate.rgb)&&verify(candidate,context);
  lease_.release();if(!observed)return false;out=candidate;return true;
 }
};
inline constexpr bool RELEASE_HOLD=true;
}
