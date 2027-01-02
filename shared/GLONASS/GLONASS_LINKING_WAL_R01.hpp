// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_LINKING_CUSTODY_R01.hpp"
#include "GLONASS_COOKING11_T_FUDGEMEAL_WAL.hpp"
// Model-only bridge for a compensated midpoint, not general transaction commit.
namespace GLONASS::LINKING_WAL {
namespace L=::GLONASS::LINKING_CUSTODY;
namespace F=::GLONASS::COOKING11::T::FUDGEMEAL::WAL;
namespace Q=F::Q;namespace J=L::J;namespace W=L::W;
using U=L::U;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
enum class STATUS { HOLD,REJECTED,MODEL_READY };
struct BINDING {
 L::KEY key{};F::C::CONTEXT context{};U intent{},required_lsn{};
};
constexpr bool same(const BINDING& a,const BINDING& b) noexcept {
 return L::same(a.key,b.key)&&F::C::SAME_CONTEXT(a.context,b.context)&&
 a.intent==b.intent&&a.required_lsn==b.required_lsn;
}
struct REPORT {
 STATUS status{STATUS::HOLD};U claimed_lsn{},claimed_sequence{};
 bool native_write_permitted{false};
};
// External immutable manifest must bind the complete LINKING bytes to this
// transaction and intent; the existing 113-byte ESSENCE cannot hold LNK2.
template<unsigned N,unsigned B,unsigned A>
constexpr REPORT admit(L::WATERMARK& watermark,W::V::VIEW& out,
 const BINDING& binding,const BINDING& expected_binding,
 const L::ACK& ack,const W::R::REGISTRY& registry,W::R::FAMILY family,
 const W::X::RECORD& symbols,W::G::CUSTODY custody,const W::S::PLAN& plan,U revision,
 const F::REQUEST& write,const J::U8 (&bytes)[B],unsigned length,
 const Q::V::ITEM (&manifest)[N],unsigned count,const F::C::ACK (&acks)[A],
 unsigned ack_count,F::C::CONTEXT context,const F::T::ESSENCE& essence,
 F::T::G::CLOCK origin,U base,F::D::REQUEST request,const F::D::RECEIPT& intent,
 const J::EVIDENCE& evidence,J::WITNESS binding_evidence) noexcept {
 REPORT r{};r.claimed_lsn=base;r.claimed_sequence=watermark.claimed_sequence();
 if(!L::valid(binding.key)||!same(binding,expected_binding)||
 !L::same(binding.key,ack.key)||!F::C::SAME_CONTEXT(binding.context,context)||
 !F::C::SAME_CONTEXT(write.context,context)||!F::D::VALID(request)||
 !F::C::SAME_CONTEXT(request.context,context)||binding.intent!=request.identity||
 binding.required_lsn!=request.tail+1||write.required_lsn!=binding.required_lsn||
 unsigned(binding_evidence)>unsigned(J::WITNESS::VERIFIED)){
  r.status=STATUS::REJECTED;return r;
 }
 // Stage the LINKING ACK independently; no publication on either failure.
 auto candidate=watermark;W::V::VIEW view{};
 const auto link=candidate.admit(ack,registry,family,symbols,custody,plan,revision,evidence,view);
 const auto wal=F::ADMIT(write,bytes,length,manifest,count,acks,ack_count,
 context,essence,origin,base,request,intent,evidence);
 r.claimed_lsn=wal.claimed;
 if(link==J::STATUS::REJECTED||wal.status==F::STATUS::REJECTED){
  r.status=STATUS::REJECTED;return r;
 }
 if(link!=J::STATUS::PASS||wal.status!=F::STATUS::MODEL_READY||
 binding_evidence!=J::WITNESS::VERIFIED)return r;
 // Claim timestamps are logical; enforce ordering against every log ACK and intent.
 if(F::D::H::LESS(ack.observed,intent.observed)){
  r.status=STATUS::REJECTED;return r;
 }
 for(unsigned i=0;i<ack_count;++i)
  if(F::D::H::LESS(ack.observed,acks[i].observed)){
   r.status=STATUS::REJECTED;return r;
  }
 watermark=candidate;out=view;r.claimed_sequence=watermark.claimed_sequence();
 r.status=STATUS::MODEL_READY;return r;
}
inline constexpr auto NATIVE_PERSISTENCE=F::NATIVE_PERSISTENCE;
// No native I/O, no rollback of external effects, no actual write authorization.
}
