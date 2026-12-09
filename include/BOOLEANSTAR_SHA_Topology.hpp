// SPDX-License-Identifier: 0BSD
#pragma once
namespace BOOLEANSTAR::Topology {
template<class W> constexpr W CH(W x,W y,W z) noexcept {return z^(x&(y^z));}
template<class W> constexpr W MAJ(W x,W y,W z) noexcept {return (x&y)|(z&(x|y));}
template<class W> constexpr W rotr(W x,unsigned n) noexcept {
    constexpr unsigned bits=sizeof(W)*8;
    n%=bits;return (x>>n)|(x<<((bits-n)%bits));
}
template<class W> constexpr bool truth() noexcept {
    for(unsigned i=0;i<8;++i){
        W x=(i&4)?~W(0):0,y=(i&2)?~W(0):0,z=(i&1)?~W(0):0;
        if(CH(x,y,z)!=((x&y)^(~x&z))||MAJ(x,y,z)!=((x&y)^(x&z)^(y&z)))return false;
    }
    return true;
}
static_assert(sizeof(unsigned int)==4 && sizeof(unsigned long long)==8);
static_assert(truth<unsigned int>()&&truth<unsigned long long>());
template<class P> constexpr void compress(typename P::Word* h,const unsigned char* block) noexcept {
    using W=typename P::Word;
    W w[16]{};
    for(unsigned i=0;i<16;++i)
        for(unsigned j=0;j<sizeof(W);++j)w[i]=(w[i]<<8)|W(block[i*sizeof(W)+j]);
    W a=h[0],b=h[1],c=h[2],d=h[3],e=h[4],f=h[5],g=h[6],v=h[7];
    for(unsigned i=0;i<P::rounds;++i){
        const unsigned j=i&15u;
        if(i>=16)w[j]=w[j]+P::small0(w[(i-15)&15])+w[(i-7)&15]+P::small1(w[(i-2)&15]);
        W t1=v+P::big1(e)+CH(e,f,g)+P::constant(i)+w[j];
        W t2=P::big0(a)+MAJ(a,b,c);
        v=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;
    }
    h[0]+=a;h[1]+=b;h[2]+=c;h[3]+=d;h[4]+=e;h[5]+=f;h[6]+=g;h[7]+=v;
}
}
