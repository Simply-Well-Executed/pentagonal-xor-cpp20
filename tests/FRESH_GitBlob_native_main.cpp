// SPDX-License-Identifier: 0BSD
// Native qualification harness. CMake provides a disposable build-only root.
// No historical source writes, no shell, no STL. CRT startup not yet qualified.
#include "../include/FRESH_GitBlob_Windows.hpp"
int fresh_windows_adapter_test(const wchar_t*,const wchar_t*,const wchar_t*) noexcept;
namespace W=FRESH_GitBlob::Windows;
namespace G=FRESH_GitBlob;

static_assert(W::local_path(L"C:\\evidence\\blob"));
static_assert(!W::local_path(L"C:\\evidence\\..\\blob"));
static_assert(!W::local_path(L"\\\\server\\share\\blob"));
static_assert(W::detail::guid_root(L"\\\\?\\Volume{01234567-89ab-cdef-0123-456789abcdef}\\"));
static_assert(!W::detail::guid_root(L"\\\\?\\Volume{01234567-89ab-cdef-0123-456789abcdef}"));
constexpr bool bounds() noexcept {
    wchar_t p[261]{L'C',L':',L'\\'};
    for(unsigned i=3;i<258;++i) p[i]=L'x';
    if(!W::local_path(p)) return false;
    p[258]=L'x';
    return !W::local_path(p);
}
static_assert(bounds());
int wmain(int argc,wchar_t** argv) {
    if(argc!=4) return 90;
    // CTest supplies paths using CMake separators; argv is writable.
    for(int i=1;i<argc;++i)
        for(wchar_t* p=argv[i];*p;++p) if(*p==L'/') *p=L'\\';
    if(!G::raw_known()||!G::streaming()||!G::rejects()) return 91;
    constexpr char hello[]="ce013625030ba8dba906f756967f9e9ca394464a";
    if(!G::verify(G::hello,6,hello,40)) return 92;
    return fresh_windows_adapter_test(argv[1],argv[2],argv[3]);
}
