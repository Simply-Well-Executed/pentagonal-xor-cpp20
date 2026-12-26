// SPDX-License-Identifier: 0BSD
#include "GAS_QUALIFICATION_ARTIFACTS_R30.hpp"
namespace Q=milletstoned::lot41::qualification;
namespace V=Q::v02;namespace A=Q::artifacts;
// Synthetic manifest only, never a real native execution receipt.
V::Evidence sample(){
 V::Evidence e{};auto& r=e.original;
 r.head.bytes[0]=1;r.msvc_version=1940;r.cmake_major=3;r.cmake_minor=30;
 r.native_windows_msvc=true;r.clean_source=true;e.ps_major=7;e.ps_minor=7;
 e.configure={1000,2000};e.build={2000,3000};
 for(unsigned i=0;i<4;++i){
  r.tests[i].id=static_cast<Q::Test>(i+1);r.tests[i].executed=true;
  e.tests[i]={{3000+100*i,3100+100*i},1,1,{}};
 }
 return e;
}
int main(){
 auto e=sample();
 // Independently enumerated field addresses, not the production role mapper.
 Q::Digest* fields[]={
  &e.original.source_manifest,&e.original.toolchain,&e.original.build_log,&e.original.ctest_log,
  &e.sdk_manifest,&e.powershell_binary,&e.configure_log,
  &e.original.tests[0].executable,&e.original.tests[0].log,&e.tests[0].junit,
  &e.original.tests[1].executable,&e.original.tests[1].log,&e.tests[1].junit,
  &e.original.tests[2].executable,&e.original.tests[2].log,&e.tests[2].junit,
  &e.original.tests[3].executable,&e.original.tests[3].log,&e.tests[3].junit};
 static_assert(sizeof(fields)/sizeof(fields[0])==19);
 for(unsigned i=0;i<19;++i)fields[i]->bytes[0]=static_cast<Q::M::B>(i+1);
 for(unsigned i=0;i<19;++i){
  Q::Digest d{};if(!A::expected(e,static_cast<A::Role>(i),d)||d.bytes[0]!=i+1)return 1;
 }
 Q::Digest sentinel{};sentinel.bytes[0]=99;
 if(A::expected(e,static_cast<A::Role>(19),sentinel)||sentinel.bytes[0]!=99)return 2;
 // Published SHA-256 known-answer vector for ASCII abc. Every role gets
 // its own CREATE_NEW file, even though this synthetic content matches.
 const Q::M::B abc_sha[32]={
  0xba,0x78,0x16,0xbf,0x8f,0x01,0xcf,0xea,0x41,0x41,0x40,0xde,0x5d,0xae,0x22,0x23,
  0xb0,0x03,0x61,0xa3,0x96,0x17,0x7a,0x9c,0xb4,0x10,0xff,0x61,0xf2,0x00,0x15,0xad};
 for(auto* d:fields)for(unsigned j=0;j<32;++j)d->bytes[j]=abc_sha[j];
 wchar_t root[MAX_PATH]{},dir[MAX_PATH]{},names[20][MAX_PATH]{};
 DWORD n=GetTempPathW(MAX_PATH,root);if(!n||n>MAX_PATH-48)return 3;
 for(DWORD i=0;i<n;++i)dir[i]=root[i];
 const wchar_t prefix[]=L"r30-artifacts-";unsigned at=n;
 for(unsigned i=0;prefix[i];++i)dir[at++]=prefix[i];
 FILETIME t{};GetSystemTimeAsFileTime(&t);
 const auto stamp=(static_cast<unsigned long long>(t.dwHighDateTime)<<32)|t.dwLowDateTime;
 for(unsigned i=0;i<16;++i)dir[at++]=L"0123456789abcdef"[(stamp>>(60-4*i))&15ULL];
 dir[at]=0;
 if(!A::fixed_path(dir)||!CreateDirectoryW(dir,nullptr))return 4;
 A::Plan p{};p.total_cap=57;
 for(unsigned i=0;i<20;++i){
  unsigned off=0;for(;dir[off];++off)names[i][off]=dir[off];
  names[i][off++]=L'\\';names[i][off++]=L'a';names[i][off++]=wchar_t(L'0'+i/10);
  names[i][off++]=wchar_t(L'0'+i%10);names[i][off]=0;
  if(i==19)break; // missing-path fixture, never created
  p.entries[i]={static_cast<A::Role>(i),names[i],3};
  HANDLE h=CreateFileW(names[i],GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
  if(h==INVALID_HANDLE_VALUE)return 5;
  const unsigned char data[]={0x61,0x62,0x63};DWORD wrote=0;
  const bool ok=WriteFile(h,data,3,&wrote,nullptr)&&wrote==3&&FlushFileBuffers(h);
  const bool closed=CloseHandle(h)!=0;if(!ok||!closed)return 6;
 }
 if(!A::verify(e,p))return 7;
 auto bad=p;bad.total_cap=56;if(A::verify(e,bad))return 8;
 bad=p;bad.total_cap=A::TOTAL_LIMIT+1;if(A::verify(e,bad))return 9;
 bad=p;bad.entries[0].length=0;if(A::verify(e,bad))return 10;
 bad=p;bad.total_cap=58;bad.entries[0].length=4;if(A::verify(e,bad))return 11;
 bad=p;bad.entries[1].role=A::Role::source;if(A::verify(e,bad))return 12;
 bad=p;bad.entries[18].path=names[19];if(A::verify(e,bad))return 13;
 bad=p;bad.entries[18].path=names[0];if(A::verify(e,bad))return 14;
 bad=p;bad.entries[0].path=L"relative";if(A::verify(e,bad))return 15;
 auto changed=e;changed.tests[3].junit.bytes[31]^=1;
 if(A::verify(changed,p))return 16;
 // Ensure all retained handles were released even on late rejection.
 HANDLE probe=CreateFileW(names[0],GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
  nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(probe==INVALID_HANDLE_VALUE||!CloseHandle(probe))return 17;
 if(!A::verify(e,p)||A::LOT42_AUTHORIZED||!A::RELEASE_HOLD)return 18;
 return 0;
}
