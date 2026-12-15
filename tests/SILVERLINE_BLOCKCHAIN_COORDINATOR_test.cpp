// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE.hpp"
#include "../shared/SILVERLINE_HIERARCHY_ROUTE.hpp"
#include "../shared/SILVERLINE_BLOCKCHAIN_COORDINATOR.hpp"
#include "../shared/MAGAZINE_METADATA_BINDER.hpp"
#include "../shared/BLOCKCHANGE_QJECTS.hpp"
namespace C=GLONASS::BLOCKCHANGE;
namespace B=GLONASS::BOOK;
namespace M=GLONASS::MAGAZINE;
namespace P=C::PAGEFILE;
namespace A=P::ACCOUNTING;
namespace BA=C::BA;
namespace MP=C::MP;
namespace MM=M::METADATA_BINDER;
using U=C::U;
struct CHILD {
 C::F::VALUE value[2]{};
 C::F::FRAME frame[2]{};
 C::H::Digest seals[2]{},v1{},v2{};
 C::F::Byte payload[82]{};
 U length{};
 B::PAYLOAD::OBJECT<1> book{};
};
bool build(CHILD& x,U object) noexcept {
 const U members[]={4ULL,5ULL};
 U lengths[2]{};
 for(unsigned j=0;j<2;++j){
  x.value[j]={{members[j],3},8,object+j,12+j};
  auto& f=x.frame[j];
  if(!C::F::encode(x.value[j],f)||!C::F::digest(f.bytes,f.size,x.seals[j]))return false;
  lengths[j]=f.size;
  for(U k=0;k<f.size;++k)x.payload[x.length++]=f.bytes[k];
 }
 B::P::OBJECT<1> group{};
 if(!B::P::group<1>({1,object,3},members,lengths,group))return false;
 B::OBJECT<1> book{};
 if(!B::open(group,object+100,book))return false;
 B::T::WITNESS witnesses[7]{};
 for(unsigned j=0;j<2;++j)
  if(B::append(book,B::LEVEL::NONE,{1,object,3,members[j]},
     {},{},witnesses,nullptr,nullptr,x.frame[j].bytes,lengths[j],true,nullptr)
     !=B::STATUS::READY)return false;
 if(!B::INTEGRITY::digest(book,x.v1)||!B::PAYLOAD::open(book,x.book))return false;
 for(unsigned j=0;j<2;++j)
  if(B::PAYLOAD::append(x.book,x.frame[j].bytes,lengths[j],&x.seals[j])
     !=B::STATUS::READY)return false;
 return B::PAYLOAD::digest(x.book,x.v2);
}
int main(){
 CHILD children[2]{};
 if(!build(children[0],2)||!build(children[1],3))return 1;
 const U slots[]={11ULL,12ULL},counts[]={2ULL,2ULL};
 M::P::OBJECT<1> group{};MP::OBJECT<1> magazine{};
 if(!M::P::group<1>({1,99,3},slots,counts,group)||!MP::open(group,magazine))return 2;
 for(auto& child:children)
  if(MP::append(magazine,child.book,&child.v1,&child.v2)!=B::STATUS::READY)return 3;
 C::H::Digest m1{},m2{};
 if(!M::digest(magazine.metadata,m1)||!MP::digest(magazine,m2))return 4;
 MM::FRAME<1> meta{};MP::BINDER::FRAME<1> manifest{};
 M::OBJECT<1> restored_meta{};MP::OBJECT<1> restored{};
 if(!MM::encode(magazine.metadata,meta)||!MP::BINDER::encode(magazine,manifest)||
 MM::decode(meta.bytes,meta.SIZE,&m1,restored_meta)!=B::STATUS::READY||
 MP::BINDER::decode(manifest.bytes,manifest.SIZE,restored_meta,&m2,restored)!=B::STATUS::READY)return 5;
 static P::BATCH_SCAN scan{};
 namespace X=GLONASS::SILVERLINE::BLOCKCHAIN::COMPARTMENTS;
 X::ROW rows[4]{};
 P::BLOCK blocks[4]{};
 U sequence=0,archives=0;
 for(unsigned j=0;j<2;++j){
  const auto& child=children[j];
  BA::SCRATCH<1> scratch{};C::F::Byte archive[1024]{};U written=0;
  B::PAYLOAD::OBJECT<1> book{};BA::VIEW view{};
  if(BA::encode(child.book,child.payload,child.length,&child.v2,archive,1024,written,scratch)!=B::STATUS::READY||
     BA::decode(archive,written,&child.v1,&child.v2,book,view,scratch)!=B::STATUS::READY||
     view.length!=child.length)return 6;
  archives+=written;
  for(U k=0;k<view.length;++k)if(view.bytes[k]!=child.payload[k])return 7;
  for(unsigned k=0;k<2;++k){
   const auto& r=book.compartments[k];
   C::F::FRAME f{};f.size=r.extent;
   if(f.size>C::F::MAX_FRAME)return 8;
   for(U q=0;q<f.size;++q)f.bytes[q]=view.bytes[r.begin+q];
   C::PAGE page{r.key,sequence*4096,f.size,1,r.payload,C::STATE::RESIDENT};
   C::F::VALUE decoded{};
   if(C::unpage(restored,j,book,k,page,f,&m2,decoded)!=C::STATUS::READY||
      decoded.a!=child.value[k].a||decoded.b!=child.value[k].b||
      decoded.width!=child.value[k].width||decoded.key.record!=child.value[k].key.record||
      decoded.key.revision!=child.value[k].key.revision)return 9;
   auto wrong=page;wrong.key.object=99;
   if(C::unpage(restored,j,book,k,wrong,f,&m2,decoded)!=C::STATUS::CONTRADICTED||
      C::unpage(restored,j,book,k,page,f,nullptr,decoded)!=C::STATUS::HOLD)return 10;
   P::RECORD intent{P::KIND::INTENT,++sequence,page};
   auto commit=intent;commit.kind=P::KIND::COMMIT;
   P::BLOCK block{};P::OBSERVED i{},c{};
   if(!P::build_block(intent,f,block)||!P::encode(intent,i.wire)||!P::encode(commit,c.wire))return 11;
   i.state=c.state=P::PRESENCE::PRESENT;scan.observe(sequence,i,c,&block);
   blocks[sequence-1]=block;rows[sequence-1]={intent,i,c,&blocks[sequence-1]};
  }
  archive[written-1]^=1;
  if(BA::decode(archive,written,&child.v1,&child.v2,book,view,scratch)!=B::STATUS::CONTRADICTED)return 12;
 }
 C::ACCOUNT extent{};A::LEDGER ledger{};
 if(!C::account<1,1>(restored,extent)||extent.payload.value!=children[0].length+children[1].length||
 extent.book_archives.value!=archives||extent.magazine_manifest.value!=manifest.SIZE||
 extent.subtotal.value!=archives+manifest.SIZE)return 13;
 if(scan.result(true)!=P::SCAN::CONSISTENT||!A::derive(scan,true,ledger)||
 ledger.account.accepted!=4||ledger.account.variance()!=0||ledger.reserved_bytes!=16384||
 ledger.verified_prefix!=4)return 14;
 namespace R=GLONASS::SILVERLINE::ROSE;
 namespace O=R::ONE_LOT;
 namespace J=R::HIERARCHY;
 R::TOPOLOGY<O::COUNT> topology{};topology.executive=900;
 O::BINDING bindings[O::COUNT]{};
 for(unsigned j=0;j<O::COUNT;++j){
  topology.areas[j]={U(j)+100,900,1};
  const auto& p=O::L::roster[j];
  bindings[j]={topology.areas[j].id,p.pr,p.lot};
 }
 J::BINDING source{451,24,1,99,3};
 J::REPORT report{};
 if(J::inspect<1,1>(topology,bindings,source,restored,&m2,report)!=C::STATUS::READY||
 report.route.partition!=24||report.route.area!=124||
 report.bytes.subtotal.value!=extent.subtotal.value)return 15;
 if(J::inspect<1,1>(topology,bindings,source,restored,nullptr,report)!=C::STATUS::HOLD)return 16;
 source.object=98;
 if(J::inspect<1,1>(topology,bindings,source,restored,&m2,report)!=C::STATUS::CONTRADICTED||
 report.source.object!=99)return 17;
 C::MP::BP::OBJECT<1> books[]={children[0].book,children[1].book};
 C::H::Stream h;C::H::Digest expected{};
 namespace D=GLONASS::DIMEPIECE;
 if(!D::word(h,0x534c434f4d500001ULL)||!h.update(m2.bytes,32)||!D::word(h,4))return 18;
 for(const auto& row:rows){
  P::WIRE wire{};if(!P::encode(row.expected,wire)||!h.update(wire.bytes,P::SIZE))return 19;
 }
 if(!h.finish(expected))return 20;
 X::REPORT proof{};
 if(X::inspect(restored,books,&m2,rows,4,nullptr,proof)!=C::STATUS::HOLD||proof.verified)return 21;
 if(X::inspect(restored,books,&m2,rows,4,&expected,proof)!=C::STATUS::READY||
 proof.verified!=4||proof.payload!=extent.payload.value||proof.reserved!=16384)return 22;
 blocks[2].bytes[4095]^=1;
 if(X::inspect(restored,books,&m2,rows,4,&expected,proof)!=C::STATUS::CONTRADICTED||proof.verified!=4)return 23;
 blocks[2].bytes[4095]^=1;
 auto saved=rows[2];rows[2].commit={};
 if(X::inspect(restored,books,&m2,rows,4,&expected,proof)!=C::STATUS::HOLD)return 24;
 rows[2]=saved;rows[2].expected.page.offset=rows[0].expected.page.offset;
 if(X::inspect(restored,books,&m2,rows,4,&expected,proof)!=C::STATUS::CONTRADICTED)return 25;
 rows[2]=saved;rows[2].expected.page.key.object=99;
 if(X::inspect(restored,books,&m2,rows,4,&expected,proof)!=C::STATUS::CONTRADICTED)return 26;
 rows[2]=saved;source.object=99;
 namespace BC=GLONASS::SILVERLINE::BLOCKCHAIN;
 namespace Q=BC::COORDINATOR;
 namespace S=P::PERSISTENCE;
 S::OBSERVATION observation{};
 observation.receipt={{71,3,{7,8},4},4,4,4,P::SCAN::CONSISTENT};
 observation.ledger=ledger;observation.qualification=C::STATUS::HOLD;
 BC::BINDING binding{source,{{1,99,3,77},71,3,11,12}};
 D::T::WITNESS witnesses[7]{};for(auto& w:witnesses)w={true,true};
 D::RECORD record{};
 record.ledger=21;record.sequence=1;record.actor=22;record.custodian=23;
 record.tool=24;record.tool_revision=1;record.clock_resolution_fs=1;
 record.clock_uncertainty_fs=2;record.clock_calibration=25;
 if(S::CUSTODY::prepare(observation,binding.custody,record,witnesses,D::T::FOLD::XX)!=D::STATUS::INTEGRITY_READY)return 27;
 S::ARCHIVE::WIRE receipt{};
 if(!S::ARCHIVE::encode(observation,receipt))return 28;
 Q::Y::VIEW views[]={ {receipt.bytes,S::ARCHIVE::SIZE,true} };
 BC::WIRE::CONTENT base{report,m2,record.seal};
 Q::E::CONTENT envelope{};
 if(!BC::WIRE::encode(base,envelope.composite))return 29;
 envelope.compartments=expected;envelope.ledger=21;envelope.count=1;
 envelope.pages=4;envelope.reserved=16384;envelope.payload=extent.payload.value;
 Q::E::FRAME frame{};if(!Q::E::encode(envelope,frame))return 30;
 C::H::Digest composite{},seal{};
 for(unsigned j=0;j<32;++j){
  composite.bytes[j]=envelope.composite.bytes[BC::WIRE::BODY+j];
  seal.bytes[j]=frame.bytes[Q::E::BODY+j];
 }
 Q::ANCHORS anchors{&m2,&expected,&record.seal,&composite,&seal,21,1};
 static P::BATCH_SCAN scratch{};
 Q::REPORT result{};
 if(Q::inspect(topology,bindings,binding,restored,books,rows,4,observation,true,
 &record,views,1,witnesses,D::T::FOLD::XX,anchors,frame,scratch,result)!=C::STATUS::READY||
 result.compartments.verified!=4||result.history.verified!=1)return 31;
 static P::BATCH_SCAN fresh{};
 views[0].available=false;
 if(Q::inspect(topology,bindings,binding,restored,books,rows,4,observation,true,
 &record,views,1,witnesses,D::T::FOLD::XX,anchors,frame,fresh,result)!=C::STATUS::HOLD||
 fresh.seen||result.compartments.verified!=4)return 32;
 views[0].available=true;blocks[0].bytes[4095]^=1;
 if(Q::inspect(topology,bindings,binding,restored,books,rows,4,observation,true,
 &record,views,1,witnesses,D::T::FOLD::XX,anchors,frame,fresh,result)!=C::STATUS::CONTRADICTED)return 33;
 return Q::RELEASE_HOLD?0:34;
}
