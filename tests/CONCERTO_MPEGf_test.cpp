// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_MPEGf.hpp"
namespace C=GLONASS::CONCERTO;
namespace F=C::MPEGf;
namespace I=F::I;
namespace R=F::R;
namespace A=F::A;
namespace D=F::D;
int main(){
 I::R::TOPOLOGY<I::O::COUNT> topology{};topology.executive=900;
 I::O::BINDING areas[I::O::COUNT]{};
 for(unsigned i=0;i<I::O::COUNT;++i){
 topology.areas[i]={100+i,900,1};const auto p=I::O::L::roster[i];areas[i]={100+i,p.pr,p.lot};
 }
 I::ENTRY index{451,0,100,900,0,0,{1,20,1},{1,2,3},1,3,160};
 index.magazine_seal.bytes[0]=1;index.book_seal.bytes[0]=2;
 index.payload_seal.bytes[0]=3;index.catalog_seal.bytes[0]=4;
 I::REPORT report{};if(I::digest(topology,areas,&index,1,report)!=F::STATUS::EXACT)return 1;
 R::ROOT a{1,{}},b{2,report.seal};a.seal.bytes[0]=5;
 R::STATE initial{};initial.current=a;
 R::RECORD log[3]={{7,1,R::OP::BEGIN,a,a},{7,2,R::OP::REDO,a,b},{7,3,R::OP::COMMIT,b,b}};
 F::Byte journal[3*R::SIZE]{};
 for(unsigned i=0;i<3;++i){R::FRAME f{};if(!R::encode(log[i],f))return 2;
 for(C::U j=0;j<R::SIZE;++j)journal[i*R::SIZE+j]=f.bytes[j];}
 F::P::RECEIPT receipt{};
 if(F::P::observe(1,2,0,journal,sizeof(journal),log,3,initial,receipt)!=F::STATUS::EXACT)return 3;
 const auto retained=receipt;
 A::FRAME history{};
 if(A::materialize(receipt,&retained,journal,sizeof(journal),log,3,initial,history)!=F::STATUS::EXACT)return 4;
 D::RECORD r{};r.stamp={{1,2,2,4},9,8,{1,0},true};
 r.ledger=9;r.sequence=1;r.actor=1;r.custodian=2;r.tool=3;r.tool_revision=1;
 r.extent=A::SIZE;r.clock_resolution_fs=1;r.clock_uncertainty_fs=1;r.clock_calibration=1;
 r.source_record=1;r.transaction=7;r.event=D::EVENT::VERIFY;
 if(!D::seal(r,history.bytes,A::SIZE))return 5;
 D::CHAIN::PAYLOAD::VIEW view{history.bytes,A::SIZE,true};
 F::EVIDENCE e{&receipt,&retained,journal,sizeof(journal),log,3,initial,&r,&view,1,9,1,0,&r.seal};
 F::FRAME f{};F::CONTENT content{};
 if(F::materialize(topology,areas,&index,1,nullptr,e,f)!=F::STATUS::HOLD||f.bytes[0])return 6;
 if(F::materialize(topology,areas,&index,1,&report.seal,e,f)!=F::STATUS::EXACT)return 7;
 F::H::Digest seal{};for(unsigned i=0;i<32;++i)seal.bytes[i]=f.bytes[F::BODY+i];
 if(F::verify(f,nullptr,topology,areas,&index,1,&report.seal,e,content)!=F::STATUS::HOLD||
 F::verify(f,&seal,topology,areas,&index,1,&report.seal,e,content)!=F::STATUS::EXACT||
 content.root_revision!=2||content.lsn!=3)return 8;
 for(C::U i=0;i<F::SIZE;++i){f.bytes[i]^=1;
 if(F::verify(f,&seal,topology,areas,&index,1,&report.seal,e,content)!=F::STATUS::REJECTED)return 9;
 f.bytes[i]^=1;}
 view.available=false;
 if(F::materialize(topology,areas,&index,1,&report.seal,e,f)!=F::STATUS::HOLD)return 10;
 view.available=true;index.payload_bytes=4;
 if(I::digest(topology,areas,&index,1,report)!=F::STATUS::EXACT||
 F::materialize(topology,areas,&index,1,&report.seal,e,f)!=F::STATUS::REJECTED)return 11;
 return F::RELEASE_HOLD&&!F::DURABLE&&!F::NATIVE_QUALIFIED?0:12;
}
