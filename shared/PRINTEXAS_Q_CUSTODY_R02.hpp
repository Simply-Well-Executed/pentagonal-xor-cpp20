// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_Q_REPLAY.hpp"
namespace PRINTEXAS::Q_CUSTODY_R02 {
namespace C=Q_CUSTODY;
namespace R=Q_REPLAY;
namespace A=C::A;
namespace D=C::D;
using U=C::U;
inline constexpr U PROTOCOL=2;
inline constexpr bool RELEASE_HOLD=true;
// R02 envelope: magic, version, R01 byte length, exact R01 bytes,
// 99 watermarks in lane order, then completion triples (lane, bytes, success)
// for active stages 7 and 15 in lane order, then envelope checksum.
constexpr C::RECORD encode(const A::PRINT_COORDINATOR& Q,U lineage,U revision) {
    C::RECORD out{};
    const auto inner=C::encode(Q,lineage,revision);
    const auto v=R::decode(inner,lineage,revision);
    if(v.status!=R::STATUS::VERIFIED_CHECKPOINT){out.valid=false;return out;}
    C::put(out,0x32514350ULL);C::put(out,PROTOCOL);C::put(out,inner.size);
    for(unsigned i=0;i<inner.size;++i)out.bytes[out.size++]=inner.bytes[i];
    U marks[D::LANES]{};
    for(unsigned i=0;i<D::LANES;++i){
        if(!Q.watermark_at(i,marks[i])){out.valid=false;return out;}
        C::put(out,marks[i]);
    }
    unsigned retired_ok=0,retired_bad=0;
    for(unsigned i=0;i<v.occupied;++i){
        const auto j=v.active[i];
        if(marks[j.lane]!=j.sequence){out.valid=false;return out;}
        if(j.stage!=7&&j.stage!=15)continue;
        D::COMPLETION c{};
        if(!Q.completion_at(static_cast<unsigned>(j.lane),c)||
           !D::same(c.endpoint,Q.endpoint())||c.lane!=j.lane||
           c.sequence!=j.sequence||c.buffer_id!=j.buffer||
           c.bytes>j.bytes||(c.success&&c.bytes!=j.bytes)){
            out.valid=false;return out;
        }
        C::put(out,j.lane);C::put(out,c.bytes);C::put(out,c.success?1:0);
        if(j.stage==15){if(c.success)++retired_ok;else ++retired_bad;}
    }
    if(retired_ok>v.account.succeeded||retired_bad>v.account.failed)out.valid=false;
    if(out.valid)C::put(out,C::digest(out,out.size));
    return out;
}
static_assert(24+112+198*56+99*8+99*24+8<=C::CAPACITY);
// No hydration or durable acknowledgement. Payload identity and historical
// receipts after recycle require a separate qualified custody contract.
}
