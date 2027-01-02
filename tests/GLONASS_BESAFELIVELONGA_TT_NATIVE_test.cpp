// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_BESAFELIVELONGA_TT_NATIVE.hpp"
namespace B=GLONASS::QUARTZE::BESAFELIVELONGA;
namespace T=B::TT_NATIVE;
namespace S=GLONASS::STORMING::RECOVERY;
namespace L=GLONASS::LITERACY;
namespace X=L::TEXTILE;
namespace D=X::DOWELL;
int main(){
 wchar_t temp[512]{};DWORD n=GetTempPathW(512,temp);
 if(!n||n>=512)return 1;
 T::PATH dir{};unsigned pos=0;
 if(!T::APPEND(dir,pos,temp)||!T::APPEND(dir,pos,L"glonass-tt-")||
 !T::NUMBER(dir,pos,GetCurrentProcessId())||!T::APPEND(dir,pos,L"-")||
 !T::NUMBER(dir,pos,GetTickCount64())||!CreateDirectoryW(dir.text,nullptr))return 2;
 static S::CONTROLLER storm;
 X::YAWN::STRAND s{};s.provenance={1,1,1,{}};s.original.size=2;s.original.bytes[0]=65;s.original.bytes[1]=66;
 X::DARNING::FABRIC fabric{};D::COIL coil{};
 if(X::DARNING::WEAVE(s,2,fabric)!=L::STATUS::READY||D::WIND(fabric,3,coil)!=L::STATUS::READY)return 3;
 D::WITNESS w{s,2,3,L::EVIDENCE::SUPPORTED};
 if(!storm.START(10)||!storm.REGISTER(1,1,coil,w)||!storm.REGISTER(2,1,coil,w))return 4;
 static T::STORE store,replay;
 if(!store.START(dir.text,1)||!replay.START(dir.text,1))return 5;
 T::REQUEST req{};req.route=1;req.generation=1;req.identity=1;req.size=T::LIMIT;
 for(unsigned i=0;i<req.size;++i)req.bytes[i]=static_cast<unsigned char>(i);
 T::FRAME preview{};T::RECEIPT receipt{};
 if(!store.PREVIEW(storm,req,preview))return 6;
 if(store.SUBMIT(storm,req,preview,B::CHOICE::DECLINE,receipt)!=T::STATUS::DECLINED||store.COUNT())return 7;
 auto bad=preview;bad.bytes[T::HEADER]^=1;
 if(store.SUBMIT(storm,req,bad,B::CHOICE::ADMIT_AND_DEFER,receipt)!=T::STATUS::REJECTED)return 8;
 for(unsigned i=1;i<=49;++i){
  req.identity=i;
  if(!store.PREVIEW(storm,req,preview)||store.SUBMIT(storm,req,preview,B::CHOICE::ADMIT_AND_DEFER,receipt)!=T::STATUS::COMMITTED)return 9;
  if(!replay.PREVIEW(storm,req,preview)||replay.SUBMIT(storm,req,preview,B::CHOICE::ADMIT_AND_DEFER,receipt)!=T::STATUS::REPLAYED)return 10;
 }
 if(store.CURRENT()!=B::MAXIMUM||replay.CURRENT()!=B::MAXIMUM||receipt.admitted!=1983||receipt.deferred!=2113)return 11;
 T::FRAME disk{};if(!store.READ_RECORD(48,disk)||T::GET(disk,64)!=1983)return 12;
 for(unsigned i=0;i<req.size;++i)if(disk.bytes[T::HEADER+i]!=req.bytes[i])return 13;
 // Separate lineage proves isolation before capacity saturation.
 static T::STORE isolated;if(!isolated.START(dir.text,2))return 14;
 req.identity=1;req.size=3;req.route=2;
 if(!isolated.PREVIEW(storm,req,preview))return 15;
 S::WITNESS event{{2,1,0,1},S::FLOW::STORMING,10,0,1,L::EVIDENCE::SUPPORTED,L::EVIDENCE::SUPPORTED};
 if(storm.DETECT(event)!=S::RESULT::ADVANCED)return 16;
 if(isolated.SUBMIT(storm,req,preview,B::CHOICE::ADMIT_AND_DEFER,receipt)!=T::STATUS::REJECTED)return 17;
 if(!isolated.PREVIEW(storm,req,preview)||isolated.SUBMIT(storm,req,preview,B::CHOICE::ADMIT_AND_DEFER,receipt)!=T::STATUS::COMMITTED||receipt.admitted||receipt.deferred!=3)return 18;
 req.route=1;req.identity=2;
 if(!isolated.PREVIEW(storm,req,preview)||isolated.SUBMIT(storm,req,preview,B::CHOICE::ADMIT_AND_DEFER,receipt)!=T::STATUS::COMMITTED||receipt.admitted!=3||receipt.deferred)return 19;
 req.generation=2;req.identity=3;if(isolated.PREVIEW(storm,req,preview))return 20;
 // Native records intentionally retained in runner temp for custody; no overwrite/delete.
 return 0;
}
