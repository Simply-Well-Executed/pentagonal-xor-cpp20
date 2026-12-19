// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOMIZZ_OPTIMAL.hpp"
namespace GLONASS::BIOMIZZ_XHTML_STRICT {
namespace O=::GLONASS::BIOMIZZ_OPTIMAL;
namespace B=O::B;
namespace F=O::F;
namespace R=O::R;
enum class STATUS { EXACT,HOLD,UNDEFINED };
inline constexpr unsigned SERIALIZATION_CONTRACT=1;
template<unsigned C>struct DOCUMENT {
 static_assert(C>0&&C<=4096);
 char bytes[C]{};unsigned size{};
};
template<unsigned C>constexpr bool put(DOCUMENT<C>& d,char c) noexcept {
 if(d.size>=C-1)return false;d.bytes[d.size++]=c;d.bytes[d.size]=0;return true;
}
template<unsigned C>constexpr bool append(DOCUMENT<C>& d,const char* s) noexcept {
 for(unsigned i=0;s[i];++i)if(!put(d,s[i]))return false;return true;
}
template<unsigned C>constexpr bool decimal(DOCUMENT<C>& d,B::U v) noexcept {
 char reversed[20]{};unsigned n=0;
 do{reversed[n++]=char('0'+v%10);v/=10;}while(v);
 while(n)if(!put(d,reversed[--n]))return false;return true;
}
// Exact hexadecimal magnitude, canonical minimal digits, no precision loss.
template<unsigned N,unsigned C>constexpr bool hex(DOCUMENT<C>& d,const R::NAT<N>& v) noexcept {
 if(!append(d,"0x"))return false;
 bool started=false;constexpr char digits[]="0123456789abcdef";
 for(unsigned i=N;i>0;--i)for(unsigned j=8;j>0;--j){
  unsigned x=(v.limb[i-1]>>(4*(j-1)))&15U;
  if(x||started){if(!put(d,digits[x]))return false;started=true;}
 }
 return started||put(d,'0');
}
template<unsigned N,unsigned C>constexpr bool fraction(DOCUMENT<C>& d,const F::Q<N>& q) noexcept {
 return R::accounting(q)&&(!q.negative||put(d,'-'))&&hex(d,q.numerator)&&put(d,'/')&&hex(d,q.denominator);
}
template<unsigned N>constexpr bool same(const F::Q<N>& a,const F::Q<N>& b) noexcept {
 return R::accounting(a)&&R::accounting(b)&&a.negative==b.negative&&
 R::cmp(a.numerator,b.numerator)==0&&R::cmp(a.denominator,b.denominator)==0;
}
// Recompute the scalar witness before admitting a presentation. This is
// arithmetic consistency, not authenticated origin or native qualification.
template<unsigned N>constexpr STATUS validate(const O::RESULT<N>& r) noexcept {
 if((r.profile!=O::PROFILE::GENERAL&&r.profile!=O::PROFILE::SHADER_SHORT)||
 !r.value.interval.jewels||r.value.interval.jewels>4096||r.value.places>18||
 (r.profile==O::PROFILE::SHADER_SHORT&&r.value.places!=2))return STATUS::UNDEFINED;
 F::ZED<N> z{};F::Q<N> lo{},hi{};
 if(F::PI(r.value.interval.jewels,z)!=R::STATE::EXACT)return STATUS::HOLD;
 if(!same(z.lower,r.value.interval.lower)||!same(z.upper,r.value.interval.upper)||
 !same(z.width,r.value.interval.width)||!same(z.first_omitted,r.value.interval.first_omitted))return STATUS::UNDEFINED;
 if(F::round(z.lower,r.value.places,lo)!=R::STATE::EXACT||
 F::round(z.upper,r.value.places,hi)!=R::STATE::EXACT)return STATUS::HOLD;
 if(!same(lo,hi)||!same(lo,r.value.scalar))return STATUS::UNDEFINED;
 if(r.profile==O::PROFILE::SHADER_SHORT&&!F::equal(lo,157,50))return STATUS::UNDEFINED;
 return STATUS::EXACT;
}
// One admitted document serialization event. Preflight verification and buffer
// construction are outside this serialization-only cost contract. Neither a
// physical line count nor a full CPU cost claim. No external DTD retrieval.
// Publish document and charged receipt together; unchanged on rejection.
template<unsigned N,unsigned C>constexpr STATUS serialize(const O::RESULT<N>& source,DOCUMENT<C>& out,O::RESULT<N>& receipt) noexcept {
 auto valid=validate(source);if(valid!=STATUS::EXACT)return valid;
 auto r=source;
 auto s=B::charge(r.budget,r.time,B::EVENT::SERIALIZATION,r.budget,r.time);
 if(s!=B::STATUS::EXACT)return s==B::STATUS::UNDEFINED?STATUS::UNDEFINED:STATUS::HOLD;
 DOCUMENT<C> d{};bool ok=true;
 ok=ok&&append(d,"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<!DOCTYPE html PUBLIC \"-//W3C//DTD XHTML 1.0 Strict//EN\" \"http://www.w3.org/TR/xhtml1/DTD/xhtml1-strict.dtd\">\n<html xmlns=\"http://www.w3.org/1999/xhtml\" xml:lang=\"en\" lang=\"en\">\n<head><title>BIOMIZZ FLAWLESS</title></head>\n<body>\n<h1>FLAWLESS receipt</h1>\n");
 ok=ok&&append(d,"<p>Profile: ")&&append(d,r.profile==O::PROFILE::GENERAL?"GENERAL":"SHADER_SHORT")&&append(d,"</p>\n<p>JEWELS: ")&&decimal(d,r.value.interval.jewels)&&append(d,"</p>\n<p>Decimal places: ")&&decimal(d,r.value.places);
 ok=ok&&append(d,"</p>\n<p>Lower: ")&&fraction(d,r.value.interval.lower)&&append(d,"</p>\n<p>Upper: ")&&fraction(d,r.value.interval.upper);
 ok=ok&&append(d,"</p>\n<p>First omitted: ")&&fraction(d,r.value.interval.first_omitted)&&append(d,"</p>\n<p>Width: ")&&fraction(d,r.value.interval.width);
 ok=ok&&append(d,"</p>\n<p>Rounded scalar: ")&&fraction(d,r.value.scalar)&&append(d,"</p>\n<p>Allocation: ")&&decimal(d,r.budget.allocation);
 ok=ok&&append(d,"</p>\n<p>Expenditure: ")&&decimal(d,r.budget.expenditure)&&append(d,"</p>\n<p>Reservation: ")&&decimal(d,r.budget.reservation)&&append(d,"</p>\n<p>Available: ")&&decimal(d,r.budget.available);
 ok=ok&&append(d,"</p>\n<p>Calculations: ")&&decimal(d,r.time.calculation)&&append(d,"</p>\n<p>Tabulations: ")&&decimal(d,r.time.tabulation)&&append(d,"</p>\n<p>Serializations: ")&&decimal(d,r.time.serialization);
 ok=ok&&append(d,"</p>\n<p>Logical femtoseconds: ")&&decimal(d,r.time.femtoseconds)&&append(d,"</p>\n<p>Release: HOLD</p>\n</body>\n</html>\n");
 if(!ok)return STATUS::HOLD;
 out=d;receipt=r;return STATUS::EXACT;
}
constexpr bool regression() noexcept {
 bool ok=true;O::RESULT<2> r{},receipt{};
 B::LEDGER b{B::UNIT::LOGICAL_TING,22,0,22,0};
 ok=ok&&O::evaluate(O::PROFILE::SHADER_SHORT,6,8,2,b,{},r)==O::STATUS::EXACT;
 DOCUMENT<2048> d{};DOCUMENT<8> tiny{};
 ok=ok&&serialize(r,tiny,receipt)==STATUS::HOLD&&tiny.size==0&&receipt.value.interval.jewels==0;
 ok=ok&&serialize(r,d,receipt)==STATUS::EXACT&&d.size>0&&d.bytes[d.size]==0;
 ok=ok&&receipt.budget.expenditure==22&&receipt.time.femtoseconds==220&&receipt.time.serialization==1;
 ok=ok&&F::equal(receipt.value.scalar,157,50)&&r.budget.expenditure==21;
 auto before=d.size;
 ok=ok&&serialize(receipt,d,receipt)==STATUS::HOLD&&d.size==before&&receipt.budget.expenditure==22;
 auto bad=r;bad.value.scalar={};
 ok=ok&&serialize(bad,d,receipt)==STATUS::UNDEFINED&&d.size==before;
 return ok;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
