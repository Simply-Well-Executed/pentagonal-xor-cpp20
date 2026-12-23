// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_FART_DREAM_STAGE.hpp"
namespace S=PRINTEXAS::FART_DREAM_STAGE;namespace A=S::A;namespace F=PRINTEXAS::FART_RX;
namespace M=S::M;namespace D=S::D;namespace Q=D::R;namespace X=PRINTEXAS::RX_DREAM;
bool witness(const F::TERMINAL& t,const X::PAGE& p,void* ctx) noexcept {
 const auto* expected=static_cast<const F::TERMINAL*>(ctx);
 return expected&&p.acquisition==31&&p.revision==2&&p.protocol==3&&p.calibration==4&&
 F::same_file_witness(t.original,expected->original);
}
struct RGB {
 unsigned char bytes[6]{};unsigned used{};
 bool WRITE_BYTE(F::U64 offset,unsigned char value) noexcept {
  if(offset!=used||used==6)return false;bytes[used++]=value;return true;
 }
};
int main(){
 wchar_t path[F::ID_CAP]{},root[MAX_PATH]{};
 DWORD n=GetTempPathW(MAX_PATH,root);if(!n||n>MAX_PATH-64)return 1;
 for(unsigned i=0;i<n;++i)path[i]=root[i];
 const wchar_t prefix[]=L"fart-two-";for(unsigned i=0;prefix[i];++i)path[n++]=prefix[i];
 FILETIME ft{};GetSystemTimeAsFileTime(&ft);F::U64 stamp=(F::U64(ft.dwHighDateTime)<<32)|ft.dwLowDateTime;
 for(unsigned i=0;i<16;++i)path[n++]=L"0123456789abcdef"[(stamp>>(60-4*i))&15ULL];
 const wchar_t ext[]=L".bmp";for(unsigned i=0;ext[i];++i)path[n++]=ext[i];
 unsigned char bmp[62]{};bmp[0]='B';bmp[1]='M';bmp[2]=62;bmp[10]=54;bmp[14]=40;bmp[18]=2;bmp[22]=1;bmp[26]=1;bmp[28]=24;
 const unsigned char raw[8]={11,12,13,21,22,23,0xfa,0xfb};
 for(unsigned i=0;i<8;++i)bmp[54+i]=raw[i];
 F::TERMINAL t{};F::BOUNDED_STREAM* stream=nullptr;
 if(F::BOUNDED_STREAM::create(path,62,&stream)!=S_OK||!stream)return 2;
 ULONG done=0;bool ok=stream->Write(bmp,62,&done)==S_OK&&done==62&&stream->seal_original(t.original)==S_OK;stream->Release();
 if(!ok)return 3;t.receipt={31,62,F::TRANSFER::COMPLETE,0};
 X::PAGE page{31,2,3,4,2,1};M::BUDGET budget;
 {
 A::SOURCE source;if(!source.open(budget,sizeof(S::R::BATCH)+4096,path,t,page,witness,&t))return 4;
 D::P::SIGNAL signal{};signal.identity=1;signal.island=2;signal.workload=3;signal.protocol=3;signal.revision=2;
 signal.source_receipt=31;signal.resource_receipt=4;signal.pool_generation=1;signal.bus_width=1;
 if(!signal.measured.ADD(6))return 5;
 OCEANSTREAM::DREAM::WITNESS counted{};counted.state=OCEANSTREAM::DREAM::STATE::COUNTED;counted.signal=signal;
 auto session=D::START<3>(counted);auto pool=Q::INITIAL<2>({3,0,1});RGB rgb{};X::DESTINATION<RGB> dest{page,rgb};
 for(unsigned i=0;i<2;++i){
  auto p=signal;p.identity=i+1;p.resource_receipt=4+i;p.pool_generation=pool.generation;p=D::P::PREPARE(p,3,3);
  auto req=D::P::REQUEST(p);if(!req.valid||Q::RESERVE(pool,req.request)!=Q::RESULT::ACCEPTED)return 6;
  Q::EVIDENCE e{p.identity,2,3,3,2,10+i*4,Q::PHASE::ACTIVE,true};
  if(Q::TRANSITION(pool,e,pool.generation)!=Q::RESULT::ACCEPTED)return 7;
  D::SEGMENT seg{};seg.reservation=p;seg.predecessor=i;seg.ordinal=i+1;seg.epoch=i+1;seg.light=19+i;
  if(!seg.offset.ADD(i*3))return 8;
  if(i&&S::stage(budget,source,session,seg,pool,0,1)!=D::STATE::CONTRADICTION)return 9;
  if(S::stage(budget,source,session,seg,pool,i,1)!=D::STATE::ACTIVE)return 10;
  D::CREDIT credit{p.identity,seg.epoch,11+i*4,3,3,true};
  if(D::TRANSMIT(session,pool,credit,dest)!=D::STATE::TAIL)return 11;
  e.receipt=12+i*4;e.next=Q::PHASE::RELEASED;
  if(Q::TRANSITION(pool,e,pool.generation)!=Q::RESULT::ACCEPTED)return 12;
  if(D::TAIL(session,pool,e.receipt)!=(i?D::STATE::COMPLETE:D::STATE::HOLD))return 13;
 }
 const unsigned char expected[6]={13,12,11,23,22,21};
 if(!dest.COMPLETE()||rgb.used!=6)return 14;
 for(unsigned i=0;i<6;++i)if(rgb.bytes[i]!=expected[i])return 15;
 }
 return !budget.used()&&F::observe_original(path,62,t.original)?0:16;
}
