// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_BUMPMAPPING.hpp"
namespace GLONASS::UNICORN::BUMPMAPPING_JOURNAL {
namespace E=ENDLESS_COREAO;
using U=unsigned long long;
enum class ACTION:unsigned char {INTENT=1,BUMPED=2,RETRIED=3,DISCARDED=4};
struct EVENT {U ordinal{},session{};ACTION action{};E::BUMP bump{};E::TICKET replacement{};};
constexpr bool ticket_valid(E::TICKET t) noexcept {
 return t.sequence&&t.source&&t.token.pool&&t.token.generation&&t.id.route&&t.id.revision;
}
constexpr bool same_bump(const E::BUMP& a,const E::BUMP& b) noexcept {
 return E::same(a.ticket,b.ticket)&&a.reason==b.reason&&a.evidence==b.evidence;
}
constexpr bool empty_ticket(E::TICKET t) noexcept {
 return !t.sequence&&!t.source&&!t.token.pool&&!t.token.generation&&!t.token.slot&&!t.id.route&&!t.id.revision;
}
constexpr bool valid(const EVENT& e) noexcept {
 if(!e.ordinal||!e.session||!ticket_valid(e.bump.ticket)||!e.bump.reason||!e.bump.evidence)return false;
 if(e.action==ACTION::RETRIED){
  const auto& a=e.bump.ticket;const auto& b=e.replacement;
  return ticket_valid(b)&&a.sequence==b.sequence&&a.source==b.source&&
   HAODA::same(a.id,b.id)&&a.token.pool==b.token.pool&&!E::same(a,b)&&
   (a.token.slot!=b.token.slot||b.token.generation>a.token.generation);
 }
 return (e.action==ACTION::INTENT||e.action==ACTION::BUMPED||e.action==ACTION::DISCARDED)&&empty_ticket(e.replacement);
}
// Canonical little-endian record, no native padding. All fields are
// represented as 64-bit words; checksum is noncryptographic corruption
// detection only. Independent custody authentication remains required.
inline constexpr unsigned WORDS=20,BYTES=WORDS*8;
struct WIRE {unsigned char byte[BYTES]{};};
constexpr void put(WIRE& w,unsigned i,U v) noexcept {
 for(unsigned j=0;j<8;++j)w.byte[i*8+j]=static_cast<unsigned char>(v>>(8*j));
}
constexpr U get(const WIRE& w,unsigned i) noexcept {
 U v=0;for(unsigned j=0;j<8;++j)v|=U(w.byte[i*8+j])<<(8*j);return v;
}
constexpr U checksum(const WIRE& w) noexcept {
 U h=14695981039346656037ULL;
 for(unsigned i=0;i<BYTES-8;++i){h^=w.byte[i];h*=1099511628211ULL;}
 return h;
}
constexpr void put_ticket(WIRE& w,unsigned i,E::TICKET t) noexcept {
 put(w,i,t.sequence);put(w,i+1,t.source);put(w,i+2,t.token.pool);
 put(w,i+3,t.token.generation);put(w,i+4,t.token.slot);put(w,i+5,t.id.route);put(w,i+6,t.id.revision);
}
constexpr bool get_ticket(const WIRE& w,unsigned i,E::TICKET& out) noexcept {
 if(get(w,i+4)>~0U)return false;
 out={get(w,i),get(w,i+1),{get(w,i+2),get(w,i+3),static_cast<unsigned>(get(w,i+4))},{get(w,i+5),get(w,i+6)}};
 return true;
}
constexpr bool encode(const EVENT& e,WIRE& out) noexcept {
 if(!valid(e))return false;
 WIRE w{};put(w,0,e.ordinal);put(w,1,e.session);put(w,2,static_cast<unsigned>(e.action));
 put_ticket(w,3,e.bump.ticket);put(w,10,e.bump.reason);put(w,11,e.bump.evidence);
 put_ticket(w,12,e.replacement);put(w,19,checksum(w));out=w;return true;
}
constexpr bool decode(const WIRE& w,EVENT& out) noexcept {
 if(get(w,19)!=checksum(w)||get(w,2)<1||get(w,2)>4)return false;
 EVENT e{};e.ordinal=get(w,0);e.session=get(w,1);e.action=static_cast<ACTION>(get(w,2));
 if(!get_ticket(w,3,e.bump.ticket)||!get_ticket(w,12,e.replacement))return false;
 e.bump.reason=get(w,10);e.bump.evidence=get(w,11);
 if(!valid(e))return false;out=e;return true;
}
// One interruption transaction per journal session. Retry/terminal discard
// are mutually exclusive. Incomplete intent is never treated as completion.
enum class STATE {EMPTY,INTENT,BUMPED,RETRIED,DISCARDED};
struct PREFIX {U session{};unsigned count{};STATE state{};E::BUMP bump{};E::TICKET replacement{};};
constexpr bool apply(PREFIX& p,const EVENT& e) noexcept {
 if(!valid(e)||e.ordinal!=U(p.count)+1)return false;
 PREFIX q=p;
 if(p.state==STATE::EMPTY){
  if(e.action!=ACTION::INTENT)return false;
  q.session=e.session;q.bump=e.bump;q.state=STATE::INTENT;
 }else{
  if(e.session!=p.session||!same_bump(p.bump,e.bump))return false;
  if(p.state==STATE::INTENT&&e.action==ACTION::BUMPED)q.state=STATE::BUMPED;
  else if(p.state==STATE::BUMPED&&e.action==ACTION::RETRIED){q.state=STATE::RETRIED;q.replacement=e.replacement;}
  else if(p.state==STATE::BUMPED&&e.action==ACTION::DISCARDED)q.state=STATE::DISCARDED;
  else return false;
 }
 ++q.count;p=q;return true;
}
struct RECOVERY {PREFIX prefix{};unsigned rejected_bytes{};bool complete{};};
// Scan exact byte count, stop at first invalid or torn record. Never skip
// a corrupt record to admit later data. This is a recovery model, not IO.
constexpr RECOVERY recover(const unsigned char* bytes,unsigned size) noexcept {
 RECOVERY r{};if(!bytes&&size){r.rejected_bytes=size;return r;}
 unsigned pos=0;
 while(size-pos>=BYTES){
  WIRE w{};for(unsigned i=0;i<BYTES;++i)w.byte[i]=bytes[pos+i];
  EVENT e{};if(!decode(w,e)||!apply(r.prefix,e))break;pos+=BYTES;
 }
 r.rejected_bytes=size-pos;
 r.complete=!r.rejected_bytes&&(r.prefix.state==STATE::RETRIED||r.prefix.state==STATE::DISCARDED);
 return r;
}
constexpr bool regression() noexcept {
 E::TICKET t{1,2,{3,1,0},{4,5}},next=t;next.token.generation=2;
 E::BUMP b{t,6,7};WIRE a{},c{},d{};
 if(!encode({1,9,ACTION::INTENT,b,{}},a)||!encode({2,9,ACTION::BUMPED,b,{}},c)||
 !encode({3,9,ACTION::RETRIED,b,next},d))return false;
 unsigned char stream[3*BYTES]{};
 for(unsigned i=0;i<BYTES;++i){stream[i]=a.byte[i];stream[BYTES+i]=c.byte[i];stream[2*BYTES+i]=d.byte[i];}
 for(unsigned n=0;n<3*BYTES;++n){
  auto r=recover(stream,n);
  if(r.complete||r.prefix.count!=n/BYTES||r.rejected_bytes!=n%BYTES)return false;
 }
 auto r=recover(stream,sizeof(stream));
 if(!r.complete||r.prefix.state!=STATE::RETRIED||!E::same(r.prefix.replacement,next))return false;
 stream[BYTES+8]^=1;r=recover(stream,sizeof(stream));
 return !r.complete&&r.prefix.count==1&&r.rejected_bytes==2*BYTES;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,DURABLE_STORAGE_VERIFIED=false,RELEASE_HOLD=true;
}
