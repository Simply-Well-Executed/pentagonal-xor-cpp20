// SPDX-License-Identifier: 0BSD
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows MSVC required
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "../shared/BLOCKCHANGE_THAIZARKEEPERS_NATIVE_ARCHIVE.hpp"
namespace P=GLONASS::BLOCKCHANGE::PAGEFILE;
namespace S=P::PERSISTENCE;
namespace A=S::ARCHIVE;
// Explicit operator-owned fresh directory. Never delete test evidence.
// No default path, no automatic filesystem-writing invocation.
int wmain(int argc,wchar_t** argv){
 if(argc!=2||!argv[1]||!*argv[1])return 1;
 const wchar_t* dir=argv[1];
 if(!CreateDirectoryW(dir,nullptr))return 2;
 S::OBSERVATION o{};
 o.receipt={{1,2,{3,4},2},1,1,2,P::SCAN::RECONCILE};
 o.ledger={{2,1,0,1,0},8192,1,false};
 if(A::publish_new(dir,o)!=A::PUBLICATION::OBSERVED)return 3;
 S::OBSERVATION back{};A::WIRE a{},b{};
 if(A::read_existing(dir,o.receipt.request,back)!=A::PUBLICATION::OBSERVED||
 !A::encode(o,a)||!A::encode(back,b))return 4;
 for(unsigned j=0;j<A::SIZE;++j)if(a.bytes[j]!=b.bytes[j])return 5;
 auto different=o;different.receipt.request.clock.femtoseconds=5;
 if(A::publish_new(dir,different)!=A::PUBLICATION::CONFLICT)return 6;
 if(A::read_existing(dir,different.receipt.request,back)!=A::PUBLICATION::CONFLICT)return 7;
 if(A::read_existing(dir,o.receipt.request,back)!=A::PUBLICATION::OBSERVED||
 !A::encode(back,b))return 8;
 for(unsigned j=0;j<A::SIZE;++j)if(a.bytes[j]!=b.bytes[j])return 9;
 // Create a separate deliberately truncated fixture, never modify a receipt.
 wchar_t path[1024]{};unsigned n=0;
 for(const wchar_t* p=dir;*p;++p){if(n>=1023)return 10;path[n++]=*p;}
 for(const wchar_t* p=L"\\receipt-1-3.tk";*p;++p){if(n>=1023)return 10;path[n++]=*p;}
 HANDLE h=CreateFileW(path,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 11;
 DWORD written=0;
 bool ok=WriteFile(h,a.bytes,1,&written,nullptr)&&written==1&&FlushFileBuffers(h);
 if(!CloseHandle(h))ok=false;
 if(!ok)return 12;
 auto q=o.receipt.request;q.revision=3;
 if(A::read_existing(dir,q,back)!=A::PUBLICATION::IO_UNCERTAIN)return 13;
 if(A::encode(back,b)){
  for(unsigned j=0;j<A::SIZE;++j)if(a.bytes[j]!=b.bytes[j])return 14;
 }else return 15;
 return S::NATIVE_ACKNOWLEDGED||A::DURABILITY_QUALIFIED?16:0;
}
