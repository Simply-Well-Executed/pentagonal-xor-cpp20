// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_Q_CUSTODY_R02.hpp"
namespace PRINTEXAS::Q_REPLAY_R02 {
namespace E=Q_CUSTODY_R02;
namespace C=E::C;
namespace R=E::R;
namespace D=E::D;
using U=E::U;
struct COMPLETION_VIEW { U bytes{}; bool present{},success{}; };
struct VIEW {
    R::VIEW inner{};
    U watermark[D::LANES]{};
    COMPLETION_VIEW completion[D::LANES]{};
    R::STATUS status=R::STATUS::INVALID;
};
constexpr VIEW decode(const C::RECORD& record,U lineage,U revision) {
    VIEW v{};
    constexpr unsigned minimum=24+112+D::LANES*8+8;
    constexpr unsigned maximum=24+112+2*D::LANES*56+D::LANES*32+8;
    if(!record.valid||record.size<minimum||record.size>maximum||record.size%8)
        return v;
    R::READER seal{record,record.size-8,record.size};
    if(seal.get()!=C::digest(record,record.size-8))return v;
    R::READER q{record,0,record.size-8};
    if(q.get()!=0x32514350ULL||q.get()!=E::PROTOCOL)return v;
    const U n=q.get();
    if(n<112||n>112+2*D::LANES*56||n%8||
       n>q.end-q.pos-D::LANES*8)return v;
    C::RECORD inner{};
    inner.size=static_cast<unsigned>(n);
    for(unsigned i=0;i<inner.size;++i)inner.bytes[i]=record.bytes[q.pos++];
    v.inner=R::decode(inner,lineage,revision);
    if(v.inner.status!=R::STATUS::VERIFIED_CHECKPOINT)return v;
    unsigned marked=0;
    for(unsigned i=0;i<D::LANES;++i){
        v.watermark[i]=q.get();
        if(v.watermark[i])++marked;
    }
    if(!q.valid||marked>v.inner.account.queue.transferred)return v;
    unsigned retired_ok=0,retired_bad=0;
    for(unsigned i=0;i<v.inner.occupied;++i){
        const auto j=v.inner.active[i];
        if(v.watermark[j.lane]!=j.sequence)return v;
        if(j.stage!=7&&j.stage!=15)continue;
        const U lane=q.get(),bytes=q.get(),success=q.get();
        if(!q.valid||lane!=j.lane||bytes>j.bytes||success>1||
           (success&&bytes!=j.bytes))return v;
        v.completion[lane]={bytes,true,success==1};
        if(j.stage==15){if(success)++retired_ok;else ++retired_bad;}
    }
    if(!q.valid||q.pos!=q.end||retired_ok>v.inner.account.succeeded||
       retired_bad>v.inner.account.failed)return v;
    v.status=R::STATUS::VERIFIED_CHECKPOINT;
    return v;
}
// Stale pending sequences remain evidence; they do not authorize dispatch.
constexpr R::STATUS recovery_admission(const VIEW&) {return R::STATUS::HOLD;}
inline constexpr bool RELEASE_HOLD=true;
}
