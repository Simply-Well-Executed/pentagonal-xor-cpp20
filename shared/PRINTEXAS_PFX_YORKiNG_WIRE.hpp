// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_PFX_YORKiNG.hpp"
namespace PRINTEXAS::PFX::YORKiNG_WIRE {
namespace K=YORKiNG;
namespace F=K::F;
namespace H=K::H;
using U=F::U;
using STATUS=F::STATUS;
inline constexpr U MAGIC=0x315749474E494B59ULL,PROTOCOL=1;
inline constexpr unsigned HEADER=176; // six LE64 words and two 64-byte tags
inline constexpr unsigned CAPACITY=HEADER+F::CAPACITY+32;
inline constexpr bool RELEASE_HOLD=true;
enum class MODE:unsigned { RAW=0,BITMAP=1 };
struct RECORD { unsigned char bytes[CAPACITY]{};unsigned size{};bool valid=true; };
struct VIEW { K::RECORD value{};STATUS status=STATUS::INVALID; };
constexpr bool shape(const K::RECORD& r){
    return r.protocol==K::PROTOCOL&&F::valid(r.target)&&F::valid(r.moss)&&
        r.target.lineage==r.moss.lineage&&r.target.kind==r.moss.kind&&
        r.target.length==r.moss.length&&r.folded.length==r.target.length;
}
constexpr MODE choose(const K::RECORD& r){
    unsigned count=0;
    for(unsigned i=0;i<r.folded.length;++i)if(r.folded.data[i])++count;
    return (r.folded.length+7)/8+count<r.folded.length?MODE::BITMAP:MODE::RAW;
}
constexpr void byte(RECORD& r,unsigned char v){
    if(!r.valid||r.size>=CAPACITY){r.valid=false;return;}
    r.bytes[r.size++]=v;
}
constexpr void word(RECORD& r,U v){
    for(unsigned i=0;i<8;++i)byte(r,static_cast<unsigned char>(v>>(8*i)));
}
constexpr void tag(RECORD& r,const F::TAG& t){
    word(r,t.lineage);word(r,t.revision);word(r,static_cast<U>(t.kind));word(r,t.length);
    for(unsigned i=0;i<32;++i)byte(r,t.digest.bytes[i]);
}
// Wire: magic, version, transform protocol, depth, mode, terminal,
// target tag, moss tag, canonical residual, original COREAO digest.
// COREAO commits decoded fields; strict mode selection eliminates alternate encodings.
constexpr RECORD encode(const K::RECORD& x){
    RECORD r{};H::Digest digest{};
    if(!shape(x)||!K::seal(x,digest)||!H::equal(digest,x.coreao)){
        r.valid=false;return r;
    }
    const auto mode=choose(x);
    word(r,MAGIC);word(r,PROTOCOL);word(r,x.protocol);word(r,K::DEPTH);
    word(r,static_cast<U>(mode));word(r,x.terminal);
    tag(r,x.target);tag(r,x.moss);
    const unsigned n=x.folded.length;
    if(mode==MODE::RAW){
        for(unsigned i=0;i<n;++i)byte(r,x.folded.data[i]);
    }else{
        for(unsigned i=0;i<n;i+=8){
            unsigned char mask=0;
            for(unsigned j=0;j<8&&i+j<n;++j)
                if(x.folded.data[i+j])mask=static_cast<unsigned char>(mask|(1u<<j));
            byte(r,mask);
        }
        for(unsigned i=0;i<n;++i)if(x.folded.data[i])byte(r,x.folded.data[i]);
    }
    for(unsigned i=0;i<32;++i)byte(r,x.coreao.bytes[i]);
    return r;
}
struct READER {
    const RECORD& r;unsigned pos{},end{};bool valid=true;
    constexpr unsigned char next(){
        if(!valid||pos>=end){valid=false;return 0;}
        return r.bytes[pos++];
    }
    constexpr U word(){
        U v=0;
        for(unsigned i=0;i<8;++i)v|=U(next())<<(8*i);
        return v;
    }
    constexpr F::TAG tag(){
        F::TAG t{};t.lineage=word();t.revision=word();
        const U k=word(),n=word();
        if(k<1||k>3||!n||n>F::CAPACITY){valid=false;return {};}
        t.kind=static_cast<F::KIND>(k);t.length=static_cast<unsigned>(n);
        for(unsigned i=0;i<32;++i)t.digest.bytes[i]=next();
        return t;
    }
};
constexpr VIEW decode(const RECORD& r){
    if(!r.valid||r.size<HEADER+1+32||r.size>CAPACITY)return {};
    const unsigned end=r.size-32;
    READER q{r,0,end};
    if(q.word()!=MAGIC||q.word()!=PROTOCOL||q.word()!=K::PROTOCOL||
       q.word()!=K::DEPTH)return {};
    const U mode=q.word(),terminal=q.word();
    if(mode>1||terminal>255)return {};
    K::RECORD x{};x.terminal=static_cast<unsigned char>(terminal);
    x.target=q.tag();x.moss=q.tag();x.folded.length=x.target.length;
    if(!q.valid||q.pos!=HEADER||!shape(x))return {};
    const unsigned n=x.folded.length;
    if(mode==static_cast<U>(MODE::RAW)){
        for(unsigned i=0;i<n;++i)x.folded.data[i]=q.next();
    }else{
        unsigned char mask[(F::CAPACITY+7)/8]{};
        const unsigned count=(n+7)/8;
        for(unsigned i=0;i<count;++i)mask[i]=q.next();
        if(n%8&&(mask[count-1]>>(n%8)))return {};
        for(unsigned i=0;i<n;++i)if(mask[i/8]&(1u<<(i%8))){
            const auto v=q.next();if(!v)return {};x.folded.data[i]=v;
        }
    }
    if(!q.valid||q.pos!=end||static_cast<U>(choose(x))!=mode)return {};
    for(unsigned i=0;i<32;++i)x.coreao.bytes[i]=r.bytes[end+i];
    H::Digest digest{};
    if(!K::seal(x,digest)||!H::equal(digest,x.coreao))return {};
    return {x,STATUS::VERIFIED};
}
constexpr STATUS recover(const RECORD& r,const F::TAG& target,const F::TAG& moss_tag,
    const H::Digest& independently_expected,const F::BYTES* moss,F::BYTES& out){
    const auto v=decode(r);
    if(v.status!=STATUS::VERIFIED)return v.status;
    return K::recover(v.value,target,moss_tag,independently_expected,moss,out);
}
constexpr STATUS recovery_admission(const VIEW&){return STATUS::HOLD;}
static_assert(CAPACITY==8400);
// Separate from IPB COREAO_WIRE; no overwrite of earlier protocol.
// Structural verification is not authentication or durable acknowledgement.
}
