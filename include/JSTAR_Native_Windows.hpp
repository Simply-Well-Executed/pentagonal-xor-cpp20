// SPDX-License-Identifier: 0BSD
#pragma once
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error JSTAR requires native Windows MSVC.
#endif
#include <Windows.h>
#include "JSTAR_Native_SHA256.hpp"
namespace JSTAR::Native {
using U64=unsigned long long;
static_assert(sizeof(DWORD)==4 && sizeof(U64)==8 && sizeof(wchar_t)==2);
inline constexpr DWORD capacity=1024;
enum class State : unsigned {
    unavailable, invalid_request, process_open_failed, birth_unavailable,
    birth_mismatch, exited, path_unavailable, path_mismatch,
    file_open_failed, file_identity_failed, changed, close_failed,
    observed_path_candidate, digest_mismatch, custody_unavailable
};
// Candidate is deliberately NOT an admission or mapped-image attestation.
struct Receipt {
    State state{State::unavailable};
    DWORD error{},pid{};
    U64 birth{};
    FILE_ID_INFO file_id{};
    wchar_t path[capacity]{};
    SHA256::Evidence sha256{};
    FRESH_GitBlob::Windows::Status custody{FRESH_GitBlob::Windows::Status::invalid_argument};
    bool expected_digest_matched{};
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
// Caller-provided birth is exact FILETIME ticks from a trusted observation.
// No rounding window, name-based fallback, or PID-only admission.
// The file handle is borrowed only for the callback; callback must not close it.
// Callback success means candidate evidence collected, never policy admission.
template<class Observe> Receipt capture(DWORD pid,U64 expected_birth,const SHA256::Digest& expected_digest,Observe& observe) noexcept {
    const SHA256::Digest expected=expected_digest;
    Receipt r{};r.pid=pid;
    if(!pid||!expected_birth){r.state=State::invalid_request;return r;}
    HANDLE process=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION|SYNCHRONIZE,FALSE,pid);
    if(!process){r.state=State::process_open_failed;r.error=GetLastError();return r;}
    namespace W=FRESH_GitBlob::Windows;
    do {
        if(!birth_of(process,r.birth)){r.state=State::birth_unavailable;r.error=GetLastError();break;}
        if(r.birth!=expected_birth){r.state=State::birth_mismatch;break;}
        if(!alive(process)){r.state=State::exited;break;}
        if(!image(process,r.path)){r.state=State::path_unavailable;r.error=GetLastError();break;}
        if(!W::local_path(r.path)){r.state=State::path_mismatch;break;}
        auto guarded=[&](HANDLE file,const W::detail::Stamp& stamp) noexcept -> W::Result {
            W::Result result{};
            result.status=W::Status::custody_failed;
            r.file_id=stamp.id;
            r.sha256=SHA256::repeat(file);
            if(!r.sha256.complete){r.state=State::file_identity_failed;return result;}
            if(stamp.standard.EndOfFile.QuadPart<0 ||
               r.sha256.bytes!=static_cast<U64>(stamp.standard.EndOfFile.QuadPart)){
                r.state=State::changed;return result;
            }
            if(!SHA256::equal(r.sha256.digest,expected)){
                r.state=State::digest_mismatch;result.status=W::Status::mismatch;return result;
            }
            LARGE_INTEGER zero{};
            if(!SetFilePointerEx(file,zero,nullptr,FILE_BEGIN)||!observe(file)){
                r.state=State::file_identity_failed;return result;
            }
            wchar_t again[capacity]{};U64 after=0;
            if(!alive(process)||!birth_of(process,after)||after!=r.birth||
               !image(process,again)||!same(again,r.path)){
                r.state=State::changed;return result;
            }
            result.status=W::Status::verified;return result;
        };
        const auto custody=W::observe_file(r.path,guarded);
        r.custody=custody.status;
        if(!custody.observation_complete){
            if(r.state==State::unavailable||custody.status==W::Status::changed||
               custody.status==W::Status::close_failed) r.state=State::custody_unavailable;
            r.error=custody.win32_error;break;
        }
        if(custody.status!=W::Status::verified) break;
        wchar_t again[capacity]{};U64 after=0;
        if(!alive(process)||!birth_of(process,after)||after!=r.birth||
           !image(process,again)||!same(again,r.path)){r.state=State::changed;break;}
        r.expected_digest_matched=true;
        r.state=State::observed_path_candidate;
    }while(false);
    if(!CloseHandle(process)){r.state=State::close_failed;r.error=GetLastError();r.expected_digest_matched=false;}
    return r;
}
// No admission function: candidate path/file observation is insufficient
// to establish loaded image identity, signer trust, or complete ancestry.
}
