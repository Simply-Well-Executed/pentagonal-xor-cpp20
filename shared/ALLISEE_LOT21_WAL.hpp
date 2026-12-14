// SPDX-License-Identifier: 0BSD
#pragma once
#include "ALLISEE_LOT20_RAW.hpp"
namespace GLONASS::ALLISEE::ODBD::LOT21 {
namespace R=LOT20::RAW;
namespace W=LOT20;
namespace L=LOT19;
namespace H=P::H;
inline constexpr U MAGIC=0x414c4c57414c0001ULL;
inline constexpr unsigned NAME_CAP=256, SIZE=704, BODY=SIZE-32;
enum class KIND:U { INTENT=1,RESULT=2 };
struct RECORD {KIND kind{};R::INTENT intent{};wchar_t printer[NAME_CAP]{};W::RECEIPT receipt{};};
struct WIRE {H::Byte bytes[SIZE]{};};
constexpr bool name_valid(const wchar_t (&name)[NAME_CAP]) noexcept {
 if(!name[0])return false;
 bool ended=false;
 for(unsigned i=0;i<NAME_CAP;++i){
  if(!name[i])ended=true;
  else if(ended||static_cast<U>(name[i])>65535)return false;
 }
 return ended;
}
constexpr bool valid_record(const RECORD& r) noexcept {
 const auto& i=r.intent;
 if(!i.ready||!valid(i.request)||i.lane>=P::D::LANES||!i.length||i.length>L::CAP||!name_valid(r.printer))return false;
 if(r.kind==KIND::INTENT)return r.receipt.result==W::RESULT::HOLD&&!r.receipt.job&&!r.receipt.bytes&&
 !r.receipt.request.session&&!r.receipt.request.epoch&&!r.receipt.request.sequence&&!r.receipt.request.snapshot&&
 !r.receipt.request.revision&&!r.receipt.request.object&&r.receipt.request.format==FORMAT::PDF;
 if(r.kind!=KIND::RESULT||!same(r.receipt.request,i.request))return false;
 W::HANDOFF h{i.request,i.lane,i.length,true,false,{}};
 return W::record(h,r.receipt);
}
constexpr void put(WIRE& w,unsigned& pos,U value) noexcept {
 for(unsigned j=0;j<8;++j)w.bytes[pos++]=static_cast<H::Byte>(value>>(8*j));
}
constexpr U get(const WIRE& w,unsigned& pos) noexcept {
 U v=0;for(unsigned j=0;j<8;++j)v|=U(w.bytes[pos++])<<(8*j);return v;
}
// 11 LE64 words, digest32, 256 UTF16 code units, 3 LE64 result words,
// 16 reserved zero bytes, SHA256 seal. No native struct padding serialized.
static_assert(11*8+32+2*NAME_CAP+3*8+16==BODY);
constexpr bool encode(const RECORD& r,WIRE& out) noexcept {
 if(!valid_record(r))return false;
 WIRE w{};unsigned p=0;const auto& i=r.intent;const auto q=i.request;
 const U words[]={MAGIC,U(r.kind),q.session,q.epoch,q.sequence,q.snapshot,q.revision,q.object,U(q.format),i.lane,i.length};
 for(U v:words)put(w,p,v);
 for(unsigned j=0;j<32;++j)w.bytes[p++]=i.digest.bytes[j];
 for(unsigned j=0;j<NAME_CAP;++j){U v=static_cast<U>(r.printer[j]);w.bytes[p++]=static_cast<H::Byte>(v);w.bytes[p++]=static_cast<H::Byte>(v>>8);}
 put(w,p,U(r.receipt.result));put(w,p,r.receipt.job);put(w,p,r.receipt.bytes);
 H::Stream h;H::Digest digest{};if(!h.update(w.bytes,BODY)||!h.finish(digest))return false;
 for(unsigned j=0;j<32;++j)w.bytes[BODY+j]=digest.bytes[j];
 out=w;return true;
}
constexpr bool decode(const WIRE& w,RECORD& out) noexcept {
 H::Stream h;H::Digest seal{},observed{};
 for(unsigned j=0;j<32;++j)observed.bytes[j]=w.bytes[BODY+j];
 if(!h.update(w.bytes,BODY)||!h.finish(seal)||!H::equal(seal,observed))return false;
 unsigned p=0;if(get(w,p)!=MAGIC)return false;
 const U k=get(w,p);if(k<1||k>2)return false;
 RECORD r{};r.kind=KIND(k);auto& i=r.intent;
 i.request.session=get(w,p);i.request.epoch=get(w,p);i.request.sequence=get(w,p);
 i.request.snapshot=get(w,p);i.request.revision=get(w,p);i.request.object=get(w,p);
 const U f=get(w,p),lane=get(w,p),len=get(w,p);
 if(f>4||lane>=P::D::LANES||!len||len>L::CAP)return false;
 i.request.format=FORMAT(f);i.lane=static_cast<unsigned>(lane);i.length=static_cast<unsigned long>(len);i.ready=true;
 for(unsigned j=0;j<32;++j)i.digest.bytes[j]=w.bytes[p++];
 for(unsigned j=0;j<NAME_CAP;++j){unsigned v=w.bytes[p++];v|=unsigned(w.bytes[p++])<<8;r.printer[j]=static_cast<wchar_t>(v);}
 const U status=get(w,p),job=get(w,p),bytes=get(w,p);
 if(status>U(W::RESULT::UNCERTAIN)||job>0xffffffffULL||bytes>len)return false;
 r.receipt.result=W::RESULT(status);r.receipt.job=static_cast<unsigned long>(job);r.receipt.bytes=static_cast<unsigned long>(bytes);
 if(r.kind==KIND::RESULT)r.receipt.request=i.request;
 for(;p<BODY;++p)if(w.bytes[p])return false;
 if(!valid_record(r))return false;out=r;return true;
}
constexpr bool same_intent(const RECORD& a,const RECORD& b) noexcept {
 if(!valid_record(a)||!valid_record(b)||!same(a.intent.request,b.intent.request)||
 a.intent.lane!=b.intent.lane||a.intent.length!=b.intent.length||!H::equal(a.intent.digest,b.intent.digest))return false;
 for(unsigned j=0;j<NAME_CAP;++j)if(a.printer[j]!=b.printer[j])return false;
 return true;
}
constexpr bool prepare(const R::TARGET& target,const R::INTENT& i,const W::HANDOFF& h,const L::DOCUMENT& d,RECORD& out) noexcept {
 if(!target.authorized||!target.pdf_passthrough||!target.printer||!R::matches(i,h,d))return false;
 RECORD r{};r.kind=KIND::INTENT;r.intent=i;
 unsigned n=0;while(n<NAME_CAP-1&&target.printer[n]){r.printer[n]=target.printer[n];++n;}
 if(target.printer[n]||!valid_record(r))return false;out=r;return true;
}
enum class RECOVERY { HOLD,RECONCILE,ACCEPTED,REJECTED,CONTRADICTED };
enum class PRESENCE { MISSING,PRESENT,UNREADABLE };
struct OBSERVED {PRESENCE state{};WIRE wire{};};
// An intent without a result is ambiguous even if no spooler job is visible.
// Missing is distinct from unreadable. Never issue retry authority.
constexpr RECOVERY recover(const RECORD& expected,const OBSERVED& intent,const OBSERVED& result) noexcept {
 if(expected.kind!=KIND::INTENT||!valid_record(expected))return RECOVERY::CONTRADICTED;
 if(intent.state==PRESENCE::UNREADABLE||result.state==PRESENCE::UNREADABLE)return RECOVERY::HOLD;
 if(intent.state==PRESENCE::MISSING)return result.state==PRESENCE::MISSING?RECOVERY::HOLD:RECOVERY::CONTRADICTED;
 if(intent.state!=PRESENCE::PRESENT)return RECOVERY::CONTRADICTED;
 RECORD a{};if(!decode(intent.wire,a)||a.kind!=KIND::INTENT||!same_intent(a,expected))return RECOVERY::CONTRADICTED;
 if(result.state==PRESENCE::MISSING)return RECOVERY::RECONCILE;
 RECORD b{};if(result.state!=PRESENCE::PRESENT||!decode(result.wire,b)||b.kind!=KIND::RESULT||!same_intent(a,b))return RECOVERY::CONTRADICTED;
 return b.receipt.result==W::RESULT::ACCEPTED?RECOVERY::ACCEPTED:
 b.receipt.result==W::RESULT::REJECTED?RECOVERY::REJECTED:RECOVERY::RECONCILE;
}
inline constexpr bool AUTO_RETRY=false,PHYSICAL_COMPLETION=false,RELEASE_HOLD=true;
}
