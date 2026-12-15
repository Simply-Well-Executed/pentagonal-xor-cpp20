// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PAGEFILE.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE {
enum class PRESENCE {MISSING,PRESENT,UNREADABLE};
struct OBSERVED {PRESENCE state=PRESENCE::MISSING;WIRE wire{};};
enum class RECOVERY {HOLD,RECONCILE,CONTENT_VERIFIED,CONTRADICTED};
constexpr RECOVERY recover(const RECORD& expected,const OBSERVED& intent,
 const OBSERVED& commit,const F::FRAME* data,U cap) noexcept {
 if(expected.kind!=KIND::INTENT||!valid_record(expected)||
 !W::within(expected.page.offset,W::PAGE_BYTES,cap))return RECOVERY::CONTRADICTED;
 if(intent.state==PRESENCE::UNREADABLE||commit.state==PRESENCE::UNREADABLE)return RECOVERY::HOLD;
 if(intent.state==PRESENCE::MISSING)return commit.state==PRESENCE::MISSING?RECOVERY::HOLD:RECOVERY::CONTRADICTED;
 RECORD a{},b{};
 if(intent.state!=PRESENCE::PRESENT||!decode(intent.wire,a)||
 a.kind!=KIND::INTENT||!matches(a,expected))return RECOVERY::CONTRADICTED;
 if(commit.state==PRESENCE::MISSING)return RECOVERY::RECONCILE;
 if(commit.state!=PRESENCE::PRESENT||!decode(commit.wire,b)||
 b.kind!=KIND::COMMIT||!matches(a,b))return RECOVERY::CONTRADICTED;
 if(!data)return RECOVERY::HOLD;
 F::VALUE v{};
 if(data->size!=a.page.extent||F::decode(data->bytes,data->size,
 {a.page.key.datum,a.page.key.revision},&a.page.seal,v)!=STATUS::READY)return RECOVERY::CONTRADICTED;
 return RECOVERY::CONTENT_VERIFIED;
}
constexpr U verified_prefix(const RECORD* e,const OBSERVED* i,const OBSERVED* c,
 const F::FRAME* data,U count,U cap) noexcept {
 if(!e||!i||!c||!data)return 0;
 U n=0;
 for(;n<count;++n){
  if(n&&(e[n-1].sequence==~U(0)||e[n].sequence!=e[n-1].sequence+1))break;
  if(recover(e[n],i[n],c[n],data+n,cap)!=RECOVERY::CONTENT_VERIFIED)break;
 }
 return n;
}
inline constexpr bool AUTO_RETRY=false,EVICTION_AUTHORIZED=false;
}
