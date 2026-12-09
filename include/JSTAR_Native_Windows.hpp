// SPDX-License-Identifier: 0BSD
#pragma once
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error JSTAR requires native Windows MSVC.
#endif
#include <Windows.h>
namespace JSTAR::Native {
using U64=unsigned long long;
static_assert(sizeof(DWORD)==4 && sizeof(U64)==8 && sizeof(wchar_t)==2);
inline constexpr DWORD capacity=1024;
enum class State : unsigned {
    unavailable, invalid_request, process_open_failed, birth_unavailable,
    birth_mismatch, exited, path_unavailable, path_mismatch,
    file_open_failed, file_identity_failed, changed, close_failed,
    observed_path_candidate
};
// Candidate is deliberately NOT an admission or mapped-image attestation.
struct Receipt {
    State state{State::unavailable};
    DWORD error{},pid{};
    U64 birth{};
    FILE_ID_INFO file_id{};
    wchar_t path[capacity]{};
};
constexpr U64 ticks(FILETIME t) noexcept {
    return (U64(t.dwHighDateTime)<<32)|U64(t.dwLowDateTime);
}
inline bool birth_of(HANDLE h,U64& b) noexcept {
    FILETIME c{},e{},k{},u{};
    if(!GetProcessTimes(h,&c,&e,&k,&u)) return false;
    b=ticks(c);return b!=0;
}
inline bool alive(HANDLE h) noexcept {return WaitForSingleObject(h,0)==WAIT_TIMEOUT;}
inline bool same(const wchar_t* a,const wchar_t* b) noexcept {
    return CompareStringOrdinal(a,-1,b,-1,TRUE)==CSTR_EQUAL;
}
inline bool image(HANDLE h,wchar_t* p) noexcept {
    DWORD n=capacity;
    return QueryFullProcessImageNameW(h,0,p,&n)&&n>0&&n<capacity&&p[n]==0;
}
inline bool ordinary_path(const wchar_t* p) noexcept {
    if(!p||!p[0]) return false;
    const wchar_t c=p[0];
    if(!((c>=L'A'&&c<=L'Z')||(c>=L'a'&&c<=L'z'))||
       p[1]!=L':'||p[2]!=L'\\'||!p[3]) return false;
    const wchar_t* segment=p+3;
    for(const wchar_t* q=segment;;++q) {
        const auto ch=*q;
        if(ch==L':'||ch==L'/'||ch==L'?'||ch==L'*'||ch==L'<'||
           ch==L'>'||ch==L'"'||ch==L'|'||(ch&&ch<32)) return false;
        if(!ch||ch==L'\\') {
            if(q==segment||q[-1]==L'.'||q[-1]==L' ') return false;
            if(!ch) break;
            segment=q+1;
        }
    }
    wchar_t root[]{c,L':',L'\\',0};
    return GetDriveTypeW(root)==DRIVE_FIXED;
}
inline bool file_stamp(HANDLE h,FILE_ID_INFO& id,FILE_BASIC_INFO& b,
                       FILE_STANDARD_INFO& s) noexcept {
    return GetFileType(h)==FILE_TYPE_DISK &&
        GetFileInformationByHandleEx(h,FileIdInfo,&id,sizeof(id)) &&
        GetFileInformationByHandleEx(h,FileBasicInfo,&b,sizeof(b)) &&
        GetFileInformationByHandleEx(h,FileStandardInfo,&s,sizeof(s)) &&
        !s.Directory&&!s.DeletePending&&s.NumberOfLinks==1&&
        !(b.FileAttributes&(FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DEVICE|
          FILE_ATTRIBUTE_OFFLINE|FILE_ATTRIBUTE_RECALL_ON_OPEN|FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS));
}
inline bool stable(const FILE_ID_INFO& a,const FILE_ID_INFO& b,
                   const FILE_BASIC_INFO& x,const FILE_BASIC_INFO& y,
                   const FILE_STANDARD_INFO& m,const FILE_STANDARD_INFO& n) noexcept {
    if(a.VolumeSerialNumber!=b.VolumeSerialNumber||x.FileAttributes!=y.FileAttributes||
       x.ChangeTime.QuadPart!=y.ChangeTime.QuadPart||
       x.LastWriteTime.QuadPart!=y.LastWriteTime.QuadPart||
       m.EndOfFile.QuadPart!=n.EndOfFile.QuadPart||m.NumberOfLinks!=n.NumberOfLinks) return false;
    for(unsigned i=0;i<16;++i) if(a.FileId.Identifier[i]!=b.FileId.Identifier[i]) return false;
    return true;
}
// Caller-provided birth is exact FILETIME ticks from a trusted observation.
// No rounding window, name-based fallback, or PID-only admission.
// The file handle is borrowed only for the callback; callback must not close it.
// Callback success means candidate evidence collected, never policy admission.
template<class Observe> Receipt capture(DWORD pid,U64 expected_birth,Observe& observe) noexcept {
    Receipt r{};r.pid=pid;
    if(!pid||!expected_birth){r.state=State::invalid_request;return r;}
    HANDLE process=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION|SYNCHRONIZE,FALSE,pid);
    if(!process){r.state=State::process_open_failed;r.error=GetLastError();return r;}
    HANDLE file=INVALID_HANDLE_VALUE;
    do {
        if(!birth_of(process,r.birth)){r.state=State::birth_unavailable;r.error=GetLastError();break;}
        if(r.birth!=expected_birth){r.state=State::birth_mismatch;break;}
        if(!alive(process)){r.state=State::exited;break;}
        if(!image(process,r.path)){r.state=State::path_unavailable;r.error=GetLastError();break;}
        if(!ordinary_path(r.path)){r.state=State::path_mismatch;break;}
        file=CreateFileW(r.path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,
                         FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
        if(file==INVALID_HANDLE_VALUE){r.state=State::file_open_failed;r.error=GetLastError();break;}
        FILE_BASIC_INFO b0{},b1{};FILE_STANDARD_INFO s0{},s1{};FILE_ID_INFO id1{};
        if(!file_stamp(file,r.file_id,b0,s0)){r.state=State::file_identity_failed;break;}
        wchar_t final[capacity]{};
        DWORD len=GetFinalPathNameByHandleW(file,final,capacity,VOLUME_NAME_DOS|FILE_NAME_NORMALIZED);
        // Reject aliases and ancestor redirects where canonical path differs.
        // This is not a complete no-reparse traversal or mapped-image proof.
        if(!len||len>=capacity||final[0]!=L'\\'||final[1]!=L'\\'||
           final[2]!=L'?'||final[3]!=L'\\'||!same(final+4,r.path)){
            r.state=State::path_mismatch;break;
        }
        if(!observe(file)){r.state=State::file_identity_failed;break;}
        wchar_t again[capacity]{};U64 after=0;
        if(!alive(process)||!birth_of(process,after)||after!=r.birth||
           !image(process,again)||!same(again,r.path)||
           !file_stamp(file,id1,b1,s1)||!stable(r.file_id,id1,b0,b1,s0,s1)){
            r.state=State::changed;break;
        }
        r.state=State::observed_path_candidate;
    }while(false);
    if(file!=INVALID_HANDLE_VALUE&&!CloseHandle(file)){
        r.state=State::close_failed;r.error=GetLastError();
    }
    if(!CloseHandle(process)){r.state=State::close_failed;r.error=GetLastError();}
    return r;
}
// No admission function: candidate path/file observation is insufficient
// to establish loaded image identity, signer trust, or complete ancestry.
}
