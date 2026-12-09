// SPDX-License-Identifier: 0BSD
#pragma once
// Native Windows adapter for historical Git SHA-1 object identity.
// No shell, CRT file API, STL, or explicit networking API.
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error FRESH_GitBlob Windows adapter requires native MSVC on Windows.
#endif
#include <Windows.h>
#include <winternl.h>
#include "FRESH_GitBlob_SHA1.hpp"
#include "FRESH_GitBlob_Newline.hpp"

namespace FRESH_GitBlob::Windows {
enum class Status : unsigned {
    verified, mismatch, invalid_argument, unsupported_path,
    open_failed, unsupported_file, metadata_failed, size_out_of_range,
    read_failed, premature_eof, unexpected_data, changed,
    hash_failed, close_failed, custody_failed, remote_or_unsupported_volume,
    reparse_or_redirect, native_open_failed, repeat_mismatch
};
struct Result {
    Status status{Status::invalid_argument};
    DWORD win32_error{};
    U64 bytes_read{};
    Digest digest{};
    LONG native_status{};
    Newline::Counts newline{};
    bool observation_complete{false};
};
inline constexpr DWORD buffer_size=4096;
inline constexpr unsigned max_handles=32;
inline constexpr unsigned max_component=255;
static_assert(sizeof(DWORD)==4 && sizeof(ULONG)==4 && sizeof(LONG)==4);
static_assert(sizeof(NTSTATUS)==4 && sizeof(USHORT)==2 && sizeof(wchar_t)==2);
static_assert(sizeof(LARGE_INTEGER)==8 && sizeof(ACCESS_MASK)==4);
static_assert(sizeof(HANDLE)==sizeof(void*) && sizeof(ULONG_PTR)==sizeof(void*));
static_assert(sizeof(void*)==8 || sizeof(void*)==4);
static_assert(sizeof(UNICODE_STRING)==(sizeof(void*)==8?16:8));
static_assert(sizeof(OBJECT_ATTRIBUTES)==(sizeof(void*)==8?48:24));
static_assert(sizeof(IO_STATUS_BLOCK)==2*sizeof(void*));
static_assert(buffer_size>0 && buffer_size<=0xffffffffu);

// Restrict to ordinary absolute drive paths; no UNC, device namespace,
// alternate stream, relative segments or slash aliases.
// Lexical check only; actual custody is established by retained handles.
inline constexpr bool local_path(const wchar_t* p) noexcept {
    if(!p || !p[0]) return false;
    const wchar_t c=p[0];
    if(!((c>=L'A'&&c<=L'Z')||(c>=L'a'&&c<=L'z'))) return false;
    if(p[1]!=L':' || p[2]!=L'\\' || !p[3]) return false;
    unsigned depth=0;
    const wchar_t* segment=p+3;
    for(const wchar_t* q=segment;;++q) {
        const wchar_t ch=*q;
        if(q-segment>max_component) return false;
        if(ch==L':'||ch==L'/'||ch==L'*'||ch==L'?'||ch==L'"'||
           ch==L'<'||ch==L'>'||ch==L'|'||(ch&&ch<32)) return false;
        if(ch==L'\\'||!ch) {
            if(q==segment || q-segment>255 || ++depth>=max_handles || q[-1]==L'.'||q[-1]==L' ') return false;
            if(!ch) break;
            segment=q+1;
        }
    }
    return true;
}
inline bool expected_hex(const char* p,U64 n) noexcept {
    if(!p||n!=40) return false;
    for(unsigned i=0;i<40;++i) if(nibble(p[i])<0) return false;
    return true;
}
namespace detail {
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
        if(got>request||!hash.update(bytes,got)||!r.newline.update(bytes,got)) {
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
// Each relative open has exactly one component, so there is no uninspected
// intermediate path. Keep all ancestors open until hashing is complete.

// Use the SDK declaration itself, including calling convention.
using NtOpen = decltype(&NtCreateFile);
static_assert(max_component* sizeof(wchar_t)<=0xffffu);
static_assert(max_handles>=2);
inline constexpr unsigned path_capacity=1024;
static_assert(path_capacity<=32768);
inline bool same_text(const wchar_t* a,const wchar_t* b) noexcept {
    return CompareStringOrdinal(a,-1,b,-1,TRUE)==CSTR_EQUAL;
}
inline constexpr bool guid_root(const wchar_t* s) noexcept {
    if(!s) return false;
    constexpr wchar_t prefix[]=L"\\\\?\\Volume{";
    for(unsigned i=0;i<11;++i) if(s[i]!=prefix[i]) return false;
    for(unsigned i=11;i<47;++i) {
        wchar_t c=s[i];
        if(i==19||i==24||i==29||i==34) {if(c!=L'-') return false;}
        else if(!((c>=L'0'&&c<=L'9')||(c>=L'a'&&c<=L'f')||
                  (c>=L'A'&&c<=L'F'))) return false;
    }
    return s[47]==L'}'&&s[48]==L'\\'&&s[49]==0;
}
// Compare the DOS-device targets themselves, not merely volume serials.
// Reject SUBST-style subdirectory mappings and redirector device names.
inline bool direct_disk_mapping(const wchar_t* drive,const wchar_t* volume,
                                wchar_t* target) noexcept {
    wchar_t letter[]{drive[0],L':',0};
    wchar_t volume_name[45]{};
    // Volume{GUID} is 44 characters, excluding the trailing backslash.
    for(unsigned i=0;i<44;++i) volume_name[i]=volume[i+4];
    wchar_t a[512]{},b[512]{};
    if(!QueryDosDeviceW(letter,a,512)||!QueryDosDeviceW(volume_name,b,512))
        return false;
    constexpr wchar_t prefix[]=L"\\Device\\HarddiskVolume";
    unsigned i=0;
    for(;prefix[i];++i) if(a[i]!=prefix[i]) return false;
    if(a[i]<L'0'||a[i]>L'9') return false;
    for(;a[i];++i) if(a[i]<L'0'||a[i]>L'9') return false;
    if(!same_text(a,b)) return false;
    for(unsigned j=0;j<=i;++j) target[j]=a[j];
    return true;
}
inline bool root_nt_identity(HANDLE root,const wchar_t* target) noexcept {
    wchar_t actual[512]{};
    DWORD n=GetFinalPathNameByHandleW(root,actual,512,VOLUME_NAME_NT|FILE_NAME_NORMALIZED);
    if(!n||n>=512) return false;
    if(actual[n-1]==L'\\') actual[--n]=0;
    return same_text(actual,target);
}
struct Held {
    HANDLE h[max_handles];
    unsigned count=0;
    bool add(HANDLE x) noexcept {
        if(count==max_handles) return false;
        h[count++]=x;return true;
    }
    void close(Result& r) noexcept {
        while(count) if(!CloseHandle(h[--count])) {
            r.status=Status::close_failed;r.win32_error=GetLastError();
            r.observation_complete=false;
        }
    }
};
struct Stamp {
    FILE_ID_INFO id{};
    FILE_BASIC_INFO basic{};
    FILE_STANDARD_INFO standard{};
};
inline bool local_protocol(HANDLE h) noexcept {
    FILE_REMOTE_PROTOCOL_INFO remote{};
    if(GetFileInformationByHandleEx(h,FileRemoteProtocolInfo,&remote,sizeof(remote))) return false;
    return GetLastError()==ERROR_INVALID_PARAMETER;
}
inline bool inspect(HANDLE h,bool directory,Stamp& s) noexcept {
    return GetFileType(h)==FILE_TYPE_DISK && local_protocol(h) &&
        GetFileInformationByHandleEx(h,FileIdInfo,&s.id,sizeof(s.id)) &&
        GetFileInformationByHandleEx(h,FileBasicInfo,&s.basic,sizeof(s.basic)) &&
        GetFileInformationByHandleEx(h,FileStandardInfo,&s.standard,sizeof(s.standard)) &&
        bool(s.standard.Directory)==directory && !s.standard.DeletePending &&
        !(s.basic.FileAttributes&(FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DEVICE|
           FILE_ATTRIBUTE_OFFLINE|FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS|
           FILE_ATTRIBUTE_RECALL_ON_OPEN));
}
inline bool stable(const Stamp& a,const Stamp& b) noexcept {
    if(a.id.VolumeSerialNumber!=b.id.VolumeSerialNumber||
       a.basic.FileAttributes!=b.basic.FileAttributes||
       a.basic.ChangeTime.QuadPart!=b.basic.ChangeTime.QuadPart||
       a.basic.LastWriteTime.QuadPart!=b.basic.LastWriteTime.QuadPart||
       a.standard.EndOfFile.QuadPart!=b.standard.EndOfFile.QuadPart||
       a.standard.NumberOfLinks!=b.standard.NumberOfLinks) return false;
    for(unsigned i=0;i<16;++i)
        if(a.id.FileId.Identifier[i]!=b.id.FileId.Identifier[i]) return false;
    return true;
}
inline bool same_digest(const Digest& a,const Digest& b) noexcept {
    unsigned diff=0;
    for(unsigned i=0;i<20;++i) diff|=unsigned(a.b[i])^unsigned(b.b[i]);
    return diff==0;
}
template<class Observe>
inline Result traverse_observe(const wchar_t* path,Held& held,Stamp* first,Observe& observe) noexcept {
    Result r{};
    wchar_t drive[]{path[0],L':',L'\\',0};
    wchar_t volume[64]{}, resolved[64]{}, fs[16]{}, target[512]{};
    r.status=Status::remote_or_unsupported_volume;
    if(GetDriveTypeW(drive)!=DRIVE_FIXED ||
       !GetVolumeNameForVolumeMountPointW(drive,volume,64) ||
       !guid_root(volume) || GetDriveTypeW(volume)!=DRIVE_FIXED ||
       !direct_disk_mapping(drive,volume,target)) return r;
    // Bind to volume GUID instead of reopening through a mutable drive alias.
    HANDLE root=CreateFileW(volume,FILE_READ_ATTRIBUTES|FILE_TRAVERSE|SYNCHRONIZE,
        FILE_SHARE_READ,nullptr,OPEN_EXISTING,
        FILE_FLAG_BACKUP_SEMANTICS|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
    if(root==INVALID_HANDLE_VALUE) {
        r.status=Status::open_failed;r.win32_error=GetLastError();return r;
    }
    held.add(root);
    DWORD len=GetFinalPathNameByHandleW(root,resolved,64,VOLUME_NAME_GUID|FILE_NAME_NORMALIZED);
    if(!len||len>=64||!same_text(volume,resolved)||!root_nt_identity(root,target)||
       !GetVolumeInformationByHandleW(root,nullptr,0,nullptr,nullptr,nullptr,fs,16)||
       !same_text(fs,L"NTFS")) return r;
    // On a remote handle, FileRemoteProtocolInfo can succeed. A failed
    // query alone is not proof of locality; GUID + NTFS + fixed root is
    // also required, and every child stays on that volume.
    if(!local_protocol(root)) return r;
    if(!inspect(root,true,first[0])) {r.status=Status::custody_failed;return r;}
    HMODULE nt=GetModuleHandleW(L"ntdll.dll");
    auto open=nt?reinterpret_cast<NtOpen>(GetProcAddress(nt,"NtCreateFile")):nullptr;
    if(!open) {r.status=Status::native_open_failed;return r;}
    const wchar_t* p=path+3;
    for(;;) {
        unsigned count=0;
        while(p[count]&&p[count]!=L'\\') {
            if(count==max_component) {r.status=Status::unsupported_path;return r;}
            ++count;
        }
        const bool directory=p[count]!=0;
        if(!count||held.count==max_handles) {r.status=Status::unsupported_path;return r;}
        UNICODE_STRING name{};
        name.Length=static_cast<USHORT>(count*sizeof(wchar_t));
        name.MaximumLength=name.Length;
        name.Buffer=const_cast<wchar_t*>(p);
        OBJECT_ATTRIBUTES oa{};
        oa.Length=sizeof(oa);oa.RootDirectory=held.h[held.count-1];
        oa.ObjectName=&name;oa.Attributes=0x40u|0x1000u; // CASE_INSENSITIVE | DONT_REPARSE
        IO_STATUS_BLOCK io{};
        HANDLE child=nullptr;
        constexpr ULONG open_existing=1, sync_nonalert=0x20,
            open_reparse=0x00200000, directory_file=1, non_directory_file=0x40;
        ACCESS_MASK access=FILE_READ_ATTRIBUTES|SYNCHRONIZE|
            (directory?FILE_TRAVERSE:FILE_READ_DATA);
        NTSTATUS st=open(&child,access,&oa,&io,nullptr,0,FILE_SHARE_READ,
            open_existing,sync_nonalert|open_reparse|
            (directory?directory_file:non_directory_file),nullptr,0);
        if(st!=0 || !child || child==INVALID_HANDLE_VALUE) {
            r.status=Status::native_open_failed;r.native_status=st;
            if(child&&child!=INVALID_HANDLE_VALUE&&!CloseHandle(child)) {
                r.status=Status::close_failed;r.win32_error=GetLastError();
            }
            return r;
        }
        held.add(child);
        Stamp& stamp=first[held.count-1];
        if(!inspect(child,directory,stamp) ||
           stamp.id.VolumeSerialNumber!=first[0].id.VolumeSerialNumber) {
            r.status=Status::reparse_or_redirect;return r;
        }
        if(!directory) {
            // Deny hard-link aliases as an additional conservative restriction.
            if(stamp.standard.NumberOfLinks!=1) {r.status=Status::unsupported_file;return r;}
            break;
        }
        p+=count+1;
    }
    HANDLE file=held.h[held.count-1];
    r=observe(file,first[held.count-1]);
    r.observation_complete=false;
    if(r.status!=Status::verified&&r.status!=Status::mismatch) return r;
    for(unsigned i=0;i<held.count;++i) {
        Stamp now{};
        if(!inspect(held.h[i],i+1<held.count,now)||!stable(first[i],now)) {
            r.status=Status::changed;return r;
        }
    }
    // Detect drive-letter remapping during the operation.
    wchar_t final_volume[64]{}, final_target[512]{};
    if(!GetVolumeNameForVolumeMountPointW(drive,final_volume,64)||
       !same_text(volume,final_volume)||!direct_disk_mapping(drive,volume,final_target)||
       !same_text(target,final_target)||!root_nt_identity(root,target))
        r.status=Status::changed;
    else r.observation_complete=true;
    return r;
}
inline Result traverse(const wchar_t* path,const char* expected,U64 n,Held& held,Stamp* first) noexcept {
    auto observer=[&](HANDLE file,const Stamp&) noexcept -> Result {
        Result r{};
        r=hash_open_handle(file,expected,n);
        if(r.status!=Status::verified&&r.status!=Status::mismatch) return r;
        LARGE_INTEGER zero{};
        if(!SetFilePointerEx(file,zero,nullptr,FILE_BEGIN)) {
            r.status=Status::read_failed;r.win32_error=GetLastError();return r;
        }
        Result second=hash_open_handle(file,expected,n);
        if(second.status!=r.status||second.bytes_read!=r.bytes_read||
           !same_digest(second.digest,r.digest)||!r.newline.same(second.newline)) {
            r.status=Status::repeat_mismatch;r.win32_error=second.win32_error;return r;
        }
        return r;
    };
    return traverse_observe(path,held,first,observer);
}
} // namespace detail

// Borrowed read-only handle and initial stamp remain valid only during callback.
// Callback returns verified/mismatch solely as a local observation result;
// the outer custody check and handle closes must also succeed.
template<class Observe> Result observe_file(const wchar_t* path,Observe& observe) noexcept {
    Result r{};
    if(!path) return r;
    wchar_t snapshot[detail::path_capacity];
    unsigned i=0;
    for(;i<detail::path_capacity;++i) {snapshot[i]=path[i];if(!snapshot[i]) break;}
    if(i==detail::path_capacity||!local_path(snapshot)) {
        r.status=Status::unsupported_path;return r;
    }
    detail::Held held;
    detail::Stamp stamps[max_handles];
    r=detail::traverse_observe(snapshot,held,stamps,observe);
    held.close(r);
    return r;
}

// Scoped to trusted offline local NTFS, ordinary drive paths and user-mode
// filesystem sharing semantics. Not a defense against privileged kernel,
// storage/filter-driver or pre-existing writable mapping adversaries.
inline Result verify_file(const wchar_t* path,const char* expected,U64 n) noexcept {
    Result r{};
    if(!expected_hex(expected,n)||!path) return r;
    // Caller must keep input memory readable and stable during this copy.
    // A private bounded snapshot prevents subsequent caller-side edits.
    constexpr unsigned path_capacity=detail::path_capacity;
    wchar_t snapshot[path_capacity];
    unsigned i=0;
    for(;i<path_capacity;++i) { snapshot[i]=path[i]; if(!snapshot[i]) break; }
    if(i==path_capacity||!local_path(snapshot)) {
        r.status=Status::unsupported_path;
        return r;
    }
    char digest_text[40];
    for(unsigned j=0;j<40;++j) digest_text[j]=expected[j];
    if(expected_hex(digest_text,40)) {
        detail::Held held;
        detail::Stamp stamps[detail::max_handles];
        r=detail::traverse(snapshot,digest_text,40,held,stamps);
        held.close(r);
    }
    return r;
}
} // namespace FRESH_GitBlob::Windows
