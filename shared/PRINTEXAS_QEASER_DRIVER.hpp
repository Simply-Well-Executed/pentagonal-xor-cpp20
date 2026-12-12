// SPDX-License-Identifier: 0BSD
#pragma once
#include "QEASER.hpp"
#include "PRINTEXAS_PDF_ROUTING.hpp"
#include "../DIRVE_PRIME.hpp"
namespace PRINTEXAS::QEASER_DRIVER {
namespace D=::DIRVE_PRIME;
namespace P=PDF_ROUTING;
inline constexpr bool RELEASE_HOLD=true;
struct JOB {
    D::REQUEST request{};
    P::ROUTE route{};
    unsigned long length{};
};
constexpr bool prepare(const qeaser::receipt& receipt,const char* pdf,
    unsigned long capacity,D::ENDPOINT endpoint,D::U sequence,D::U buffer_id,
    unsigned lane,JOB& out) {
    if(receipt.status!=qeaser::STATUS::PASS || receipt.completed!=5 ||
       !pdf || receipt.bytes<15 || receipt.bytes>capacity ||
       !D::valid(endpoint) || endpoint.device!=D::DEVICE::PARALLEL_CONTROLLER ||
       endpoint.bus!=D::BUS::VIRTUAL || !sequence || !buffer_id || lane>=D::LANES)
        return false;
    constexpr char head[]="%PDF-1.4\n",tail[]="%%EOF\n";
    for(unsigned i=0;i<9;++i) if(pdf[i]!=head[i]) return false;
    for(unsigned i=0;i<6;++i) if(pdf[receipt.bytes-6+i]!=tail[i]) return false;
    const auto route=P::SELECT(P::DIRECTION::TX,P::FORMAT::PDF);
    if(route.count!=6 || route.stages[0]!=P::STAGE::INTERPRET) return false;
    out={{endpoint,sequence,buffer_id,0,receipt.bytes,lane},route,receipt.bytes};
    return true;
}
// The driver tracks descriptors only; neither submit nor dispatch prints bytes.
// Caller retains exclusive buffer custody until retirement.
constexpr D::STATE submit(D::PIPELINE& pipe,const JOB& job) {
    if(!job.length || job.request.bytes!=job.length) return D::STATE::INVALID;
    return pipe.submit(job.request);
}
constexpr bool network_witness(const JOB& job,const char* pdf,unsigned long capacity) {
    if(!pdf || !job.length || job.length>capacity || job.request.bytes!=job.length ||
       !job.request.sequence) return false;
    for(unsigned long i=0;i<job.length;++i)
        if(!D::byte_witness(static_cast<unsigned char>(pdf[i]),65,job.request.sequence)) return false;
    return true;
}
}
