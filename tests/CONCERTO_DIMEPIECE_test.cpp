// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_DIMEPIECE.hpp"
namespace C=GLONASS::CONCERTO;
namespace A=C::HISTORY;
namespace P=A::P;
namespace R=A::R;
namespace D=A::D;
int main(){
 R::ROOT a{1,{}},b{2,{}};a.seal.bytes[0]=1;b.seal.bytes[0]=2;
 R::STATE initial{};initial.current=a;
 R::RECORD log[3]={{7,1,R::OP::BEGIN,a,a},{7,2,R::OP::REDO,a,b},{7,3,R::OP::COMMIT,b,b}};
 A::Byte bytes[3*R::SIZE]{};
 for(unsigned i=0;i<3;++i){R::FRAME f{};if(!R::encode(log[i],f))return 1;
 for(C::U j=0;j<R::SIZE;++j)bytes[i*R::SIZE+j]=f.bytes[j];}
 P::RECEIPT receipt{};
 if(P::observe(1,2,0,bytes,sizeof(bytes),log,3,initial,receipt)!=A::STATUS::EXACT)return 2;
 A::FRAME frame{};
 if(A::materialize(receipt,nullptr,bytes,sizeof(bytes),log,3,initial,frame)!=A::STATUS::HOLD||frame.bytes[0])return 3;
 if(A::materialize(receipt,&receipt,bytes,sizeof(bytes),log,3,initial,frame)!=A::STATUS::EXACT)return 4;
 D::RECORD r{};
 r.stamp={{1,2,2,4},9,8,{1,0},true};
 r.ledger=9;r.sequence=1;r.actor=1;r.custodian=2;r.tool=3;r.tool_revision=1;
 r.extent=A::SIZE;r.clock_resolution_fs=1;r.clock_uncertainty_fs=1;r.clock_calibration=1;
 r.source_record=1;r.transaction=7;r.event=D::EVENT::VERIFY;
 if(!D::seal(r,frame.bytes,A::SIZE))return 5;
 D::CHAIN::PAYLOAD::VIEW view{frame.bytes,A::SIZE,true};
 if(A::inspect(&r,&view,1,9,1,nullptr,0,receipt,frame)!=A::STATUS::HOLD||
 A::inspect(&r,&view,1,9,1,&r.seal,0,receipt,frame)!=A::STATUS::EXACT)return 6;
 for(C::U i=0;i<A::SIZE;++i){
 frame.bytes[i]^=1;
 if(A::inspect(&r,&view,1,9,1,&r.seal,0,receipt,frame)!=A::STATUS::REJECTED)return 7;
 frame.bytes[i]^=1;
 }
 view.available=false;
 if(A::inspect(&r,&view,1,9,1,&r.seal,0,receipt,frame)!=A::STATUS::HOLD)return 8;
 bytes[0]^=1;
 if(A::materialize(receipt,&receipt,bytes,sizeof(bytes),log,3,initial,frame)!=A::STATUS::REJECTED)return 9;
 return A::RELEASE_HOLD&&!A::DURABLE&&!A::TRUSTED_TIMESTAMP?0:10;
}
