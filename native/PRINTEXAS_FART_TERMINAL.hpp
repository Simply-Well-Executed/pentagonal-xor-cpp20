// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_FART_INTENT.hpp"
namespace PRINTEXAS::FART_RX {
// Terminal evidence is not a new authorization. Intent without an observed
// terminal is uncertain after restart and must never trigger automatic retry.
inline constexpr unsigned TERMINAL_BODY=128,TERMINAL_SIZE=160;
struct TERMINAL_WIRE { BYTE bytes[TERMINAL_SIZE]{}; };
struct TERMINAL { RECEIPT receipt{}; FILE_WITNESS original{}; };
inline U64 terminal_get(const BYTE* p) noexcept {
 U64 v=0;for(unsigned i=0;i<8;++i)v|=U64(p[i])<<(8*i);return v;
}
inline bool terminal_hash(TERMINAL_WIRE& w) noexcept {
 BCRYPT_ALG_HANDLE a=nullptr;BCRYPT_HASH_HANDLE h=nullptr;
 NTSTATUS s=BCryptOpenAlgorithmProvider(&a,BCRYPT_SHA256_ALGORITHM,nullptr,0);
 if(s>=0)s=BCryptCreateHash(a,&h,nullptr,0,nullptr,0,0);
 if(s>=0)s=BCryptHashData(h,w.bytes,TERMINAL_BODY,0);
 if(s>=0)s=BCryptFinishHash(h,w.bytes+TERMINAL_BODY,32,0);
 if(h)BCryptDestroyHash(h);if(a)BCryptCloseAlgorithmProvider(a,0);
 return s>=0;
}
inline bool terminal_equal(const TERMINAL_WIRE& a,const TERMINAL_WIRE& b) noexcept {
 unsigned diff=0;for(unsigned i=0;i<TERMINAL_SIZE;++i)diff|=a.bytes[i]^b.bytes[i];return !diff;
}
inline bool terminal_name(const wchar_t* directory,U64 id,wchar_t (&out)[ID_CAP]) noexcept {
 wchar_t name[ID_CAP]{};if(!intent_name(directory,id,name))return false;
 unsigned n=0;while(name[n])++n;if(n<4)return false;
 // Replace ".bin" with ".end", same size; preserve original intent.
 name[n-3]=L'e';name[n-2]=L'n';name[n-1]=L'd';
 for(unsigned i=0;i<ID_CAP;++i)out[i]=name[i];return true;
}
inline bool terminal_encode(const INTENT_WIRE& intent,const TERMINAL& t,TERMINAL_WIRE& out) noexcept {
 INTENT_WIRE canonical=intent;
 if(!intent_digest(canonical)||!intent_same(canonical,intent))return false;
 const auto& r=t.receipt;const auto& w=t.original;
 if(!r.acquisition||r.acquisition!=terminal_get(intent.bytes+8)||r.bytes>terminal_get(intent.bytes+16))return false;
 if(r.state!=TRANSFER::COMPLETE&&r.state!=TRANSFER::FAILED&&r.state!=TRANSFER::CANCELLED&&r.state!=TRANSFER::UNCERTAIN)return false;
 if(r.state==TRANSFER::COMPLETE){
  if(!r.bytes||r.bytes!=w.length||r.native_error!=0)return false;
 }else{
  DIGEST zero{};if(w.length||w.volume||w.index_high||w.index_low||!equal_digest(w.digest,zero))return false;
 }
 TERMINAL_WIRE z{};
 intent_word(z.bytes,0x46415254454e4431ULL);intent_word(z.bytes+8,r.acquisition);
 intent_word(z.bytes+16,static_cast<U64>(r.state));intent_word(z.bytes+24,r.bytes);
 intent_word(z.bytes+32,static_cast<unsigned long>(r.native_error));
 intent_word(z.bytes+40,w.volume);intent_word(z.bytes+48,(U64(w.index_high)<<32)|w.index_low);
 for(unsigned i=0;i<32;++i){z.bytes[56+i]=intent.bytes[INTENT_BODY+i];z.bytes[88+i]=w.digest.value[i];}
 intent_word(z.bytes+120,w.length);
 if(!terminal_hash(z))return false;out=z;return true;
}
inline bool terminal_decode(const INTENT_WIRE& intent,const TERMINAL_WIRE& wire,TERMINAL& out) noexcept {
 if(terminal_get(wire.bytes)!=0x46415254454e4431ULL||terminal_get(wire.bytes+16)>static_cast<U64>(TRANSFER::UNCERTAIN)||
 terminal_get(wire.bytes+32)>0xffffffffULL||terminal_get(wire.bytes+40)>0xffffffffULL)return false;
 TERMINAL t{};t.receipt={terminal_get(wire.bytes+8),terminal_get(wire.bytes+24),static_cast<TRANSFER>(terminal_get(wire.bytes+16)),static_cast<long>(static_cast<unsigned long>(terminal_get(wire.bytes+32)))};
 t.original.length=terminal_get(wire.bytes+120);t.original.volume=DWORD(terminal_get(wire.bytes+40));
 U64 index=terminal_get(wire.bytes+48);t.original.index_high=DWORD(index>>32);t.original.index_low=DWORD(index);
 for(unsigned i=0;i<32;++i)t.original.digest.value[i]=wire.bytes[88+i];
 TERMINAL_WIRE canonical{};if(!terminal_encode(intent,t,canonical)||!terminal_equal(canonical,wire))return false;
 out=t;return true;
}
// Exact readback and live file identity for the terminal publication itself.
// No wire change; no claim of continuous write exclusion across writer close.
inline bool terminal_read_exact(HANDLE h,const TERMINAL_WIRE& expected) noexcept {
 if(h==INVALID_HANDLE_VALUE||!intent_plain(h))return false;
 LARGE_INTEGER zero{},size{};DWORD n=0;TERMINAL_WIRE actual{};
 return GetFileSizeEx(h,&size)&&size.QuadPart==TERMINAL_SIZE&&
  SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&
  ReadFile(h,actual.bytes,TERMINAL_SIZE,&n,nullptr)&&n==TERMINAL_SIZE&&
  GetFileSizeEx(h,&size)&&size.QuadPart==TERMINAL_SIZE&&terminal_equal(actual,expected);
}
inline bool terminal_same_identity(HANDLE a,HANDLE b) noexcept {
 BY_HANDLE_FILE_INFORMATION x{},y{};
 return a!=INVALID_HANDLE_VALUE&&b!=INVALID_HANDLE_VALUE&&intent_plain(a)&&intent_plain(b)&&
  GetFileInformationByHandle(a,&x)&&GetFileInformationByHandle(b,&y)&&
  (x.nFileIndexHigh||x.nFileIndexLow)&&(y.nFileIndexHigh||y.nFileIndexLow)&&
  x.dwVolumeSerialNumber==y.dwVolumeSerialNumber&&x.nFileIndexHigh==y.nFileIndexHigh&&
  x.nFileIndexLow==y.nFileIndexLow;
}
class TERMINAL_RECORD_GUARD {
 HANDLE h_=INVALID_HANDLE_VALUE;
 bool hold(const wchar_t* path,DWORD share,HANDLE predecessor,const TERMINAL_WIRE& expected) noexcept {
  if(h_!=INVALID_HANDLE_VALUE||!local_path(path)||predecessor==INVALID_HANDLE_VALUE)return false;
  HANDLE h=CreateFileW(path,GENERIC_READ,share,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
  if(h==INVALID_HANDLE_VALUE)return false;
  if(!terminal_same_identity(h,predecessor)||!terminal_read_exact(h,expected)){CloseHandle(h);return false;}
  h_=h;return true;
 }
public:
 TERMINAL_RECORD_GUARD()=default;
 TERMINAL_RECORD_GUARD(const TERMINAL_RECORD_GUARD&)=delete;
 TERMINAL_RECORD_GUARD& operator=(const TERMINAL_RECORD_GUARD&)=delete;
 ~TERMINAL_RECORD_GUARD(){if(h_!=INVALID_HANDLE_VALUE)CloseHandle(h_);}
 // The bridge admits existing writer access, but excludes ordinary deletion.
 bool hold_bridge(const wchar_t* path,HANDLE writer,const TERMINAL_WIRE& expected) noexcept {
  return hold(path,FILE_SHARE_READ|FILE_SHARE_WRITE,writer,expected);
 }
 // A new read-sharing handle excludes ordinary writers and deleters.
 bool hold_final(const wchar_t* path,const TERMINAL_RECORD_GUARD& bridge,const TERMINAL_WIRE& expected) noexcept {
  return hold(path,FILE_SHARE_READ,bridge.h_,expected);
 }
 bool check(const TERMINAL_WIRE& expected) const noexcept{return terminal_read_exact(h_,expected);}
 bool matches(HANDLE h) const noexcept{return terminal_same_identity(h_,h);}
};
// Keep the observed original open with read-only sharing across terminal
// publication and its separate readback. This prevents ordinary competing
// Win32 writers/deleters during the critical section, not permanent
// immutability, protected-directory enforcement or privileged mutation.
class TERMINAL_ORIGINAL_GUARD {
 HANDLE h_=INVALID_HANDLE_VALUE;
public:
 TERMINAL_ORIGINAL_GUARD()=default;
 TERMINAL_ORIGINAL_GUARD(const TERMINAL_ORIGINAL_GUARD&)=delete;
 TERMINAL_ORIGINAL_GUARD& operator=(const TERMINAL_ORIGINAL_GUARD&)=delete;
 ~TERMINAL_ORIGINAL_GUARD(){if(h_!=INVALID_HANDLE_VALUE)CloseHandle(h_);}
 bool hold(const wchar_t* path,U64 cap,const FILE_WITNESS& expected) noexcept {
  if(h_!=INVALID_HANDLE_VALUE||!valid_id(path))return false;
  HANDLE h=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
  if(h==INVALID_HANDLE_VALUE)return false;
  FILE_WITNESS observed{};
  if(!capture_witness(h,cap,observed)||!same_file_witness(expected,observed)){CloseHandle(h);return false;}
  h_=h;return true;
 }
 bool check(U64 cap,const FILE_WITNESS& expected) const noexcept {
  FILE_WITNESS observed{};
  return h_!=INVALID_HANDLE_VALUE&&capture_witness(h_,cap,observed)&&same_file_witness(expected,observed);
 }
};
inline INTENT_STATUS recover_terminal(const wchar_t* dir,const INVENTORY& v,const REQUEST& r,const wchar_t* item,const wchar_t* output,U64 cap,TERMINAL& out,CAPTURE_MODE mode=CAPTURE_MODE::BMP) noexcept {
 INTENT_WIRE intent{};wchar_t name[ID_CAP]{};
 if(!make_intent(v,r,item,output,cap,intent,mode)||!terminal_name(dir,r.acquisition,name))return INTENT_STATUS::invalid;
 wchar_t intent_path[ID_CAP]{};
 INTENT_GUARD intent_guard;
 if(!intent_name(dir,r.acquisition,intent_path)||
    intent_guard.hold(intent_path,intent)!=INTENT_STATUS::observed)return INTENT_STATUS::uncertain;
 HANDLE h=CreateFileW(name,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return INTENT_STATUS::uncertain;
 struct RECORD_HANDLE {HANDLE h;~RECORD_HANDLE(){if(h!=INVALID_HANDLE_VALUE)CloseHandle(h);}} record_handle{h};
 TERMINAL_WIRE wire{};DWORD n=0;LARGE_INTEGER size{};
 bool ok=intent_plain(h)&&GetFileSizeEx(h,&size)&&size.QuadPart==TERMINAL_SIZE&&ReadFile(h,wire.bytes,TERMINAL_SIZE,&n,nullptr)&&n==TERMINAL_SIZE;
 if(!ok)return INTENT_STATUS::uncertain;
 TERMINAL t{};if(!terminal_decode(intent,wire,t))return INTENT_STATUS::conflict;
 TERMINAL_ORIGINAL_GUARD original_guard;
 if(t.receipt.state==TRANSFER::COMPLETE&&!original_guard.hold(output,cap,t.original))return INTENT_STATUS::conflict;
 // Re-read intent, original (when COMPLETE) and terminal while all
 // three ordinary read-sharing handles remain in scope.
 if((t.receipt.state==TRANSFER::COMPLETE&&!original_guard.check(cap,t.original))||
    intent_guard.check(intent)!=INTENT_STATUS::observed||
    !terminal_read_exact(h,wire))return INTENT_STATUS::uncertain;
 record_handle.h=INVALID_HANDLE_VALUE;
 if(!CloseHandle(h))return INTENT_STATUS::uncertain;
 out=t;return INTENT_STATUS::observed;
}
inline INTENT_STATUS publish_terminal(const wchar_t* dir,const INVENTORY& v,const REQUEST& r,const wchar_t* item,const wchar_t* output,U64 cap,const TERMINAL& t,CAPTURE_MODE mode=CAPTURE_MODE::BMP) noexcept {
 INTENT_WIRE intent{};TERMINAL_WIRE w{};wchar_t name[ID_CAP]{};
 if(!make_intent(v,r,item,output,cap,intent,mode)||!terminal_name(dir,r.acquisition,name)||!terminal_encode(intent,t,w))return INTENT_STATUS::invalid;
 wchar_t intent_path[ID_CAP]{};
 INTENT_GUARD intent_guard;
 if(!intent_name(dir,r.acquisition,intent_path)||
    intent_guard.hold(intent_path,intent)!=INTENT_STATUS::observed)return INTENT_STATUS::uncertain;
 TERMINAL_ORIGINAL_GUARD original_guard;
 if(t.receipt.state==TRANSFER::COMPLETE&&!original_guard.hold(output,cap,t.original))return INTENT_STATUS::conflict;
 HANDLE h=CreateFileW(name,GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE){DWORD e=GetLastError();return e==ERROR_FILE_EXISTS||e==ERROR_ALREADY_EXISTS?INTENT_STATUS::conflict:INTENT_STATUS::uncertain;}
 DWORD n=0;bool ok=intent_plain(h)&&WriteFile(h,w.bytes,TERMINAL_BODY,&n,nullptr)&&n==TERMINAL_BODY&&FlushFileBuffers(h);
 if(ok)ok=WriteFile(h,w.bytes+TERMINAL_BODY,32,&n,nullptr)&&n==32&&FlushFileBuffers(h);
 TERMINAL_RECORD_GUARD bridge;
 if(ok)ok=terminal_read_exact(h,w)&&bridge.hold_bridge(name,h,w);
 if(!CloseHandle(h))ok=false;
 // No ordinary pathname deletion is allowed while the bridge is held.
 // A competing writer during the writer-close/final-open interval can
 // prevent observation; preserve uncertain output rather than retry.
 TERMINAL_RECORD_GUARD final_guard;
 if(!ok||!final_guard.hold_final(name,bridge,w))return INTENT_STATUS::uncertain;
 TERMINAL back{};TERMINAL_WIRE observed{};
 if(recover_terminal(dir,v,r,item,output,cap,back,mode)!=INTENT_STATUS::observed||
    !terminal_encode(intent,back,observed)||!terminal_equal(w,observed)||
    (t.receipt.state==TRANSFER::COMPLETE&&!original_guard.check(cap,t.original))||
    intent_guard.check(intent)!=INTENT_STATUS::observed||
    !final_guard.check(w))return INTENT_STATUS::uncertain;
 return INTENT_STATUS::observed;
}
}
