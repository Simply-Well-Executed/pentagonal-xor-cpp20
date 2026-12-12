// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_Q_REPLAY_R02.hpp"
namespace PRINTEXAS::Q_CUSTODY_R03 {
namespace E=Q_CUSTODY_R02;
namespace R=Q_REPLAY_R02;
namespace C=E::C;
namespace A=E::A;
namespace D=E::D;
namespace H=A::H;
using U=E::U;
inline constexpr U PROTOCOL=3;
inline constexpr unsigned CAPACITY=32768;
inline constexpr unsigned MAX_ENCODED=24+14400+198*32+32;
inline constexpr bool RELEASE_HOLD=true;
static_assert(MAX_ENCODED<=CAPACITY);
struct RECORD { unsigned char bytes[CAPACITY]{}; unsigned size{}; bool valid=true; };
constexpr void put(RECORD& r,U value) {
    if(!r.valid||r.size>CAPACITY-8){r.valid=false;return;}
    for(unsigned i=0;i<8;++i)r.bytes[r.size++]=static_cast<unsigned char>((value>>(8*i))&255);
}
constexpr bool append(RECORD& r,const unsigned char* bytes,unsigned n) {
    if(!r.valid||!bytes||r.size>CAPACITY||n>CAPACITY-r.size){r.valid=false;return false;}
    for(unsigned i=0;i<n;++i)r.bytes[r.size++]=bytes[i];
    return true;
}
constexpr bool bind(RECORD& r,const A::JOB& j,const E::R::DESCRIPTOR& d) {
    if(!j.payload_bound||j.request.sequence!=d.sequence||j.request.buffer_id!=d.buffer||
       j.request.offset!=d.offset||j.request.bytes!=d.bytes||j.request.lane!=d.lane||
       j.length!=d.length){r.valid=false;return false;}
    return append(r,j.payload_digest.bytes,32);
}
// Envelope: magic, version, R02 length, exact R02, pending digests in FIFO
// order, active digests in lane order, SHA256 of every preceding byte.
// Caller must serialize access; digest identity is not authentication.
constexpr RECORD encode(const A::PRINT_COORDINATOR& Q,U lineage,U revision) {
    RECORD r{};
    const auto inner=E::encode(Q,lineage,revision);
    const auto v=R::decode(inner,lineage,revision);
    if(v.status!=E::R::STATUS::VERIFIED_CHECKPOINT){r.valid=false;return r;}
    put(r,0x33514350ULL);put(r,PROTOCOL);put(r,inner.size);
    if(!append(r,inner.bytes,inner.size))return r;
    for(unsigned i=0;i<v.inner.account.queue.pending;++i){
        A::JOB j{};
        if(!Q.pending_at(i,j)||!bind(r,j,v.inner.pending[i])){r.valid=false;return r;}
    }
    for(unsigned i=0;i<v.inner.occupied;++i){
        A::JOB j{};D::BYTE stage{};
        const auto& d=v.inner.active[i];
        if(!Q.active_at(static_cast<unsigned>(d.lane),j,stage)||stage!=d.stage||
           !bind(r,j,d)){r.valid=false;return r;}
    }
    H::Stream stream;H::Digest seal{};
    if(!stream.update(r.bytes,r.size)||!stream.finish(seal)){r.valid=false;return r;}
    append(r,seal.bytes,32);
    return r;
}
constexpr bool matches(const RECORD& r,const A::PRINT_COORDINATOR& Q,U lineage,U revision){
    if(!r.valid||r.size>CAPACITY)return false;
    const auto expected=encode(Q,lineage,revision);
    if(!expected.valid||r.size!=expected.size)return false;
    unsigned diff=0;
    for(unsigned i=0;i<r.size;++i)diff|=r.bytes[i]^expected.bytes[i];
    return diff==0;
}
// Checkpoint evidence only: no payload bytes, historical receipts, hydration,
// authenticated origin, durable acknowledgement or dispatch authorization.
}
