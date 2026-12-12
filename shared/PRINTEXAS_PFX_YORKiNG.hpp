// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_PFX_YOR_FOLD.hpp"
namespace PRINTEXAS::PFX::YORKiNG {
namespace Y=YOR_FOLD;
namespace F=Y::F;
namespace C=Y::C;
namespace T=C::THEORYMID;
namespace H=F::H;
using STATUS=F::STATUS;
inline constexpr F::U PROTOCOL=1;
inline constexpr bool RELEASE_HOLD=true;
inline constexpr unsigned N_WITNESS[]{0x0049,0x0142,0x0049};
inline constexpr unsigned DEPTH=3;
// Existing CALCI(0,-1) represents multiplication by +i: (-y,x).
// Existing CALCI(0,+1) represents multiplication by -i: (y,-x).
constexpr bool imaginary(Y::XY p,bool inverse,Y::XY& out){
    return Y::axis(p,!inverse,out);
}
namespace CALCULUSlonga {
constexpr bool X_TO_Y(Y::XY p,Y::XY& out){return imaginary(p,false,out);}
constexpr bool Y_TO_X(Y::XY p,Y::XY& out){return imaginary(p,true,out);}
}
// N uses the existing THEORYMID DUTCH sign transform and a separate
// byte-coordinate tri-fold. Three stages retain order even if signs cancel.
constexpr bool dutch3(T::Point p,bool inverse,T::Point& out){
    T::Route route{};
    for(unsigned k=0;k<DEPTH;++k)if(!T::push(route,T::Op::dutch))return false;
    return inverse?T::rx_route(p,route,out):T::tx_route(p,route,out);
}
constexpr unsigned coordinate(unsigned n,unsigned i,bool inverse){
    if(n>F::CAPACITY||i>=n)return F::CAPACITY;
    for(unsigned k=0;k<DEPTH;++k)i=inverse?Y::unfold(n,i):Y::fold(n,i);
    return i;
}
struct RECORD {
    F::U protocol=PROTOCOL;
    F::TAG target{},moss{};
    F::BYTES folded{};
    unsigned char terminal{};
    H::Digest coreao{};
};
constexpr bool word(H::Stream& s,F::U v){
    unsigned char bytes[8]{};
    for(unsigned k=0;k<8;++k)bytes[k]=static_cast<unsigned char>(v>>(8*k));
    return s.update(bytes,8);
}
constexpr bool tag(H::Stream& s,const F::TAG& t){
    return word(s,t.lineage)&&word(s,t.revision)&&word(s,static_cast<F::U>(t.kind))&&
        word(s,t.length)&&s.update(t.digest.bytes,32);
}
// G: domain-separated COREAO commitment to all canonical fields.
// This is a digest witness, not a signature or external attestation.
constexpr bool seal(const RECORD& r,H::Digest& out){
    if(r.protocol!=PROTOCOL||!F::valid(r.target)||!F::valid(r.moss)||
       r.folded.length!=r.target.length)return false;
    H::Stream s;
    if(!word(s,0x31474E494B524F59ULL)||!word(s,r.protocol)||!word(s,DEPTH)||
       !tag(s,r.target)||!tag(s,r.moss))return false;
    for(unsigned cp:N_WITNESS)if(!word(s,cp))return false;
    return word(s,r.folded.length)&&s.update(r.folded.data,r.folded.length)&&
        word(s,r.terminal)&&s.finish(out);
}
constexpr STATUS encode(const F::TAG& target,const F::BYTES& input,
    const F::TAG& moss_tag,const F::BYTES& moss,RECORD& out){
    Y::RECORD base{};
    const auto status=Y::encode(target,input,moss_tag,moss,base);
    if(status!=STATUS::VERIFIED)return status;
    RECORD r{};r.target=target;r.moss=moss_tag;
    r.folded.length=base.folded.length;r.terminal=base.terminal;
    for(unsigned i=0;i<r.folded.length;++i)
        r.folded.data[coordinate(r.folded.length,i,false)]=base.folded.data[i];
    if(!seal(r,r.coreao))return STATUS::INVALID;
    out=r;return STATUS::VERIFIED;
}
constexpr STATUS recover(const RECORD& r,const F::TAG& target,const F::TAG& moss_tag,
    const H::Digest& expected_coreao,const F::BYTES* moss,F::BYTES& out){
    H::Digest actual{};
    if(!seal(r,actual))return STATUS::INVALID;
    if(!H::equal(actual,r.coreao)||!H::equal(actual,expected_coreao)||
       !F::same(r.target,target)||!F::same(r.moss,moss_tag))return STATUS::CONFLICT;
    Y::RECORD base{};base.target=r.target;base.moss=r.moss;
    base.folded.length=r.folded.length;base.terminal=r.terminal;
    for(unsigned i=0;i<r.folded.length;++i)
        base.folded.data[coordinate(r.folded.length,i,true)]=r.folded.data[i];
    return Y::recover(base,target,moss_tag,moss,out);
}
constexpr bool geometry_fixture(){
    Y::XY p{{2,3,true},{5,7,true}},q{},r{};
    if(!CALCULUSlonga::X_TO_Y(p,q)||!C::equal(q.x,C::neg(p.y))||!C::equal(q.y,p.x)||
       !CALCULUSlonga::Y_TO_X(q,r)||!C::equal(p.x,r.x)||!C::equal(p.y,r.y))return false;
    T::Point a{p.x,p.y,{1,3,true}},b{},c{};
    if(!dutch3(a,false,b)||!dutch3(b,true,c)||!T::equal(a,c))return false;
    for(unsigned n=1;n<=99;++n)for(unsigned i=0;i<n;++i)
        if(coordinate(n,i,false)>=n||coordinate(n,coordinate(n,i,false),true)!=i)return false;
    return true;
}
static_assert(geometry_fixture());
constexpr STATUS recovery_admission(const RECORD&){return STATUS::HOLD;}
// YOR plus three additional coordinate folds; rational DUTCH and CALCI
// geometry are separate from the byte codec. No runtime speed or security claim.
}
