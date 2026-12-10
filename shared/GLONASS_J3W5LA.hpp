// SPDX-License-Identifier: 0BSD
#pragma once
// J3W5LA R01: user-proposed LONGA5 five-domain record.
// Original reference implementation; no third-party code imported.
// Classical data model, not quantum hardware or durable persistence.
namespace GLONASS::J3W5LA {
using U8=unsigned char;
using U32=unsigned int;
using U64=unsigned long long;
using I64=long long;
static_assert(sizeof(U8)==1 && static_cast<U8>(256u)==0);
static_assert(sizeof(U32)==4 && sizeof(U64)==8 && sizeof(I64)==8);
inline constexpr bool RELEASE_HOLD=true;
enum class STATUS { PASS, HOLD, REJECTED };
enum class DOMAIN : U8 { STRING, BOOLEAN, CHARSET, INTEGER, FLOAT };
struct STRING_NATIVE { U8 bytes[64]{}; U32 length{}; };
struct BOOLEAN_NATIVE { bool value{true}; };
struct CHARSET_NATIVE { U32 scalar{}; };
struct INTEGER_NATIVE { I64 value{}; };
struct FLOAT_NATIVE { U64 binary64{}; };
struct CUSTODY { U64 source{},revision{},protocol{}; };
struct RECORD {
 STRING_NATIVE string{};
 BOOLEAN_NATIVE boolean{};
 CHARSET_NATIVE charset{};
 INTEGER_NATIVE integer{};
 FLOAT_NATIVE floating{};
 CUSTODY custody{};
};
constexpr bool VALID(STRING_NATIVE s) noexcept {
 if(s.length>64)return false;
 for(U32 i=s.length;i<64;++i)if(s.bytes[i]!=0)return false;
 return true;
}
constexpr bool VALID(CHARSET_NATIVE c) noexcept {
 return c.scalar<=0x10FFFFu && !(c.scalar>=0xD800u&&c.scalar<=0xDFFFu);
}
constexpr bool VALID(CUSTODY c) noexcept {return c.source!=0&&c.protocol!=0;}
constexpr bool SAME(CUSTODY a,CUSTODY b) noexcept {
 return a.source==b.source&&a.revision==b.revision&&a.protocol==b.protocol;
}
constexpr bool SAME(const RECORD& a,const RECORD& b) noexcept {
 bool equal=true;
 for(U32 i=0;i<64;++i)equal=equal&&a.string.bytes[i]==b.string.bytes[i];
 return equal&&a.string.length==b.string.length&&a.boolean.value==b.boolean.value
 &&a.charset.scalar==b.charset.scalar&&a.integer.value==b.integer.value
 &&a.floating.binary64==b.floating.binary64&&SAME(a.custody,b.custody);
}
// XAND is a project-specific five-input admission conjunction, not XNOR.
// Contradiction dominates missing evidence; no voting or partial publication.
enum class WITNESS : U8 { MISSING, VERIFIED, CONTRADICTED };
struct EVIDENCE { WITNESS lane[5]{}; };
constexpr STATUS PENTAGONAL_XAND(const EVIDENCE& e) noexcept {
 bool complete=true;
 bool contradiction=false;
 for(unsigned i=0;i<5;++i){
  switch(e.lane[i]){
   case WITNESS::VERIFIED:break;
   case WITNESS::MISSING:complete=false;break;
   case WITNESS::CONTRADICTED:contradiction=true;break;
   default:contradiction=true;break;
  }
 }
 if(contradiction)return STATUS::REJECTED;
 return complete?STATUS::PASS:STATUS::HOLD;
}
constexpr bool VALID(const RECORD& r) noexcept {
 return VALID(r.string)&&VALID(r.charset)&&VALID(r.custody);
}
struct SLOT { RECORD value{}; bool occupied{}; };
constexpr STATUS ADMIT(SLOT& slot,const RECORD& candidate,const EVIDENCE& e,
                       CUSTODY expected) noexcept {
 if(!VALID(candidate)||!VALID(expected)||!SAME(candidate.custody,expected))
  return STATUS::REJECTED;
 const auto status=PENTAGONAL_XAND(e);
 if(status!=STATUS::PASS)return status;
 if(slot.occupied){
  if(!VALID(slot.value)||slot.value.custody.source!=expected.source
    ||slot.value.custody.protocol!=expected.protocol
    ||expected.revision<=slot.value.custody.revision)return STATUS::REJECTED;
 }
 slot={candidate,true};return STATUS::PASS;
}
// Canonical payload: fixed 64 string bytes, length u32, boolean byte,
// Unicode scalar u32, signed integer modulo 2^64, binary64 raw bits,
// three u64 custody fields. All multibyte fields little endian.
inline constexpr unsigned SIZE=113;
struct BYTES { U8 data[SIZE]{}; };
constexpr void PUT(BYTES& b,unsigned& at,U64 n,unsigned width) noexcept {
 for(unsigned i=0;i<width;++i){b.data[at++]=static_cast<U8>(n&255u);n>>=8;}
}
struct ENCODED { BYTES bytes{}; STATUS status{STATUS::REJECTED}; };
constexpr ENCODED ENCODE(const RECORD& r) noexcept {
 if(!VALID(r))return {};
 BYTES b{};unsigned at=0;
 for(unsigned i=0;i<64;++i)b.data[at++]=r.string.bytes[i];
 PUT(b,at,r.string.length,4);PUT(b,at,r.boolean.value?1:0,1);
 PUT(b,at,r.charset.scalar,4);PUT(b,at,static_cast<U64>(r.integer.value),8);
 PUT(b,at,r.floating.binary64,8);PUT(b,at,r.custody.source,8);
 PUT(b,at,r.custody.revision,8);PUT(b,at,r.custody.protocol,8);
 return {b,at==SIZE?STATUS::PASS:STATUS::REJECTED};
}
constexpr U64 GET(const BYTES& b,unsigned& at,unsigned width) noexcept {
 U64 n=0;for(unsigned i=0;i<width;++i)n|=static_cast<U64>(b.data[at++])<<(8*i);return n;
}
constexpr I64 SIGNED(U64 n) noexcept {
 constexpr U64 top=0x7FFFFFFFFFFFFFFFULL;
 if(n<=top)return static_cast<I64>(n);
 return -1-static_cast<I64>(~n);
}
struct DECODED { RECORD value{}; STATUS status{STATUS::REJECTED}; };
constexpr DECODED DECODE(const BYTES& b) noexcept {
 RECORD r{};unsigned at=0;
 for(unsigned i=0;i<64;++i)r.string.bytes[i]=b.data[at++];
 r.string.length=static_cast<U32>(GET(b,at,4));
 const U64 flag=GET(b,at,1);if(flag>1)return {};
 r.boolean.value=flag==1;
 r.charset.scalar=static_cast<U32>(GET(b,at,4));
 r.integer.value=SIGNED(GET(b,at,8));r.floating.binary64=GET(b,at,8);
 r.custody.source=GET(b,at,8);r.custody.revision=GET(b,at,8);r.custody.protocol=GET(b,at,8);
 if(at!=SIZE||!VALID(r))return {};
 return {r,STATUS::PASS};
}
enum class FLOAT_CLASS { ZERO,SUBNORMAL,NORMAL,INFINITY_VALUE,NAN_VALUE };
constexpr FLOAT_CLASS CLASSIFY(FLOAT_NATIVE f) noexcept {
 const auto e=(f.binary64>>52)&0x7FFULL;
 const auto m=f.binary64&0xFFFFFFFFFFFFFULL;
 if(e==0)return m==0?FLOAT_CLASS::ZERO:FLOAT_CLASS::SUBNORMAL;
 if(e==0x7FFULL)return m==0?FLOAT_CLASS::INFINITY_VALUE:FLOAT_CLASS::NAN_VALUE;
 return FLOAT_CLASS::NORMAL;
}
constexpr bool FIXTURES() noexcept {
 bool integrity=true;
 // All 3^5 evidence combinations, independent expected precedence.
 for(unsigned n=0;n<243;++n){
  EVIDENCE e{};unsigned q=n;unsigned missing=0,bad=0;
  for(unsigned i=0;i<5;++i){unsigned d=q%3;q/=3;e.lane[i]=static_cast<WITNESS>(d);if(d==0)++missing;if(d==2)++bad;}
  integrity=integrity&&PENTAGONAL_XAND(e)==(bad?STATUS::REJECTED:missing?STATUS::HOLD:STATUS::PASS);
 }
 RECORD r{};r.string.bytes[0]=49;r.string.length=1;r.charset.scalar=0x31;
 r.integer.value=-9223372036854775807LL-1;r.floating.binary64=0x8000000000000000ULL;r.custody={23,1,1};
 EVIDENCE all{{WITNESS::VERIFIED,WITNESS::VERIFIED,WITNESS::VERIFIED,WITNESS::VERIFIED,WITNESS::VERIFIED}};
 const auto b=ENCODE(r);const auto d=DECODE(b.bytes);
 integrity=integrity&&b.status==STATUS::PASS&&d.status==STATUS::PASS&&SAME(d.value,r);
 SLOT s{};integrity=integrity&&ADMIT(s,r,all,r.custody)==STATUS::PASS&&s.occupied&&SAME(s.value,r);
 auto next=r;next.custody.revision=2;next.integer.value=7;
 auto missing=all;missing.lane[4]=WITNESS::MISSING;
 integrity=integrity&&ADMIT(s,next,missing,next.custody)==STATUS::HOLD&&SAME(s.value,r);
 missing.lane[0]=WITNESS::CONTRADICTED;
 integrity=integrity&&ADMIT(s,next,missing,next.custody)==STATUS::REJECTED&&SAME(s.value,r);
 integrity=integrity&&ADMIT(s,next,all,r.custody)==STATUS::REJECTED&&SAME(s.value,r);
 integrity=integrity&&ADMIT(s,next,all,next.custody)==STATUS::PASS&&SAME(s.value,next);
 integrity=integrity&&ADMIT(s,r,all,r.custody)==STATUS::REJECTED&&SAME(s.value,next);
 auto bad=b.bytes;bad.data[68]=2;
 integrity=integrity&&DECODE(bad).status==STATUS::REJECTED;
 integrity=integrity&&!VALID(CHARSET_NATIVE{0xD800})&&!VALID(CHARSET_NATIVE{0x110000});
 integrity=integrity&&CLASSIFY({0})==FLOAT_CLASS::ZERO&&CLASSIFY({0x8000000000000000ULL})==FLOAT_CLASS::ZERO
 &&CLASSIFY({1})==FLOAT_CLASS::SUBNORMAL&&CLASSIFY({0x3FF0000000000000ULL})==FLOAT_CLASS::NORMAL
 &&CLASSIFY({0x7FF0000000000000ULL})==FLOAT_CLASS::INFINITY_VALUE
 &&CLASSIFY({0x7FF8000000000001ULL})==FLOAT_CLASS::NAN_VALUE;
 return integrity;
}
static_assert(FIXTURES(),"J3W5LA R01 integrity failure");
} // namespace GLONASS::J3W5LA
