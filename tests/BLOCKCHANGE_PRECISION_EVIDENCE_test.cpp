// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_PRECISION_EVIDENCE.hpp"
namespace P=GLONASS::BLOCKCHANGE::PRECISION;
int main(){
 P::CONTEXT c{};
 c.commit.bytes[0]=1;c.tree.bytes[0]=2;
 c.configuration.bytes[0]=3;c.protocol.bytes[0]=4;
 P::H::Digest binary{},log{};binary.bytes[0]=5;log.bytes[0]=6;
 const P::SLOT slots[]={{1,1,binary},{1,2,binary},{2,1,binary},{2,2,binary},{3,1,binary}};
 P::RECEIPT r[]={{c,slots[0],log,true,0},{c,slots[1],log,true,1},
 {c,slots[2],{},true,0},{c,slots[3],log,true,0}};
 r[3].context.commit.bytes[0]=9;
 P::ACCOUNT a{};
 if(!P::reconcile(c,slots,r,4,a)||!a.conserved()||a.planned!=5||
 a.passed!=1||a.failed!=1||a.missing!=1||a.invalid!=1||a.not_run!=1)return 1;
 r[3]=r[0];
 if(P::reconcile(c,slots,r,4,a)||a.planned!=5||a.passed!=1)return 2;
 r[3]={c,slots[3],log,true,0};r[3].slot.executable.bytes[0]=8;
 if(P::assess(c,slots[3],r+3)!=P::RESULT::INVALID)return 3;
 r[3]={c,slots[3],{},false,0};
 if(P::assess(c,slots[3],r+3)!=P::RESULT::NOT_RUN)return 4;
 return P::RELEASE_HOLD?0:5;
}
