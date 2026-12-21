// SPDX-License-Identifier: 0BSD
#include "NATIVE_CUSTODY_R07.hpp"
#include "BINARY64_ATTEST_R06.hpp"
#include <float.h>
#include <intrin.h>
using namespace milletstoned::lot18;
constexpr Evidence fixture(){
 Evidence e{};e.sequence=1;e.utc_seconds=1;e.compiler=1;e.target=1;e.probe_mask=31;e.test_mask=15;
 for(auto& b:e.head)b='a';e.build.bytes[0]=1;e.tests.bytes[0]=2;return e;
}
int main(){
 const auto env=milletstoned::lot17::binary64_probe();
 if(!milletstoned::lot17::probes_ok(env))return 1;
 unsigned int control=0;if(_controlfp_s(&control,0,0)!=0||(control&_MCW_RC)!=_RC_NEAR)return 2;
 Evidence first=fixture(),next=first,out{};
 Wire w{};if(!encode(first,w)||!decode(w,out))return 3;
 next.sequence=2;next.utc_seconds=2;next.previous=seal(w);
 Journal j{};if(!journal(next,j)||!linked(first,next))return 4;
 for(unsigned n=0;n<WAL_SIZE;++n){
 out=first;if(scan(j.bytes,n,next)!=Recovery::partial||recover(j.bytes,n,first,next,out)||out.sequence!=1)return 5;
 }
 if(!recover(j.bytes,WAL_SIZE,first,next,out)||out.sequence!=2)return 6;
 for(unsigned i=0;i<WAL_SIZE;++i){
 Journal corrupt=j;corrupt.bytes[i]^=1;out=first;
 if(scan(corrupt.bytes,WAL_SIZE,next)!=Recovery::invalid||recover(corrupt.bytes,WAL_SIZE,first,next,out)||out.sequence!=1)return 7;
 }
 // Synthetic local files only, unique directory, retained after run.
 wchar_t root[MAX_PATH+1]{},dir[MAX_PATH+1]{};
 const auto n=GetTempPathW(MAX_PATH,root);if(!n||n>=MAX_PATH)return 8;
 if(!GetTempFileNameW(root,L"mlt",0,dir))return 9;
 // GetTempFileName creates an empty file. Never delete it: use sibling directory.
 Path p{};if(!append(p,dir)||!append(p,L".custody")||!CreateDirectoryW(p.text,nullptr))return 10;
 if(publish(p.text,nullptr,first)!=Publication::observed||publish(p.text,nullptr,first)!=Publication::conflict)return 11;
 if(publish(p.text,&first,next)!=Publication::observed||observe(p.text,next)!=Publication::observed)return 12;
 Evidence third=next;third.sequence=3;third.utc_seconds=3;
 if(!encode(next,w))return 13;third.previous=seal(w);
 Path torn{};Journal t{};if(!path(torn,p.text,3)||!journal(third,t))return 14;
 HANDLE h=CreateFileW(torn.text,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 15;
 DWORD wrote=0;bool ok=WriteFile(h,t.bytes,SIZE+1,&wrote,nullptr)&&wrote==SIZE+1&&FlushFileBuffers(h);
 if(!CloseHandle(h))ok=false;
 if(!ok||observe(p.text,third)!=Publication::io_uncertain||publish(p.text,&next,third)!=Publication::conflict)return 16;
 return observe(p.text,next)==Publication::observed?0:17;
}
