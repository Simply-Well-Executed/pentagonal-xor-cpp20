/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_FART_DISPATCH_GUARD.hpp"
namespace F=PRINTEXAS::FART_RX;
// Independent local Win32 fixtures; never call enumerate, inspect or Download.
bool absent(const wchar_t* path) noexcept {
 return GetFileAttributesW(path)==INVALID_FILE_ATTRIBUTES&&GetLastError()==ERROR_FILE_NOT_FOUND;
}
bool write_blocked(const wchar_t* path,DWORD access) noexcept {
 HANDLE h=CreateFileW(path,access,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
  nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h!=INVALID_HANDLE_VALUE){CloseHandle(h);return false;}
 return GetLastError()==ERROR_SHARING_VIOLATION;
}
int main(){
 wchar_t root[MAX_PATH]{},dir[F::ID_CAP]{},output[F::ID_CAP]{};
 DWORD n=GetTempPathW(MAX_PATH,root);
 if(!n||n>=MAX_PATH||n>MAX_PATH-64)return 1;
 for(unsigned i=0;i<n;++i)dir[i]=root[i];
 const wchar_t prefix[]=L"fart-dispatch-";
 for(unsigned i=0;prefix[i];++i)dir[n++]=prefix[i];
 FILETIME ft{};GetSystemTimeAsFileTime(&ft);
 const F::U64 stamp=(F::U64(ft.dwHighDateTime)<<32)|ft.dwLowDateTime;
 for(unsigned i=0;i<16;++i)dir[n++]=L"0123456789abcdef"[(stamp>>(60-4*i))&15ULL];
 if(!CreateDirectoryW(dir,nullptr))return 2;
 for(unsigned i=0;i<n;++i)output[i]=dir[i];
 const wchar_t leaf[]=L"\\original.bin";
 for(unsigned i=0;leaf[i];++i)output[n+i]=leaf[i];
 F::DEVICE devices[1]={{L"fixture-id",L"fixture-name"}};
 F::INVENTORY v{devices,1,1,0};
 F::REQUEST r{devices[0],31,false};
 const auto mode=F::CAPTURE_MODE::BMP;
 using S=F::INTENT_STATUS;
 wchar_t ip[F::ID_CAP]{},ep[F::ID_CAP]{};
 if(!F::intent_name(dir,r.acquisition,ip)||!F::terminal_name(dir,r.acquisition,ep))return 3;
 F::ATTEMPT a;
 {F::DISPATCH_GUARD g;
  if(g.begin(a,v,r,L"item",dir,output,3,mode)!=S::invalid||!absent(ip))return 4;}
 r.authorized=true;
 {F::DISPATCH_GUARD g;
  if(g.begin(a,v,r,L"item",dir,ep,3,mode)!=S::invalid||!absent(ip)||!absent(ep))return 5;}
 {F::DISPATCH_GUARD g;
  if(g.begin(a,v,r,L"item",dir,output,3,mode)!=S::observed||
     g.check(v,r,L"item",output,3,mode)!=S::observed||
     !write_blocked(ip,GENERIC_WRITE)||!write_blocked(ip,DELETE)||
     !absent(output)||!absent(ep))return 6;
  F::ATTEMPT second;F::DISPATCH_GUARD duplicate;
  if(duplicate.begin(second,v,r,L"item",dir,output,3,mode)!=S::conflict||
     duplicate.check(v,r,L"item",output,3,mode)==S::observed||
     g.begin(second,v,r,L"item",dir,output,3,mode)!=S::invalid)return 7;
  F::TERMINAL cancelled{};cancelled.receipt={31,0,F::TRANSFER::CANCELLED,E_ABORT};
  if(F::publish_terminal(dir,v,r,L"item",output,3,cancelled,mode)!=S::observed||
     g.check(v,r,L"item",output,3,mode)!=S::observed)return 8;
  F::TERMINAL result{};
  if(F::recover_terminal(dir,v,r,L"item",output,3,result,mode)!=S::observed||
     result.receipt.state!=F::TRANSFER::CANCELLED)return 9;
  if(g.check(v,r,L"other",output,3,mode)!=S::conflict||
     g.check(v,r,L"item",output,3,mode)==S::observed)return 10;
 }
 HANDLE probe=CreateFileW(ip,GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
  nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(probe==INVALID_HANDLE_VALUE||!CloseHandle(probe))return 11;
 // Independent torn record with no seal: never dispatch or overwrite.
 r.acquisition=32;
 if(!F::intent_name(dir,32,ip)||!F::terminal_name(dir,32,ep))return 12;
 HANDLE torn=CreateFileW(ip,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(torn==INVALID_HANDLE_VALUE)return 13;
 const unsigned char marker=0x5a;DWORD wrote=0;
 bool ok=WriteFile(torn,&marker,1,&wrote,nullptr)&&wrote==1&&FlushFileBuffers(torn);
 if(!CloseHandle(torn)||!ok)return 14;
 F::ATTEMPT b;F::DISPATCH_GUARD g;
 if(g.begin(b,v,r,L"item",dir,output,3,mode)!=S::conflict||!absent(ep)||!absent(output))return 15;
 HANDLE h=CreateFileW(ip,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 16;
 LARGE_INTEGER size{};DWORD got=0;unsigned char value=0;
 ok=GetFileSizeEx(h,&size)&&size.QuadPart==1&&ReadFile(h,&value,1,&got,nullptr)&&got==1&&value==marker;
 if(!CloseHandle(h)||!ok)return 17;
 return 0;
}
