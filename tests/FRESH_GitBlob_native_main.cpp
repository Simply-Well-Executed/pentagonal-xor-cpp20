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
namespace N=G::Newline;
constexpr bool newline_fixtures() noexcept {
    constexpr G::Byte lf[]{'a',10,'b',10};
    constexpr G::Byte crlf[]{'a',13,10,'b',13,10};
    constexpr G::Byte mixed[]{'a',13,10,'b',10};
    constexpr G::Byte bad[]{'a',13,'b',10};
    constexpr G::Byte nul[]{0,10,'b',10};
    constexpr G::Byte no_end[]{'a',10,10,'b'};
    N::Counts a,b,c,d,e,f,g;
    if(!a.update(lf,4)||!b.update(crlf,2)||!b.update(crlf+2,4)||
       !c.update(mixed,5)||!d.update(bad,4)||!e.update(nul,4)||
       !f.update(no_end,4)||!g.update(crlf,6)) return false;
    return N::classify(a,4,2,true)==N::Shape::canonical_lf_shape &&
        N::classify(b,4,2,true)==N::Shape::full_crlf_shape &&
        N::classify(c,4,2,true)==N::Shape::partial_crlf_shape &&
        N::classify(d,4,2,true)==N::Shape::other_discrepancy &&
        N::classify(e,4,2,true)==N::Shape::other_discrepancy &&
        N::classify(f,4,2,true)==N::Shape::other_discrepancy &&
        N::classify(b,4,2,false)==N::Shape::unavailable &&
        b.same(g)&&!a.same(b)&&!a.update(nullptr,1)&&
        !a.update(lf,G::max_bytes);
}
static_assert(newline_fixtures());
int wmain(int argc,wchar_t** argv) {
    if(argc!=4) return 90;
    if(!newline_fixtures()) return 93;
    // CTest supplies paths using CMake separators; argv is writable.
    for(int i=1;i<argc;++i)
        for(wchar_t* p=argv[i];*p;++p) if(*p==L'/') *p=L'\\';
    if(!G::raw_known()||!G::streaming()||!G::rejects()) return 91;
    constexpr char hello[]="ce013625030ba8dba906f756967f9e9ca394464a";
    if(!G::verify(G::hello,6,hello,40)) return 92;
    return fresh_windows_adapter_test(argv[1],argv[2],argv[3]);
}
