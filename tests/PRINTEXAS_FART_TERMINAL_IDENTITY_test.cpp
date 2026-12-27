/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_FART_TERMINAL.hpp"
namespace F=PRINTEXAS::FART_RX;
bool child(const wchar_t* dir,const wchar_t* leaf,wchar_t (&out)[F::ID_CAP]) noexcept {
 unsigned n=0;
 for(;dir[n];++n){if(n==F::ID_CAP-1)return false;out[n]=dir[n];}
 for(unsigned i=0;leaf[i];++i){if(n==F::ID_CAP-1)return false;out[n++]=leaf[i];}
 out[n]=0;return true;
}
HANDLE create_wire(const wchar_t* path,const F::TERMINAL_WIRE& w) noexcept {
 HANDLE h=CreateFileW(path,GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ,nullptr,CREATE_NEW,
  FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return h;
 DWORD n=0;
 if(!WriteFile(h,w.bytes,F::TERMINAL_SIZE,&n,nullptr)||n!=F::TERMINAL_SIZE||!FlushFileBuffers(h)){
  CloseHandle(h);return INVALID_HANDLE_VALUE;
 }
 return h;
}
bool blocked(const wchar_t* path,DWORD access) noexcept {
 HANDLE h=CreateFileW(path,access,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
  nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h!=INVALID_HANDLE_VALUE){CloseHandle(h);return false;}
 return GetLastError()==ERROR_SHARING_VIOLATION;
}
int main(){
 wchar_t root[MAX_PATH]{},dir[F::ID_CAP]{},a[F::ID_CAP]{},b[F::ID_CAP]{},out[F::ID_CAP]{};
 DWORD n=GetTempPathW(MAX_PATH,root);
 if(!n||n>=MAX_PATH||n>MAX_PATH-64)return 1;
 for(unsigned i=0;i<n;++i)dir[i]=root[i];
 const wchar_t prefix[]=L"fart-terminal-id-";
 for(unsigned i=0;prefix[i];++i)dir[n++]=prefix[i];
 FILETIME ft{};GetSystemTimeAsFileTime(&ft);
 const F::U64 stamp=(F::U64(ft.dwHighDateTime)<<32)|ft.dwLowDateTime;
 for(unsigned i=0;i<16;++i)dir[n++]=L"0123456789abcdef"[(stamp>>(60-4*i))&15ULL];
 if(!CreateDirectoryW(dir,nullptr)||!child(dir,L"\\a.end",a)||
    !child(dir,L"\\b.end",b)||!child(dir,L"\\original.bin",out))return 2;
 F::DEVICE devices[1]={{L"fixture-id",L"fixture-name"}};
 F::INVENTORY v{devices,1,1,0};F::REQUEST r{devices[0],41,true};
 F::INTENT_WIRE intent{};F::TERMINAL cancelled{};F::TERMINAL_WIRE w{};
 cancelled.receipt={41,0,F::TRANSFER::CANCELLED,E_ABORT};
 if(!F::make_intent(v,r,L"item",out,3,intent)||!F::terminal_encode(intent,cancelled,w))return 3;
 auto wrong=w;wrong.bytes[0]^=1;
 HANDLE writer=create_wire(a,w),second=create_wire(b,w);
 if(writer==INVALID_HANDLE_VALUE||second==INVALID_HANDLE_VALUE)return 4;
 if(F::terminal_same_identity(writer,second)||!F::terminal_read_exact(second,w)||
    !CloseHandle(second))return 5;
 {
  F::TERMINAL_RECORD_GUARD bridge;
  // Same bytes on a distinct live file must not authorize the handoff.
  if(bridge.hold_bridge(b,writer,w)||bridge.hold_bridge(a,writer,wrong)||
     !bridge.hold_bridge(a,writer,w)||!bridge.matches(writer)||
     !blocked(a,GENERIC_WRITE)||!blocked(a,DELETE))return 6;
  if(!CloseHandle(writer)||!blocked(a,DELETE))return 7;
  // The documented bridge-only window admits ordinary writes; probe
  // access without changing bytes, and require final guard to reject it.
  HANDLE competitor=CreateFileW(a,GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
   nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
  if(competitor==INVALID_HANDLE_VALUE)return 8;
  F::TERMINAL_RECORD_GUARD final_guard;
  const bool denied=!final_guard.hold_final(a,bridge,w);
  if(!CloseHandle(competitor)||!denied)return 9;
  if(final_guard.hold_final(b,bridge,w)||final_guard.hold_final(a,bridge,wrong)||
     !final_guard.hold_final(a,bridge,w)||!final_guard.check(w)||final_guard.check(wrong)||
     final_guard.hold_final(a,bridge,w)||!blocked(a,GENERIC_WRITE)||!blocked(a,DELETE))return 10;
 }
 // Verify release of scoped protection; do not write or delete evidence.
 HANDLE probe=CreateFileW(a,GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
  nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(probe==INVALID_HANDLE_VALUE||!CloseHandle(probe))return 11;
 // Exercise actual publication and restart observation, no provider calls.
 using S=F::INTENT_STATUS;
 if(F::publish_intent(dir,v,r,L"item",out,3)!=S::observed||
    F::publish_terminal(dir,v,r,L"item",out,3,cancelled)!=S::observed)return 12;
 F::TERMINAL back{};
 if(F::recover_terminal(dir,v,r,L"item",out,3,back)!=S::observed||
    back.receipt.state!=F::TRANSFER::CANCELLED||back.receipt.acquisition!=41||
    F::publish_terminal(dir,v,r,L"item",out,3,cancelled)!=S::conflict)return 13;
 return 0;
}
