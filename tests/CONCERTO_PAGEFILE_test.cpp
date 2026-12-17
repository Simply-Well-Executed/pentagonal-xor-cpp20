// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_PAGEFILE.hpp"
namespace P=GLONASS::CONCERTO::PAGEFILE;
namespace R=P::R;
namespace W=P::W;
using U=GLONASS::CONCERTO::U;
int main(){
 P::PLAN p{};
 if(P::plan(0,4096,p)!=P::STATUS::EXACT||p.logical!=458752||p.pages!=112||p.reserved!=458752)return 1;
 if(P::plan(W::PAGEFILE_BYTES-W::PAGE_BYTES,3,p)!=P::STATUS::EXACT||
 p.logical!=336||p.reserved!=4096||p.end!=W::PAGEFILE_BYTES)return 2;
 if(P::plan(W::PAGEFILE_BYTES,3,p)!=P::STATUS::REJECTED||
 P::plan(1,3,p)!=P::STATUS::REJECTED||P::plan(0,4097,p)!=P::STATUS::REJECTED||
 p.end!=W::PAGEFILE_BYTES)return 3;
 R::ROOT a{1,{}},b{2,{}};a.seal.bytes[0]=1;b.seal.bytes[0]=2;
 R::STATE initial{};initial.current=a;
 R::RECORD log[3]={{7,1,R::OP::BEGIN,a,a},{7,2,R::OP::REDO,a,b},{7,3,R::OP::COMMIT,b,b}};
 P::Byte bytes[3*R::SIZE]{};
 for(unsigned i=0;i<3;++i){R::FRAME f{};if(!R::encode(log[i],f))return 4;
 for(U j=0;j<R::SIZE;++j)bytes[i*R::SIZE+j]=f.bytes[j];}
 P::RECEIPT receipt{};
 if(P::observe(1,2,0,bytes,2*R::SIZE,log,3,initial,receipt)!=P::STATUS::HOLD||receipt.lsn)return 5;
 if(P::observe(1,2,0,bytes,sizeof(bytes),log,3,initial,receipt)!=P::STATUS::EXACT||
 receipt.lsn!=3||receipt.transaction!=7||receipt.allocation.pages!=1)return 6;
 const auto retained=receipt;
 if(P::reconcile(receipt,nullptr,bytes,sizeof(bytes),log,3,initial)!=P::STATUS::HOLD||
 P::reconcile(receipt,&retained,bytes,sizeof(bytes),log,3,initial)!=P::STATUS::EXACT)return 7;
 receipt.allocation.pages=2;
 if(P::reconcile(receipt,&retained,bytes,sizeof(bytes),log,3,initial)!=P::STATUS::REJECTED)return 8;
 receipt=retained;bytes[0]^=1;
 if(P::reconcile(receipt,&retained,bytes,sizeof(bytes),log,3,initial)!=P::STATUS::REJECTED)return 9;
 return P::RELEASE_HOLD&&!P::DURABLE&&!P::NATIVE_ACKNOWLEDGED?0:10;
}
