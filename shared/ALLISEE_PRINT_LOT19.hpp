// SPDX-License-Identifier: 0BSD
#pragma once
#include "ALLISEE_ODBD.hpp"
namespace GLONASS::ALLISEE::ODBD::LOT19 {
namespace D=P::D;
namespace H=P::H;
inline constexpr unsigned CAP=8192;
struct DOCUMENT {char bytes[CAP]{};unsigned long length{};};
struct MANIFEST {REQUEST request{};H::Digest source{},pdf{};unsigned long length{};};
// Expected manifest must originate independently from the submitted bytes.
// SHA256 is integrity binding, not authentication or rendering equivalence.
constexpr bool verify_pdf(const MANIFEST& expected,const DOCUMENT& pdf) noexcept {
 H::Digest digest{};
 return valid(expected.request)&&pdf.length==expected.length&&pdf.length<=CAP&&
 P::payload_hash(pdf.bytes,pdf.length,digest)&&H::equal(digest,expected.pdf);
}
constexpr bool pdf(const MANIFEST& expected,const DOCUMENT& input,DOCUMENT& out) noexcept {
 if(expected.request.format!=FORMAT::PDF||!verify_pdf(expected,input)||
 !H::equal(expected.source,expected.pdf))return false;
 out=input;return true;
}
constexpr bool pdfx(const MANIFEST& expected,const X::RECORD& input,
 const X::M::MANIFEST& binding,DOCUMENT& out) noexcept {
 if(expected.request.format!=FORMAT::PDFX||binding.lineage!=expected.request.snapshot||
 binding.revision!=expected.request.revision||input.size>X::CAPACITY||!input.valid)return false;
 H::Stream h;H::Digest digest{};
 if(!h.update(input.bytes,input.size)||!h.finish(digest)||!H::equal(digest,expected.source)||
 X::verify(input,binding)!=X::STATUS::VERIFIED_BINDINGS)return false;
 const auto v=X::decode(input,binding.lineage,binding.revision);
 if(v.status!=X::STATUS::VERIFIED_BINDINGS||v.presentation.length>CAP)return false;
 DOCUMENT d{};d.length=v.presentation.length;
 for(unsigned i=0;i<d.length;++i)d.bytes[i]=v.presentation.bytes[i];
 if(!verify_pdf(expected,d))return false;out=d;return true;
}
// XHTML route accepts only a verified project PDFX pair and exact XHTML source.
// Does not claim general XHTML rendering or DTD validation.
constexpr bool xhtml(const MANIFEST& expected,const X::RECORD& container,
 const X::M::MANIFEST& binding,const char* source,unsigned long length,DOCUMENT& out) noexcept {
 if(expected.request.format!=FORMAT::XHTML||!source||!length||length>CAP||
 binding.lineage!=expected.request.snapshot||binding.revision!=expected.request.revision||
 X::verify(container,binding)!=X::STATUS::VERIFIED_BINDINGS)return false;
 H::Digest digest{};
 if(!P::payload_hash(source,length,digest)||!H::equal(digest,expected.source))return false;
 const auto v=X::decode(container,binding.lineage,binding.revision);
 if(v.status!=X::STATUS::VERIFIED_BINDINGS||v.source.length!=length||v.presentation.length>CAP)return false;
 for(unsigned i=0;i<length;++i)if(source[i]!=v.source.bytes[i])return false;
 DOCUMENT d{};d.length=v.presentation.length;
 for(unsigned i=0;i<d.length;++i)d.bytes[i]=v.presentation.bytes[i];
 if(!verify_pdf(expected,d))return false;out=d;return true;
}
// MPEGd: deterministic human-readable audit page of raster identity and hash,
// not a raster-to-PDF image renderer. Canonical RGBA order is row-major.
constexpr bool raster_hash(const M::FRAME& frame,H::Digest& out) noexcept {
 if(!M::verify(frame))return false;
 H::Stream h;
 for(unsigned y=0;y<64;++y){H::Byte row[256]{};
  for(unsigned x=0;x<64;++x){const auto p=frame.pixels.pixels[y][x];
   row[4*x]=p.r;row[4*x+1]=p.g;row[4*x+2]=p.b;row[4*x+3]=p.a;}
  if(!h.update(row,256))return false;
 }
 return h.finish(out);
}
constexpr bool mpegd_audit(const M::FRAME& frame,DOCUMENT& out) noexcept {
 H::Digest digest{};if(!raster_hash(frame,digest))return false;
 constexpr char hex[]="0123456789ABCDEF";
 char line[65]{};
 for(unsigned i=0;i<32;++i){line[2*i]=hex[digest.bytes[i]>>4];line[2*i+1]=hex[digest.bytes[i]&15];}
 const juche::line lines[]={{"MPEGd raster audit - 64 x 64 RGBA",36,750},
 {"SHA256 of canonical row-major raster:",36,730},{line,36,710},
 {"Audit representation only; not a raster image print.",36,690}};
 DOCUMENT d{};char scratch[CAP]{};
 if(!juche::seal(lines,4,scratch,CAP,d.bytes,CAP,d.length))return false;
 out=d;return true;
}
constexpr bool mpegd(const MANIFEST& expected,const M::FRAME& frame,
 M::OBJECTID identity,DOCUMENT& out) noexcept {
 if(expected.request.format!=FORMAT::MPEGd||!M::same(frame.id,identity))return false;
 H::Digest digest{};DOCUMENT d{};
 if(!raster_hash(frame,digest)||!H::equal(digest,expected.source)||
 !mpegd_audit(frame,d)||!verify_pdf(expected,d))return false;
 out=d;return true;
}
// Intrinsic original PRINT_COORDINATOR owns descriptors. This wrapper owns
// bounded immutable pending bytes per lane, releases only on explicit cancel.
// Transfer/dispatch deliberately remain private to later native lifecycle LOT.
template<unsigned N> class SERVICE {
 static_assert(N>=1&&N<=8);
 P::PRINT_COORDINATOR queue_;
 DOCUMENT bytes_[D::LANES]{};
 REQUEST requests_[D::LANES]{};
 bool occupied_[D::LANES]{};
 U session_,epoch_,last_{};
 constexpr STATUS commit(const ODBDa& a,const REPLICA (&replicas)[N+1],
 const MANIFEST& manifest,const DOCUMENT& d,const qeaser::receipt& receipt,unsigned lane) noexcept {
  ODBDc c{};const auto status=connect<N>(a,replicas,c);
  if(status!=STATUS::READY)return status;
  const auto r=c.request;
  if(!same(r,manifest.request)||r.session!=session_||r.epoch!=epoch_||r.sequence<=last_)
   return STATUS::CONTRADICTED;
  if(lane>=D::LANES||!verify_pdf(manifest,d))return STATUS::INVALID;
  if(occupied_[lane])return STATUS::BUSY;
  // Existing driver requires a separately supplied QEASER receipt.
  // The receipt is not synthesized from a hash or presentation binding.
  if(receipt.status!=qeaser::STATUS::PASS||receipt.completed!=5||receipt.bytes!=d.length)return STATUS::HOLD;
  const auto s=queue_.enqueue(receipt,d.bytes,CAP,r.sequence,r.object,lane);
  if(s==D::STATE::ACCEPTED){bytes_[lane]=d;requests_[lane]=r;occupied_[lane]=true;last_=r.sequence;return STATUS::READY;}
  if(s==D::STATE::BUSY)return STATUS::BUSY;
  if(s==D::STATE::CONTRADICTED)return STATUS::CONTRADICTED;
  return s==D::STATE::INVALID?STATUS::INVALID:STATUS::HOLD;
 }
public:
 constexpr SERVICE(D::ENDPOINT ep,U session,U epoch) noexcept:queue_(ep),session_(session),epoch_(epoch){}
 SERVICE(const SERVICE&)=delete;SERVICE& operator=(const SERVICE&)=delete;
 constexpr P::PIPE_ACCOUNT account() const noexcept{return queue_.account();}
 constexpr STATUS submit_pdf(const ODBDa& a,const REPLICA (&r)[N+1],const MANIFEST& m,const DOCUMENT& d,const qeaser::receipt& receipt,unsigned lane) noexcept {
  DOCUMENT p{};return pdf(m,d,p)?commit(a,r,m,p,receipt,lane):STATUS::INVALID;
 }
 constexpr STATUS submit_pdfx(const ODBDa& a,const REPLICA (&r)[N+1],const MANIFEST& m,const X::RECORD& input,const X::M::MANIFEST& binding,const qeaser::receipt& receipt,unsigned lane) noexcept {
  DOCUMENT p{};return pdfx(m,input,binding,p)?commit(a,r,m,p,receipt,lane):STATUS::INVALID;
 }
 constexpr STATUS submit_xhtml(const ODBDa& a,const REPLICA (&r)[N+1],const MANIFEST& m,const X::RECORD& input,const X::M::MANIFEST& binding,const char* source,unsigned long length,const qeaser::receipt& receipt,unsigned lane) noexcept {
  DOCUMENT p{};return xhtml(m,input,binding,source,length,p)?commit(a,r,m,p,receipt,lane):STATUS::INVALID;
 }
 constexpr STATUS submit_mpegd(const ODBDa& a,const REPLICA (&r)[N+1],const MANIFEST& m,const M::FRAME& frame,M::OBJECTID identity,const qeaser::receipt& receipt,unsigned lane) noexcept {
  DOCUMENT p{};return mpegd(m,frame,identity,p)?commit(a,r,m,p,receipt,lane):STATUS::INVALID;
 }
 constexpr bool pending(unsigned ordinal,REQUEST& r,DOCUMENT& d) const noexcept {
  P::JOB j{};if(!queue_.pending_at(ordinal,j))return false;
  const unsigned lane=j.request.lane;
  if(lane>=D::LANES||!occupied_[lane]||!P::payload_matches(j,bytes_[lane].bytes,CAP))return false;
  r=requests_[lane];d=bytes_[lane];return true;
 }
 constexpr STATUS cancel_head(const ODBDa& a,const REPLICA (&r)[N+1],bool authorized) noexcept {
  ODBDc c{};auto s=connect<N>(a,r,c);if(s!=STATUS::READY)return s;
  P::JOB j{};if(!queue_.pending_at(0,j))return STATUS::HOLD;
  const unsigned lane=j.request.lane;
  if(!authorized)return STATUS::HOLD;
  if(lane>=D::LANES||!occupied_[lane]||!same(requests_[lane],c.request))return STATUS::CONTRADICTED;
  P::JOB receipt{};
  if(queue_.cancel_head(j.request.sequence,j.request.buffer_id,lane,true,receipt)!=D::STATE::COMPLETE)return STATUS::HOLD;
  occupied_[lane]=false;return STATUS::READY;
 }
 // LOT20 serialized virtual handoff. Retain owned bytes until retirement
 // and recycle; no physical printer completion is implied.
 constexpr STATUS transfer_head(const ODBDa& a,const REPLICA (&r)[N+1],P::JOB& out) noexcept {
  ODBDc c{};auto s=connect<N>(a,r,c);if(s!=STATUS::READY)return s;
  P::JOB j{};if(!queue_.pending_at(0,j))return STATUS::HOLD;
  unsigned lane=j.request.lane;
  if(lane>=D::LANES||!occupied_[lane]||!same(requests_[lane],c.request)||
     !P::payload_matches(j,bytes_[lane].bytes,CAP))return STATUS::CONTRADICTED;
  return translate(queue_.transfer(out));
 }
 static constexpr STATUS translate(D::STATE s) noexcept {
  switch(s){case D::STATE::ACCEPTED:case D::STATE::COMPLETE:return STATUS::READY;
  case D::STATE::INVALID:return STATUS::INVALID;case D::STATE::BUSY:return STATUS::BUSY;
  case D::STATE::CONTRADICTED:return STATUS::CONTRADICTED;default:return STATUS::HOLD;}
 }
 constexpr STATUS active(const ODBDa& a,const REPLICA (&r)[N+1],unsigned lane,P::JOB& j) const noexcept {
  ODBDc c{};auto s=connect<N>(a,r,c);if(s!=STATUS::READY)return s;
  if(lane>=D::LANES)return STATUS::INVALID;
  if(!occupied_[lane]||!same(requests_[lane],c.request))return STATUS::CONTRADICTED;
  P::JOB t{};D::BYTE stage{};
  if(!queue_.active_at(lane,t,stage))return STATUS::HOLD;
  if(!P::payload_matches(t,bytes_[lane].bytes,CAP))return STATUS::CONTRADICTED;
  j=t;return STATUS::READY;
 }
 constexpr STATUS dispatch(const ODBDa& a,const REPLICA (&r)[N+1],unsigned lane,DOCUMENT& out) noexcept {
  P::JOB j{};auto s=active(a,r,lane,j);if(s!=STATUS::READY)return s;
  s=translate(queue_.dispatch(lane,j.request.sequence));
  if(s==STATUS::READY)out=bytes_[lane];return s;
 }
 constexpr STATUS observe(const ODBDa& a,const REPLICA (&r)[N+1],D::COMPLETION receipt) noexcept {
  P::JOB j{};auto s=active(a,r,receipt.lane,j);if(s!=STATUS::READY)return s;
  return translate(queue_.observe(receipt));
 }
 constexpr STATUS retire(const ODBDa& a,const REPLICA (&r)[N+1],unsigned lane,D::COMPLETION& out) noexcept {
  P::JOB j{};auto s=active(a,r,lane,j);if(s!=STATUS::READY)return s;
  return translate(queue_.retire(lane,j.request.sequence,out));
 }
 constexpr STATUS recycle(const ODBDa& a,const REPLICA (&r)[N+1],unsigned lane) noexcept {
  P::JOB j{};auto s=active(a,r,lane,j);if(s!=STATUS::READY)return s;
  s=translate(queue_.recycle(lane,j.request.sequence));
  if(s==STATUS::READY){occupied_[lane]=false;bytes_[lane]={};requests_[lane]={};}
  return s;
 }

};
inline constexpr bool RELEASE_HOLD=true;
}
