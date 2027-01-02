// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_LITERACY_CONCISE_UNICODE.hpp"
namespace GLONASS::LITERACY::TEXTILE {
namespace C=CONCISE::UNICODE;
inline constexpr unsigned PROVENANCE_BYTES=56;
inline constexpr unsigned PACK_CAPACITY=CAPACITY+PROVENANCE_BYTES;
static_assert(sizeof(unsigned char)==1 && static_cast<unsigned char>(256)==0);
constexpr bool SAME_SOURCE(const SOURCE& a,const SOURCE& b) noexcept {
 if(a.document!=b.document||a.revision!=b.revision||a.receipt!=b.receipt)return false;
 for(unsigned i=0;i<32;++i)if(a.digest.bytes[i]!=b.digest.bytes[i])return false;
 return true;
}
namespace YAWN {
struct STRAND { TEXT original{}; SOURCE provenance{}; };
constexpr STATUS QUALIFY(const STRAND& s) noexcept {
 C::COUNTS c{};
 return VALID(s.provenance)?C::MEASURE(s.original,c):STATUS::REJECTED;
}
constexpr bool SAME(const STRAND& a,const STRAND& b) noexcept {
 return LITERACY::SAME(a.original,b.original)&&SAME_SOURCE(a.provenance,b.provenance);
}
}
namespace DARNING {
struct THREAD { unsigned char bytes[PROVENANCE_BYTES]{}; };
constexpr THREAD SERIALIZE(const SOURCE& s) noexcept {
 THREAD t{};const U ids[3]={s.document,s.revision,s.receipt};
 for(unsigned i=0;i<3;++i)
  for(unsigned j=0;j<8;++j)t.bytes[8*i+j]=static_cast<unsigned char>(ids[i]>>(8*j));
 for(unsigned i=0;i<32;++i)t.bytes[24+i]=s.digest.bytes[i];
 return t;
}
constexpr SOURCE DESERIALIZE(const THREAD& t) noexcept {
 U ids[3]{};
 for(unsigned i=0;i<3;++i)
  for(unsigned j=0;j<8;++j)ids[i]|=U(t.bytes[8*i+j])<<(8*j);
 SOURCE s{ids[0],ids[1],ids[2],{}};
 for(unsigned i=0;i<32;++i)s.digest.bytes[i]=t.bytes[24+i];
 return s;
}
struct FABRIC {
 unsigned char bytes[PACK_CAPACITY]{};
 unsigned text_size{},size{};
 U protocol{},receipt{};
};
constexpr bool VALID(const FABRIC& f) noexcept {
 return f.protocol==1&&f.receipt&&f.text_size<=CAPACITY&&
 f.size==f.text_size+PROVENANCE_BYTES;
}
// Ordered zipper: text byte then provenance byte at each common index,
// then append the longer strand's remaining bytes. No padding or compression.
constexpr STATUS WEAVE(const YAWN::STRAND& s,U receipt,FABRIC& out) noexcept {
 if(!receipt||receipt==s.provenance.receipt||YAWN::QUALIFY(s)!=STATUS::READY)return STATUS::REJECTED;
 FABRIC f{};f.text_size=s.original.size;f.protocol=1;f.receipt=receipt;
 auto p=SERIALIZE(s.provenance);
 unsigned extent=f.text_size>PROVENANCE_BYTES?f.text_size:PROVENANCE_BYTES;
 for(unsigned i=0;i<extent;++i){
  if(i<f.text_size)f.bytes[f.size++]=s.original.bytes[i];
  if(i<PROVENANCE_BYTES)f.bytes[f.size++]=p.bytes[i];
 }
 out=f;return STATUS::READY;
}
constexpr STATUS UNWEAVE(const FABRIC& f,YAWN::STRAND& out) noexcept {
 if(!VALID(f))return STATUS::REJECTED;
 YAWN::STRAND s{};s.original.size=f.text_size;THREAD p{};unsigned pos=0;
 unsigned extent=f.text_size>PROVENANCE_BYTES?f.text_size:PROVENANCE_BYTES;
 for(unsigned i=0;i<extent;++i){
  if(i<f.text_size)s.original.bytes[i]=f.bytes[pos++];
  if(i<PROVENANCE_BYTES)p.bytes[i]=f.bytes[pos++];
 }
 s.provenance=DESERIALIZE(p);
 if(pos!=f.size||f.receipt==s.provenance.receipt||YAWN::QUALIFY(s)!=STATUS::READY)return STATUS::REJECTED;
 out=s;return STATUS::READY;
}
}
namespace DOWELL {
// Exact dimension in millimeters: diameter 127/15, radius 127/30.
// Logical geometry metadata; not a physical isolation or encryption guarantee.
struct AIRGAP { U diameter_numerator=127,diameter_denominator=15; };
constexpr bool VALID(AIRGAP a) noexcept {
 return a.diameter_numerator==127&&a.diameter_denominator==15;
}
inline constexpr unsigned TURN_WIDTH=32;
struct COIL {
 AIRGAP core{};
 unsigned char bytes[PACK_CAPACITY]{};
 unsigned text_size{},size{},turns{};
 U protocol{},packed_receipt{},receipt{};
};
// Serpentine winding: reverse each odd-numbered logical turn.
// The last partial turn reverses only its occupied bytes.
constexpr unsigned INDEX(unsigned i,unsigned size) noexcept {
 unsigned turn=i/TURN_WIDTH,base=turn*TURN_WIDTH;
 unsigned width=size-base<TURN_WIDTH?size-base:TURN_WIDTH;
 return turn%2?base+width-1-(i-base):i;
}
constexpr STATUS WIND(const DARNING::FABRIC& f,U receipt,COIL& out) noexcept {
 YAWN::STRAND s{};
 if(!receipt||receipt==f.receipt||DARNING::UNWEAVE(f,s)!=STATUS::READY||
 receipt==s.provenance.receipt)return STATUS::REJECTED;
 COIL c{};c.text_size=f.text_size;c.size=f.size;
 c.turns=(f.size+TURN_WIDTH-1)/TURN_WIDTH;c.protocol=1;
 c.packed_receipt=f.receipt;c.receipt=receipt;
 for(unsigned i=0;i<f.size;++i)c.bytes[INDEX(i,f.size)]=f.bytes[i];
 out=c;return STATUS::READY;
}
constexpr STATUS UNWIND(const COIL& c,DARNING::FABRIC& out) noexcept {
 if(!VALID(c.core)||c.protocol!=1||!c.receipt||!c.packed_receipt||
 c.receipt==c.packed_receipt||c.text_size>CAPACITY||
 c.size!=c.text_size+PROVENANCE_BYTES||c.turns!=(c.size+TURN_WIDTH-1)/TURN_WIDTH)
  return STATUS::REJECTED;
 DARNING::FABRIC f{};f.text_size=c.text_size;f.size=c.size;
 f.protocol=1;f.receipt=c.packed_receipt;
 for(unsigned i=0;i<c.size;++i)f.bytes[i]=c.bytes[INDEX(i,c.size)];
 YAWN::STRAND s{};
 if(DARNING::UNWEAVE(f,s)!=STATUS::READY||s.provenance.receipt==c.receipt)return STATUS::REJECTED;
 out=f;return STATUS::READY;
}
struct WITNESS {
 YAWN::STRAND original{}; U packed_receipt{},coil_receipt{};
 EVIDENCE external_integrity=EVIDENCE::UNKNOWN;
};
// Roundtrip compares every meaningful byte and all provenance fields.
// External integrity is a supplied assessment, not computed authentication.
constexpr STATUS RECONCILE(const COIL& c,const WITNESS& w) noexcept {
 if(w.external_integrity==EVIDENCE::CONTRADICTED||
 (w.external_integrity!=EVIDENCE::SUPPORTED&&w.external_integrity!=EVIDENCE::UNKNOWN))
  return STATUS::REJECTED;
 DARNING::FABRIC f{};YAWN::STRAND s{};
 if(UNWIND(c,f)!=STATUS::READY||DARNING::UNWEAVE(f,s)!=STATUS::READY||
 !YAWN::SAME(s,w.original)||c.packed_receipt!=w.packed_receipt||c.receipt!=w.coil_receipt)
  return STATUS::REJECTED;
 return w.external_integrity==EVIDENCE::SUPPORTED?STATUS::READY:STATUS::HOLD;
}
}
}
