// SPDX-License-Identifier: 0BSD
#include "PENTA_OHM_CUSTODY_R24.hpp"
namespace L=milletstoned::lot34;
namespace T=milletstoned::lot35;
namespace C=T::custody;
namespace F=milletstoned::lot22;
namespace M=milletstoned::lot18;
int main(){
 C::Record e{};e.frame.frame.generation=1;e.frame.frame.tests.bytes[0]=1;
 auto& f=e.frame.frame.frame;
 if(!milletstoned::lot32::pitch({3,4},f.angular_pitch))return 1;
 f.modulation=8;f.symbol=3;
 if(!milletstoned::lot30::encode(8,3,f.phase))return 2;
 milletstoned::lot31::Child children[5]{};
 for(unsigned j=0;j<5;++j){
 F::Head p[5]{},q[5]{};
 for(unsigned i=0;i<5;++i){p[i]={i+1,F::Polarity::p,true,1};q[i]={i+1,F::Polarity::q,true,-2};}
 children[j].id=j+1;f.bond[j]=milletstoned::lot32::BONDS[j];
 if(!F::fuse(p,q,children[j].model))return 3;
 }
 if(!milletstoned::lot31::fuse(children,f.hydro))return 4;
 auto& r=e.frame.request;r.voltage={{1,1000}};r.duration={{2,1}};
 r.thermal={{{400,1},{1,1000},{1,100}},{{200,1},{1,1000},{1,100}},{1,40}};

 for(auto& c:e.capacitors.cells)c={{2,1}};
 e.voltage={{2,1}};
 e.thermal={{{2,1}},{{1,1}},{{6,1}},{{1,1}}};
 C::Wire w{},nw{};C::Record out{};
 if(!C::encode(e,w)||!C::decode(w,out))return 20;
 for(unsigned i=0;i<C::SIZE;++i){
 C::Record sentinel{};sentinel.frame.frame.generation=99;
 if(C::recover(w,w.bytes,i,sentinel)!=milletstoned::lot32::custody::Recovery::partial||sentinel.frame.frame.generation!=99)return 21;
 auto corrupt=w;corrupt.bytes[i]^=1;
 if(C::recover(w,corrupt.bytes,C::SIZE,sentinel)!=milletstoned::lot32::custody::Recovery::invalid||sentinel.frame.frame.generation!=99||C::decode(corrupt,sentinel))return 22;
 }
 if(C::recover(w,w.bytes,C::SIZE,out)!=milletstoned::lot32::custody::Recovery::verified)return 23;
 auto next=e;next.frame.frame.generation=2;next.frame.frame.previous=C::seal(w);
 if(!T::step(e.before,e.thermal,next.before))return 24;
 next.thermal.input={{0,1}};
 if(!C::encode(next,nw)||!C::linked(w,next.frame.frame.previous,nw))return 25;
 auto wrong=next.frame.frame.previous;wrong.bytes[0]^=1;
 if(C::linked(w,wrong,nw))return 26;
 auto discontinuity=next;discontinuity.before=e.before;C::Wire invalid{};
 if(!C::encode(discontinuity,invalid)||C::linked(w,next.frame.frame.previous,invalid))return 27;
 wchar_t temp[MAX_PATH]{},reservation[MAX_PATH]{},dir[MAX_PATH]{},one[MAX_PATH]{},two[MAX_PATH]{},partial[MAX_PATH]{};
 DWORD len=GetTempPathW(MAX_PATH,temp);
 if(!len||len>=MAX_PATH||!GetTempFileNameW(temp,L"PNT",0,reservation)||lstrlenW(reservation)+24>=MAX_PATH)return 28;
 lstrcpyW(dir,reservation);lstrcatW(dir,L".custody");if(!CreateDirectoryW(dir,nullptr))return 29;
 lstrcpyW(one,dir);lstrcatW(one,L"\\one.wal");lstrcpyW(two,dir);lstrcatW(two,L"\\two.wal");lstrcpyW(partial,dir);lstrcatW(partial,L"\\partial.wal");
 if(C::persist(one,w,nullptr,nullptr,nullptr)!=M::Publication::observed)return 30;
 if(C::persist(one,w,nullptr,nullptr,nullptr)!=M::Publication::conflict)return 31;
 if(C::persist(two,nw,one,&w,&wrong)!=M::Publication::conflict)return 32;
 HANDLE h=CreateFileW(partial,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 33;
 DWORD n=0;bool ok=WriteFile(h,nw.bytes,C::BODY,&n,nullptr)&&n==C::BODY&&FlushFileBuffers(h);
 if(!CloseHandle(h)||!ok)return 34;
 if(C::observe(partial,nw)==M::Publication::observed||C::persist(partial,nw,one,&w,&next.frame.frame.previous)!=M::Publication::conflict)return 35;
 if(C::persist(two,nw,one,&w,&next.frame.frame.previous)!=M::Publication::observed||C::observe(one,w)!=M::Publication::observed||C::observe(two,nw)!=M::Publication::observed)return 36;
 return 0;
}
