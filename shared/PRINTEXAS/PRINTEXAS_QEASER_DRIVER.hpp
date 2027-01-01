// SPDX-License-Identifier: 0BSD
#pragma once
#include "../QEASER.hpp"
#include "PRINTEXAS_PDF_ROUTING.hpp"
#include "../../DIRVE_PRIME.hpp"
#include "../../include/JSTAR_Independent_SHA256.hpp"
namespace PRINTEXAS::QEASER_DRIVER {
namespace D=::DIRVE_PRIME;
namespace P=PDF_ROUTING;
namespace H=::JSTAR::IndependentSHA256;
inline constexpr bool RELEASE_HOLD=true;
struct JOB {
    D::REQUEST request{};
    P::ROUTE route{};
    unsigned long length{};
    H::Digest payload_digest{};
    bool payload_bound=false;
};
// Hash exact bytes, including embedded NULs, without pointer reinterpretation.
constexpr bool payload_hash(const char* pdf,unsigned long length,H::Digest& out) {
    if(!pdf || !length) return false;
    H::Stream stream;
    unsigned long offset=0;
    while(offset<length){
        H::Byte block[64]{};
        const unsigned long remaining=length-offset;
        const unsigned n=remaining<64?static_cast<unsigned>(remaining):64;
        for(unsigned i=0;i<n;++i)block[i]=static_cast<H::Byte>(pdf[offset+i]);
        if(!stream.update(block,n))return false;
        offset+=n;
    }
    return stream.finish(out);
}
constexpr bool payload_matches(const JOB& job,const char* pdf,unsigned long capacity) {
    H::Digest digest{};
    return job.payload_bound && job.length<=capacity &&
        payload_hash(pdf,job.length,digest)&&H::equal(digest,job.payload_digest);
}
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
    const unsigned long Q=receipt.bytes-6; // queue admission boundary
    for(unsigned i=0;i<6;++i) if(pdf[Q+i]!=tail[i]) return false;
    const auto route=P::SELECT(P::DIRECTION::TX,P::FORMAT::PDF);
    if(route.count!=6 || route.stages[0]!=P::STAGE::INTERPRET) return false;
    H::Digest digest{};
    if(!payload_hash(pdf,receipt.bytes,digest))return false;
    out={{endpoint,sequence,buffer_id,0,receipt.bytes,lane},route,receipt.bytes,digest,true};
    return true;
}
// The driver tracks descriptors only; neither submit nor dispatch prints bytes.
// Caller retains exclusive buffer custody until retirement.
constexpr D::STATE submit(D::PIPELINE& pipe,const JOB& job) {
    if(!job.payload_bound || !job.length || job.request.bytes!=job.length) return D::STATE::INVALID;
    return pipe.submit(job.request);
}
// Bounded FIFO of validated virtual print descriptors; no owned PDF bytes.
// Single caller serializes access and retains buffers through pipeline retirement.
struct Q_ACCOUNT {
    D::U admitted{}, transferred{}, cancelled{};
    unsigned pending{};
    constexpr bool conserved() const noexcept {
        return transferred<=admitted && cancelled<=admitted-transferred &&
            pending==admitted-transferred-cancelled && pending<=D::LANES;
    }
};
class PRINT_QUEUE {
    JOB jobs_[D::LANES]{};
    unsigned head_{}, count_{};
    D::U admitted_{}, transferred_{}, cancelled_{};
public:
    constexpr unsigned pending() const noexcept { return count_; }
    constexpr bool pending_at(unsigned ordinal,JOB& out) const noexcept {
        if(ordinal>=count_) return false;
        out=jobs_[(head_+ordinal)%D::LANES];
        return true;
    }
    constexpr Q_ACCOUNT account() const noexcept {
        return {admitted_,transferred_,cancelled_,count_};
    }
    constexpr D::STATE enqueue(const qeaser::receipt& receipt,const char* pdf,
        unsigned long capacity,D::ENDPOINT endpoint,D::U sequence,D::U buffer_id,
        unsigned lane) {
        JOB Q{};
        if(!prepare(receipt,pdf,capacity,endpoint,sequence,buffer_id,lane,Q))
            return D::STATE::INVALID;
        if(!account().conserved() || admitted_==~D::U(0)) return D::STATE::HOLD;
        if(count_==D::LANES) return D::STATE::BUSY;
        for(unsigned i=0;i<count_;++i) {
            const auto& prior=jobs_[(head_+i)%D::LANES].request;
            if(prior.buffer_id==buffer_id ||
               (D::same(prior.endpoint,endpoint)&&prior.lane==lane&&prior.sequence>=sequence))
                return D::STATE::CONTRADICTED;
        }
        jobs_[(head_+count_)%D::LANES]=Q;
        ++count_; ++admitted_;
        return D::STATE::ACCEPTED;
    }
    // Explicit cancellation of a pending head only. Never cancel a transferred
    // descriptor or imply that a physical print operation has been stopped.
    // Caller retains the returned descriptor as the cancellation receipt.
    constexpr D::STATE cancel_head(D::ENDPOINT endpoint,D::U sequence,
        D::U buffer_id,unsigned lane,bool authorized,JOB& out) {
        if(!authorized || !count_ || !account().conserved()) return D::STATE::HOLD;
        if(!D::valid(endpoint)||!sequence||!buffer_id||lane>=D::LANES)
            return D::STATE::INVALID;
        const auto& Q=jobs_[head_];
        const auto& r=Q.request;
        if(!D::same(r.endpoint,endpoint)||r.sequence!=sequence||
           r.buffer_id!=buffer_id||r.lane!=lane)
            return D::STATE::CONTRADICTED;
        out=Q;
        jobs_[head_]={};
        head_=(head_+1)%D::LANES;
        --count_; ++cancelled_;
        return D::STATE::COMPLETE;
    }
    // Transfer only when the pipeline accepts; preserve FIFO on BUSY/HOLD.
    constexpr D::STATE transfer(D::PIPELINE& pipe,JOB& out) {
        if(!count_ || !account().conserved()) return D::STATE::HOLD;
        const auto& Q=jobs_[head_];
        const auto result=submit(pipe,Q);
        if(result!=D::STATE::ACCEPTED) return result;
        out=Q;
        jobs_[head_]={};
        head_=(head_+1)%D::LANES;
        --count_; ++transferred_;
        return result;
    }
};
// Exclusive in-memory coordinator; callers serialize access.
// Retirement counts descriptor outcomes, not physical print receipts.
struct PIPE_ACCOUNT {
    Q_ACCOUNT queue{};
    D::U succeeded{}, failed{};
    unsigned in_flight{};
    constexpr bool conserved() const noexcept {
        return queue.conserved() && succeeded<=queue.transferred &&
            failed<=queue.transferred-succeeded &&
            in_flight==queue.transferred-succeeded-failed &&
            in_flight<=D::LANES;
    }
};
class PRINT_COORDINATOR {
    D::ENDPOINT endpoint_;
    D::PIPELINE pipe_;
    PRINT_QUEUE Q_{};
    JOB active_[D::LANES]{};
    unsigned in_flight_{};
    D::U succeeded_{}, failed_{};
public:
    constexpr explicit PRINT_COORDINATOR(D::ENDPOINT endpoint)
        :endpoint_(endpoint),pipe_(endpoint) {}
    PRINT_COORDINATOR(const PRINT_COORDINATOR&)=delete;
    PRINT_COORDINATOR& operator=(const PRINT_COORDINATOR&)=delete;
    constexpr D::ENDPOINT endpoint() const noexcept { return endpoint_; }
    constexpr bool pending_at(unsigned ordinal,JOB& out) const noexcept {
        return Q_.pending_at(ordinal,out);
    }
    constexpr bool active_at(unsigned lane,JOB& out,D::BYTE& stage) const noexcept {
        if(lane>=D::LANES || !active_[lane].length) return false;
        out=active_[lane]; stage=pipe_.status(lane); return true;
    }
    constexpr bool watermark_at(unsigned lane,D::U& out) const noexcept {
        return pipe_.watermark_at(lane,out);
    }
    constexpr bool completion_at(unsigned lane,D::COMPLETION& out) const noexcept {
        return pipe_.completion_at(lane,out);
    }
    constexpr PIPE_ACCOUNT account() const noexcept {
        return {Q_.account(),succeeded_,failed_,in_flight_};
    }
    constexpr D::STATE enqueue(const qeaser::receipt& receipt,const char* pdf,
        unsigned long capacity,D::U sequence,D::U buffer_id,unsigned lane) {
        if(!account().conserved()) return D::STATE::HOLD;
        for(unsigned i=0;i<D::LANES;++i)
            if(active_[i].length && active_[i].request.buffer_id==buffer_id)
                return D::STATE::CONTRADICTED;
        return Q_.enqueue(receipt,pdf,capacity,endpoint_,sequence,buffer_id,lane);
    }
    constexpr D::STATE transfer(JOB& out) {
        if(!account().conserved()) return D::STATE::HOLD;
        JOB next{};
        const auto result=Q_.transfer(pipe_,next);
        if(result!=D::STATE::ACCEPTED) return result;
        active_[next.request.lane]=next;
        ++in_flight_; out=next;
        return result;
    }
    constexpr D::STATE cancel_head(D::U sequence,D::U buffer_id,
        unsigned lane,bool authorized,JOB& out) {
        if(!account().conserved()) return D::STATE::HOLD;
        return Q_.cancel_head(endpoint_,sequence,buffer_id,lane,authorized,out);
    }
    constexpr D::STATE dispatch(unsigned lane,D::U sequence) {
        if(!account().conserved()) return D::STATE::HOLD;
        return pipe_.dispatch(lane,sequence);
    }
    constexpr D::STATE observe(D::COMPLETION completion) {
        if(!account().conserved()) return D::STATE::HOLD;
        return pipe_.observe(completion);
    }
    constexpr D::STATE retire(unsigned lane,D::U sequence,D::COMPLETION& out) {
        if(!account().conserved()) return D::STATE::HOLD;
        if(lane>=D::LANES || !sequence) return D::STATE::INVALID;
        if(!active_[lane].length) return D::STATE::HOLD;
        D::COMPLETION receipt{};
        const auto result=pipe_.retire(lane,sequence,receipt);
        if(result!=D::STATE::COMPLETE) return result;
        if(receipt.success) ++succeeded_; else ++failed_;
        --in_flight_;
        // Retain buffer identity until explicit recycle.
        out=receipt;
        return result;
    }
    constexpr D::STATE recycle(unsigned lane,D::U sequence) {
        if(!account().conserved()) return D::STATE::HOLD;
        const auto result=pipe_.recycle(lane,sequence);
        if(result==D::STATE::ACCEPTED) active_[lane]={};
        return result;
    }
};
constexpr bool queue_fixture() {
    constexpr char pdf[]="%PDF-1.4\n%%EOF\n";
    constexpr qeaser::receipt receipt{5,15,qeaser::STATUS::PASS};
    const D::ENDPOINT endpoint{1,1,D::DEVICE::PARALLEL_CONTROLLER,D::BUS::VIRTUAL};
    D::PIPELINE pipe(endpoint);
    PRINT_QUEUE Q{};
    JOB job{};
    if(Q.transfer(pipe,job)!=D::STATE::HOLD) return false;
    if(Q.enqueue(receipt,pdf,15,endpoint,1,1,0)!=D::STATE::ACCEPTED ||
       Q.enqueue(receipt,pdf,15,endpoint,2,2,0)!=D::STATE::ACCEPTED ||
       Q.enqueue(receipt,pdf,15,endpoint,3,2,0)!=D::STATE::CONTRADICTED ||
       Q.enqueue(receipt,"%PDF-1.4\n%%EOX\n",15,endpoint,3,3,0)!=D::STATE::INVALID ||
       Q.pending()!=2) return false;
    if(Q.transfer(pipe,job)!=D::STATE::ACCEPTED || job.request.sequence!=1 ||
       Q.transfer(pipe,job)!=D::STATE::BUSY || Q.pending()!=1) return false;
    D::COMPLETION done{endpoint,1,1,15,0,true}, retired{};
    if(pipe.dispatch(0,1)!=D::STATE::ACCEPTED ||
       pipe.observe(done)!=D::STATE::ACCEPTED ||
       pipe.retire(0,1,retired)!=D::STATE::COMPLETE ||
       pipe.recycle(0,1)!=D::STATE::ACCEPTED) return false;
    return Q.transfer(pipe,job)==D::STATE::ACCEPTED &&
        job.request.sequence==2 && Q.pending()==0;
}
static_assert(queue_fixture());
constexpr bool network_witness(const JOB& job,const char* pdf,unsigned long capacity) {
    if(!pdf || !job.length || job.length>capacity || job.request.bytes!=job.length ||
       !job.request.sequence || !payload_matches(job,pdf,capacity)) return false;
    for(unsigned long i=0;i<job.length;++i)
        if(!D::byte_witness(static_cast<unsigned char>(pdf[i]),65,job.request.sequence)) return false;
    return true;
}
}
