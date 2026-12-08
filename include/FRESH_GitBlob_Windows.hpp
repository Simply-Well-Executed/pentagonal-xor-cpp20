// SPDX-License-Identifier: 0BSD
#pragma once
// Native Windows adapter for historical Git SHA-1 object identity.
// No shell, CRT file API, STL, or explicit networking API.
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error FRESH_GitBlob Windows adapter requires native MSVC on Windows.
#endif
#include <Windows.h>
#include "FRESH_GitBlob_SHA1.hpp"

namespace FRESH_GitBlob::Windows {
enum class Status : unsigned {
    verified, mismatch, invalid_argument, unsupported_path,
    open_failed, unsupported_file, metadata_failed, size_out_of_range,
    read_failed, premature_eof, unexpected_data, changed,
    hash_failed, close_failed
};
struct Result {
    Status status{Status::invalid_argument};
    DWORD win32_error{};
    U64 bytes_read{};
    Digest digest{};
};
inline constexpr DWORD buffer_size=16384;
static_assert(sizeof(DWORD)==4);

// Restrict to ordinary absolute drive paths; no UNC, device namespace,
// alternate stream, relative segments or slash aliases.
// Fixed-drive check is not a sandbox: ancestor junctions can redirect.
// Caller must provide a trusted local, offline evidence root.
inline bool local_path(const wchar_t* p) noexcept {
    if(!p || !p[0]) return false;
    const wchar_t c=p[0];
    if(!((c>=L'A'&&c<=L'Z')||(c>=L'a'&&c<=L'z'))) return false;
    if(p[1]!=L':' || p[2]!=L'\\' || !p[3]) return false;
    const wchar_t* segment=p+3;
    for(const wchar_t* q=segment;;++q) {
        const wchar_t ch=*q;
        if(ch==L':'||ch==L'/'||ch==L'*'||ch==L'?'||ch==L'"'||
           ch==L'<'||ch==L'>'||ch==L'|'||(ch&&ch<32)) return false;
        if(ch==L'\\'||!ch) {
            if(q==segment || q[-1]==L'.'||q[-1]==L' ') return false;
            if(!ch) break;
            segment=q+1;
        }
    }
    wchar_t root[]{c,L':',L'\\',0};
    return GetDriveTypeW(root)==DRIVE_FIXED;
}
inline bool expected_hex(const char* p,U64 n) noexcept {
    if(!p||n!=40) return false;
    for(unsigned i=0;i<40;++i) if(nibble(p[i])<0) return false;
    return true;
}
inline Result hash_open_handle(HANDLE h,const char* expected,U64 n) noexcept {
    Result r{};
    if(!expected_hex(expected,n)) return r;
    if(GetFileType(h)!=FILE_TYPE_DISK) {
        r.status=Status::unsupported_file;return r;
    }
    FILE_STANDARD_INFO before{},after{};
    FILE_BASIC_INFO b0{},b1{};
    if(!GetFileInformationByHandleEx(h,FileStandardInfo,&before,sizeof(before))||
       !GetFileInformationByHandleEx(h,FileBasicInfo,&b0,sizeof(b0))) {
        r.status=Status::metadata_failed;r.win32_error=GetLastError();return r;
    }
    if(before.Directory || before.DeletePending ||
       (b0.FileAttributes&(FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DEVICE))) {
        r.status=Status::unsupported_file;return r;
    }
    LARGE_INTEGER size{};
    if(!GetFileSizeEx(h,&size)) {
        r.status=Status::metadata_failed;r.win32_error=GetLastError();return r;
    }
    if(size.QuadPart<0||size.QuadPart!=before.EndOfFile.QuadPart) {
        r.status=Status::changed;return r;
    }
    const U64 length=static_cast<U64>(size.QuadPart);
    Blob hash;
    if(!hash.begin(length)) {r.status=Status::size_out_of_range;return r;}
    Byte bytes[buffer_size];
    while(r.bytes_read<length) {
        const U64 left=length-r.bytes_read;
        const DWORD request=left<buffer_size?static_cast<DWORD>(left):buffer_size;
        DWORD got=0;
        if(!ReadFile(h,bytes,request,&got,nullptr)) {
            r.status=Status::read_failed;r.win32_error=GetLastError();return r;
        }
        if(!got) {r.status=Status::premature_eof;return r;}
        if(got>request||!hash.update(bytes,got)) {
            r.status=Status::hash_failed;return r;
        }
        r.bytes_read+=got;
    }
    DWORD extra=0;
    if(!ReadFile(h,bytes,1,&extra,nullptr)) {
        r.status=Status::read_failed;r.win32_error=GetLastError();return r;
    }
    if(extra) {r.status=Status::unexpected_data;return r;}
    if(!GetFileInformationByHandleEx(h,FileStandardInfo,&after,sizeof(after))||
       !GetFileInformationByHandleEx(h,FileBasicInfo,&b1,sizeof(b1))||
       !GetFileSizeEx(h,&size)) {
        r.status=Status::metadata_failed;r.win32_error=GetLastError();return r;
    }
    if(after.Directory||after.DeletePending||
       after.EndOfFile.QuadPart!=before.EndOfFile.QuadPart||
       size.QuadPart!=before.EndOfFile.QuadPart||
       b1.LastWriteTime.QuadPart!=b0.LastWriteTime.QuadPart||
       b1.ChangeTime.QuadPart!=b0.ChangeTime.QuadPart||
       b1.FileAttributes!=b0.FileAttributes) {
        r.status=Status::changed;return r;
    }
    if(!hash.finish(r.digest)) {r.status=Status::hash_failed;return r;}
    r.status=matches(r.digest,expected,n)?Status::verified:Status::mismatch;
    return r;
}
// Opens at offset zero, read-only, denies ordinary concurrent write/delete
// opens, and refuses final-component reparse points. No files are created.
inline Result verify_file(const wchar_t* path,const char* expected,U64 n) noexcept {
    Result r{};
    if(!expected_hex(expected,n)||!path) return r;
    if(!local_path(path)) {r.status=Status::unsupported_path;return r;}
    HANDLE h=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,
                        FILE_FLAG_OPEN_REPARSE_POINT|FILE_FLAG_SEQUENTIAL_SCAN,nullptr);
    if(h==INVALID_HANDLE_VALUE) {
        r.status=Status::open_failed;r.win32_error=GetLastError();return r;
    }
    r=hash_open_handle(h,expected,n);
    if(!CloseHandle(h)) {
        r.status=Status::close_failed;r.win32_error=GetLastError();
    }
    return r;
}
} // namespace FRESH_GitBlob::Windows
