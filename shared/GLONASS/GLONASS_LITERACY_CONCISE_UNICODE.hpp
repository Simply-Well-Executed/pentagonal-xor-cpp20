// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_LITERACY.hpp"
namespace GLONASS::LITERACY::CONCISE::UNICODE {
using CP=unsigned int;
static_assert(sizeof(CP)==4);
enum class POLICY:unsigned {UNKNOWN,UTF8_BYTES,UTF16_UNITS,CODEPOINTS,GRAPHEMES};
struct SCALAR {CP value{};unsigned begin{},width{};};
constexpr bool DECODE(const TEXT& t,unsigned& offset,SCALAR& out) noexcept {
 if(!VALID(t)||offset>=t.size)return false;
 unsigned n{};CP cp{},minimum{};auto lead=t.bytes[offset];
 if(lead<=0x7f){n=1;cp=lead;}
 else if(lead>=0xc2&&lead<=0xdf){n=2;cp=lead&31u;minimum=0x80;}
 else if(lead>=0xe0&&lead<=0xef){n=3;cp=lead&15u;minimum=0x800;}
 else if(lead>=0xf0&&lead<=0xf4){n=4;cp=lead&7u;minimum=0x10000;}
 else return false;
 if(n>t.size-offset)return false;
 for(unsigned i=1;i<n;++i){
  auto b=t.bytes[offset+i];if((b&0xc0u)!=0x80u)return false;
  cp=(cp<<6)|(b&63u);
 }
 if(cp<minimum||cp>0x10ffff||(cp>=0xd800&&cp<=0xdfff))return false;
 out={cp,offset,n};offset+=n;return true;
}
struct COUNTS {unsigned bytes{},utf16{},codepoints{},graphemes{};};
constexpr STATUS MEASURE(const TEXT& t,COUNTS& out) noexcept {
 if(!VALID(t))return STATUS::REJECTED;
 COUNTS c{};c.bytes=t.size;unsigned offset=0;
 while(offset<t.size){
  SCALAR s{};if(!DECODE(t,offset,s))return STATUS::REJECTED;
  ++c.codepoints;c.utf16+=s.value>=0x10000?2u:1u;
 }
 out=c;return STATUS::READY;
}
// Exact source copy binds the witness to bytes, not to a mutable display or
// a caller-supplied hash. No independent UAX29 segmentation implemented.
struct GRAPHEME_WITNESS {
 TEXT source{};
 unsigned boundary[CAPACITY+1]{},count{};
 U unicode_version{},protocol{},receipt{};
 EVIDENCE conformance=EVIDENCE::UNKNOWN;
};
constexpr STATUS RECONCILE(const TEXT& t,const GRAPHEME_WITNESS& w,COUNTS& out) noexcept {
 COUNTS c{};if(MEASURE(t,c)!=STATUS::READY||!SAME(t,w.source))return STATUS::REJECTED;
 if(!w.count||w.count>c.codepoints+1||w.boundary[0]!=0||
    w.boundary[w.count-1]!=t.size)return STATUS::REJECTED;
 for(unsigned i=1;i<w.count;++i)if(w.boundary[i]<=w.boundary[i-1])return STATUS::REJECTED;
 unsigned offset=0,index=1;
 while(offset<t.size){
  SCALAR s{};if(!DECODE(t,offset,s))return STATUS::REJECTED;
  if(index<w.count){
   if(w.boundary[index]<offset)return STATUS::REJECTED;
   if(w.boundary[index]==offset)++index;
  }
 }
 if(index!=w.count)return STATUS::REJECTED;
 if(w.conformance==EVIDENCE::CONTRADICTED)return STATUS::REJECTED;
 if(w.conformance!=EVIDENCE::SUPPORTED&&w.conformance!=EVIDENCE::UNKNOWN)return STATUS::REJECTED;
 if(!w.unicode_version||!w.protocol||!w.receipt||w.conformance==EVIDENCE::UNKNOWN)return STATUS::HOLD;
 c.graphemes=w.count-1;out=c;return STATUS::READY;
}
struct BUDGET {POLICY policy=POLICY::UNKNOWN;unsigned maximum{};};
struct REPORT {STATUS status=STATUS::HOLD;unsigned used{},remaining{},excess{};};
// Recompute from original bytes rather than trust caller-supplied counts.
constexpr REPORT CHECK(const TEXT& t,BUDGET b,const GRAPHEME_WITNESS* w=nullptr) noexcept {
 COUNTS c{};if(MEASURE(t,c)!=STATUS::READY)return {STATUS::REJECTED};
 unsigned used{};
 switch(b.policy){
 case POLICY::UNKNOWN:return {};
 case POLICY::UTF8_BYTES:used=c.bytes;break;
 case POLICY::UTF16_UNITS:used=c.utf16;break;
 case POLICY::CODEPOINTS:used=c.codepoints;break;
 case POLICY::GRAPHEMES:{
  if(!w)return {};
  auto q=RECONCILE(t,*w,c);if(q!=STATUS::READY)return {q};
  used=c.graphemes;break;
 }
 default:return {STATUS::REJECTED};
 }
 if(used>b.maximum)return {STATUS::OVER_BUDGET,used,0,used-b.maximum};
 return {STATUS::READY,used,b.maximum-used,0};
}
// No text normalization, truncation, replacement or bidi removal occurs.
}
