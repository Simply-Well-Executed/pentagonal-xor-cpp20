// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_MPEGb_MPEGp.hpp"
namespace GLONASS::CONCERTO::REEL_TIME {
namespace I=MPEGb_MPEGp;
namespace H=I::H;
namespace W=I::S::W;
using Byte=I::S::Byte;
using STATUS=I::STATUS;
// Index-root transaction model, separate from COOKING11 seam journal.
// LSN is logical sequence, not elapsed time. One writer, one transaction.
enum class OP:U { BEGIN=1,REDO=2,UNDO=3,COMMIT=4 };
struct ROOT {U revision{};H::Digest seal{};};
constexpr bool valid(const ROOT& r) noexcept {return r.revision&&I::present(r.seal);}
constexpr bool same(const ROOT& a,const ROOT& b) noexcept {
 return a.revision==b.revision&&H::equal(a.seal,b.seal);
}
struct RECORD {U transaction{},lsn{};OP op{};ROOT before{},after{};};
struct STATE {U transaction{},lsn{};ROOT origin{},current{};bool active{},started{};};
constexpr STATUS replay(const RECORD& r,STATE& out) noexcept {
 if(!r.transaction||!r.lsn||!valid(r.before)||!valid(r.after)||
 out.lsn==~U(0)||r.lsn!=out.lsn+1||!same(r.before,out.current))return STATUS::REJECTED;
 STATE s=out;
 switch(r.op){
 case OP::BEGIN:
  if(s.started||!same(r.before,r.after))return STATUS::REJECTED;
  s.transaction=r.transaction;s.origin=r.before;s.started=true;s.active=true;break;
 case OP::REDO:
  if(!s.active||r.transaction!=s.transaction||r.before.revision==~U(0)||
     r.after.revision!=r.before.revision+1)return STATUS::REJECTED;
  break;
 case OP::UNDO:
  if(!s.active||r.transaction!=s.transaction||!same(r.after,s.origin))return STATUS::REJECTED;
  s.active=false;break;
 case OP::COMMIT:
  if(!s.active||r.transaction!=s.transaction||!same(r.before,r.after))return STATUS::REJECTED;
  s.active=false;break;
 default:return STATUS::REJECTED;
 }
 s.current=r.after;s.lsn=r.lsn;out=s;return STATUS::EXACT;
}
// MEMORYGON fixed canonical record: schema, transaction, LSN, operation,
// before revision/digest, after revision/digest. No native layout padding.
inline constexpr U SCHEMA=0x43545245454c0001ULL,SIZE=112;
struct FRAME {Byte bytes[SIZE]{};};
constexpr bool encode(const RECORD& r,FRAME& out) noexcept {
 if(!r.transaction||!r.lsn||!valid(r.before)||!valid(r.after)||
 U(r.op)<1||U(r.op)>4)return false;
 FRAME f{};const U fields[]={SCHEMA,r.transaction,r.lsn,U(r.op),r.before.revision,r.after.revision};
 for(unsigned i=0;i<6;++i)W::B::put(f.bytes+8*i,fields[i]);
 for(unsigned i=0;i<32;++i){f.bytes[48+i]=r.before.seal.bytes[i];f.bytes[80+i]=r.after.seal.bytes[i];}
 out=f;return true;
}
constexpr bool decode(const Byte* p,U n,RECORD& out) noexcept {
 if(!p||n!=SIZE||W::B::get(p)!=SCHEMA)return false;
 RECORD r{W::B::get(p+8),W::B::get(p+16),OP(W::B::get(p+24)),
 {W::B::get(p+32),{}},{W::B::get(p+40),{}}};
 for(unsigned i=0;i<32;++i){r.before.seal.bytes[i]=p[48+i];r.after.seal.bytes[i]=p[80+i];}
 FRAME f{};if(!encode(r,f))return false;
 out=r;return true;
}
// Independent expected manifest binds every intended record, including torn tail.
struct PREFIX {U complete{},tail{},verified_lsn{};STATE state{};};
constexpr STATUS scan(const Byte* bytes,U size,const RECORD* expected,U count,
 const STATE& initial,PREFIX& out) noexcept {
 if(!expected||!count||count>4096||(!bytes&&size)||size>count*SIZE||
 !valid(initial.current)||initial.started||initial.active)return STATUS::REJECTED;
 PREFIX p{size/SIZE,size%SIZE,initial.lsn,initial};STATE candidate=initial;
 for(U i=0;i<count;++i){
  FRAME f{};if(!encode(expected[i],f)||replay(expected[i],candidate)!=STATUS::EXACT)return STATUS::REJECTED;
  const U offset=i*SIZE;
  const U available=size>offset?(size-offset<SIZE?size-offset:SIZE):0;
  for(U j=0;j<available;++j)if(bytes[offset+j]!=f.bytes[j])return STATUS::REJECTED;
  if(available==SIZE){p.state=candidate;p.verified_lsn=candidate.lsn;}
 }
 out=p;return size==count*SIZE?STATUS::EXACT:STATUS::HOLD;
}
// SUPERPINE restores prior root only as a proposed append-only UNDO.
constexpr STATUS propose_undo(const PREFIX& p,RECORD& out) noexcept {
 const auto& s=p.state;
 if(p.tail||!s.active||!s.started||!valid(s.origin)||!valid(s.current)||s.lsn==~U(0))return STATUS::HOLD;
 out={s.transaction,s.lsn+1,OP::UNDO,s.current,s.origin};return STATUS::EXACT;
}
// FUDGEMEAL admission uses an external acknowledgement verifier. Claimed
// watermark is not durable proof by itself. Never authorizes physical writes.
template<class V>constexpr STATUS admit(const PREFIX& p,U watermark,const ROOT& requested,
 const V& verifier) noexcept {
 if(!valid(requested)||!same(requested,p.state.current)||watermark>p.verified_lsn)return STATUS::REJECTED;
 if(p.tail||!p.complete||p.state.active||watermark!=p.verified_lsn)return STATUS::HOLD;
 return verifier.verify(p,watermark)?STATUS::EXACT:STATUS::HOLD;
}
inline constexpr bool NATIVE_WRITE_PERMITTED=false,DURABLE=false,RELEASE_HOLD=true;
}
