// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_VAULT_CAPACITY.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::VAULT_WIRE {
namespace P=VAULT_CAPACITY;namespace A=P::A;namespace S=P::S;
namespace T=P::T;namespace V=P::V;namespace Q=P::Q;namespace C=Q::C;
inline constexpr bool RELEASE_HOLD=true,NATIVE_WRITE_ENABLED=false;
constexpr U PROTOCOL=0x4B47565700000001ULL;
constexpr unsigned HEADER=64,ROW_META=56,LIMIT=HEADER+32*(ROW_META+A::ROW_LIMIT);
struct WIRE { unsigned char bytes[LIMIT]{};unsigned size{}; };
struct OBJECT { P::OBJECT value;U predecessor_watermark; };
constexpr bool valid(const OBJECT& o) noexcept {
 if(!P::valid_object(o.value)||o.predecessor_watermark<o.value.boundary.before.last_receipt)return false;
 U mark=o.predecessor_watermark;
 for(U i=0;i<o.value.key.count;++i){
  const auto& s=o.value.segment.rows[i];V::REQUEST r{};bool root=false;
  if(!Q::decode(s.entry.primary,r,root)||
   !A::chronology(mark,s.entry.trace,r.tx.operation==T::OP::OBLITERATION,s.checkpoint))return false;
 }
 return mark==o.value.boundary.watermark;
}
constexpr bool encode(const OBJECT& o,WIRE& out) noexcept {
 if(!valid(o))return false;
 WIRE w{};const auto& k=o.value.key;const auto& b=o.value.boundary;
 const U h[]{PROTOCOL,k.manifest,k.epoch,k.first,k.count,
 b.before.last_receipt,o.predecessor_watermark,b.watermark};
 for(unsigned i=0;i<8;++i)C::put(w.bytes+8*i,h[i]);
 unsigned at=HEADER;
 for(U i=0;i<k.count;++i){
  const auto& s=o.value.segment.rows[i];const auto& cp=s.checkpoint;
  A::ROW row{};if(!A::row(k.manifest,k.first+i,s.entry,cp,row))return false;
  const U m[]{row.size,cp.primary,cp.witness,cp.receipts.write,cp.receipts.flush,
   cp.receipts.readback,cp.receipts.close};
  for(unsigned j=0;j<7;++j)C::put(w.bytes+at+8*j,m[j]);
  at+=ROW_META;for(unsigned j=0;j<row.size;++j)w.bytes[at++]=row.bytes[j];
 }
 w.size=at;out=w;return true;
}
constexpr C::STATE compare(const WIRE& a,const WIRE& b) noexcept {
 if(b.size<HEADER||b.size>LIMIT||a.size>b.size)return C::STATE::REJECTED;
 for(unsigned i=0;i<a.size;++i)if(a.bytes[i]!=b.bytes[i])return C::STATE::REJECTED;
 return a.size==b.size?C::STATE::MATCH:C::STATE::HOLD;
}
constexpr bool read_row(const unsigned char* p,unsigned n,U manifest,U index,
 P::D::SLOT& out) noexcept {
 if(n<A::ROW_HEADER||n>A::ROW_LIMIT||C::get(p)!=A::PROTOCOL||
 C::get(p+8)!=manifest||C::get(p+16)!=index)return false;
 const U a=C::get(p+24),b=C::get(p+32),c=C::get(p+40),d=C::get(p+152),fresh=C::get(p+72);
 if(a>V::LIMIT||b>V::LIMIT||c>V::LIMIT||d>A::K::LIMIT||fresh>1||
 n!=A::ROW_HEADER+a+b+c+d)return false;
 P::D::SLOT s{};s.present=true;auto& e=s.entry;
 e.primary_custody=C::get(p+48);e.witness_custody=C::get(p+56);
 e.archive_custody=C::get(p+64);e.fresh=fresh==1;
 e.trace={C::get(p+80),C::get(p+88),C::get(p+96),C::get(p+104),
 C::get(p+112),C::get(p+120),C::get(p+128),C::get(p+136),C::get(p+144)};
 e.primary.size=static_cast<unsigned>(a);e.witness.size=static_cast<unsigned>(b);
 e.archive.size=static_cast<unsigned>(c);s.checkpoint.bytes.size=static_cast<unsigned>(d);
 unsigned at=A::ROW_HEADER;
 for(unsigned i=0;i<a;++i)e.primary.bytes[i]=p[at++];
 for(unsigned i=0;i<b;++i)e.witness.bytes[i]=p[at++];
 for(unsigned i=0;i<c;++i)e.archive.bytes[i]=p[at++];
 for(unsigned i=0;i<d;++i)s.checkpoint.bytes.bytes[i]=p[at++];
 out=s;return true;
}
constexpr bool decode(const WIRE& w,OBJECT& out) noexcept {
 if(w.size<HEADER||w.size>LIMIT||C::get(w.bytes)!=PROTOCOL)return false;
 OBJECT o{};auto& k=o.value.key;
 k={C::get(w.bytes+8),C::get(w.bytes+16),C::get(w.bytes+24),C::get(w.bytes+32)};
 if(!P::valid_key(k))return false;
 o.predecessor_watermark=C::get(w.bytes+48);
 auto& seg=o.value.segment;seg.manifest=k.manifest;seg.first=k.first;seg.count=k.count;
 auto& b=o.value.boundary;b.manifest=k.manifest;b.first=k.first;b.count=k.count;
 b.watermark=C::get(w.bytes+56);
 unsigned at=HEADER;
 for(U i=0;i<k.count;++i){
  if(w.size-at<ROW_META)return false;
  const auto* p=w.bytes+at;U n=C::get(p);
  if(n>A::ROW_LIMIT||n>w.size-at-ROW_META)return false;
  auto& s=seg.rows[i];
  if(!read_row(p+ROW_META,static_cast<unsigned>(n),k.manifest,k.first+i,s))return false;
  s.checkpoint.primary=C::get(p+8);s.checkpoint.witness=C::get(p+16);
  s.checkpoint.receipts={C::get(p+24),C::get(p+32),C::get(p+40),C::get(p+48)};
  V::REQUEST r{};bool root=false;
  if(!Q::decode(s.entry.primary,r,root))return false;
  if(!i)b.before={k.epoch,k.first,C::get(w.bytes+40),r.tx.before};
  b.after={k.epoch,k.first+i+1,s.entry.trace.close,r.tx.after};
  at+=ROW_META+static_cast<unsigned>(n);
 }
 WIRE canonical{};
 if(at!=w.size||!encode(o,canonical)||compare(w,canonical)!=C::STATE::MATCH)return false;
 out=o;return true;
}
// Windows-safe deterministic basename; no paths or user-controlled text.
struct NAME { wchar_t text[80]{}; };
constexpr bool name(P::KEY k,NAME& out) noexcept {
 if(!P::valid_key(k))return false;
 NAME n{};n.text[0]=L'k';n.text[1]=L'v';n.text[2]=L'1';
 unsigned at=3;const U fields[]{k.manifest,k.epoch,k.first,k.count};
 for(U x:fields){n.text[at++]=L'-';for(unsigned j=0;j<16;++j){
  unsigned d=static_cast<unsigned>((x>>(60-4*j))&15);
  n.text[at++]=static_cast<wchar_t>(d<10?L'0'+d:L'a'+d-10);
 }}
 out=n;return true;
}
constexpr bool same_name(const NAME& a,const NAME& b) noexcept {
 for(unsigned i=0;i<80;++i)if(a.text[i]!=b.text[i])return false;return true;
}
// Separate chain and publication watermarks. Publication receipts consume
// the same ordered namespace as subsequent lifecycle/checkpoint receipts.
// Retain latest exact bytes, older objects require independent vault custody.
struct LEDGER { U manifest{},epoch{},next{},watermark{};T::HEAD head{};
 bool occupied{};WIRE retained{}; };
enum class RESULT { HOLD,REJECTED,CREATE_NEW,MODEL_PUBLISHED,MODEL_RETAINED };
constexpr RESULT admit(LEDGER& l,const OBJECT& expected,P::PRESENCE presence,
 const NAME& observed_name,const WIRE& observed,const WIRE& witness,
 U primary,U observer,const P::RECEIPTS& receipts,bool exclusive) noexcept {
 WIRE canonical{};NAME canonical_name{};
 if(!encode(expected,canonical)||!name(expected.value.key,canonical_name)||
 static_cast<unsigned>(presence)>2)return RESULT::REJECTED;
 const auto k=expected.value.key;const auto& b=expected.value.boundary;
 if(!l.manifest||k.manifest!=l.manifest||k.epoch!=l.epoch||
 l.head.epoch!=l.epoch||l.head.revision!=l.next||l.next>S::MAX_ROWS||
 l.watermark<l.head.last_receipt||(!l.occupied&&(l.next||l.retained.size)))
 return RESULT::REJECTED;
 const bool retained=l.occupied&&k.first+k.count==l.next&&k.first<l.next;
 if(retained){
  if(compare(canonical,l.retained)!=C::STATE::MATCH)return RESULT::REJECTED;
 }else if(k.first<l.next)return RESULT::REJECTED;
 else if(k.first>l.next)return RESULT::HOLD;
 else if(!A::K::same_head(l.head,b.before)||expected.predecessor_watermark!=l.watermark)
  return RESULT::REJECTED;
 const U ids[]{receipts.create,receipts.write,receipts.flush,receipts.close,
 receipts.reopen,receipts.readback,receipts.final_close};
 if(presence!=P::PRESENCE::PRESENT){
  for(U id:ids)if(id)return RESULT::REJECTED;
  if(observed.size||witness.size||(retained&&presence==P::PRESENCE::ABSENT))return RESULT::REJECTED;
  return presence==P::PRESENCE::ABSENT&&exclusive?RESULT::CREATE_NEW:RESULT::HOLD;
 }
 if(!same_name(observed_name,canonical_name))return RESULT::REJECTED;
 auto a=compare(observed,canonical),w=compare(witness,canonical);
 if(a==C::STATE::REJECTED||w==C::STATE::REJECTED)return RESULT::REJECTED;
 // Requalification of retained objects must not claim a second create/write.
 U mark=retained?l.watermark:b.watermark;bool missing=false;
 for(unsigned i=0;i<7;++i){
  if(retained&&i<4){if(ids[i])return RESULT::REJECTED;continue;}
  if(!ids[i]){missing=true;continue;}
  if(missing||!A::advance(mark,ids[i]))return RESULT::REJECTED;
 }
 if(receipts.readback&&a!=C::STATE::MATCH)return RESULT::REJECTED;
 if(missing||a!=C::STATE::MATCH||w!=C::STATE::MATCH||!exclusive||
 !primary||!observer||primary==observer)return RESULT::HOLD;
 l.watermark=mark;
 if(retained)return RESULT::MODEL_RETAINED;
 l.next=k.first+k.count;l.head=b.after;l.retained=canonical;l.occupied=true;
 return RESULT::MODEL_PUBLISHED;
}
constexpr bool fixtures() noexcept {
 P::FIXTURE f{};if(!f.init())return false;
 OBJECT o{};auto& x=o.value;x.key={9,8,0,1};
 x.segment.manifest=9;x.segment.first=0;x.segment.count=1;
 auto& s=x.segment.rows[0];s.present=f.get(0,s.entry,s.checkpoint)==1;
 f.boundary(0,1,x.boundary);
 WIRE w{};OBJECT decoded{};NAME n{};
 if(!encode(o,w)||!decode(w,decoded)||!P::same_object(x,decoded.value)||!name(x.key,n))return false;
 LEDGER l{};l.manifest=9;l.epoch=8;l.head=f.head(0);
 P::RECEIPTS full{6,7,8,9,10,11,12};
 if(admit(l,o,P::PRESENCE::ABSENT,{}, {}, {},1,2,{},true)!=RESULT::CREATE_NEW)return false;
 for(unsigned cut=0;cut<w.size;++cut){
  auto partial=w;partial.size=cut;
  if(decode(partial,decoded))return false;
  if(admit(l,o,P::PRESENCE::PRESENT,n,partial,w,1,2,{},true)!=RESULT::HOLD||
     l.next||l.watermark)return false;
  if(admit(l,o,P::PRESENCE::PRESENT,n,partial,w,1,2,full,true)!=RESULT::REJECTED)return false;
 }
 if(admit(l,o,P::PRESENCE::PRESENT,n,w,w,1,2,full,true)!=RESULT::MODEL_PUBLISHED||
 l.next!=1||l.watermark!=12)return false;
 if(admit(l,o,P::PRESENCE::PRESENT,n,w,w,1,2,full,true)!=RESULT::REJECTED)return false;
 if(admit(l,o,P::PRESENCE::PRESENT,n,w,w,1,2,{0,0,0,0,13,14,15},true)!=RESULT::MODEL_RETAINED)return false;
 auto changed=o;++changed.value.segment.rows[0].entry.primary_custody;
 WIRE alternate{};if(!encode(changed,alternate))return false;
 if(admit(l,changed,P::PRESENCE::PRESENT,n,alternate,alternate,1,2,{},true)!=RESULT::REJECTED)return false;
 OBJECT overlap=o;overlap.value.key.count=2;overlap.value.segment.count=2;
 auto& second=overlap.value.segment.rows[1];second.present=f.get(1,second.entry,second.checkpoint)==1;
 f.boundary(0,2,overlap.value.boundary);
 if(admit(l,overlap,P::PRESENCE::ABSENT,{}, {}, {},1,2,{},true)!=RESULT::REJECTED)return false;
 OBJECT next{};next.value.key={9,8,1,1};next.value.segment.manifest=9;
 next.value.segment.first=1;next.value.segment.count=1;
 auto& row=next.value.segment.rows[0];row.present=f.get(1,row.entry,row.checkpoint)==1;
 f.boundary(1,1,next.value.boundary);
 // Earlier transaction receipts cannot cross the global publication watermark.
 return admit(l,next,P::PRESENCE::ABSENT,{}, {}, {},1,2,{},true)==RESULT::REJECTED;
}
// Callable reference fixtures; native execution intentionally held.
}
