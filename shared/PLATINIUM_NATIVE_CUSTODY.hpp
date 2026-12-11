// SPDX-License-Identifier: 0BSD
#pragma once
#include "PLATINIUM_ATOMIC_CUSTODY.hpp"
#include "THAIZARKEEPERS_RECOVERY.hpp"

namespace GLONASS::PLATINIUM::ATOMIC_CUSTODY::NATIVE {
namespace N=::DAVINCI::OPTIMAL::NATIVE_SAVE;
// Trusted private local directory; cooperating writers use the same lock.
// No overwrite, deletion, automatic promotion or fresh ACK on recovery.
class STORE final {
 const wchar_t* directory_;
 HANDLE lock_=INVALID_HANDLE_VALUE;
 N::PATH intent_{},state_{},pending_{};
 static bool name(N::PATH& p,const wchar_t* dir,U64 lineage,U64 tx,const wchar_t* suffix) noexcept {
 unsigned n=0;
 return dir&&*dir&&N::APPEND(p,n,dir)&&N::APPEND(p,n,L"\\platinium-")&&
 N::NUMBER(p,n,lineage)&&N::APPEND(p,n,L"-")&&N::NUMBER(p,n,tx)&&N::APPEND(p,n,suffix);
 }
 static bool read(const N::PATH&p,WIRE&out) noexcept {
 HANDLE h=CreateFileW(p.text,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;
 LARGE_INTEGER size{};BY_HANDLE_FILE_INFORMATION info{};DWORD count=0;WIRE w{};
 bool ok=GetFileInformationByHandle(h,&info)&&!(info.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))&&
 GetFileSizeEx(h,&size)&&size.QuadPart==SIZE&&ReadFile(h,w.bytes,SIZE,&count,nullptr)&&count==SIZE;
 if(!CloseHandle(h))ok=false;
 if(ok)out=w;return ok;
 }
 static bool write_new(const N::PATH&p,const WIRE&w) noexcept {
 HANDLE h=CreateFileW(p.text,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;
 DWORD count=0;
 bool ok=WriteFile(h,w.bytes,SIZE,&count,nullptr)&&count==SIZE;
 if(ok)ok=FlushFileBuffers(h)!=0;
 if(!CloseHandle(h))ok=false;
 return ok;
 }
public:
 explicit STORE(const wchar_t* directory) noexcept:directory_(directory){}
 STORE(const STORE&)=delete;STORE& operator=(const STORE&)=delete;
 ~STORE(){if(lock_!=INVALID_HANDLE_VALUE)CloseHandle(lock_);}
 bool begin(U64 lineage,U64 transaction) noexcept {
 if(lock_!=INVALID_HANDLE_VALUE||!lineage||!transaction)return false;
 N::PATH p{};
 if(!name(p,directory_,lineage,0,L".lock")||!name(intent_,directory_,lineage,transaction,L".intent")||
 !name(state_,directory_,lineage,transaction,L".state")||!name(pending_,directory_,lineage,transaction,L".pending"))return false;
 lock_=CreateFileW(p.text,GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(lock_==INVALID_HANDLE_VALUE)return false;
 BY_HANDLE_FILE_INFORMATION info{};
 if(!GetFileInformationByHandle(lock_,&info)||(info.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))){end();return false;}
 return true;
 }
 bool end() noexcept {if(lock_==INVALID_HANDLE_VALUE)return false;HANDLE h=lock_;lock_=INVALID_HANDLE_VALUE;return CloseHandle(h)!=0;}
 bool write_intent(const WIRE&w) noexcept {return lock_!=INVALID_HANDLE_VALUE&&write_new(intent_,w);}
 bool read_intent(WIRE&w) noexcept {return lock_!=INVALID_HANDLE_VALUE&&read(intent_,w);}
 bool write_state(const WIRE&w) noexcept {
 if(lock_==INVALID_HANDLE_VALUE)return false;
 WIRE intent{},check{};
 if(!read(intent_,intent)||!same(intent,w)||!write_new(pending_,w)||!read(pending_,check)||!same(check,w))return false;
 return MoveFileExW(pending_.text,state_.text,MOVEFILE_WRITE_THROUGH)!=0;
 }
 bool read_state(WIRE&w) noexcept {return lock_!=INVALID_HANDLE_VALUE&&read(state_,w);}
};
}
