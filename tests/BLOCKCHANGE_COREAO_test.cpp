// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_COREAO.hpp"
namespace C=GLONASS::BLOCKCHANGE;
namespace P=C::PAGEFILE;
namespace S=P::PERSISTENCE;
namespace R=S::COREAO;
namespace D=R::D;
int main(){
 static P::BATCH_SCAN scan{};
 P::OBSERVED missing{};
 scan.observe(1,missing,missing,nullptr);
 S::OBSERVATION o{};
 o.receipt={{1,2,{3,4},1},0,0,0,P::SCAN::RECONCILE};
 if(!P::ACCOUNTING::derive(scan,false,o.ledger))return 1;
 S::CUSTODY::BINDING b{{7,8,2,9},1,2,11,12};
 D::T::WITNESS w[7]{};for(auto& x:w)x={true,true};
 D::RECORD d{};d.ledger=21;d.sequence=1;d.actor=22;d.custodian=23;
 d.tool=24;d.tool_revision=1;d.clock_resolution_fs=1;
 d.clock_uncertainty_fs=2;d.clock_calibration=25;
 if(S::CUSTODY::prepare(o,b,d,w,D::T::FOLD::XX)!=D::STATUS::INTEGRITY_READY)return 2;
 const auto seal=d.seal;
 auto r=R::review(o,scan,false,b,d,nullptr,&seal,w,D::T::FOLD::XX);
 if(r.state!=C::STATUS::HOLD||!r.accounting||!r.custody)return 3;
 r=R::review(o,scan,false,b,d,nullptr,nullptr,w,D::T::FOLD::XX);
 if(r.state!=C::STATUS::HOLD||!r.accounting||r.custody)return 4;
 // Same conserved total, different classification: source scan wins.
 o.ledger.account.quarentines=0;o.ledger.account.quagmires=1;
 r=R::review(o,scan,false,b,d,nullptr,&seal,w,D::T::FOLD::XX);
 if(r.state!=C::STATUS::CONTRADICTED||r.accounting)return 5;
 return R::RELEASE_HOLD?0:6;
}
