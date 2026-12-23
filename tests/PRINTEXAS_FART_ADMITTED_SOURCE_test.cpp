// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_FART_ADMITTED_SOURCE.hpp"
namespace A=PRINTEXAS::FART_ADMITTED_SOURCE;
namespace F=PRINTEXAS::FART_RX;namespace M=PRINTEXAS::MEMORY_ADMISSION;
namespace R=PRINTEXAS::FART_RX_DREAM;namespace D=PRINTEXAS::RX_DREAM;
bool witness(const F::TERMINAL& t,const D::PAGE& p,void* context) noexcept {
 auto* expected=static_cast<const F::TERMINAL*>(context);
 return expected&&t.receipt.acquisition==7&&p.revision==2&&p.protocol==3&&p.calibration==4&&
 F::same_file_witness(expected->original,t.original);
}
int main(){
 wchar_t path[F::ID_CAP]{},root[MAX_PATH]{};
 DWORD n=GetTempPathW(MAX_PATH,root);if(!n||n>=MAX_PATH||n>MAX_PATH-64)return 1;
 for(unsigned i=0;i<n;++i)path[i]=root[i];
 const wchar_t prefix[]=L"fart-source-";for(unsigned i=0;prefix[i];++i)path[n++]=prefix[i];
 FILETIME ft{};GetSystemTimeAsFileTime(&ft);F::U64 stamp=(F::U64(ft.dwHighDateTime)<<32)|ft.dwLowDateTime;
 for(unsigned i=0;i<16;++i)path[n++]=L"0123456789abcdef"[(stamp>>(60-4*i))&15ULL];
 const wchar_t ext[]=L".bmp";for(unsigned i=0;ext[i];++i)path[n++]=ext[i];
 unsigned char bmp[58]{};bmp[0]='B';bmp[1]='M';bmp[2]=58;bmp[10]=54;bmp[14]=40;bmp[18]=1;bmp[22]=1;bmp[26]=1;bmp[28]=24;
 bmp[54]=11;bmp[55]=12;bmp[56]=13;bmp[57]=0xfa;
 F::TERMINAL t{};F::BOUNDED_STREAM* s=nullptr;
 if(F::BOUNDED_STREAM::create(path,58,&s)!=S_OK||!s)return 2;
 ULONG done=0;bool ok=s->Write(bmp,58,&done)==S_OK&&done==58&&s->seal_original(t.original)==S_OK;s->Release();
 if(!ok)return 3;t.receipt={7,58,F::TRANSFER::COMPLETE,0};
 D::PAGE page{7,2,3,4,1,1};M::BUDGET budget;
 constexpr F::U64 scratch=sizeof(R::BATCH)+4096;
 {A::SOURCE source;auto bad=page;bad.revision=9;
 if(source.open(budget,scratch,path,t,bad,witness,&t)||budget.used())return 4;}
 {A::SOURCE source;M::BUDGET::LEASE all;
 if(!budget.reserve(M::LIMIT,all)||source.open(budget,scratch,path,t,page,witness,&t))return 5;}
 if(budget.used())return 6;
 {A::SOURCE source;if(!source.open(budget,scratch,path,t,page,witness,&t)||!source.ready())return 7;
 HANDLE writer=CreateFileW(path,GENERIC_WRITE,0,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(writer!=INVALID_HANDLE_VALUE){CloseHandle(writer);return 8;}
 R::BATCH b{};R::CMY_SEGMENT c{};if(!source.prepare(0,1,b)||!R::cmy(b,c)||c.length!=3||
 c.bytes[0]!=242||c.bytes[1]!=243||c.bytes[2]!=244||source.prepare(1,1,b))return 9;
 }
 if(budget.used()||!F::observe_original(path,58,t.original))return 10;
 return 0;
}
