// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_PFX_IPB.hpp"
#include "../../include/SUPERMATHALONGA.hpp"
namespace PRINTEXAS::PFX::YOR_FOLD {
namespace F=IPB;
namespace C=::BOOLEANSTAR::CALCI;
namespace S=C::SUPERMATHALONGA;
using STATUS=F::STATUS;
inline constexpr bool RELEASE_HOLD=true;
inline constexpr unsigned TERMINAL[]{0x0049,0x0142,0x0049};
inline constexpr F::U PROTOCOL=1;
struct XY { C::Q x{},y{}; };
constexpr bool axis(XY p,bool inverse,XY& out){
    if(!C::valid(p.x)||!C::valid(p.y))return false;
    const auto m=S::CALCI(S::ZERO,inverse?C::neg(S::ONE):S::ONE);
    XY q{C::add(C::mul(m.A1,p.x),C::mul(m.B1,p.y)),
         C::add(C::mul(m.A2,p.x),C::mul(m.B2,p.y))};
    if(!C::valid(q.x)||!C::valid(q.y))return false;
    out=q;return true;
}
// Pure unsigned axis exchange is CALCULA(0,1), not CALCI(0,1).
constexpr bool swap(XY p,XY& out){
    XY q{};
    if(!axis(p,false,q))return false;
    q.y=C::neg(q.y);
    if(!C::valid(q.y))return false;
    out=q;return true;
}
constexpr unsigned left_count(unsigned n){return n/3+(n%3!=0?1u:0u);}
constexpr unsigned fold(unsigned n,unsigned i){
    if(n>F::CAPACITY||i>=n)return F::CAPACITY;
    return i%3==0?i/3:left_count(n)+2*(i/3)+(i%3-1);
}
constexpr unsigned unfold(unsigned n,unsigned j){
    if(n>F::CAPACITY||j>=n)return F::CAPACITY;
    if(j<left_count(n))return 3*j;
    const unsigned k=j-left_count(n);
    return 3*(k/2)+1+k%2;
}
struct RECORD {
    F::U protocol=PROTOCOL;
    F::TAG target{},moss{};
    F::BYTES folded{};
    unsigned char terminal{};
};
constexpr STATUS encode(const F::TAG& target,const F::BYTES& input,
    const F::TAG& moss_tag,const F::BYTES& moss,RECORD& out){
    if(!F::matches(target,input)||!F::matches(moss_tag,moss))return STATUS::CONFLICT;
    if(target.lineage!=moss_tag.lineage||target.kind!=moss_tag.kind||
       target.length!=moss_tag.length)return STATUS::INVALID;
    RECORD r{};r.target=target;r.moss=moss_tag;r.folded.length=input.length;
    unsigned char c=0;
    for(unsigned i=0;i<input.length;++i){
        c^=moss.data[i];
        r.folded.data[fold(input.length,i)]=input.data[i]^c;
    }
    r.terminal=c;out=r;return STATUS::VERIFIED;
}
constexpr STATUS recover(const RECORD& r,const F::TAG& target,const F::TAG& moss_tag,
    const F::BYTES* moss,F::BYTES& out){
    if(r.protocol!=PROTOCOL||!F::valid(target)||!F::valid(moss_tag)||
       r.folded.length!=target.length||target.length!=moss_tag.length||
       target.lineage!=moss_tag.lineage||target.kind!=moss_tag.kind)return STATUS::INVALID;
    if(!F::same(r.target,target)||!F::same(r.moss,moss_tag))return STATUS::CONFLICT;
    if(!moss)return STATUS::HOLD;
    if(!F::matches(moss_tag,*moss))return STATUS::CONFLICT;
    F::BYTES result{};result.length=target.length;
    unsigned char c=r.terminal;
    for(unsigned k=result.length;k;--k){
        const unsigned i=k-1;
        result.data[i]=r.folded.data[fold(result.length,i)]^c;
        c^=moss->data[i];
    }
    if(c||!F::matches(target,result))return STATUS::CONFLICT;
    out=result;return STATUS::VERIFIED;
}
constexpr bool fixture(){
    XY p{{2,3,true},{5,7,true}},q{},r{};
    if(!axis(p,false,q)||!axis(q,true,r)||!C::equal(p.x,r.x)||!C::equal(p.y,r.y))return false;
    if(!swap(p,q)||!swap(q,r)||!C::equal(p.x,r.x)||!C::equal(p.y,r.y))return false;
    for(unsigned n=1;n<=33;++n)
        for(unsigned i=0;i<n;++i)
            if(fold(n,i)>=n||unfold(n,fold(n,i))!=i)return false;
    F::BYTES a{},m{},back{};a.length=m.length=5;
    for(unsigned i=0;i<5;++i){a.data[i]=static_cast<unsigned char>(i*31);m.data[i]=static_cast<unsigned char>(i+9);}
    F::TAG t{},mt{};
    if(!F::identify(1,2,F::KIND::P,a,t)||!F::identify(1,1,F::KIND::P,m,mt))return false;
    RECORD w{};
    if(encode(t,a,mt,m,w)!=STATUS::VERIFIED||recover(w,t,mt,&m,back)!=STATUS::VERIFIED)return false;
    for(unsigned i=0;i<5;++i)if(a.data[i]!=back.data[i])return false;
    w.terminal^=1;
    return recover(w,t,mt,&m,back)==STATUS::CONFLICT;
}
static_assert(fixture());
constexpr STATUS recovery_admission(const RECORD&){return STATUS::HOLD;}
// Separate candidate protocol: no mutation of IPB/COREAO wire.
// CALCI axis exchange is rational geometry, not the byte permutation itself.
// MOSS transform is not encryption, authentication or proven compression.
}
