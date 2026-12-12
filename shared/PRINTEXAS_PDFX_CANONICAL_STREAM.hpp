// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_PDFX_MULTIPLEXER.hpp"
namespace PRINTEXAS::PDFX::CANONICAL_STREAM {
namespace M=MULTIPLEXER;
namespace E=M::E;
namespace X=M::X;
namespace H=M::H;
using U=M::U;
using STATUS=M::STATUS;
inline constexpr U MAGIC=0x3158464450ULL,PROTOCOL=1;
inline constexpr unsigned DOCUMENT_CAPACITY=8192;
inline constexpr unsigned HEADER=64;
inline constexpr unsigned MAX_ENCODED=HEADER+E::MAX_ENCODED+X::CAPACITY+2*DOCUMENT_CAPACITY+32;
inline constexpr unsigned CAPACITY=65536;
inline constexpr bool RELEASE_HOLD=true;
static_assert(MAX_ENCODED<=CAPACITY);
struct RECORD { unsigned char bytes[CAPACITY]{}; unsigned size{}; bool valid=true; };
struct DOCUMENT { char bytes[DOCUMENT_CAPACITY]{}; unsigned length{}; };
struct VIEW {
    E::RECORD checkpoint{};
    X::RECORD watermark{};
    DOCUMENT source{},presentation{};
    M::MANIFEST manifest{};
    STATUS status=STATUS::INVALID;
};
constexpr void put(RECORD& r,U value){
    if(!r.valid||r.size>CAPACITY-8){r.valid=false;return;}
    for(unsigned i=0;i<8;++i)r.bytes[r.size++]=static_cast<unsigned char>((value>>(8*i))&255);
}
constexpr bool append(RECORD& r,const unsigned char* bytes,unsigned n){
    if(!r.valid||!bytes||r.size>CAPACITY||n>CAPACITY-r.size){r.valid=false;return false;}
    for(unsigned i=0;i<n;++i)r.bytes[r.size++]=bytes[i];
    return true;
}
constexpr bool append_text(RECORD& r,const char* bytes,unsigned n){
    if(!r.valid||!bytes||r.size>CAPACITY||n>CAPACITY-r.size){r.valid=false;return false;}
    for(unsigned i=0;i<n;++i)r.bytes[r.size++]=static_cast<unsigned char>(bytes[i]);
    return true;
}
// Eight LE64 words: magic, protocol, lineage, revision, R03 length,
// watermark length, XHTML source length, PDF presentation length.
// Four exact byte streams in that order, followed by SHA256 of all prior bytes.
constexpr RECORD encode(const E::RECORD& checkpoint,U lineage,U revision,
    const X::RECORD& watermark,const char* source,unsigned long source_length,
    const char* pdf,unsigned long pdf_length){
    RECORD r{};
    if(source_length>DOCUMENT_CAPACITY||pdf_length>DOCUMENT_CAPACITY||
       watermark.size>X::CAPACITY||checkpoint.size>E::MAX_ENCODED){
        r.valid=false;return r;
    }
    M::MANIFEST m{};
    if(M::bind(checkpoint,lineage,revision,watermark,source,source_length,
       pdf,pdf_length,m)!=STATUS::VERIFIED_BINDINGS){r.valid=false;return r;}
    put(r,MAGIC);put(r,PROTOCOL);put(r,lineage);put(r,revision);
    put(r,checkpoint.size);put(r,watermark.size);put(r,source_length);put(r,pdf_length);
    if(!append(r,checkpoint.bytes,checkpoint.size)||
       !append_text(r,watermark.bytes,watermark.size)||
       !append_text(r,source,static_cast<unsigned>(source_length))||
       !append_text(r,pdf,static_cast<unsigned>(pdf_length)))return r;
    H::Stream stream;H::Digest seal{};
    if(!stream.update(r.bytes,r.size)||!stream.finish(seal)){r.valid=false;return r;}
    append(r,seal.bytes,32);return r;
}
constexpr U word(const RECORD& r,unsigned offset){
    U v=0;
    for(unsigned i=0;i<8;++i)v|=U(r.bytes[offset+i])<<(8*i);
    return v;
}
constexpr VIEW decode(const RECORD& r,U lineage,U revision){
    VIEW v{};
    if(!r.valid||r.size<HEADER+992+32||r.size>MAX_ENCODED||!lineage||!revision)return v;
    const unsigned end=r.size-32;
    if(word(r,0)!=MAGIC||word(r,8)!=PROTOCOL||
       word(r,16)!=lineage||word(r,24)!=revision)return v;
    const U a=word(r,32),b=word(r,40),c=word(r,48),d=word(r,56);
    if(a<992||a>E::MAX_ENCODED||!b||b>X::CAPACITY||!c||c>DOCUMENT_CAPACITY||
       !d||d>DOCUMENT_CAPACITY||a+b+c+d!=end-HEADER)return v;
    H::Stream stream;H::Digest seal{},observed{};
    if(!stream.update(r.bytes,end)||!stream.finish(seal))return v;
    for(unsigned i=0;i<32;++i)observed.bytes[i]=r.bytes[end+i];
    if(!H::equal(seal,observed))return v;
    unsigned pos=HEADER;
    v.checkpoint.size=static_cast<unsigned>(a);
    v.watermark.size=static_cast<unsigned>(b);
    v.source.length=static_cast<unsigned>(c);
    v.presentation.length=static_cast<unsigned>(d);
    for(unsigned i=0;i<v.checkpoint.size;++i)v.checkpoint.bytes[i]=r.bytes[pos++];
    for(unsigned i=0;i<v.watermark.size;++i)v.watermark.bytes[i]=static_cast<char>(r.bytes[pos++]);
    for(unsigned i=0;i<v.source.length;++i)v.source.bytes[i]=static_cast<char>(r.bytes[pos++]);
    for(unsigned i=0;i<v.presentation.length;++i)v.presentation.bytes[i]=static_cast<char>(r.bytes[pos++]);
    if(pos!=end)return VIEW{};
    v.status=M::bind(v.checkpoint,lineage,revision,v.watermark,v.source.bytes,v.source.length,
        v.presentation.bytes,v.presentation.length,v.manifest);
    return v;
}
// Independent expected manifest required to detect resealed substitutions.
constexpr STATUS verify(const RECORD& r,const M::MANIFEST& expected){
    const auto v=decode(r,expected.lineage,expected.revision);
    if(v.status!=STATUS::VERIFIED_BINDINGS)return v.status;
    return M::verify(expected,v.checkpoint,v.watermark,v.source.bytes,v.source.length,
        v.presentation.bytes,v.presentation.length);
}
constexpr STATUS recovery_admission(const VIEW&){return STATUS::HOLD;}
// Bounded reference container only. No office rendering, general XML parsing,
// PDF/X certification, authenticated origin or persistent publication.
}
