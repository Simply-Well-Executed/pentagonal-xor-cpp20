// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_MONKEY_GRIP.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::MONKEY_GRIP {
constexpr U JOURNAL_PROTOCOL=0x4D474A5200000001ULL;
constexpr unsigned JOURNAL_BYTES=128;
struct JOURNAL { unsigned char bytes[JOURNAL_BYTES]{}; };
struct RECORD { P::KEY key; U predecessor,transaction_close,object_size; P::RECEIPTS receipts; };
constexpr bool record_valid(const RECORD& r) noexcept {
 if(!P::valid_key(r.key)||r.object_size<HEADER||r.object_size>LIMIT||
 r.transaction_close<=r.predecessor)return false;
 U mark=r.transaction_close;
 const U ids[]{r.receipts.create,r.receipts.write,r.receipts.flush,r.receipts.close,
 r.receipts.reopen,r.receipts.readback,r.receipts.final_close};
 for(U id:ids)if(!A::advance(mark,id))return false;
 return true;
}
constexpr bool journal_encode(const RECORD& r,JOURNAL& out) noexcept {
 if(!record_valid(r))return false;
 JOURNAL w{};
 const U f[]{JOURNAL_PROTOCOL,r.key.manifest,r.key.epoch,r.key.first,r.key.count,
 r.predecessor,r.transaction_close,r.object_size,r.receipts.create,r.receipts.write,
 r.receipts.flush,r.receipts.close,r.receipts.reopen,r.receipts.readback,r.receipts.final_close,0};
 for(unsigned i=0;i<16;++i)C::put(w.bytes+8*i,f[i]);
 out=w;return true;
}
constexpr bool journal_same(const JOURNAL& a,const JOURNAL& b) noexcept {
 for(unsigned i=0;i<JOURNAL_BYTES;++i)if(a.bytes[i]!=b.bytes[i])return false;
 return true;
}
constexpr bool journal_decode(const JOURNAL& w,RECORD& out) noexcept {
 if(C::get(w.bytes)!=JOURNAL_PROTOCOL||C::get(w.bytes+120))return false;
 const auto* p=w.bytes;
 RECORD r{{C::get(p+8),C::get(p+16),C::get(p+24),C::get(p+32)},
 C::get(p+40),C::get(p+48),C::get(p+56),
 {C::get(p+64),C::get(p+72),C::get(p+80),C::get(p+88),C::get(p+96),C::get(p+104),C::get(p+112)}};
 JOURNAL canonical{};if(!journal_encode(r,canonical)||!journal_same(w,canonical))return false;
 out=r;return true;
}
struct LEDGER { U manifest,epoch,next,watermark,objects;T::HEAD head; };
constexpr bool initial(U manifest,const T::HEAD& root,LEDGER& out) noexcept {
 if(!manifest||!root.epoch||root.revision||root.last_receipt||!T::same(root.active,root.active))return false;
 out={manifest,root.epoch,0,0,0,root};return true;
}
// Each journal record binds a range and receipt chronology. Exact object
// identity is established by independent retained bytes, never size alone.
template<class Source,class Witness> constexpr STATUS exact_object(const OBJECT& o,
 unsigned size,Source& source,Witness& witness) noexcept {
 STATUS result=STATUS::MATCH;
 auto compare=[&](unsigned at,const unsigned char* p,unsigned n) constexpr noexcept {
  unsigned char a[WORKSPACE]{},b[WORKSPACE]{};
  auto x=source(at,a,n),y=witness(at,b,n);
  if(x>1||y>1){result=STATUS::REJECTED;return false;}
  for(unsigned j=0;j<n;++j)if((x==1&&a[j]!=p[j])||(y==1&&b[j]!=p[j])){
   result=STATUS::REJECTED;return false;
  }
  if(!x||!y)result=STATUS::HOLD;
  return true;
 };
 unsigned total=0;if(!encode_stream(o,compare,total))return STATUS::REJECTED;
 return total==size?result:STATUS::REJECTED;
}
// Catalog is append-only, contiguous by coordinate, and externally retained.
// read(index,journal,independent_journal) returns 0 missing, 1 present, 2 conflict.
// open(index,offset,buffer,n) and witness counterpart must bind exact immutable
// objects to that index for the entire call. No native persistence performed.
template<class Catalog,class Open,class Witness>
constexpr STATUS recover(const T::HEAD& root,U manifest,U count,U final_next,U final_mark,
 Catalog& catalog,Open& open,Witness& witness,U primary,U observer,LEDGER& out) noexcept {
 LEDGER l{};if(!initial(manifest,root,l)||count>P::S::MAX_ROWS||
 final_next>P::S::MAX_ROWS)return STATUS::REJECTED;
 bool incomplete=!primary||!observer||primary==observer;
 for(U i=0;i<count;++i){
  JOURNAL a{},b{};auto got=catalog(i,a,b);
  if(got>1)return STATUS::REJECTED;
  if(!got)return STATUS::HOLD;
  RECORD r{};if(!journal_same(a,b)||!journal_decode(a,r)||
 r.key.manifest!=manifest||r.key.epoch!=l.epoch||r.key.first!=l.next||
 r.predecessor!=l.watermark)return STATUS::REJECTED;
  auto source=[&](unsigned at,unsigned char* p,unsigned n) constexpr noexcept {return open(i,at,p,n);};
  auto ref=[&](unsigned at,unsigned char* p,unsigned n) constexpr noexcept {return witness(i,at,p,n);};
  OBJECT o{};auto s=decode_stream(ref,static_cast<unsigned>(r.object_size),o);
  if(s!=STATUS::MATCH)return s;
  if(!P::same_key(o.value.key,r.key)||o.predecessor_watermark!=r.predecessor||
 o.value.boundary.watermark!=r.transaction_close||
 !A::K::same_head(l.head,o.value.boundary.before))return STATUS::REJECTED;
  s=exact_object(o,static_cast<unsigned>(r.object_size),source,ref);
  if(s==STATUS::REJECTED)return s;
  incomplete=incomplete||s==STATUS::HOLD;
  l.next+=r.key.count;l.watermark=r.receipts.final_close;
  l.head=o.value.boundary.after;++l.objects;
 }
 JOURNAL a{},b{};if(catalog(count,a,b))return STATUS::REJECTED;
 if(l.next!=final_next||l.watermark!=final_mark)return STATUS::REJECTED;
 if(incomplete)return STATUS::HOLD;
 out=l;return STATUS::MATCH;
}
enum class NEXT { HOLD,REJECTED,CREATE_NEW,APPEND_PENDING,FLUSH_PENDING,REQUALIFY,MODEL_COMPLETE };
struct PENDING { P::KEY key;U predecessor,create,verified_size;bool unpublished; };
// Continuation is confined to a separately named unpublished staging object.
// Final-name objects are never appended to. Stable identity and exclusive
// handle custody are external prerequisites; no native write is enabled.
template<class Source> constexpr NEXT continuation(const LEDGER& l,const OBJECT& o,
 const PENDING& p,unsigned actual_size,bool final_present,bool stable,bool exclusive,
 Source& source) noexcept {
 if(!R01::valid(o)||!P::same_key(p.key,o.value.key)||
 p.key.manifest!=l.manifest||p.key.epoch!=l.epoch||p.key.first!=l.next||
 p.predecessor!=l.watermark||o.predecessor_watermark!=l.watermark||
 !A::K::same_head(l.head,o.value.boundary.before)||actual_size>LIMIT||
 p.verified_size!=actual_size)return NEXT::REJECTED;
 unsigned total=0;STATUS result=STATUS::MATCH;
 auto prefix=[&](unsigned at,const unsigned char* bytes,unsigned n) constexpr noexcept {
  if(at>=actual_size)return true;
  unsigned take=actual_size-at<n?actual_size-at:n;
  unsigned char got[WORKSPACE]{};auto s=source(at,got,take);
  if(s>1){result=STATUS::REJECTED;return false;}
  if(!s){result=STATUS::HOLD;return true;}
  for(unsigned i=0;i<take;++i)if(got[i]!=bytes[i]){result=STATUS::REJECTED;return false;}
  return true;
 };
 if(!encode_stream(o,prefix,total)||actual_size>total)return NEXT::REJECTED;
 if(final_present){
  if(actual_size!=total)return NEXT::REJECTED;
  return result==STATUS::MATCH&&stable&&exclusive?NEXT::REQUALIFY:NEXT::HOLD;
 }
 if(!p.unpublished)return NEXT::REJECTED;
 if(!p.create){
  if(actual_size)return NEXT::REJECTED;
  return stable&&exclusive?NEXT::CREATE_NEW:NEXT::HOLD;
 }
 if(p.create<=o.value.boundary.watermark)return NEXT::REJECTED;
 if(result!=STATUS::MATCH||!stable||!exclusive)return NEXT::HOLD;
 return actual_size<total?NEXT::APPEND_PENDING:NEXT::FLUSH_PENDING;
}
}
