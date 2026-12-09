// SPDX-License-Identifier: 0BSD
// Standalone native adapter regression entry; invoke against a trusted
// offline fixture root via a native harness. No fixture writes.
#include "../include/FRESH_GitBlob_Windows.hpp"
namespace W=FRESH_GitBlob::Windows;
using FRESH_GitBlob::U64;
int fresh_windows_adapter_test(const wchar_t* empty_path,
                               const wchar_t* hello_path,
                               const wchar_t* missing_path) noexcept {
    constexpr char empty[]="e69de29bb2d1d6434b8b29ae775ad8c2e48c5391";
    constexpr char hello[]="ce013625030ba8dba906f756967f9e9ca394464a";
    auto a=W::verify_file(empty_path,empty,40);
    if(a.status!=W::Status::verified||a.bytes_read!=0) return 1;
    auto b=W::verify_file(hello_path,hello,40);
    if(b.status!=W::Status::verified||b.bytes_read!=6) return 2;
    if(W::verify_file(hello_path,empty,40).status!=W::Status::mismatch) return 3;
    if(W::verify_file(missing_path,empty,40).status!=W::Status::native_open_failed) return 4;
    if(W::verify_file(hello_path,"bad",3).status!=W::Status::invalid_argument) return 5;
    if(W::verify_file(L"relative.txt",empty,40).status!=W::Status::unsupported_path) return 6;
    if(W::verify_file(L"C:\\fixture.txt:stream",empty,40).status!=W::Status::unsupported_path) return 7;
    if(W::verify_file(L"\\\\server\\share\\fixture",empty,40).status!=W::Status::unsupported_path) return 8;
    return 0;
}

// Fixture preparation is external and must use a disposable local NTFS root.
// Existing links, mapped drives and busy files are supplied by the harness;
// no historical sources are touched and no network path is opened for testing.
int fresh_windows_custody_test(const wchar_t* ancestor_junction,
    const wchar_t* final_reparse,const wchar_t* hardlink,
    const wchar_t* substituted_drive,const wchar_t* busy_file,
    const wchar_t* normal_file) noexcept {
    constexpr char hello[]="ce013625030ba8dba906f756967f9e9ca394464a";
    auto rejected=[](const W::Result& r) noexcept {
        return r.status!=W::Status::verified && r.bytes_read==0;
    };
    if(W::verify_file(normal_file,hello,40).status!=W::Status::verified) return 11;
    if(!rejected(W::verify_file(ancestor_junction,hello,40))) return 12;
    if(!rejected(W::verify_file(final_reparse,hello,40))) return 13;
    if(!rejected(W::verify_file(hardlink,hello,40))) return 14;
    if(!rejected(W::verify_file(substituted_drive,hello,40))) return 15;
    if(!rejected(W::verify_file(busy_file,hello,40))) return 16;
    if(W::verify_file(L"Z:\\..\\fixture",hello,40).status!=W::Status::unsupported_path) return 17;
    return 0;
}
