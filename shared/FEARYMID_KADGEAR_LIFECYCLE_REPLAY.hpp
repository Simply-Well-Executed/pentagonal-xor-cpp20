// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_LIFECYCLE_TX.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::LIFECYCLE_REPLAY {
namespace T=LIFECYCLE_TX; namespace C=CUSTODY;
namespace L=LIFECYCLE; namespace M=T::M; namespace J=T::J;
inline constexpr bool RELEASE_HOLD=true,NATIVE_MUTATION_ENABLED=false;
constexpr bool read_snapshot(const T::INTENT& w,unsigned& at,unsigned n,T::SNAPSHOT& out) noexcept {
 if(w.size>T::LIMIT||at>w.size||n<V2::HEADER||n>V2::LIMIT||
    w.size-at<T::BINDING_BYTES||n>w.size-at-T::BINDING_BYTES)return false;
 const auto* p=w.bytes+at;const U kind=C::get(p+40);
 if(kind>1)return false;
 T::ALI3_BINDING b{C::get(p),C::get(p+8),
  {C::get(p+16),C::get(p+24),C::get(p+32)},static_cast<L::LINK_KIND>(kind)};
 if(!T::same(b,b))return false;
 V2::WIRE v{};v.size=n;
 for(unsigned i=0;i<n;++i)v.bytes[i]=p[T::BINDING_BYTES+i];
 GENOME g{};if(!V2::decode_wire(v,g))return false;
 at+=T::BINDING_BYTES+n;out={g,b};return true;
}
// Structural decoder. No authority or authenticity inferred from wire.
constexpr bool decode(const T::INTENT& w,T::REQUEST& out) noexcept {
 if(w.size<252||w.size>T::LIMIT||C::get(w.bytes)!=T::PROTOCOL)return false;
 const auto* p=w.bytes;
 const U op=C::get(p+24),a=C::get(p+48),b=C::get(p+56);
 if(op>5||a<V2::HEADER||a>V2::LIMIT||b<V2::HEADER||b>V2::LIMIT||
    w.size!=T::HEADER+2*T::BINDING_BYTES+a+b)return false;
 T::REQUEST r{static_cast<T::OP>(op),C::get(p+8),C::get(p+16),
 C::get(p+32),C::get(p+40),{},{}};
 if(!r.epoch||!r.revision||!r.authorization)return false;
 unsigned at=T::HEADER;
 if(!read_snapshot(w,at,static_cast<unsigned>(a),r.before)||
    !read_snapshot(w,at,static_cast<unsigned>(b),r.after)||at!=w.size)return false;
 // Check operation semantics using synthetic history ONLY for structure.
 // Independent historical proof remains mandatory at verified replay.
 T::HEAD h{r.epoch,r.revision-1,0,r.before};
 T::HISTORICAL synthetic{r.epoch,r.restore_revision,r.after,true};
 T::INTENT canonical{};
 if(!T::prepare(h,r,synthetic,canonical)||T::compare(w,canonical)!=C::STATE::MATCH)return false;
 out=r;return true;
}
// Recover folded wire using externally retained source/revision/length.
// Zero baseline is reconstructed, not the expected payload.
constexpr bool unfold(const T::FOLDED& f,U source,U revision,unsigned size,T::INTENT& out) noexcept {
 if(!source||!revision||size<252||size>T::LIMIT||f.count!=(size+63)/64)return false;
 T::INTENT w{};w.size=size;
 for(unsigned i=0;i<f.count;++i){
  const auto core=T::record(w,source,revision,i,true);
  const auto r=M::RECOVER_UNVERIFIED(core,f.frames[i]);
  if(r.status!=J::STATUS::PASS||r.value.string.length!=core.string.length||
     r.value.integer.value!=static_cast<J::I64>(i))return false;
  for(unsigned k=0;k<core.string.length;++k)w.bytes[i*64+k]=r.value.string.bytes[k];
  if(!J::SAME(r.value,T::record(w,source,revision,i,false)))return false;
 }
 T::REQUEST r{};
 if(!decode(w,r)||r.revision!=revision||r.before.genome.axis.source!=source)return false;
 out=w;return true;
}
enum class DIRECTION { FORWARD, REVERSE };
// Replay returns a logical projection, never rolls back HEAD or receipts.
constexpr bool replay(const T::HEAD& prior,const T::REQUEST& expected,
 const T::HISTORICAL& history,const T::INTENT& observed,const T::FOLDED& f,
 const J::EVIDENCE& evidence,const T::SNAPSHOT& current,DIRECTION direction,
 T::SNAPSHOT& out) noexcept {
 T::INTENT canonical{},recovered{};
 if(!T::prepare(prior,expected,history,canonical)||
 T::compare(observed,canonical)!=C::STATE::MATCH||
 T::verify(prior,expected,history,f,evidence)!=J::STATUS::PASS||
 !unfold(f,expected.before.genome.axis.source,expected.revision,observed.size,recovered)||
 T::compare(recovered,observed)!=C::STATE::MATCH)return false;
 T::REQUEST r{};if(!decode(recovered,r))return false;
 if(direction==DIRECTION::FORWARD&&T::same(current,r.before)){out=r.after;return true;}
 if(direction==DIRECTION::REVERSE&&T::same(current,r.after)){out=r.before;return true;}
 return false;
}
// Tombstone custody is an exact retained obliteration intent, not erasure.
struct TOMBSTONE { U epoch,revision; T::INTENT retained; };
constexpr bool tombstone(const T::HEAD& prior,const T::REQUEST& r,
 const T::HISTORICAL& history,const T::INTENT& observed,TOMBSTONE& out) noexcept {
 T::INTENT canonical{};
 if(r.operation!=T::OP::OBLITERATION||!T::prepare(prior,r,history,canonical)||
 T::compare(observed,canonical)!=C::STATE::MATCH)return false;
 out={r.epoch,r.revision,observed};return true;
}
// Historical target restoration is a new symbolic exchange; historical
// source proof is a separate claim. No old binding revision is reused.
constexpr bool ali3_restore(const T::HEAD& h,const T::HISTORICAL& past,
 U authorization,T::REQUEST& out) noexcept {
 const auto& a=h.active.binding;const auto& b=past.value.binding;
 if(!past.verified||past.epoch!=h.epoch||!past.revision||past.revision>=h.revision||
 !T::same(b,b)||a.ali3!=b.ali3||a.kind!=L::LINK_KIND::SYMBOLIC||
 b.kind!=L::LINK_KIND::SYMBOLIC||b.revision>=a.revision||
 a.revision==~U{0}||h.revision==~U{0}||L::same_target(a.target,b.target))return false;
 T::REQUEST r{T::OP::SYMBOLIC_LINK_EXCHANGE,h.epoch,h.revision+1,authorization,0,h.active,h.active};
 r.after.binding.target=b.target;++r.after.binding.revision;
 if(!T::admissible(h,r,past))return false;
 out=r;return true;
}
constexpr bool exercise(const T::HEAD& h,const T::REQUEST& r,const T::HISTORICAL& hist) noexcept {
 T::INTENT w{},decoded_wire{};T::FOLDED f{};T::REQUEST decoded{};
 J::EVIDENCE e{};for(auto& x:e.lane)x=J::WITNESS::VERIFIED;
 if(!T::prepare(h,r,hist,w)||!decode(w,decoded)||!T::fold(h,r,hist,f)||
 !unfold(f,r.before.genome.axis.source,r.revision,w.size,decoded_wire)||
 T::compare(decoded_wire,w)!=C::STATE::MATCH)return false;
 T::SNAPSHOT after{},before{};
 if(!replay(h,r,hist,w,f,e,r.before,DIRECTION::FORWARD,after)||
 !T::same(after,r.after)||!replay(h,r,hist,w,f,e,after,DIRECTION::REVERSE,before)||
 !T::same(before,r.before))return false;
 for(unsigned i=0;i<w.size;++i){
  auto cut=w;cut.size=i;
  if(decode(cut,decoded))return false;
 }
 auto bad=w;bad.bytes[0]^=1;if(decode(bad,decoded))return false;
 auto damaged=f;damaged.frames[0].r_prime.data[0]^=1;
 if(replay(h,r,hist,w,damaged,e,r.before,DIRECTION::FORWARD,after))return false;
 auto next=h;T::RECEIPT receipt{r.epoch,r.revision,r.authorization,
 h.last_receipt+1,h.last_receipt+2,h.last_receipt+3,h.last_receipt+4,h.last_receipt+5};
 if(T::acknowledge(next,r,hist,w,w,w,f,e,receipt,true)!=T::STATUS::MODEL_ACK||
 !T::same(next.active,r.after)||next.revision!=r.revision)return false;
 return T::acknowledge(next,r,hist,w,w,w,f,e,receipt,true)==T::STATUS::REJECTED;
}
constexpr bool fixtures() noexcept {
 GENOME empty{{1,2,3,4},10,VERSION,0,{}},full=empty;CELL c{};
 if(!FEARYMID::decode(1,c)||!append(full,full.axis,10,c))return false;
 GENOME small=full;
 if(!FEARYMID::decode(2,c)||!append(full,full.axis,11,c))return false;
 T::ALI3_BINDING binding{7,1,{1,2,3},L::LINK_KIND::SYMBOLIC};
 T::SNAPSHOT a{full,binding},b{small,binding},z{empty,binding},s=a,x=a;
 s.genome.chromosome[0].packed[0]=(s.genome.chromosome[0].packed[0]+1)%TOTAL;
 x.binding.target.object=9;++x.binding.revision;
 T::HEAD h{8,2,10,a};T::HISTORICAL hist{8,1,a,true};
 const T::OP ops[]{T::OP::STASIS,T::OP::SHRINKAGE,T::OP::OBLITERATION,
 T::OP::SUBSTITUTION,T::OP::SYMBOLIC_LINK_EXCHANGE};
 const T::SNAPSHOT targets[]{a,b,z,s,x};
 for(unsigned i=0;i<5;++i){
  T::REQUEST r{ops[i],8,3,11,0,a,targets[i]};
  if(!exercise(h,r,hist))return false;
 }
 T::REQUEST obl{T::OP::OBLITERATION,8,3,11,0,a,z};T::INTENT w{};TOMBSTONE tomb{};
 if(!T::prepare(h,obl,hist,w)||!tombstone(h,obl,hist,w,tomb))return false;
 T::HEAD retired{8,3,16,z};T::REQUEST restore{T::OP::RESTORATION,8,4,17,1,z,a};
 if(!exercise(retired,restore,hist))return false;
 T::HEAD exchanged{8,3,16,x};T::REQUEST back{};
 if(!ali3_restore(exchanged,hist,17,back)||back.after.binding.revision!=3||
 !L::same_target(back.after.binding.target,a.binding.target)||!exercise(exchanged,back,hist))return false;
 hist.verified=false;return !ali3_restore(exchanged,hist,17,back);
}
// Callable fixtures; native compilation and execution remain HOLD.
}
