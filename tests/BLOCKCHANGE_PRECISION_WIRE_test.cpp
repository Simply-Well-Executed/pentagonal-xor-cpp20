// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_PRECISION_WIRE.hpp"
namespace P=GLONASS::BLOCKCHANGE::PRECISION;
namespace W=P::WIRE;
int main(){
 P::RECEIPT r{};
 r.context.commit.bytes[0]=1;r.context.tree.bytes[0]=2;
 r.context.configuration.bytes[0]=3;r.context.protocol.bytes[0]=4;
 r.slot.target=1;r.slot.pass=2;r.slot.executable.bytes[0]=5;
 r.executed=true;r.log.bytes[0]=6;
 W::FRAME f{},back{};P::RECEIPT decoded{};
 if(!W::encode(r,f)||!W::decode(f,decoded)||!W::encode(decoded,back))return 1;
 for(P::U j=0;j<W::SIZE;++j)if(f.bytes[j]!=back.bytes[j])return 2;
 for(P::U j=0;j<W::SIZE;++j){
  auto bad=f;bad.bytes[j]^=1;
  if(W::decode(bad,decoded))return 3;
 }
 if(P::assess(r.context,r.slot,&decoded)!=P::RESULT::PASS)return 4;
 r.log={};if(!W::encode(r,f)||!W::decode(f,decoded)||
 P::assess(r.context,r.slot,&decoded)!=P::RESULT::MISSING_EVIDENCE)return 5;
 r.exit_code=0x100000000ULL;if(W::encode(r,f))return 6;
 return P::RELEASE_HOLD?0:7;
}
