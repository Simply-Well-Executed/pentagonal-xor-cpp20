// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_QEASER_DRIVER.hpp"
namespace PRINTEXAS::Q_CUSTODY {
namespace A=QEASER_DRIVER;
namespace D=A::D;
using U=D::U;
inline constexpr unsigned CAPACITY=16384;
inline constexpr U PROTOCOL=1;
inline constexpr bool RELEASE_HOLD=true;
struct RECORD { unsigned char bytes[CAPACITY]{}; unsigned size{}; bool valid=true; };
constexpr void put(RECORD& r,U value) {
    if(r.size>CAPACITY-8){r.valid=false;return;}
    for(unsigned i=0;i<8;++i) r.bytes[r.size++]=static_cast<unsigned char>((value>>(8*i))&255);
}
constexpr U digest(const RECORD& r,unsigned n) {
    U h=14695981039346656037ULL;
    for(unsigned i=0;i<n;++i){h^=r.bytes[i];h*=1099511628211ULL;}
    return h;
}
constexpr void job(RECORD& r,const A::JOB& j,unsigned stage) {
    put(r,j.request.sequence);put(r,j.request.buffer_id);
    put(r,j.request.offset);put(r,j.request.bytes);
    put(r,j.request.lane);put(r,j.length);put(r,stage);
    // Route identity is canonical TX PDF; never serialize its pointer.
    if(j.route.stages!=A::P::TX_PDF||j.route.count!=6) r.valid=false;
}
constexpr RECORD encode(const A::PRINT_COORDINATOR& Q,U lineage,U revision) {
    RECORD r{}; const auto a=Q.account();const auto e=Q.endpoint();
    if(!lineage||!revision||!a.conserved()||!D::valid(e)||
       e.device!=D::DEVICE::PARALLEL_CONTROLLER||e.bus!=D::BUS::VIRTUAL){
        r.valid=false;return r;
    }
    put(r,0x31514350ULL);put(r,PROTOCOL);put(r,lineage);put(r,revision);
    put(r,e.identity);put(r,e.generation);
    put(r,a.queue.admitted);put(r,a.queue.transferred);put(r,a.queue.cancelled);
    put(r,a.queue.pending);put(r,a.succeeded);put(r,a.failed);put(r,a.in_flight);
    for(unsigned i=0;i<a.queue.pending;++i){
        A::JOB j{};if(!Q.pending_at(i,j)){r.valid=false;return r;}
        job(r,j,0);
    }
    unsigned occupied=0,flight=0;
    for(unsigned i=0;i<D::LANES;++i){
        A::JOB j{};D::BYTE stage{};
        if(!Q.active_at(i,j,stage))continue;
        if(stage!=1&&stage!=3&&stage!=7&&stage!=15){r.valid=false;return r;}
        if(j.request.lane!=i){r.valid=false;return r;}
        ++occupied;if(stage!=15)++flight;
        job(r,j,stage);
    }
    if(flight!=a.in_flight||occupied>D::LANES){r.valid=false;return r;}
    if(r.valid)put(r,digest(r,r.size));
    return r;
}
// Exact comparison against a freshly encoded live coordinator.
// Not a decoder, recovery image, authenticated record or durable receipt.
constexpr bool matches(const RECORD& observed,const A::PRINT_COORDINATOR& Q,U lineage,U revision){
    const auto expected=encode(Q,lineage,revision);
    if(!observed.valid||!expected.valid||observed.size!=expected.size||
       observed.size>CAPACITY)return false;
    for(unsigned i=0;i<expected.size;++i)if(observed.bytes[i]!=expected.bytes[i])return false;
    return true;
}
constexpr bool fixture(){
    const D::ENDPOINT e{1,1,D::DEVICE::PARALLEL_CONTROLLER,D::BUS::VIRTUAL};
    A::PRINT_COORDINATOR Q(e);
    constexpr char pdf[]="%PDF-1.4\n%%EOF\n";
    constexpr qeaser::receipt receipt{5,15,qeaser::STATUS::PASS};
    if(Q.enqueue(receipt,pdf,15,1,1,0)!=D::STATE::ACCEPTED)return false;
    auto r=encode(Q,1,1);
    if(!matches(r,Q,1,1)||matches(r,Q,1,2)||matches(r,Q,2,1))return false;
    auto bad=r;bad.bytes[0]^=1;
    if(matches(bad,Q,1,1))return false;
    bad=r;--bad.size;if(matches(bad,Q,1,1))return false;
    A::JOB j{};if(Q.transfer(j)!=D::STATE::ACCEPTED||matches(r,Q,1,1))return false;
    return matches(encode(Q,1,2),Q,1,2);
}
static_assert(fixture());
}
// R01 checkpoint witnesses live descriptors and counters only. No payload bytes,
// retired completion details, pipeline watermarks, hydration or crash recovery.
// FNV-1a detects accidental changes only; no cryptographic authentication.
