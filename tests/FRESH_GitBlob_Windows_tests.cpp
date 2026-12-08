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
    if(W::verify_file(missing_path,empty,40).status!=W::Status::open_failed) return 4;
    if(W::verify_file(hello_path,"bad",3).status!=W::Status::invalid_argument) return 5;
    if(W::verify_file(L"relative.txt",empty,40).status!=W::Status::unsupported_path) return 6;
    if(W::verify_file(L"C:\\fixture.txt:stream",empty,40).status!=W::Status::unsupported_path) return 7;
    if(W::verify_file(L"\\\\server\\share\\fixture",empty,40).status!=W::Status::unsupported_path) return 8;
    return 0;
}
