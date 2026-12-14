// SPDX-License-Identifier: 0BSD
#pragma once
#include "ALLISEE_BOOLEANSTAR_MIRROR.hpp"
namespace GLONASS::ALLISEE::ODBD::SHADEDLEDGER {
namespace L=LOT19;
namespace H=P::H;
using BYTE=unsigned char;
inline constexpr U PROTOCOL=0x5348414445440001ULL;
inline constexpr unsigned WIDTH=64, BLOCKS=L::CAP/WIDTH;
enum class PHASE { STAGED,QUEUED,DISPATCHED,EXTERNAL_UNKNOWN,RETIRED };
enum class RESULT { HOLD,CLEAN,REPAIR_READY,CONTRADICTED };
struct KEY {REQUEST request{};U generation{};unsigned long length{};};
constexpr bool valid_key(const KEY& k) noexcept {
 return valid(k.request)&&k.generation&&k.length&&k.length<=L::CAP;
}
constexpr bool equal_key(const KEY& a,const KEY& b) noexcept {
 return same(a.request,b.request)&&a.generation==b.generation&&a.length==b.length;
}
// Independent expected digest is an explicit trust input; parity is not authentication.
struct SEAL {U protocol=PROTOCOL;KEY key{};H::Digest digest{};H::Digest block[BLOCKS]{};BYTE parity[WIDTH]{};bool ready=false;};
constexpr unsigned blocks(unsigned long n) noexcept {return static_cast<unsigned>((n+WIDTH-1)/WIDTH);}
constexpr bool block_hash(const L::DOCUMENT& d,unsigned b,H::Digest& out) noexcept {
 if(!d.length||d.length>L::CAP||b>=blocks(d.length))return false;
 BYTE data[WIDTH]{};
 for(unsigned j=0;j<WIDTH;++j){const unsigned i=b*WIDTH+j;if(i<d.length)data[j]=static_cast<BYTE>(d.bytes[i]);}
 H::Stream h;return h.update(data,WIDTH)&&h.finish(out);
}
constexpr bool seal(const KEY& key,const L::DOCUMENT& d,const H::Digest& expected,SEAL& out) noexcept {
 H::Digest digest{};
 if(!valid_key(key)||d.length!=key.length||!P::payload_hash(d.bytes,d.length,digest)||!H::equal(digest,expected))return false;
 SEAL s{};s.key=key;s.digest=expected;
 for(unsigned b=0;b<blocks(d.length);++b){
  if(!block_hash(d,b,s.block[b]))return false;
  for(unsigned j=0;j<WIDTH;++j){unsigned i=b*WIDTH+j;if(i<d.length)s.parity[j]^=static_cast<BYTE>(d.bytes[i]);}
 }
 s.ready=true;out=s;return true;
}
struct PATCH {
 KEY key{};unsigned block{};H::Digest before{},after{};
 L::DOCUMENT candidate{};bool ready=false;
};
struct REPORT {A::S::I::WITNESS gate[7]{};RESULT result=RESULT::HOLD;unsigned damaged{};};
constexpr RESULT finish(REPORT& r,RESULT success) noexcept {
 A::B::STEP steps[7]{};bool missing=false,rejected=false;
 for(unsigned i=0;i<7;++i){const auto w=r.gate[i];steps[i]={A::B::OP::AND,w.value,w.present};missing|=!w.present;rejected|=w.present&&!w.value;}
 const auto t=A::B::chain(true,steps,7);
 r.result=rejected?RESULT::CONTRADICTED:missing||t.result.status!=A::B::STATUS::READY||!t.result.value?RESULT::HOLD:success;
 return r.result;
}
// Five P: provenance, phase, parity localization, patch, proof.
// Two Q: QUAERO independent expected digest, RESPONDEO exact candidate recheck.
// Only detached STAGED buffers are eligible. No mutation of queue or spooler.
template<unsigned N> constexpr REPORT plan(const KEY& key,PHASE phase,const L::DOCUMENT& observed,
 const SEAL& s,const H::Digest* trusted,const REPLICA (&replicas)[N+1],PATCH& out) noexcept {
 REPORT r{};
 const auto quorum=reconcile<N>(key.request,replicas);
 r.gate[0]={true,valid_key(key)&&s.ready&&s.protocol==PROTOCOL&&equal_key(key,s.key)&&observed.length==key.length};
 if(quorum==STATUS::INVALID||quorum==STATUS::CONTRADICTED)r.gate[0].value=false;
 r.gate[1]={phase==PHASE::STAGED, true};
 r.gate[5]={trusted!=nullptr&&quorum!=STATUS::HOLD,trusted&&H::equal(*trusted,s.digest)&&quorum==STATUS::READY};
 if(!r.gate[0].value||!r.gate[1].present||!r.gate[5].present||!r.gate[5].value){finish(r,RESULT::REPAIR_READY);return r;}
 H::Digest before{};if(!P::payload_hash(observed.bytes,observed.length,before)){r.gate[2]={true,false};finish(r,RESULT::REPAIR_READY);return r;}
 unsigned bad=0;
 for(unsigned b=0;b<blocks(observed.length);++b){H::Digest d{};if(!block_hash(observed,b,d)){r.gate[2]={true,false};finish(r,RESULT::REPAIR_READY);return r;}if(!H::equal(d,s.block[b])){++r.damaged;bad=b;}}
 r.gate[2]={true,r.damaged<=1};
 if(r.damaged>1){finish(r,RESULT::REPAIR_READY);return r;}
 L::DOCUMENT candidate=observed;
 if(r.damaged){
  for(unsigned j=0;j<WIDTH;++j){BYTE v=s.parity[j];
   for(unsigned b=0;b<blocks(observed.length);++b){unsigned i=b*WIDTH+j;if(b!=bad&&i<observed.length)v^=static_cast<BYTE>(observed.bytes[i]);}
   unsigned i=bad*WIDTH+j;if(i<observed.length)candidate.bytes[i]=static_cast<char>(v);
  }
 }
 r.gate[3]={true,true};
 H::Digest after{};bool verified=P::payload_hash(candidate.bytes,candidate.length,after)&&H::equal(after,*trusted);
 r.gate[4]={true,verified};
 SEAL check{};bool exact=verified&&seal(key,candidate,*trusted,check);
 if(exact){for(unsigned b=0;b<blocks(candidate.length);++b)if(!H::equal(check.block[b],s.block[b]))exact=false;
  for(unsigned j=0;j<WIDTH;++j)if(check.parity[j]!=s.parity[j])exact=false;}
 r.gate[6]={true,exact};
 if(finish(r,r.damaged?RESULT::REPAIR_READY:RESULT::CLEAN)==RESULT::REPAIR_READY)
  out={key,bad,before,after,candidate,true};
 return r;
}
// Explicit owner publication: compare current bytes and generation before
// replacing a detached buffer. Never retry an external spooler effect.
constexpr bool apply(const PATCH& patch,const KEY& current,PHASE phase,const H::Digest& trusted,L::DOCUMENT& buffer) noexcept {
 H::Digest before{},after{};
 if(!patch.ready||phase!=PHASE::STAGED||!valid_key(current)||!equal_key(patch.key,current)||
 buffer.length!=current.length||patch.candidate.length!=current.length||
 !P::payload_hash(buffer.bytes,buffer.length,before)||!H::equal(before,patch.before)||
 !P::payload_hash(patch.candidate.bytes,patch.candidate.length,after)||
 !H::equal(after,patch.after)||!H::equal(after,trusted))return false;
 buffer=patch.candidate;return true;
}
inline constexpr bool OPERATIONAL_REPLICA=false,VOTING=false,RELEASE_HOLD=true;
}
