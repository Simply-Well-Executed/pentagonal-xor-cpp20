// SPDX-License-Identifier: 0BSD
#include "../include/FRESH_GitBlob_Historical.hpp"
#include "../include/FRESH_GitBlob_Windows.hpp"
namespace H=FRESH_GitBlob::Historical;
namespace W=FRESH_GitBlob::Windows;
namespace G=FRESH_GitBlob;
namespace N=G::Newline;

// ASCII-only receipts, explicit lengths, no CRT formatted I/O.
struct Line {
    char data[256];
    DWORD used=0;
    bool good=true;
    void ch(char c) noexcept {
        if(used==sizeof(data)) {good=false;return;}
        data[used++]=c;
    }
    void text(const char* p) noexcept {while(*p) ch(*p++);}
    void number(G::U64 n) noexcept {
        char d[20];unsigned i=0;
        do {d[i++]=char('0'+n%10);n/=10;} while(n);
        while(i) ch(d[--i]);
    }
    void digest(const G::Digest& d) noexcept {
        constexpr char hex[]="0123456789abcdef";
        for(auto b:d.b) {ch(hex[b>>4]);ch(hex[b&15]);}
    }
    bool emit() noexcept {
        ch('\n');
        if(!good) return false;
        HANDLE h=GetStdHandle(STD_OUTPUT_HANDLE);
        if(!h||h==INVALID_HANDLE_VALUE) return false;
        DWORD off=0;
        while(off<used) {
            DWORD got=0;
            if(!WriteFile(h,data+off,used-off,&got,nullptr)||!got||got>used-off) return false;
            off+=got;
        }
        return true;
    }
};
int wmain(int argc,wchar_t** argv) {
    if(argc!=2||!argv[1]) return 90;
    wchar_t path[W::detail::path_capacity];
    unsigned root=0;
    while(argv[1][root]) {
        if(root+1>=W::detail::path_capacity) return 91;
        wchar_t c=argv[1][root];
        path[root++]=c==L'/'?L'\\':c;
    }
    if(root<3) return 92;
    if(path[root-1]!=L'\\') {
        if(root+1>=W::detail::path_capacity) return 91;
        path[root++]=L'\\';
    }
    unsigned passed=0;
    G::U64 total=0;
    for(const auto& e:H::entries) {
        unsigned end=root;
        const wchar_t* p=e.archive;
        while(*p) {
            if(end+1>=W::detail::path_capacity) return 93;
            path[end++]=*p++;
        }
        path[end]=0;
        const auto r=W::verify_file(path,e.expected,40);
        const auto shape=N::classify(r.newline,e.bytes,e.lf,r.observation_complete);
        const bool pass=r.status==W::Status::verified&&r.bytes_read==e.bytes&&
            shape==N::Shape::canonical_lf_shape;
        if(pass) {++passed;total+=r.bytes_read;}
        Line line;
        line.text("FRESH|HISTORICAL|");line.text(e.id);
        line.text(pass?"|PASS|":"|HOLD|");line.number(r.bytes_read);
        line.ch('|');line.number(e.bytes);line.ch('|');line.digest(r.digest);
        line.ch('|');line.text(e.expected);line.ch('|');
        line.number(static_cast<unsigned>(r.status));line.ch('|');
        line.number(r.win32_error);line.ch('|');
        line.number(static_cast<unsigned long>(r.native_status));
        if(!line.emit()) return 94;
        Line diagnostic;
        diagnostic.text("FRESH|NEWLINE|");diagnostic.text(e.id);diagnostic.ch('|');
        diagnostic.text(N::label(shape));diagnostic.ch('|');
        diagnostic.text(r.observation_complete?"COMPLETE":"UNAVAILABLE");diagnostic.ch('|');
        diagnostic.number(r.newline.bytes);diagnostic.ch('|');
        diagnostic.number(r.newline.lf);diagnostic.ch('|');diagnostic.number(e.lf);diagnostic.ch('|');
        diagnostic.number(r.newline.crlf);diagnostic.ch('|');
        diagnostic.number(r.newline.cr-r.newline.crlf);diagnostic.ch('|');
        diagnostic.number(r.newline.nul);diagnostic.ch('|');diagnostic.number(r.newline.last);
        if(!diagnostic.emit()) return 94;
    }
    const bool pass=passed==H::count&&total==H::total_bytes();
    Line summary;
    summary.text("FRESH|HISTORICAL|");summary.text(pass?"PASS|":"HOLD|");
    summary.number(passed);summary.ch('/');summary.number(H::count);
    summary.ch('|');summary.number(total);
    if(!summary.emit()) return 94;
    return pass?0:42;
}
