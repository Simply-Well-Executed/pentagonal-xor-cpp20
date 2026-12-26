// SPDX-License-Identifier: 0BSD
#ifndef SWE_PXOR_UTF8_R01_HPP
#define SWE_PXOR_UTF8_R01_HPP
namespace pxor::utf8_r01 {
using size=decltype(sizeof(0));
enum class status { ok, invalid_input, insufficient_capacity, overflow };
struct result { status state; size bytes; };
// Explicit-length UTF-16 to UTF-8 only. No terminator added; embedded NUL preserved.
// Reject malformed surrogates. Input/output must not overlap; caller owns storage.
// nullptr output with capacity zero is a sizing query. No writes on invalid/capacity failure.
// Not a general WideCharToMultiByte ABI replacement (no code pages, flags or last-error).
constexpr result convert(const char16_t* in,size n,unsigned char* out,size cap) noexcept {
    if ((!in && n) || (!out && cap)) return {status::invalid_input,0};
    size needed=0;
    for(unsigned pass=0;pass<2;++pass) {
        size pos=0;
        for(size i=0;i<n;++i) {
            unsigned cp=in[i];
            if(cp>=0xD800u && cp<=0xDBFFu) {
                if(i==n-1) return {status::invalid_input,0};
                unsigned lo=in[++i];
                if(lo<0xDC00u || lo>0xDFFFu) return {status::invalid_input,0};
                cp=0x10000u+((cp-0xD800u)<<10)+(lo-0xDC00u);
            } else if(cp>=0xDC00u && cp<=0xDFFFu) return {status::invalid_input,0};
            unsigned k=cp<0x80u?1u:cp<0x800u?2u:cp<0x10000u?3u:4u;
            if(pos>~size{0}-k) return {status::overflow,0};
            if(pass==1) {
                if(k==1) out[pos]=static_cast<unsigned char>(cp);
                else {
                    unsigned lead=k==2?0xC0u:k==3?0xE0u:0xF0u;
                    out[pos]=static_cast<unsigned char>(lead|(cp>>(6*(k-1))));
                    for(unsigned j=1;j<k;++j)
                        out[pos+j]=static_cast<unsigned char>(0x80u|((cp>>(6*(k-1-j)))&63u));
                }
            }
            pos+=k;
        }
        if(pass==0) {
            needed=pos;
            if(!out) return {status::ok,needed};
            if(cap<needed) return {status::insufficient_capacity,needed};
        }
    }
    return {status::ok,needed};
}
static_assert(sizeof(char16_t)==2);
static_assert([]() constexpr {
    const char16_t s[]={0x41,0,0x7FF,0x800,0xD83D,0xDC09};
    unsigned char o[11]{};
    const unsigned char expected[]={0x41,0,0xDF,0xBF,0xE0,0xA0,0x80,0xF0,0x9F,0x90,0x89};
    auto q=convert(s,6,nullptr,0);
    if(q.state!=status::ok || q.bytes!=11) return false;
    auto r=convert(s,6,o,11);
    if(r.state!=status::ok || r.bytes!=11) return false;
    for(size i=0;i<11;++i) if(o[i]!=expected[i]) return false;
    unsigned char guard[1]={77};
    if(convert(s,6,guard,1).state!=status::insufficient_capacity || guard[0]!=77) return false;
    const char16_t bad[]={0x41,0xD800};
    return convert(bad,2,guard,1).state==status::invalid_input && guard[0]==77;
}());
}
#endif
