// SPDX-License-Identifier: 0BSD
#pragma once
#include "FRESH_GitBlob_Windows.hpp"
#include "JSTAR_Independent_SHA256.hpp"
namespace JSTAR::IndependentSHA256 {
struct Evidence { Digest digest{}; U64 bytes{}; DWORD win32_error{}; bool complete{}; };
inline Evidence read(HANDLE file) noexcept {
    Evidence r{};
    LARGE_INTEGER zero{},size{};
    if(!SetFilePointerEx(file,zero,nullptr,FILE_BEGIN)||!GetFileSizeEx(file,&size)){
        r.win32_error=GetLastError();return r;
    }
    if(size.QuadPart<0||static_cast<U64>(size.QuadPart)>max_bytes)return r;
    const U64 length=static_cast<U64>(size.QuadPart);
    Stream stream;
    Byte buffer[4096];
    while(r.bytes<length){
        const U64 left=length-r.bytes;
        const DWORD want=left<sizeof(buffer)?static_cast<DWORD>(left):static_cast<DWORD>(sizeof(buffer));
        DWORD got=0;
        if(!ReadFile(file,buffer,want,&got,nullptr)){r.win32_error=GetLastError();return r;}
        if(!got||got>want||!stream.update(buffer,got))return r;
        r.bytes+=got;
    }
    DWORD extra=0;
    if(!ReadFile(file,buffer,1,&extra,nullptr)){r.win32_error=GetLastError();return r;}
    if(extra)return r;
    LARGE_INTEGER after{};
    if(!GetFileSizeEx(file,&after)){r.win32_error=GetLastError();return r;}
    if(after.QuadPart!=size.QuadPart)return r;
    r.complete=stream.finish(r.digest);
    return r;
}
inline Evidence repeat(HANDLE file) noexcept {
    auto a=read(file);if(!a.complete)return a;
    const auto b=read(file);
    if(!b.complete||a.bytes!=b.bytes||!equal(a.digest,b.digest)){
        a.complete=false;a.win32_error=b.win32_error;
    }
    return a;
}
}
