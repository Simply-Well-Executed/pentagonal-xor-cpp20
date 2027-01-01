// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_Q_CUSTODY_R03.hpp"
namespace PRINTEXAS::Q_REPLAY_R03 {
namespace E=Q_CUSTODY_R03;
namespace R=E::R;
namespace H=E::H;
namespace D=E::D;
using U=E::U;
using STATUS=E::E::R::STATUS;
struct VIEW {
    R::VIEW inner{};
    H::Digest pending[D::LANES]{},active[D::LANES]{};
    STATUS status=STATUS::INVALID;
};
constexpr U word(const E::RECORD& r,unsigned offset) {
    U v=0;
    for(unsigned i=0;i<8;++i)v|=U(r.bytes[offset+i])<<(8*i);
    return v;
}
constexpr VIEW decode(const E::RECORD& r,U lineage,U revision) {
    VIEW v{};
    constexpr unsigned minimum=24+936+32;
    if(!r.valid||r.size<minimum||r.size>E::MAX_ENCODED||r.size%8)return v;
    const unsigned end=r.size-32;
    H::Stream stream;H::Digest expected{},observed{};
    if(!stream.update(r.bytes,end)||!stream.finish(expected))return v;
    for(unsigned i=0;i<32;++i)observed.bytes[i]=r.bytes[end+i];
    if(!H::equal(expected,observed))return v;
    if(word(r,0)!=0x33514350ULL||word(r,8)!=E::PROTOCOL)return v;
    const U n=word(r,16);
    if(n<936||n>14400||n%8||n>end-24)return v;
    E::C::RECORD inner{};
    inner.size=static_cast<unsigned>(n);
    unsigned pos=24;
    for(unsigned i=0;i<inner.size;++i)inner.bytes[i]=r.bytes[pos++];
    v.inner=R::decode(inner,lineage,revision);
    if(v.inner.status!=STATUS::VERIFIED_CHECKPOINT)return v;
    const unsigned pending=v.inner.inner.account.queue.pending;
    const unsigned active=v.inner.inner.occupied;
    if(pending>D::LANES||active>D::LANES||end-pos!=(pending+active)*32)return v;
    for(unsigned i=0;i<pending;++i)
        for(unsigned j=0;j<32;++j)v.pending[i].bytes[j]=r.bytes[pos++];
    for(unsigned i=0;i<active;++i)
        for(unsigned j=0;j<32;++j)v.active[i].bytes[j]=r.bytes[pos++];
    if(pos!=end)return v;
    v.status=STATUS::VERIFIED_CHECKPOINT;
    return v;
}
// Compare caller-supplied bytes against a decoded descriptor, not an arbitrary
// buffer identity. Active index is canonical occupied-lane ordinal.
constexpr bool payload_matches(const VIEW& v,bool active,unsigned ordinal,
    const char* pdf,unsigned long length) {
    if(v.status!=STATUS::VERIFIED_CHECKPOINT||!pdf)return false;
    const unsigned count=active?v.inner.inner.occupied:v.inner.inner.account.queue.pending;
    if(ordinal>=count||ordinal>=D::LANES)return false;
    const auto& d=active?v.inner.inner.active[ordinal]:v.inner.inner.pending[ordinal];
    if(length!=d.length)return false;
    H::Digest actual{};
    return E::A::payload_hash(pdf,length,actual)&&
        H::equal(actual,active?v.active[ordinal]:v.pending[ordinal]);
}
// Unkeyed digests and verified structure do not establish trustworthy origin,
// durable storage, complete payload availability or permission to redispatch.
constexpr STATUS recovery_admission(const VIEW&) {return STATUS::HOLD;}
inline constexpr bool RELEASE_HOLD=true;
}
