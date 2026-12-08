// SPDX-License-Identifier: 0BSD
#pragma once
#include "NETWORK_PRIME_BLOCKCHAIN_VALIDATION.hpp"
#include "NETWORK_PRIME_PUBLICATION.hpp"
#if defined(_WIN32) && defined(_MSC_VER) && !defined(__clang__)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
namespace SWE::NETWORK_PRIME::PUBLICATION::DURABLE {
namespace V=BLOCKCHAIN::ATOMIC_V2;
namespace B=BLOCKCHAIN;
enum class RESULT:unsigned char { HOLD, EXISTS, WRITE_FAILED, FLUSH_FAILED, REOPEN_FAILED, MISMATCH, STAGED_VERIFIED };
inline constexpr unsigned SIZE=B::BLOCKS*(390+32);
struct IMAGE { unsigned char bytes[SIZE]{}; };
template<unsigned N,class HASH> constexpr bool PREPARE(const V::RECORD (&records)[B::BLOCKS],
    const A::CUSTODY<N>& custody,A::RUN_SCOPE scope,B::DIGEST tip,HASH hash,IMAGE& out) noexcept {
    if(!V::VALIDATION::VERIFY_CUSTODY(records,custody,scope,tip,hash))return false;
    IMAGE candidate{};unsigned at=0;
    for(const auto& r:records){
        const auto bytes=V::ENCODE(r.block);
        for(auto v:bytes.data)candidate.bytes[at++]=v;
        for(auto v:r.commitment.bytes)candidate.bytes[at++]=v;
    }
    out=candidate;return true;
}
// Caller provides a unique, private staging path in an approved local directory.
// CREATE_NEW refuses replacement; failure artifacts are retained for review.
// A staging file is NOT an atomic publication or an authenticated receipt.
// No rename, deletion, automatic retry, or public network operation.
inline RESULT STAGE(const wchar_t* path,const IMAGE& image) noexcept {
    if(!path||!*path)return RESULT::HOLD;
    HANDLE h=CreateFileW(path,GENERIC_WRITE,0,nullptr,CREATE_NEW,
        FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
    if(h==INVALID_HANDLE_VALUE){
        const DWORD error=GetLastError();
        return error==ERROR_FILE_EXISTS||error==ERROR_ALREADY_EXISTS?RESULT::EXISTS:RESULT::HOLD;
    }
    DWORD written=0;
    if(!WriteFile(h,image.bytes,SIZE,&written,nullptr)||written!=SIZE){
        CloseHandle(h);return RESULT::WRITE_FAILED;
    }
    if(!FlushFileBuffers(h)){CloseHandle(h);return RESULT::FLUSH_FAILED;}
    if(!CloseHandle(h))return RESULT::FLUSH_FAILED;
    h=CreateFileW(path,GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(h==INVALID_HANDLE_VALUE)return RESULT::REOPEN_FAILED;
    LARGE_INTEGER length{};
    IMAGE readback{};DWORD read=0;
    const bool ok=GetFileSizeEx(h,&length)&&length.QuadPart==SIZE&&
        ReadFile(h,readback.bytes,SIZE,&read,nullptr)&&read==SIZE;
    const bool closed=CloseHandle(h)!=0;
    if(!ok||!closed)return RESULT::REOPEN_FAILED;
    for(unsigned i=0;i<SIZE;++i)if(readback.bytes[i]!=image.bytes[i])return RESULT::MISMATCH;
    return RESULT::STAGED_VERIFIED;
}
static_assert(SIZE==7174);
inline constexpr bool CRASH_DURABILITY_VERIFIED=false;
}
#endif
