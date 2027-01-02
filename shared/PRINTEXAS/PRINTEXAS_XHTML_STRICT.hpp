// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_Q_REPLAY_R03.hpp"
namespace PRINTEXAS::PDFX::XHTML_STRICT {
namespace R=::PRINTEXAS::Q_REPLAY_R03;
using U=R::U;
inline constexpr unsigned LANES=R::D::LANES;
inline constexpr unsigned CAPACITY=8192;
inline constexpr bool RELEASE_HOLD=true;
enum class STATUS { INVALID, VERIFIED_REPRESENTATION };
struct WATERMARK { U lane[LANES]{}; };
struct RECORD { char bytes[CAPACITY]{}; unsigned size{}; bool valid=true; };
inline constexpr char PREFIX[]=
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    "<!DOCTYPE html PUBLIC \"-//W3C//DTD XHTML 1.0 Strict//EN\" "
    "\"http://www.w3.org/TR/xhtml1/DTD/xhtml1-strict.dtd\">\n"
    "<html xmlns=\"http://www.w3.org/1999/xhtml\"><head>"
    "<title>PRINTEXAS watermark</title></head><body><ol>\n";
inline constexpr char SUFFIX[]="</ol></body></html>\n";
constexpr void put(RECORD& r,char c){
    if(!r.valid||r.size>=CAPACITY){r.valid=false;return;}
    r.bytes[r.size++]=c;
}
constexpr void append(RECORD& r,const char* s){
    while(*s&&r.valid)put(r,*s++);
}
constexpr void decimal(RECORD& r,U n){
    char digits[20]{};unsigned count=0;
    do{digits[count++]=static_cast<char>('0'+n%10);n/=10;}while(n);
    while(count&&r.valid)put(r,digits[--count]);
}
constexpr RECORD encode(const WATERMARK& w){
    RECORD r{};append(r,PREFIX);
    for(unsigned i=0;i<LANES;++i){
        append(r,"<li>");decimal(r,w.lane[i]);append(r,"</li>\n");
    }
    append(r,SUFFIX);return r;
}
constexpr bool literal(const RECORD& r,unsigned& pos,const char* s){
    while(*s){
        if(pos>=r.size||r.bytes[pos]!=*s)return false;
        ++pos;++s;
    }
    return true;
}
constexpr bool decimal_read(const RECORD& r,unsigned& pos,U& out){
    if(pos>=r.size||r.bytes[pos]<'0'||r.bytes[pos]>'9')return false;
    U value=0;
    const bool zero=r.bytes[pos]=='0';
    unsigned digits=0;
    while(pos<r.size&&r.bytes[pos]>='0'&&r.bytes[pos]<='9'){
        if(digits==20||(zero&&digits))return false;
        const U d=static_cast<U>(r.bytes[pos]-'0');
        if(value>(~U(0)-d)/10)return false;
        value=value*10+d;++pos;++digits;
    }
    out=value;return true;
}
// Closed grammar only. The fixed DOCTYPE is a literal, never resolved.
// No general XML parser, entity expansion, network, DTD load or schema claim.
constexpr STATUS decode(const RECORD& r,WATERMARK& out){
    if(!r.valid||r.size>CAPACITY)return STATUS::INVALID;
    WATERMARK candidate{};unsigned pos=0;
    if(!literal(r,pos,PREFIX))return STATUS::INVALID;
    for(unsigned i=0;i<LANES;++i)
        if(!literal(r,pos,"<li>")||!decimal_read(r,pos,candidate.lane[i])||
           !literal(r,pos,"</li>\n"))return STATUS::INVALID;
    if(!literal(r,pos,SUFFIX)||pos!=r.size)return STATUS::INVALID;
    out=candidate;return STATUS::VERIFIED_REPRESENTATION;
}
constexpr RECORD from_checkpoint(const R::VIEW& v){
    if(v.status!=R::STATUS::VERIFIED_CHECKPOINT){RECORD r{};r.valid=false;return r;}
    WATERMARK w{};
    for(unsigned i=0;i<LANES;++i)w.lane[i]=v.inner.watermark[i];
    return encode(w);
}
constexpr bool matches_checkpoint(const RECORD& r,const R::VIEW& v){
    if(v.status!=R::STATUS::VERIFIED_CHECKPOINT)return false;
    WATERMARK w{};
    if(decode(r,w)!=STATUS::VERIFIED_REPRESENTATION)return false;
    for(unsigned i=0;i<LANES;++i)if(w.lane[i]!=v.inner.watermark[i])return false;
    return true;
}
constexpr bool fixture(){
    WATERMARK a{},b{};a.lane[0]=~U(0);a.lane[98]=1;
    auto r=encode(a);
    if(decode(r,b)!=STATUS::VERIFIED_REPRESENTATION)return false;
    for(unsigned i=0;i<LANES;++i)if(a.lane[i]!=b.lane[i])return false;
    --r.size;
    return decode(r,b)==STATUS::INVALID&&b.lane[0]==~U(0);
}
static_assert(LANES==99);
static_assert(sizeof(PREFIX)-1+LANES*(4+20+6)+sizeof(SUFFIX)-1<=CAPACITY);
static_assert(fixture());
// Optional representation only; R02/R03 numerical authority is unchanged.
// This is project PDFX, not ISO PDF/X conformance or general XHTML validation.
}
