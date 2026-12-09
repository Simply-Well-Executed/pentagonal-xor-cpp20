// SPDX-License-Identifier: 0BSD
#pragma once
#include "FRESH_GitBlob_Windows.hpp"
#include <bcrypt.h>
namespace JSTAR::Native::SHA256 {
using U64=unsigned long long;
struct Digest { unsigned char bytes[32]{}; };
struct Evidence {
    Digest digest{};
    U64 bytes{};
    LONG crypto_status{};
    DWORD win32_error{};
    bool complete{};
};
inline bool equal(const Digest& a,const Digest& b) noexcept {
    unsigned d=0;for(unsigned i=0;i<32;++i) d|=a.bytes[i]^b.bytes[i];return d==0;
}
// Windows CNG, raw bytes (not Git blob framing). The hash object storage
// is provider-managed on supported Windows versions. No CRT or STL API.
inline Evidence read(HANDLE file) noexcept {
    Evidence r{};
    BCRYPT_ALG_HANDLE alg=nullptr;
    BCRYPT_HASH_HANDLE hash=nullptr;
    LARGE_INTEGER zero{},size{};
    do {
        if(!SetFilePointerEx(file,zero,nullptr,FILE_BEGIN)||!GetFileSizeEx(file,&size)){
            r.win32_error=GetLastError();break;
        }
        if(size.QuadPart<0||static_cast<U64>(size.QuadPart)>(~U64(0))/8) break;
        r.crypto_status=BCryptOpenAlgorithmProvider(&alg,BCRYPT_SHA256_ALGORITHM,
                                                   MS_PRIMITIVE_PROVIDER,0);
        if(r.crypto_status!=0) break;
        DWORD digest_length=0, returned=0;
        r.crypto_status=BCryptGetProperty(alg,BCRYPT_HASH_LENGTH,
            reinterpret_cast<PUCHAR>(&digest_length),sizeof(digest_length),&returned,0);
        if(r.crypto_status!=0||returned!=sizeof(digest_length)||digest_length!=32) break;
        r.crypto_status=BCryptCreateHash(alg,&hash,nullptr,0,nullptr,0,0);
        if(r.crypto_status!=0) break;
        unsigned char buffer[4096];
        const U64 length=static_cast<U64>(size.QuadPart);
        while(r.bytes<length) {
            const U64 remaining=length-r.bytes;
            const DWORD want=remaining<sizeof(buffer)?static_cast<DWORD>(remaining):sizeof(buffer);
            DWORD got=0;
            if(!ReadFile(file,buffer,want,&got,nullptr)){r.win32_error=GetLastError();break;}
            if(!got||got>want) break;
            r.crypto_status=BCryptHashData(hash,buffer,got,0);
            if(r.crypto_status!=0) break;
            r.bytes+=got;
        }
        if(r.bytes!=length||r.crypto_status!=0) break;
        DWORD extra=0;
        if(!ReadFile(file,buffer,1,&extra,nullptr)){r.win32_error=GetLastError();break;}
        if(extra) break;
        LARGE_INTEGER after{};
        if(!GetFileSizeEx(file,&after)){r.win32_error=GetLastError();break;}
        if(after.QuadPart!=size.QuadPart) break;
        r.crypto_status=BCryptFinishHash(hash,r.digest.bytes,32,0);
        r.complete=r.crypto_status==0;
    }while(false);
    if(hash){
        const LONG s=BCryptDestroyHash(hash);
        if(s!=0){r.crypto_status=s;r.complete=false;}
    }
    if(alg){
        const LONG s=BCryptCloseAlgorithmProvider(alg,0);
        if(s!=0){r.crypto_status=s;r.complete=false;}
    }
    return r;
}
inline Evidence repeat(HANDLE file) noexcept {
    auto first=read(file);
    if(!first.complete) return first;
    const auto second=read(file);
    if(!second.complete||first.bytes!=second.bytes||!equal(first.digest,second.digest)){
        first.complete=false;first.crypto_status=second.crypto_status;
        first.win32_error=second.win32_error;
    }
    return first;
}
}
