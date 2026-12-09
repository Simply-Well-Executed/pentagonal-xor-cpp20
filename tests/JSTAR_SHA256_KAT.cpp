// SPDX-License-Identifier: 0BSD
#include "../include/JSTAR_Independent_SHA256_Windows.hpp"
#ifdef JSTAR_COMPARE_CNG
#include "../include/JSTAR_Native_SHA256.hpp"
#endif
namespace S=JSTAR::IndependentSHA256;
namespace W=FRESH_GitBlob::Windows;
// Fixed independent answers: RFC 6234 section 8.5 and SHA-256 empty message.
struct Vector {const char* id; const char* hex; S::U64 bytes;};
constexpr Vector vectors[]{
    {"empty","e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855",0},
    {"abc","ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad",3},
    {"two_block","248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1",56},
    {"million_a","cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0",1000000}
};
constexpr unsigned nibble(char c) noexcept {
    return c>='0'&&c<='9'?unsigned(c-'0'):
           c>='a'&&c<='f'?unsigned(c-'a'+10):16;
}
constexpr bool decode(const char* p,S::Digest& d) noexcept {
    for(unsigned i=0;i<32;++i){
        unsigned a=nibble(p[2*i]),b=nibble(p[2*i+1]);
        if(a>15||b>15)return false;
        d.bytes[i]=static_cast<unsigned char>((a<<4)|b);
    }
    return p[64]==0;
}
constexpr bool vectors_valid() noexcept {
    for(const auto& v:vectors){S::Digest d{};if(!decode(v.hex,d))return false;}
    return true;
}
static_assert(vectors_valid());
int wmain(int argc,wchar_t** argv) {
    if(argc!=5)return 90;
    for(unsigned i=0;i<4;++i){
        wchar_t* path=argv[i+1];
        for(wchar_t* p=path;*p;++p)if(*p==L'/')*p=L'\\';
        S::Digest expected{};
        if(!decode(vectors[i].hex,expected))return 91;
        S::Evidence evidence{};
        auto observer=[&](HANDLE h,const W::detail::Stamp&) noexcept {
            W::Result r{};
            evidence=S::repeat(h);
#ifdef JSTAR_COMPARE_CNG
            const auto cng=JSTAR::Native::SHA256::repeat(h);
            if(!cng.complete||!evidence.complete||cng.bytes!=evidence.bytes){r.status=W::Status::hash_failed;return r;}
            for(unsigned j=0;j<32;++j)if(cng.digest.bytes[j]!=evidence.digest.bytes[j]){r.status=W::Status::hash_failed;return r;}
#endif
            r.status=!evidence.complete?W::Status::hash_failed:
                S::equal(evidence.digest,expected)?W::Status::verified:W::Status::mismatch;
            return r;
        };
        const auto custody=W::observe_file(path,observer);
        if(!custody.observation_complete||custody.status!=W::Status::verified||
           !evidence.complete||evidence.bytes!=vectors[i].bytes||
           !S::equal(evidence.digest,expected))return 10+static_cast<int>(i);
        expected.bytes[0]^=1;
        const auto wrong=W::observe_file(path,observer);
        if(!wrong.observation_complete||wrong.status!=W::Status::mismatch||
           !evidence.complete||S::equal(evidence.digest,expected))return 20+static_cast<int>(i);
    }
    const auto invalid=S::read(INVALID_HANDLE_VALUE);
    if(invalid.complete)return 30;
    return 0;
}
