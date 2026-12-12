// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_XHTML_STRICT.hpp"
namespace PRINTEXAS::PDFX::MULTIPLEXER {
namespace X=XHTML_STRICT;
namespace R=X::R;
namespace E=R::E;
namespace H=R::H;
using U=R::U;
inline constexpr bool RELEASE_HOLD=true;
enum class FORMAT : unsigned { XHTML_SOURCE=1, PDF_PRESENTATION=2 };
enum class STATUS { HOLD, INVALID, CONFLICT, VERIFIED_BINDINGS };
struct CHANNEL {
    FORMAT format{};
    U bytes{};
    H::Digest digest{};
};
struct MANIFEST {
    U lineage{},revision{};
    H::Digest checkpoint{};
    CHANNEL source{},presentation{};
    H::Digest watermark{};
};
constexpr bool hash(const char* bytes,unsigned long length,H::Digest& out){
    return E::A::payload_hash(bytes,length,out);
}
constexpr bool channel(FORMAT format,const char* bytes,unsigned long length,CHANNEL& out){
    if(format!=FORMAT::XHTML_SOURCE&&format!=FORMAT::PDF_PRESENTATION)return false;
    H::Digest d{};
    if(!hash(bytes,length,d))return false;
    out={format,length,d};return true;
}
constexpr bool same(const CHANNEL& a,const CHANNEL& b){
    return a.format==b.format&&a.bytes==b.bytes&&H::equal(a.digest,b.digest);
}
// Channels are opaque exact-byte inputs. Neither the format label nor this
// binding proves XHTML validity, PDF validity or equivalent rendered content.
constexpr STATUS bind(const E::RECORD& checkpoint,U lineage,U revision,
    const X::RECORD& watermark,const char* source,unsigned long source_length,
    const char* pdf,unsigned long pdf_length,MANIFEST& out){
    const auto v=R::decode(checkpoint,lineage,revision);
    if(v.status!=R::STATUS::VERIFIED_CHECKPOINT)return STATUS::INVALID;
    if(!X::matches_checkpoint(watermark,v))return STATUS::CONFLICT;
    MANIFEST m{};m.lineage=lineage;m.revision=revision;
    H::Stream stream;
    if(!stream.update(checkpoint.bytes,checkpoint.size)||!stream.finish(m.checkpoint)||
       !hash(watermark.bytes,watermark.size,m.watermark)||
       !channel(FORMAT::XHTML_SOURCE,source,source_length,m.source)||
       !channel(FORMAT::PDF_PRESENTATION,pdf,pdf_length,m.presentation))return STATUS::INVALID;
    out=m;return STATUS::VERIFIED_BINDINGS;
}
constexpr STATUS verify(const MANIFEST& expected,const E::RECORD& checkpoint,
    const X::RECORD& watermark,const char* source,unsigned long source_length,
    const char* pdf,unsigned long pdf_length){
    MANIFEST actual{};
    const auto s=bind(checkpoint,expected.lineage,expected.revision,watermark,
        source,source_length,pdf,pdf_length,actual);
    if(s!=STATUS::VERIFIED_BINDINGS)return s;
    return H::equal(expected.checkpoint,actual.checkpoint)&&
        H::equal(expected.watermark,actual.watermark)&&same(expected.source,actual.source)&&
        same(expected.presentation,actual.presentation)?STATUS::VERIFIED_BINDINGS:STATUS::CONFLICT;
}
constexpr bool fixture(){
    const R::D::ENDPOINT ep{1,1,R::D::DEVICE::PARALLEL_CONTROLLER,R::D::BUS::VIRTUAL};
    E::A::PRINT_COORDINATOR Q(ep);
    const auto checkpoint=E::encode(Q,1,1);
    const auto watermark=X::from_checkpoint(R::decode(checkpoint,1,1));
    constexpr char source[]="<p>A</p>";
    constexpr char changed[]="<p>B</p>";
    constexpr char pdf[]="%PDF-1.4\n%%EOF\n";
    MANIFEST m{};
    if(bind(checkpoint,1,1,watermark,source,8,pdf,15,m)!=STATUS::VERIFIED_BINDINGS)return false;
    if(verify(m,checkpoint,watermark,source,8,pdf,15)!=STATUS::VERIFIED_BINDINGS)return false;
    return verify(m,checkpoint,watermark,changed,8,pdf,15)==STATUS::CONFLICT;
}
static_assert(fixture());
// This is an in-memory binding contract, not a wire codec or converter.
// No general XML parsing, rendering, external DTD fetch, PDF/X certification,
// durable acknowledgement, or authorization to dispatch.
constexpr STATUS recovery_admission(const MANIFEST&){return STATUS::HOLD;}
}
