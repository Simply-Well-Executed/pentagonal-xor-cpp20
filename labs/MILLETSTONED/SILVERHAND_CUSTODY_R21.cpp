// SPDX-License-Identifier: 0BSD
#include "FRAME_CUSTODY_R21.hpp"
namespace L=milletstoned::lot32;
namespace C=L::custody;
namespace F=milletstoned::lot22;
namespace M=milletstoned::lot18;
static_assert(C::BODY==2024&&C::SIZE==2056);
static_assert(L::exclusive(static_cast<L::Signal>(99),L::Signal::awaited)==L::Signal::invalid);
int main(){
 C::Record a{};a.generation=1;a.tests.bytes[0]=1;
 auto& f=a.frame;
 if(!L::pitch({3,4},f.angular_pitch)||!L::tick(f.time,1))return 1;
 f.modulation=8;f.symbol=3;
 if(!milletstoned::lot30::encode(8,3,f.phase))return 2;
 milletstoned::lot31::Child children[5]{};
 for(unsigned j=0;j<5;++j){
 F::Head p[5]{},q[5]{};
 for(unsigned i=0;i<5;++i){
 p[i]={i+1,F::Polarity::p,true,-static_cast<long long>(j*5+i+1)};
 q[i]={i+1,F::Polarity::q,true,static_cast<long long>(j*5+i+1)};
 }
 children[j].id=j+1;f.bond[j]=L::BONDS[j];
 if(!F::fuse(p,q,children[j].model))return 3;
 }
 if(!milletstoned::lot31::fuse(children,f.hydro))return 4;
 C::Wire w{};C::Record back{};
 if(!C::encode(a,w)||!C::decode(w,back))return 5;
 C::Wire round{};if(!C::encode(back,round)||!C::same(w,round))return 6;
 for(unsigned i=0;i<C::SIZE;++i){
 C::Record sentinel{};sentinel.generation=99;
 if(C::recover(w,w.bytes,i,sentinel)!=C::Recovery::partial||sentinel.generation!=99)return 7;
 auto corrupt=w;corrupt.bytes[i]^=1;
 if(C::recover(w,corrupt.bytes,C::SIZE,sentinel)!=C::Recovery::invalid||sentinel.generation!=99||C::decode(corrupt,sentinel))return 8;
 }
 if(C::recover(w,w.bytes,C::SIZE,back)!=C::Recovery::verified)return 9;
 auto b=a;b.generation=2;b.previous=C::seal(w);
 C::Wire next{};if(!C::encode(b,next)||!C::linked(w,b.previous,next))return 10;
 auto bad=b.previous;bad.bytes[0]^=1;if(C::linked(w,bad,next))return 11;
 wchar_t temp[MAX_PATH]{},reservation[MAX_PATH]{},dir[MAX_PATH]{},one[MAX_PATH]{},two[MAX_PATH]{},partial[MAX_PATH]{};
 DWORD len=GetTempPathW(MAX_PATH,temp);
 if(!len||len>=MAX_PATH||!GetTempFileNameW(temp,L"PXO",0,reservation)||lstrlenW(reservation)+24>=MAX_PATH)return 12;
 lstrcpyW(dir,reservation);lstrcatW(dir,L".custody");if(!CreateDirectoryW(dir,nullptr))return 13;
 lstrcpyW(one,dir);lstrcatW(one,L"\\one.wal");lstrcpyW(two,dir);lstrcatW(two,L"\\two.wal");lstrcpyW(partial,dir);lstrcatW(partial,L"\\partial.wal");
 if(C::persist(one,w,nullptr,nullptr,nullptr)!=M::Publication::observed)return 14;
 if(C::persist(one,w,nullptr,nullptr,nullptr)!=M::Publication::conflict)return 15;
 if(C::persist(two,next,one,&w,&bad)!=M::Publication::conflict)return 16;
 HANDLE h=CreateFileW(partial,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 17;
 DWORD n=0;bool ok=WriteFile(h,next.bytes,C::BODY,&n,nullptr)&&n==C::BODY&&FlushFileBuffers(h);
 if(!CloseHandle(h)||!ok)return 18;
 if(C::observe(partial,next)==M::Publication::observed||C::persist(partial,next,one,&w,&b.previous)!=M::Publication::conflict)return 19;
 if(C::persist(two,next,one,&w,&b.previous)!=M::Publication::observed||C::observe(one,w)!=M::Publication::observed||C::observe(two,next)!=M::Publication::observed)return 20;
 return 0;
}
