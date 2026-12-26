// SPDX-License-Identifier: 0BSD
#ifndef SWE_CHESTER_MAIN_HPP
#define SWE_CHESTER_MAIN_HPP
#include "main.h"
#include "GLONASS_J3W5LA.hpp"
// ELF research consumers may include the pure gate without Win32/Unix CLI authority.
#if !defined(SWE_CHESTER_ELF_CORE)
#include "pentagonal_xor.hpp"
#include "pxor_coreao_r01.hpp"
#include "WATCHGUARD.hpp"
#endif

namespace pxor::chester {
#if !defined(SWE_CHESTER_ELF_CORE)
// CLI-local policy names, not replacements for mathematical PI definitions.
// STATPI retains scheduling requests; FASTPI avoids optional scheduler calls.
inline constexpr usize default_payload = 16u * 1024u * 1024u;
inline constexpr usize max_payload = 256u * 1024u * 1024u;
enum class policy { STATPI, FASTPI };
struct Options {
    usize bytes{default_payload};
    bool strict_affinity{false};
    bool coreao{false};
#if defined(SWE_CHESTER_FASTPI_ONLY)
    policy mode{policy::FASTPI};
#else
    policy mode{policy::STATPI};
#endif
};
// Existing CLI syntax is preserved. No silently ignored affinity request.
inline bool parse(int argc, char** argv, Options& out) noexcept {
    Options candidate{};
    if (argc < 1 || !argv) return false;
    bool seen_policy=false;
    if (argc >= 2) {
        if (argc < 3 || argc > 6 || !equals_cstr(argv[1],"--bytes") ||
            !parse_decimal_limit(argv[2],max_payload,candidate.bytes)) return false;
        for (int i=3;i<argc;++i) {
            if (!candidate.strict_affinity && equals_cstr(argv[i],"--strict-affinity"))
                candidate.strict_affinity=true;
            else if (!candidate.coreao && equals_cstr(argv[i],"--coreao"))
                candidate.coreao=true;
            else if (!seen_policy && equals_cstr(argv[i],"--fastpi")) {
                candidate.mode=policy::FASTPI; seen_policy=true;
            } else if (!seen_policy && equals_cstr(argv[i],"--statpi")) {
                candidate.mode=policy::STATPI; seen_policy=true;
            } else return false;
        }
    }
    if (candidate.mode==policy::FASTPI && candidate.strict_affinity) return false;
#if defined(SWE_CHESTER_FASTPI_ONLY)
    if (candidate.mode!=policy::FASTPI) return false;
#endif
    out=candidate;
    return true;
}

// Bounded pure C++20 formatting. Sticky failure; no partial report is published
// by this buffer when capacity is insufficient. No allocation or OS calls here.
class ReportBuffer {
    char data_[512]{};
    usize length_{0};
    bool good_{true};
public:
    constexpr void raw(const char* p, usize n) noexcept {
        if (!good_ || (!p && n) || n>sizeof(data_)-length_) { good_=false; return; }
        for (usize i=0;i<n;++i) data_[length_+i]=p[i];
        length_+=n;
    }
    template<usize N> constexpr void literal(const char (&s)[N]) noexcept { raw(s,N-1); }
    constexpr void number(u64 n) noexcept {
        char digits[20]{};
        usize at=20;
        do { digits[--at]=static_cast<char>('0'+n%10u); n/=10u; } while(n);
        raw(digits+at,20-at);
    }
    constexpr void hex(u8 n) noexcept {
        constexpr char digits[]="0123456789ABCDEF";
        const char pair[]={digits[n>>4u],digits[n&15u]};
        raw(pair,2);
    }
    constexpr bool good() const noexcept { return good_; }
    constexpr usize size() const noexcept { return length_; }
    constexpr const char* data() const noexcept { return data_; }
};

#endif // CLI policy and formatting

// SHORTESTPI = sigmasigmasigmasigmasigma. CLI-local full ICHOR5 only.
// The canonical shared XAND remains unchanged. Missing evidence is HOLD.
namespace shortestpi {
using Ligand = GLONASS::J3W5LA::WITNESS;
using ICHOR5 = GLONASS::J3W5LA::EVIDENCE;
using Status = GLONASS::J3W5LA::STATUS;
inline constexpr char name[]="sigmasigmasigmasigmasigma";
constexpr Status sigmasigmasigmasigmasigma(const ICHOR5& ichor) noexcept {
    return GLONASS::J3W5LA::PENTAGONAL_XAND(ichor);
}
constexpr bool admit_report(bool args,bool storage,bool bytes,bool counter,bool format) noexcept {
    const bool facts[5]={args,storage,bytes,counter,format};
    ICHOR5 ichor{};
    for(unsigned i=0;i<5;++i)
        ichor.lane[i]=facts[i]?Ligand::VERIFIED:Ligand::CONTRADICTED;
    return sigmasigmasigmasigmasigma(ichor)==Status::PASS;
}
constexpr bool ligand_fixtures() noexcept {
    for(unsigned n=0;n<243;++n) {
        ICHOR5 e{}; unsigned digits=n, missing=0, contradicted=0;
        for(unsigned j=0;j<5;++j) {
            const unsigned d=digits%3u; digits/=3u;
            e.lane[j]=static_cast<Ligand>(d);
            if(d==0) ++missing;
            if(d==2) ++contradicted;
        }
        const Status expected=contradicted?Status::REJECTED:
                              missing?Status::HOLD:Status::PASS;
        if(sigmasigmasigmasigmasigma(e)!=expected) return false;
    }
    ICHOR5 bad{};
    bad.lane[0]=static_cast<Ligand>(255);
    return sigmasigmasigmasigmasigma(bad)==Status::REJECTED;
}
static_assert(ligand_fixtures(),"SHORTESTPI full ICHOR5");

// R03 packed SHORTESTPI: derive the table from canonical XAND, never
// substitute a new truth table. Reserved codes and oversized inputs reject.
static_assert(static_cast<unsigned>(Ligand::MISSING)==0u &&
              static_cast<unsigned>(Ligand::VERIFIED)==1u &&
              static_cast<unsigned>(Ligand::CONTRADICTED)==2u);
inline constexpr auto packed_table=[]() consteval {
    FixedBuffer<u8,256> table{};
    for(unsigned p=0;p<256;++p) {
        if(p>=243u) {table[p]=static_cast<u8>(Status::REJECTED); continue;}
        ICHOR5 ichor{};
        for(unsigned s=0;s<5;++s)
            ichor.lane[s]=static_cast<Ligand>(flywheel::digit(p,s));
        table[p]=static_cast<u8>(sigmasigmasigmasigmasigma(ichor));
    }
    return table;
}();
constexpr Status sigmasigmasigmasigmasigma(unsigned packed) noexcept {
    return packed<256u ? static_cast<Status>(packed_table[packed]) : Status::REJECTED;
}
constexpr bool admit_report_packed(bool args,bool storage,bool bytes,
                                   bool counter,bool format) noexcept {
    // A false observed fact is CONTRADICTED (2), never MISSING (0).
    const unsigned p=flywheel::full+(!args?1u:0u)+(!storage?3u:0u)
                    +(!bytes?9u:0u)+(!counter?27u:0u)+(!format?81u:0u);
    return sigmasigmasigmasigmasigma(p)==Status::PASS;
}
constexpr bool packed_fixtures() noexcept {
    unsigned passes=0,holds=0,rejected=0;
    for(unsigned p=0;p<256;++p) {
        const auto actual=sigmasigmasigmasigmasigma(p);
        unsigned v=p;
        bool missing=false,conflict=p>=243u;
        for(unsigned s=0;s<5;++s) {
            missing=missing || v%3u==0u;
            conflict=conflict || v%3u==2u;
            v/=3u;
        }
        const auto expected=conflict?Status::REJECTED:missing?Status::HOLD:Status::PASS;
        if(actual!=expected) return false;
        if(actual==Status::PASS) ++passes;
        else if(actual==Status::HOLD) ++holds;
        else ++rejected;
    }
    for(unsigned m=0;m<32;++m) {
        if(admit_report_packed((m&1)!=0,(m&2)!=0,(m&4)!=0,(m&8)!=0,(m&16)!=0)
            !=admit_report((m&1)!=0,(m&2)!=0,(m&4)!=0,(m&8)!=0,(m&16)!=0)) return false;
    }
    return passes==1 && holds==31 && rejected==224 &&
           sigmasigmasigmasigmasigma(256u)==Status::REJECTED &&
           sigmasigmasigmasigmasigma(~0u)==Status::REJECTED;
}
static_assert(packed_fixtures(),"SHORTESTPI packed equivalence and reserved codes");
constexpr bool admit_current(bool a,bool s,bool b,bool c,bool f) noexcept {
#if defined(SWE_CHESTER_R03)
    return admit_report_packed(a,s,b,c,f);
#else
    return admit_report(a,s,b,c,f);
#endif
}
} // namespace shortestpi

#if !defined(SWE_CHESTER_ELF_CORE)
// R01 scalar reference retained for comparison with the new FASTPI layer.
// Independent scalar pentagonal key computation, not a lookup of output data.
struct Observation { u64 witness; bool valid; };
constexpr Observation observe(const u8* p,usize n,u8 fill) noexcept {
    if (!p && n) return {0,false};
    u64 witness=0;
    bool valid=true;
    for (usize i=0;i<n;++i) {
        const u64 x=pentagonal(static_cast<u64>((i%256u)+1u));
        const u8 expected=static_cast<u8>(fill^((x^(x>>8u)^(x>>16u))&255u));
        const u8 actual=p[i];
        valid=valid && actual==expected;
        witness=witness*131u+actual;
    }
    return {witness,valid};
}

// Keep actual OS output authority. One handle lookup per FASTPI report;
// WriteFile retries partial writes and rejects failure/zero progress.
inline bool publish(const ReportBuffer& report) noexcept {
    if(!report.good()) return false;
    if(!report.size()) return true;
#if defined(_WIN32)
    const HANDLE handle=GetStdHandle(STD_OUTPUT_HANDLE);
    if(!handle || handle==INVALID_HANDLE_VALUE) return false;
    usize offset=0;
    while(offset<report.size()) {
        const DWORD request=static_cast<DWORD>(report.size()-offset);
        DWORD written=0;
        if(!WriteFile(handle,report.data()+offset,request,&written,nullptr) ||
           !written || written>request) return false;
        offset+=written;
    }
    return true;
#else
    return false; // Native Windows qualification only; no new POSIX path.
#endif
}

template<bool Fast> class Reporter;
template<> class Reporter<false> {
public:
    void raw(const char* p,usize n) noexcept { write_raw(p,n); }
    template<usize N> void literal(const char (&s)[N]) noexcept { write_literal(s); }
    void number(u64 n) noexcept { write_u64(n); }
    void hex(u8 n) noexcept { write_hex_byte(n); }
    bool good() const noexcept { return true; }
    bool finish() const noexcept { return true; }
};
template<> class Reporter<true> {
    ReportBuffer buffer_{};
public:
    void raw(const char* p,usize n) noexcept { buffer_.raw(p,n); }
    template<usize N> void literal(const char (&s)[N]) noexcept { buffer_.literal(s); }
    void number(u64 n) noexcept { buffer_.number(n); }
    void hex(u8 n) noexcept { buffer_.hex(n); }
    bool good() const noexcept { return buffer_.good(); }
    bool finish() const noexcept { return publish(buffer_); }
};

constexpr bool fixtures() noexcept {
    for(unsigned mask=0;mask<32;++mask)
        if(shortestpi::admit_report((mask&1)!=0,(mask&2)!=0,(mask&4)!=0,
                        (mask&8)!=0,(mask&16)!=0)!=(mask==31)) return false;
    ReportBuffer b{};
    b.literal("X"); b.number(0); b.hex(255); b.number(~0ULL);
    constexpr char expected[]="X0FF18446744073709551615";
    if(!b.good() || b.size()!=sizeof(expected)-1) return false;
    for(usize i=0;i<b.size();++i) if(b.data()[i]!=expected[i]) return false;
    b.raw("x",513);
    if(b.good()) return false;
    u8 data[257]{};
    for(usize i=0;i<257;++i) data[i]=0x5A;
    coreao_r01::transform(data,257);
    u64 reference=0;
    for(usize i=0;i<257;++i) reference=reference*131u+data[i];
    const auto result=observe(data,257,0x5A);
    if(!result.valid || result.witness!=reference) return false;
    data[256]^=1u;
    return !observe(data,257,0x5A).valid && observe(nullptr,0,0x5A).valid;
}
static_assert(fixtures(),"CHESTER R01 reference and SHORTESTPI local invariants");
#endif // CLI reporting and reference fixtures
} // namespace pxor::chester
#endif
