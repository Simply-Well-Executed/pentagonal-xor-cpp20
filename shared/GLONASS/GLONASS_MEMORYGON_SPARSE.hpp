// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEMORYGON_CORE_DDR.hpp"
// Original lossless memory codec; MPEG names are dependency analogies only.
namespace GLONASS::MEMORYGON::SPARSE {
inline constexpr J::U64 PROTOCOL=0x4D47535000000001ULL;
inline constexpr unsigned MASK_BYTES=15;
inline constexpr unsigned HEADER_BYTES=82; // protocol 8, kind 1, three tags 72, mode 1
inline constexpr unsigned CAPACITY=HEADER_BYTES+N;
inline constexpr bool RELEASE_HOLD=true;
enum class KIND:J::U8 { MPEGi=0,MPEGp=1,MPEGb=2 };
enum class MODE:J::U8 { RAW=0,BITMAP=1 };
struct WIRE { J::U8 bytes[CAPACITY]{}; unsigned length{}; };
struct RESULT { WIRE wire{}; STATUS status{STATUS::REJECTED}; };
constexpr bool ZERO_TAG(INDEXIDTAG t) noexcept {
 return t.source==0&&t.revision==0&&t.protocol==0;
}
constexpr bool WRITE(WIRE& w,unsigned& p,J::U64 x,unsigned n) noexcept {
 if(n>8||p>CAPACITY||n>CAPACITY-p)return false;
 for(unsigned i=0;i<n;++i){w.bytes[p++]=static_cast<J::U8>(x&255u);x>>=8;}
 return true;
}
constexpr bool READ(const WIRE& w,unsigned& p,J::U64& x,unsigned n) noexcept {
 if(w.length>CAPACITY||n>8||p>w.length||n>w.length-p)return false;
 x=0;for(unsigned i=0;i<n;++i)x|=static_cast<J::U64>(w.bytes[p++])<<(8*i);
 return true;
}
constexpr bool WRITE_TAG(WIRE& w,unsigned& p,INDEXIDTAG t) noexcept {
 return WRITE(w,p,t.source,8)&&WRITE(w,p,t.revision,8)&&WRITE(w,p,t.protocol,8);
}
constexpr bool READ_TAG(const WIRE& w,unsigned& p,INDEXIDTAG& t) noexcept {
 return READ(w,p,t.source,8)&&READ(w,p,t.revision,8)&&READ(w,p,t.protocol,8);
}
constexpr unsigned NONZERO(const BYTES& b) noexcept {
 unsigned n=0;for(auto v:b.data)if(v!=0)++n;return n;
}
// Canonical mode: bitmap only if strictly shorter; raw wins ties.
constexpr MODE CHOOSE(KIND k,const BYTES& b) noexcept {
 return k!=KIND::MPEGi&&MASK_BYTES+NONZERO(b)<N?MODE::BITMAP:MODE::RAW;
}
constexpr bool TAGS(KIND k,INDEXIDTAG l,INDEXIDTAG r,INDEXIDTAG t) noexcept {
 if(!J::VALID(t))return false;
 switch(k){
 case KIND::MPEGi:return ZERO_TAG(l)&&ZERO_TAG(r);
 case KIND::MPEGp:return SUCCESSOR(l,t)&&ZERO_TAG(r);
 case KIND::MPEGb:return SUCCESSOR(l,t)&&SUCCESSOR(t,r);
 default:return false;
 }
}
struct FRAME { KIND kind{}; INDEXIDTAG left{},right{},target{}; BYTES residual{}; };
constexpr RESULT PACK(const FRAME& f) noexcept {
 if(!TAGS(f.kind,f.left,f.right,f.target))return {};
 WIRE w{};unsigned p=0;const auto mode=CHOOSE(f.kind,f.residual);
 if(!WRITE(w,p,PROTOCOL,8)||!WRITE(w,p,static_cast<J::U8>(f.kind),1)
 ||!WRITE_TAG(w,p,f.left)||!WRITE_TAG(w,p,f.right)||!WRITE_TAG(w,p,f.target)
 ||!WRITE(w,p,static_cast<J::U8>(mode),1)||p!=HEADER_BYTES)return {};
 if(mode==MODE::RAW){
  for(auto v:f.residual.data)if(!WRITE(w,p,v,1))return {};
 }else{
  J::U8 mask[MASK_BYTES]{};
  for(unsigned i=0;i<N;++i)if(f.residual.data[i])mask[i/8]|=static_cast<J::U8>(1u<<(i%8));
  for(auto v:mask)if(!WRITE(w,p,v,1))return {};
  for(auto v:f.residual.data)if(v&&!WRITE(w,p,v,1))return {};
 }
 w.length=p;return {w,STATUS::PASS};
}
struct PARSED { FRAME frame{}; STATUS status{STATUS::REJECTED}; };
constexpr PARSED UNPACK(const WIRE& w) noexcept {
 if(w.length<HEADER_BYTES||w.length>CAPACITY)return {};
 for(unsigned i=w.length;i<CAPACITY;++i)if(w.bytes[i])return {};
 unsigned p=0;J::U64 n=0;FRAME f{};
 if(!READ(w,p,n,8)||n!=PROTOCOL||!READ(w,p,n,1)||n>2)return {};
 f.kind=static_cast<KIND>(n);
 if(!READ_TAG(w,p,f.left)||!READ_TAG(w,p,f.right)||!READ_TAG(w,p,f.target)
 ||!TAGS(f.kind,f.left,f.right,f.target)||!READ(w,p,n,1)||n>1)return {};
 const auto mode=static_cast<MODE>(n);
 if(mode==MODE::RAW){
  for(unsigned i=0;i<N;++i){if(!READ(w,p,n,1))return {};f.residual.data[i]=static_cast<J::U8>(n);}
 }else{
  J::U8 mask[MASK_BYTES]{};
  for(auto& v:mask){if(!READ(w,p,n,1))return {};v=static_cast<J::U8>(n);}
  if(mask[14]&0xFEu)return {};
  for(unsigned i=0;i<N;++i)if(mask[i/8]&(1u<<(i%8))){
   if(!READ(w,p,n,1)||n==0)return {};f.residual.data[i]=static_cast<J::U8>(n);
  }
 }
 if(p!=w.length||CHOOSE(f.kind,f.residual)!=mode)return {};
 return {f,STATUS::PASS};
}
// B predictor: canonical-coordinate even bytes from earlier reference,
// odd bytes from later reference. Exact integer selection, no rounding.
constexpr BYTES PREDICT_B(const BYTES& left,const BYTES& right) noexcept {
 BYTES b{};for(unsigned i=0;i<N;++i)b.data[i]=(i%2==0?left.data[i]:right.data[i]);return b;
}
constexpr BYTES PERMUTED_XOR(const BYTES& a,const BYTES& b,const COORDINATES& map) noexcept {
 BYTES out{};if(!TELOMARE(map))return out;
 for(unsigned i=0;i<N;++i){const auto p=map.source_at[i];out.data[i]=static_cast<J::U8>(a.data[p]^b.data[p]);}
 return out;
}
constexpr RESULT ENCODE_I(const J::RECORD& target) noexcept {
 const auto t=J::ENCODE(target);if(t.status!=STATUS::PASS)return {};
 return PACK({KIND::MPEGi,{},{},target.custody,t.bytes});
}
constexpr RESULT ENCODE_P(const J::RECORD& left,const J::RECORD& target) noexcept {
 const auto f=FORWARD(left,target);if(f.status!=STATUS::PASS)return {};
 return PACK({KIND::MPEGp,left.custody,{},target.custody,f.frame.r_prime});
}
constexpr RESULT ENCODE_B(const J::RECORD& left,const J::RECORD& right,const J::RECORD& target) noexcept {
 if(!TAGS(KIND::MPEGb,left.custody,right.custody,target.custody))return {};
 const auto l=J::ENCODE(left),r=J::ENCODE(right),t=J::ENCODE(target);
 const auto map=THRICE_MAP();
 if(l.status!=STATUS::PASS||r.status!=STATUS::PASS||t.status!=STATUS::PASS||map.status!=STATUS::PASS)return {};
 return PACK({KIND::MPEGb,left.custody,right.custody,target.custody,
 PERMUTED_XOR(PREDICT_B(l.bytes,r.bytes),t.bytes,map.map)});
}
// Null pointers denote missing reference evidence, never implicit zero data.
constexpr RECOVERY RECOVER(const WIRE& w,const J::RECORD* left=nullptr,const J::RECORD* right=nullptr) noexcept {
 const auto p=UNPACK(w);if(p.status!=STATUS::PASS)return {};
 const auto& f=p.frame;BYTES raw{};
 if(f.kind==KIND::MPEGi){if(left||right)return {};raw=f.residual;}
 else{
  if(f.kind==KIND::MPEGp&&right)return {};
  if(left&&(!J::VALID(*left)||!J::SAME(left->custody,f.left)))return {};
  if(right&&(!J::VALID(*right)||!J::SAME(right->custody,f.right)))return {};
  if(!left||(f.kind==KIND::MPEGb&&!right))return {{},STATUS::HOLD};
  const auto l=J::ENCODE(*left);if(l.status!=STATUS::PASS)return {};
  BYTES predictor=l.bytes;
  if(f.kind==KIND::MPEGb){const auto r=J::ENCODE(*right);if(r.status!=STATUS::PASS)return {};predictor=PREDICT_B(l.bytes,r.bytes);}
  const auto map=THRICE_MAP();if(map.status!=STATUS::PASS)return {};
  for(unsigned i=0;i<N;++i){const auto q=map.map.source_at[i];raw.data[q]=static_cast<J::U8>(predictor.data[q]^f.residual.data[i]);}
 }
 const auto d=J::DECODE(raw);
 if(d.status!=STATUS::PASS||!J::SAME(d.value.custody,f.target))return {};
 const auto canonical=J::ENCODE(d.value);
 if(canonical.status!=STATUS::PASS||!SAME_BYTES(canonical.bytes,raw))return {};
 return {d.value,STATUS::PASS};
}
// Exact independent expected target is required for scoped verification.
// Reference tags are logical identifiers, not cryptographic commitments.
constexpr STATUS VERIFY(const WIRE& w,const J::RECORD& expected,const J::EVIDENCE& e,
 const J::RECORD* left=nullptr,const J::RECORD* right=nullptr) noexcept {
 const auto p=UNPACK(w);
 if(p.status!=STATUS::PASS||!J::VALID(expected)||!J::SAME(expected.custody,p.frame.target))return STATUS::REJECTED;
 const auto r=RECOVER(w,left,right);
 const auto x=J::PENTAGONAL_XAND(e);
 if(r.status==STATUS::REJECTED||x==STATUS::REJECTED)return STATUS::REJECTED;
 if(r.status==STATUS::HOLD)return STATUS::HOLD;
 if(!J::SAME(r.value,expected))return STATUS::REJECTED;
 return x;
}
static_assert(MASK_BYTES*8>=N&&MASK_BYTES*8-N==7);
static_assert(CAPACITY==195);
} // namespace GLONASS::MEMORYGON::SPARSE
