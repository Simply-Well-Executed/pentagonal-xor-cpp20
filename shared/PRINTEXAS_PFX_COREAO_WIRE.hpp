// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_PFX_IPB.hpp"
namespace PRINTEXAS::PFX::COREAO_WIRE {
namespace F=IPB;
namespace H=F::H;
using U=F::U;
using STATUS=F::STATUS;
inline constexpr U MAGIC=0x3158465043ULL,PROTOCOL=1;
inline constexpr unsigned HEADER=216; // magic/version/mode + 3 x 64-byte tags
inline constexpr unsigned CAPACITY=HEADER+F::CAPACITY+32;
inline constexpr bool RELEASE_HOLD=true;
enum class MODE : unsigned { RAW=0, BITMAP=1 };
struct RECORD { unsigned char bytes[CAPACITY]{}; unsigned size{}; bool valid=true; };
struct VIEW { F::FRAME frame{}; STATUS status=STATUS::INVALID; };
constexpr void put(RECORD& r,U v){
    if(!r.valid||r.size>CAPACITY-8){r.valid=false;return;}
    for(unsigned i=0;i<8;++i)r.bytes[r.size++]=static_cast<unsigned char>((v>>(8*i))&255);
}
constexpr void byte(RECORD& r,unsigned char v){
    if(!r.valid||r.size>=CAPACITY){r.valid=false;return;}
    r.bytes[r.size++]=v;
}
constexpr void tag(RECORD& r,const F::TAG& t){
    put(r,t.lineage);put(r,t.revision);put(r,static_cast<U>(t.kind));put(r,t.length);
    for(unsigned i=0;i<32;++i)byte(r,t.digest.bytes[i]);
}
constexpr MODE choose(const F::FRAME& f){
    if(f.target.kind==F::KIND::I)return MODE::RAW;
    unsigned nonzero=0;
    for(unsigned i=0;i<f.residual.length;++i)if(f.residual.data[i])++nonzero;
    return (f.residual.length+7)/8+nonzero<f.residual.length?MODE::BITMAP:MODE::RAW;
}
constexpr RECORD encode(const F::FRAME& f){
    RECORD r{};
    if(!F::topology(f)){r.valid=false;return r;}
    const auto mode=choose(f);
    put(r,MAGIC);put(r,PROTOCOL);put(r,static_cast<U>(mode));
    tag(r,f.target);tag(r,f.left);tag(r,f.right);
    const unsigned n=f.residual.length;
    if(mode==MODE::RAW){
        for(unsigned i=0;i<n;++i)byte(r,f.residual.data[i]);
    }else{
        for(unsigned i=0;i<n;i+=8){
            unsigned char mask=0;
            for(unsigned j=0;j<8&&i+j<n;++j)
                if(f.residual.data[i+j])mask=static_cast<unsigned char>(mask|(1u<<j));
            byte(r,mask);
        }
        for(unsigned i=0;i<n;++i)if(f.residual.data[i])byte(r,f.residual.data[i]);
    }
    H::Stream s;H::Digest seal{};
    if(!r.valid||!s.update(r.bytes,r.size)||!s.finish(seal)){r.valid=false;return r;}
    for(unsigned i=0;i<32;++i)byte(r,seal.bytes[i]);
    return r;
}
struct READER {
    const RECORD& r;unsigned pos{},end{};bool valid=true;
    constexpr U word(){
        if(!valid||pos>end||end-pos<8){valid=false;return 0;}
        U x=0;for(unsigned i=0;i<8;++i)x|=U(r.bytes[pos++])<<(8*i);
        return x;
    }
    constexpr unsigned char next(){
        if(!valid||pos>=end){valid=false;return 0;}
        return r.bytes[pos++];
    }
    constexpr F::TAG read_tag(){
        F::TAG t{};t.lineage=word();t.revision=word();
        const U k=word(),n=word();
        if(k>3||n>F::CAPACITY){valid=false;return {};}
        t.kind=static_cast<F::KIND>(k);t.length=static_cast<unsigned>(n);
        for(unsigned i=0;i<32;++i)t.digest.bytes[i]=next();
        return t;
    }
};
constexpr VIEW decode(const RECORD& r){
    if(!r.valid||r.size<HEADER+1+32||r.size>CAPACITY)return {};
    const unsigned end=r.size-32;
    H::Stream s;H::Digest seal{},observed{};
    if(!s.update(r.bytes,end)||!s.finish(seal))return {};
    for(unsigned i=0;i<32;++i)observed.bytes[i]=r.bytes[end+i];
    if(!H::equal(seal,observed))return {};
    READER q{r,0,end};
    if(q.word()!=MAGIC||q.word()!=PROTOCOL)return {};
    const U mode=q.word();if(mode>1)return {};
    F::FRAME f{};f.target=q.read_tag();f.left=q.read_tag();f.right=q.read_tag();
    f.residual.length=f.target.length;
    if(!q.valid||q.pos!=HEADER||!F::topology(f))return {};
    const unsigned n=f.residual.length;
    if(mode==static_cast<U>(MODE::RAW)){
        for(unsigned i=0;i<n;++i)f.residual.data[i]=q.next();
    }else{
        unsigned char mask[(F::CAPACITY+7)/8]{};
        const unsigned count=(n+7)/8;
        for(unsigned i=0;i<count;++i)mask[i]=q.next();
        if(n%8&&(mask[count-1]>>(n%8)))return {};
        for(unsigned i=0;i<n;++i)if(mask[i/8]&(1u<<(i%8))){
            const auto v=q.next();if(!v)return {};f.residual.data[i]=v;
        }
    }
    if(!q.valid||q.pos!=end||static_cast<U>(choose(f))!=mode)return {};
    return {f,STATUS::VERIFIED};
}
// Structural decoding is not target recovery. Independent expected target
// and reference tags are mandatory to detect resealed dependency substitution.
constexpr STATUS recover(const RECORD& r,const F::TAG& target,const F::TAG& left_tag,
    const F::TAG& right_tag,const F::BYTES* left,const F::BYTES* right,F::BYTES& out){
    const auto v=decode(r);
    if(v.status!=STATUS::VERIFIED)return v.status;
    if(!F::same(v.frame.left,left_tag)||!F::same(v.frame.right,right_tag))return STATUS::CONFLICT;
    return F::recover(v.frame,target,left,right,out);
}
constexpr STATUS recovery_admission(const VIEW&){return STATUS::HOLD;}
static_assert(CAPACITY==8440);
// Canonical raw wins ties. No external resolution, animation execution,
// MIME wrapper, authenticated provenance or native durability claim.
}
