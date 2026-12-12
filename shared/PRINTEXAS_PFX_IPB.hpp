// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_PDFX_CANONICAL_STREAM.hpp"
namespace PRINTEXAS::PFX::IPB {
namespace C=::PRINTEXAS::PDFX::CANONICAL_STREAM;
namespace H=C::H;
using U=C::U;
inline constexpr U PROTOCOL=1;
inline constexpr unsigned CAPACITY=8192;
inline constexpr bool RELEASE_HOLD=true;
enum class KIND : unsigned { I=1,P=2,B=3 };
enum class STATUS { HOLD,INVALID,CONFLICT,VERIFIED };
struct TAG { U lineage{},revision{}; KIND kind{}; unsigned length{}; H::Digest digest{}; };
struct BYTES { unsigned char data[CAPACITY]{}; unsigned length{}; };
struct FRAME {
    U protocol=PROTOCOL;
    TAG target{},left{},right{};
    BYTES residual{};
};
constexpr bool known(KIND k){return k==KIND::I||k==KIND::P||k==KIND::B;}
constexpr bool same(const TAG& a,const TAG& b){
    return a.lineage==b.lineage&&a.revision==b.revision&&a.kind==b.kind&&
        a.length==b.length&&H::equal(a.digest,b.digest);
}
constexpr bool empty(const TAG& t){return same(t,TAG{});}
constexpr bool valid(const TAG& t){
    return t.lineage&&t.revision&&known(t.kind)&&t.length&&t.length<=CAPACITY;
}
constexpr bool identify(U lineage,U revision,KIND kind,const BYTES& bytes,TAG& out){
    TAG t{lineage,revision,kind,bytes.length,{}};
    if(!valid(t))return false;
    H::Stream s;
    if(!s.update(bytes.data,bytes.length)||!s.finish(t.digest))return false;
    out=t;return true;
}
constexpr bool matches(const TAG& tag,const BYTES& bytes){
    TAG actual{};
    return identify(tag.lineage,tag.revision,tag.kind,bytes,actual)&&same(tag,actual);
}
// Same-channel predictors only: never XOR unrelated PDF/XHTML/watermark
// streams merely because their revisions coincide. B references surround target.
constexpr bool topology(const FRAME& f){
    if(f.protocol!=PROTOCOL||!valid(f.target)||f.residual.length!=f.target.length)return false;
    if(f.target.kind==KIND::I)return empty(f.left)&&empty(f.right);
    if(!valid(f.left)||f.left.kind!=f.target.kind||f.left.lineage!=f.target.lineage||
       f.left.revision>=f.target.revision)return false;
    if(f.target.kind==KIND::P)return empty(f.right);
    return valid(f.right)&&f.right.kind==KIND::B&&f.right.lineage==f.target.lineage&&
        f.right.revision>f.target.revision;
}
constexpr unsigned char at(const BYTES* b,unsigned i){
    return b&&i<b->length?b->data[i]:0;
}
// Zero extension applies only beyond a verified reference's actual length.
// Missing required references are HOLD, never implicit zero documents.
constexpr unsigned char predictor(KIND k,const BYTES* left,const BYTES* right,unsigned i){
    if(k==KIND::I)return 0;
    return k==KIND::P||i%2==0?at(left,i):at(right,i);
}
constexpr STATUS references(const FRAME& f,const BYTES* left,const BYTES* right){
    if(!topology(f))return STATUS::INVALID;
    if(f.target.kind==KIND::I)return !left&&!right?STATUS::VERIFIED:STATUS::INVALID;
    if(f.target.kind==KIND::P&&right)return STATUS::INVALID;
    if(left&&!matches(f.left,*left))return STATUS::CONFLICT;
    if(right&&!matches(f.right,*right))return STATUS::CONFLICT;
    if(!left||(f.target.kind==KIND::B&&!right))return STATUS::HOLD;
    return STATUS::VERIFIED;
}
constexpr STATUS encode(TAG target,const BYTES& bytes,TAG left_tag,const BYTES* left,
    TAG right_tag,const BYTES* right,FRAME& out){
    FRAME f{};f.target=target;f.left=left_tag;f.right=right_tag;f.residual.length=bytes.length;
    if(!matches(target,bytes))return STATUS::CONFLICT;
    const auto s=references(f,left,right);
    if(s!=STATUS::VERIFIED)return s;
    for(unsigned i=0;i<bytes.length;++i)
        f.residual.data[i]=bytes.data[i]^predictor(target.kind,left,right,i);
    out=f;return STATUS::VERIFIED;
}
constexpr STATUS recover(const FRAME& f,const TAG& independently_expected,
    const BYTES* left,const BYTES* right,BYTES& out){
    if(!same(f.target,independently_expected))return STATUS::CONFLICT;
    const auto s=references(f,left,right);
    if(s!=STATUS::VERIFIED)return s;
    BYTES result{};result.length=f.target.length;
    for(unsigned i=0;i<result.length;++i)
        result.data[i]=f.residual.data[i]^predictor(f.target.kind,left,right,i);
    if(!matches(independently_expected,result))return STATUS::CONFLICT;
    out=result;return STATUS::VERIFIED;
}
// Baseline extraction from a verified PDFX container. P/B reference bytes
// can originate from independently verified full snapshots, not cyclic frames.
constexpr bool extract(const C::VIEW& v,KIND k,BYTES& out,TAG& tag){
    if(v.status!=C::STATUS::VERIFIED_BINDINGS||!known(k))return false;
    const char* p=k==KIND::I?v.presentation.bytes:k==KIND::P?v.source.bytes:v.watermark.bytes;
    const unsigned n=k==KIND::I?v.presentation.length:k==KIND::P?v.source.length:v.watermark.size;
    if(!n||n>CAPACITY)return false;
    BYTES b{};b.length=n;
    for(unsigned i=0;i<n;++i)b.data[i]=static_cast<unsigned char>(p[i]);
    TAG t{};
    if(!identify(v.manifest.lineage,v.manifest.revision,k,b,t))return false;
    const auto& expected=k==KIND::I?v.manifest.presentation.digest:
        k==KIND::P?v.manifest.source.digest:v.manifest.watermark;
    if(!H::equal(t.digest,expected))return false;
    out=b;tag=t;return true;
}
constexpr STATUS recovery_admission(const FRAME&){return STATUS::HOLD;}
// MEMORYGON-inspired variable-length XOR predictor; not its fixed wire codec.
// In-memory frames only. No animation renderer, PDF embedding, MIME relabeling,
// authenticated provenance, general XML validation or durable acknowledgement.
}
