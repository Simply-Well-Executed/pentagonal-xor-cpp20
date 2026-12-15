// SPDX-License-Identifier: 0BSD
#pragma once
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error DEKATONGUE requires native Windows MSVC
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include "DEKATONGUE_CUSTODY.hpp"
namespace SWE::HENDECADI::DEKATONGUE::CUSTODY::WINDOWS {
inline constexpr unsigned PATH_CAP=260;
inline constexpr U64 MAX_BYTES=sizeof(HEADER)-1+U64(LAPS)*CAP;
// Caller supplies a dedicated, externally provisioned evidence directory.
// Lexical and reparse checks are not a race-free directory sandbox.
class STORE {
 wchar_t stage_[PATH_CAP]{},final_[PATH_CAP]{};
 HANDLE writer_=INVALID_HANDLE_VALUE;
 bool configured_{},spent_{},closed_{},staged_read_{},published_{};
 U64 extent_{};
 static bool safe_directory(const wchar_t* dir) noexcept {
  if(!dir||!((dir[0]>=L'A'&&dir[0]<=L'Z')||(dir[0]>=L'a'&&dir[0]<=L'z'))||
     dir[1]!=L':'||dir[2]!=L'\\')return false;
  wchar_t root[4]{dir[0],L':',L'\\',0};
  if(GetDriveTypeW(root)!=DRIVE_FIXED)return false;
  wchar_t path[PATH_CAP]{};unsigned n=0;
  for(;dir[n];++n){
   if(n>=PATH_CAP-32)return false;
   wchar_t c=dir[n];
   if(n>=3&&(c==L':'||c==L'/'||c==L'*'||c==L'?'||c==L'.'))return false;
   if(n>=3&&c==L'\\'&&dir[n-1]==L'\\')return false;
   path[n]=c;
   if(n>2&&c==L'\\'){
    path[n]=0;
    DWORD a=GetFileAttributesW(path);
    if(a==INVALID_FILE_ATTRIBUTES||!(a&FILE_ATTRIBUTE_DIRECTORY)||(a&FILE_ATTRIBUTE_REPARSE_POINT))return false;
    path[n]=c;
   }
  }
  if(n<=3||dir[n-1]==L'\\'||dir[n-1]==L' ')return false;
  // Reject ambiguous trailing spaces in every path component.
  for(unsigned i=3;i<n;++i)if(dir[i]==L'\\'&&dir[i-1]==L' ')return false;
  DWORD a=GetFileAttributesW(path);
  return a!=INVALID_FILE_ATTRIBUTES&&(a&FILE_ATTRIBUTE_DIRECTORY)&&!(a&FILE_ATTRIBUTE_REPARSE_POINT);
 }
 static bool join(const wchar_t* dir,const wchar_t* name,wchar_t (&out)[PATH_CAP]) noexcept {
  unsigned i=0;for(;dir[i];++i){if(i>=PATH_CAP-1)return false;out[i]=dir[i];}
  if(i>=PATH_CAP-1)return false;out[i++]=L'\\';
  for(unsigned j=0;name[j];++j){if(i>=PATH_CAP-1)return false;out[i++]=name[j];}
  out[i]=0;return true;
 }
 static bool absent(const wchar_t* path) noexcept {
  if(GetFileAttributesW(path)!=INVALID_FILE_ATTRIBUTES)return false;
  return GetLastError()==ERROR_FILE_NOT_FOUND;
 }
 static bool read(const wchar_t* path,MANIFEST& out) noexcept {
  HANDLE f=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,
      FILE_FLAG_OPEN_REPARSE_POINT|FILE_FLAG_SEQUENTIAL_SCAN,nullptr);
  if(f==INVALID_HANDLE_VALUE)return false;
  BY_HANDLE_FILE_INFORMATION info{}; LARGE_INTEGER size{};
  bool ok=GetFileType(f)==FILE_TYPE_DISK&&GetFileInformationByHandle(f,&info)&&
    !(info.dwFileAttributes&(FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DIRECTORY))&&
    info.nNumberOfLinks==1&&GetFileSizeEx(f,&size)&&size.QuadPart>=0&&U64(size.QuadPart)<=MAX_BYTES;
  H::Stream hash;U64 total=0;H::Byte buf[4096]{};
  while(ok){
   DWORD got=0;
   if(!ReadFile(f,buf,sizeof(buf),&got,nullptr)){ok=false;break;}
   if(!got)break;
   if(got>MAX_BYTES-total||!hash.update(buf,got)){ok=false;break;}
   total+=got;
  }
  MANIFEST m{};
  if(ok)ok=total==U64(size.QuadPart)&&hash.finish(m.digest);
  if(!CloseHandle(f))ok=false;
  if(!ok)return false;
  m.extent=total;m.ready=true;out=m;return true;
 }
public:
 explicit STORE(const wchar_t* directory) noexcept {
  configured_=safe_directory(directory)&&join(directory,L"dekatongue.pending",stage_)&&join(directory,L"dekatongue.tsv",final_);
 }
 STORE(const STORE&)=delete;STORE& operator=(const STORE&)=delete;
 ~STORE(){if(writer_!=INVALID_HANDLE_VALUE)CloseHandle(writer_);}
 bool begin_new() noexcept {
  if(!configured_||spent_)return false;
  spent_=true;
  if(!absent(final_))return false;
  writer_=CreateFileW(stage_,GENERIC_WRITE,0,nullptr,CREATE_NEW,
      FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
  return writer_!=INVALID_HANDLE_VALUE;
 }
 bool append(const char* data,U size) noexcept {
  if(writer_==INVALID_HANDLE_VALUE||closed_||!data||!size||size>MAX_BYTES-extent_)return false;
  DWORD wrote=0;
  if(!WriteFile(writer_,data,size,&wrote,nullptr)||wrote!=size){
   CloseHandle(writer_);writer_=INVALID_HANDLE_VALUE;return false;
  }
  extent_+=wrote;return true;
 }
 bool flush_close() noexcept {
  if(writer_==INVALID_HANDLE_VALUE||closed_)return false;
  const bool flushed=FlushFileBuffers(writer_)!=FALSE;
  const bool released=CloseHandle(writer_)!=FALSE;
  writer_=INVALID_HANDLE_VALUE;closed_=flushed&&released;return closed_;
 }
 bool read_staged(MANIFEST& out) noexcept {
  if(!closed_||published_||staged_read_)return false;
  MANIFEST m{};
  if(!read(stage_,m)||m.extent!=extent_)return false;
  staged_read_=true;out=m;return true;
 }
 bool publish_no_replace() noexcept {
  if(!staged_read_||published_||!absent(final_))return false;
  // No MOVEFILE_REPLACE_EXISTING or COPY_ALLOWED.
  published_=MoveFileExW(stage_,final_,MOVEFILE_WRITE_THROUGH)!=FALSE;
  return published_;
 }
 bool read_final(MANIFEST& out) noexcept {
  return published_&&read(final_,out);
 }
};
inline constexpr bool POWER_LOSS_QUALIFIED=false,RELEASE_HOLD=true;
}
