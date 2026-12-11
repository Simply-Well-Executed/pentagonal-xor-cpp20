// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_LIFECYCLE.hpp"
#include "FEARYMID_KADGEAR_COMPACT_V2.hpp"
#include "GLONASS_MEMORYGON_CORE_DDR.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::LIFECYCLE_TX {
namespace L=LIFECYCLE; namespace C=CUSTODY;
namespace M=::GLONASS::MEMORYGON; namespace J=::GLONASS::J3W5LA;
inline constexpr bool RELEASE_HOLD=true,NATIVE_MUTATION_ENABLED=false;
constexpr U PROTOCOL=0x4B474C5458000001ULL;
enum class OP:unsigned { STASIS,SHRINKAGE,OBLITERATION,RESTORATION,SUBSTITUTION,SYMBOLIC_LINK_EXCHANGE };
struct ALI3_BINDING { U ali3,revision; L::TARGET target; L::LINK_KIND kind; };
constexpr L::BINDING legacy(ALI3_BINDING a) noexcept {
 return {a.ali3,a.revision,a.target,a.kind};
}
constexpr bool same(ALI3_BINDING a,ALI3_BINDING b) noexcept {
 return L::classify_link(legacy(a),legacy(b))==L::LINK::STASIS;
}
struct SNAPSHOT { GENOME genome; ALI3_BINDING binding; };
constexpr bool same(const SNAPSHOT& a,const SNAPSHOT& b) noexcept {
 return L::classify(a.genome,b.genome)==L::EXTENT::STASIS&&same(a.binding,b.binding);
}
struct HEAD { U epoch,revision,last_receipt; SNAPSHOT active; };
struct REQUEST { OP operation; U epoch,revision,authorization,restore_revision; SNAPSHOT before,after; };
struct HISTORICAL { U epoch,revision; SNAPSHOT value; bool verified; };
// Authorization and historical witness are externally supplied claims.
// No native authority is conferred by a numeric receipt.
constexpr bool admissible(const HEAD& h,const REQUEST& r,const HISTORICAL& history) noexcept {
 if(!h.epoch||h.revision==~U{0}||r.epoch!=h.epoch||
 r.revision!=h.revision+1||!r.authorization||!same(h.active,r.before))return false;
 const auto extent=L::classify(r.before.genome,r.after.genome);
 const auto link=L::classify_link(legacy(r.before.binding),legacy(r.after.binding));
 if(extent==L::EXTENT::INVALID||link==L::LINK::INVALID)return false;
 if(r.operation!=OP::RESTORATION&&r.restore_revision)return false;
 if(r.operation==OP::SYMBOLIC_LINK_EXCHANGE)
  return extent==L::EXTENT::STASIS&&link==L::LINK::EXCHANGE&&
   r.before.binding.kind==L::LINK_KIND::SYMBOLIC&&r.after.binding.kind==L::LINK_KIND::SYMBOLIC;
 if(link!=L::LINK::STASIS)return false;
 switch(r.operation){
 case OP::STASIS:return extent==L::EXTENT::STASIS;
 case OP::SHRINKAGE:return extent==L::EXTENT::SHRINKAGE;
 case OP::OBLITERATION:return extent==L::EXTENT::OBLITERATION;
 case OP::SUBSTITUTION:return extent==L::EXTENT::SUBSTITUTION;
 case OP::RESTORATION:return history.verified&&history.epoch==h.epoch&&
  history.revision&&history.revision<h.revision&&history.revision==r.restore_revision&&
  extent!=L::EXTENT::STASIS&&same(history.value,r.after);
 default:return false;
 }
}
constexpr unsigned HEADER=64,BINDING_BYTES=48,LIMIT=HEADER+2*(V2::LIMIT+BINDING_BYTES);
struct INTENT { unsigned char bytes[LIMIT]{}; unsigned size{}; };
constexpr void binding_bytes(unsigned char* p,ALI3_BINDING b) noexcept {
 C::put(p,b.ali3);C::put(p+8,b.revision);C::put(p+16,b.target.volume);
 C::put(p+24,b.target.object);C::put(p+32,b.target.incarnation);
 C::put(p+40,static_cast<unsigned>(b.kind));
}
constexpr bool prepare(const HEAD& h,const REQUEST& r,const HISTORICAL& history,INTENT& out) noexcept {
 if(!admissible(h,r,history))return false;
 V2::WIRE a{},b{};if(!V2::encode(r.before.genome,a)||!V2::encode(r.after.genome,b))return false;
 INTENT t{};auto* p=t.bytes;
 C::put(p,PROTOCOL);C::put(p+8,r.epoch);C::put(p+16,r.revision);
 C::put(p+24,static_cast<unsigned>(r.operation));C::put(p+32,r.authorization);
 C::put(p+40,r.restore_revision);C::put(p+48,a.size);C::put(p+56,b.size);
 unsigned at=HEADER;
 binding_bytes(p+at,r.before.binding);at+=BINDING_BYTES;
 for(unsigned i=0;i<a.size;++i)p[at++]=a.bytes[i];
 binding_bytes(p+at,r.after.binding);at+=BINDING_BYTES;
 for(unsigned i=0;i<b.size;++i)p[at++]=b.bytes[i];
 t.size=at;out=t;return true;
}
constexpr C::STATE compare(const INTENT& observed,const INTENT& expected) noexcept {
 if(!expected.size||expected.size>LIMIT||observed.size>expected.size)return C::STATE::REJECTED;
 for(unsigned i=0;i<observed.size;++i)
  if(observed.bytes[i]!=expected.bytes[i])return C::STATE::REJECTED;
 return observed.size==expected.size?C::STATE::MATCH:C::STATE::HOLD;
}
constexpr unsigned BLOCKS=(LIMIT+63)/64;
constexpr J::RECORD record(const INTENT& t,U source,U revision,unsigned i,bool baseline) noexcept {
 J::RECORD r{};
 if(t.size>LIMIT||i>=BLOCKS||i*64>=t.size||!source||!revision)return r;
 unsigned at=i*64;r.string.length=t.size-at<64?t.size-at:64;
 if(!baseline)for(unsigned j=0;j<r.string.length;++j)r.string.bytes[j]=t.bytes[at+j];
 r.integer.value=i;r.custody={source,revision-(baseline?1:0),PROTOCOL};return r;
}
struct FOLDED { M::FRAME frames[BLOCKS]{}; unsigned count{}; };
constexpr bool fold(const HEAD& h,const REQUEST& r,const HISTORICAL& history,FOLDED& out) noexcept {
 INTENT t{};if(!prepare(h,r,history,t))return false;
 FOLDED f{};f.count=(t.size+63)/64;
 for(unsigned i=0;i<f.count;++i){
  auto v=M::FORWARD(record(t,r.before.genome.axis.source,r.revision,i,true),
   record(t,r.before.genome.axis.source,r.revision,i,false));
  if(v.status!=J::STATUS::PASS)return false;
  f.frames[i]=v.frame;
 }
 out=f;return true;
}
constexpr J::STATUS verify(const HEAD& h,const REQUEST& r,const HISTORICAL& history,
 const FOLDED& f,const J::EVIDENCE& evidence) noexcept {
 INTENT t{};if(!prepare(h,r,history,t)||f.count!=(t.size+63)/64)return J::STATUS::REJECTED;
 bool complete=true;
 for(unsigned i=0;i<f.count;++i){
  auto s=M::VERIFY(record(t,r.before.genome.axis.source,r.revision,i,true),
   record(t,r.before.genome.axis.source,r.revision,i,false),f.frames[i],evidence);
  if(s==J::STATUS::REJECTED)return s;
  complete=complete&&s==J::STATUS::PASS;
 }
 return complete?J::STATUS::PASS:J::STATUS::HOLD;
}
// Reconcile both images against independently supplied request; no partial
// publication, physical deletion, or rollback of external side effects.
constexpr bool reconstruct(const HEAD& h,const REQUEST& r,const HISTORICAL& history,
 const INTENT& observed,SNAPSHOT& before,SNAPSHOT& after) noexcept {
 if(&before==&after)return false;
 INTENT t{};if(!prepare(h,r,history,t)||compare(observed,t)!=C::STATE::MATCH)return false;
 SNAPSHOT a=r.before,b=r.after;
 before=a;after=b;return true;
}
struct RECEIPT { U epoch,revision,authorization,intent,log,state,readback,close; };
enum class STATUS { HOLD,REJECTED,MODEL_ACK };
constexpr STATUS acknowledge(HEAD& h,const REQUEST& r,const HISTORICAL& history,
 const INTENT& intent,const INTENT& log,const INTENT& state,const FOLDED& f,
 const J::EVIDENCE& evidence,const RECEIPT& receipt,bool exclusive) noexcept {
 INTENT t{};if(!prepare(h,r,history,t))return STATUS::REJECTED;
 auto i=compare(intent,t),l=compare(log,t),s=compare(state,t);
 auto m=verify(h,r,history,f,evidence);
 if(i==C::STATE::REJECTED||l==C::STATE::REJECTED||s==C::STATE::REJECTED||
 m==J::STATUS::REJECTED||receipt.epoch!=r.epoch||receipt.revision!=r.revision||
 receipt.authorization!=r.authorization)return STATUS::REJECTED;
 const U ids[]{receipt.intent,receipt.log,receipt.state,receipt.readback,receipt.close};
 const C::STATE stages[]{i,l,s,s,s};
 U last=h.last_receipt;bool missing=false;
 for(unsigned k=0;k<5;++k){
  if(!ids[k]){missing=true;continue;}
  if(missing||ids[k]<=last||stages[k]!=C::STATE::MATCH)return STATUS::REJECTED;
  last=ids[k];
 }
 if((log.size&&(!receipt.intent||i!=C::STATE::MATCH))||
 (state.size&&(!receipt.log||l!=C::STATE::MATCH)))return STATUS::REJECTED;
 if(missing||!exclusive||m!=J::STATUS::PASS)return STATUS::HOLD;
 h.active=r.after;h.revision=r.revision;h.last_receipt=last;return STATUS::MODEL_ACK;
}
constexpr bool fixtures() noexcept {
 GENOME empty{{1,2,3,4},10,VERSION,0,{}},full=empty;CELL c{};
 if(!FEARYMID::decode(1,c)||!append(full,full.axis,10,c))return false;
 GENOME small=full;
 if(!FEARYMID::decode(2,c)||!append(full,full.axis,11,c))return false;
 ALI3_BINDING binding{7,1,{1,2,3},L::LINK_KIND::SYMBOLIC};
 SNAPSHOT a{full,binding},b{small,binding},z{empty,binding};
 HEAD h{8,2,10,a};HISTORICAL hist{8,1,a,true};
 REQUEST r{OP::STASIS,8,3,11,0,a,a};
 if(!admissible(h,r,hist))return false;
 r.operation=OP::SHRINKAGE;r.after=b;if(!admissible(h,r,hist))return false;
 r.operation=OP::OBLITERATION;r.after=z;if(!admissible(h,r,hist))return false;
 INTENT t{};FOLDED f{};if(!prepare(h,r,hist,t)||!fold(h,r,hist,f))return false;
 J::EVIDENCE e{};for(auto& x:e.lane)x=J::WITNESS::VERIFIED;
 SNAPSHOT before{},after{};
 if(!reconstruct(h,r,hist,t,before,after)||!same(before,a)||!same(after,z))return false;
 RECEIPT ack{8,3,11,12,13,14,15,16};
 for(unsigned i=0;i<t.size;++i){
  auto cut=t;cut.size=i;auto unchanged=h;
  if(acknowledge(unchanged,r,hist,t,t,cut,f,e,ack,true)!=STATUS::REJECTED||
   unchanged.revision!=h.revision)return false;
 }
 auto bad=t;bad.bytes[0]^=1;
 if(acknowledge(h,r,hist,bad,t,t,f,e,ack,true)!=STATUS::REJECTED)return false;
 if(acknowledge(h,r,hist,t,t,t,f,e,ack,false)!=STATUS::HOLD||h.revision!=2)return false;
 if(acknowledge(h,r,hist,t,t,t,f,e,ack,true)!=STATUS::MODEL_ACK||!same(h.active,z))return false;
 if(acknowledge(h,r,hist,t,t,t,f,e,ack,true)!=STATUS::REJECTED)return false;
 r={OP::RESTORATION,8,4,17,1,z,a};if(!admissible(h,r,hist))return false;
 auto unverified=hist;unverified.verified=false;if(admissible(h,r,unverified))return false;
 HEAD original{8,2,10,a};auto substituted=a;
 substituted.genome.chromosome[0].packed[0]=(substituted.genome.chromosome[0].packed[0]+1)%TOTAL;
 r={OP::SUBSTITUTION,8,3,11,0,a,substituted};
 if(!admissible(original,r,hist))return false;
 auto exchanged=a;exchanged.binding.target.object=9;++exchanged.binding.revision;
 r={OP::SYMBOLIC_LINK_EXCHANGE,8,3,11,0,a,exchanged};
 if(!admissible(original,r,hist))return false;
 --r.after.binding.revision;return !admissible(original,r,hist);
}
// Callable fixtures, not native qualification.
}
