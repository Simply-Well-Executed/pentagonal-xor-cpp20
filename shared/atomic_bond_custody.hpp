/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_ATOMIC_BOND_CUSTODY_HPP
#define SWE_ATOMIC_BOND_CUSTODY_HPP
#include "continuity_custody.hpp"
#include "ATOMICTOOLONG.hpp"
#include "alonz_acorn_tree.hpp"
namespace swe::atomic_bond_custody {
using U64=unsigned long long;
namespace C=swe::continuity_custody;
namespace A=swe::alonz;
namespace T=::ATOMICTOOLONG;
// Exact tuple, not a truncated digest. Issuer and stream handles must be
// registered externally, never reused. Sequence is unique within a stream.
struct ID { U64 issuer{},stream{},sequence{}; };
constexpr bool VALID(ID i) noexcept {return i.issuer&&i.stream&&i.sequence;}
constexpr bool SAME(ID a,ID b) noexcept {
    return !BOND::ALARM(a.issuer,b.issuer)&&!BOND::ALARM(a.stream,b.stream)&&!BOND::ALARM(a.sequence,b.sequence);
}
struct FINGERPRINT {
    ID identity{};
    C::WITNESS continuity{};
    T::RECEIPT atomic{};
    bool present{};
};
constexpr bool VALID(const FINGERPRINT& f) noexcept {
    return f.present&&VALID(f.identity)&&f.continuity.present&&f.continuity.protocol&&
        f.continuity.previous_output&&f.continuity.next_input&&
        static_cast<unsigned>(f.continuity.bidi)<=2&&static_cast<unsigned>(f.continuity.pipi)<=2&&
        T::VALIDATE(T::HUALAO(f.atomic));
}
// Fixed versioned exact encoding, independent of native padding/endianness.
struct ACORN { unsigned char bytes[100]{}; };
constexpr void PUT(ACORN& a,unsigned& at,U64 v) noexcept {
    for(unsigned i=0;i<8;++i)a.bytes[at++]=static_cast<unsigned char>(v>>(8*i));
}
constexpr ACORN ENCODE(const FINGERPRINT& f) noexcept {
    ACORN a{};unsigned at=0;
    a.bytes[at++]=1; // format version
    PUT(a,at,f.identity.issuer);PUT(a,at,f.identity.stream);PUT(a,at,f.identity.sequence);
    PUT(a,at,f.continuity.previous_output);PUT(a,at,f.continuity.next_input);PUT(a,at,f.continuity.protocol);
    PUT(a,at,static_cast<U64>(f.continuity.bidi));PUT(a,at,static_cast<U64>(f.continuity.pipi));
    PUT(a,at,f.atomic.source.source);PUT(a,at,f.atomic.source.display);PUT(a,at,f.atomic.source.key);
    PUT(a,at,f.atomic.display);
    a.bytes[at++]=f.present;a.bytes[at++]=f.continuity.present;a.bytes[at++]=f.atomic.source.valid;
    return a;
}
constexpr bool EXACT(const FINGERPRINT& a,const FINGERPRINT& b) noexcept {
    if(!VALID(a)||!VALID(b))return false;
    const auto x=ENCODE(a),y=ENCODE(b);
    for(unsigned i=0;i<sizeof(x.bytes);++i)if(x.bytes[i]!=y.bytes[i])return false;
    return true;
}
constexpr A::Verdict ALONZ(const FINGERPRINT& f,const ACORN& shell,A::Witness witness) noexcept {
    if(!VALID(f))return A::Verdict::Reject;
    const auto core=ENCODE(f);
    return A::inspect(core.bytes,shell.bytes,sizeof(core.bytes),witness);
}
enum class RESULT:unsigned char { HOLD, APPENDED, REPLAY, CONFLICT, FULL };
template<unsigned N> requires(N>0)
class LEDGER final {
    FINGERPRINT entries_[N]{};
    unsigned count_{};
public:
    constexpr LEDGER() noexcept=default;
    LEDGER(const LEDGER&)=delete;
    LEDGER& operator=(const LEDGER&)=delete;
    constexpr unsigned SIZE()const noexcept{return count_;}
    constexpr const FINGERPRINT* AT(unsigned i)const noexcept{return i<count_?&entries_[i]:nullptr;}
    // Serialized caller only. No erase or overwrite API; not durable storage.
    constexpr RESULT APPEND(const FINGERPRINT& f) noexcept {
        if(!VALID(f))return RESULT::HOLD;
        for(unsigned i=0;i<count_;++i)if(SAME(entries_[i].identity,f.identity))
            return EXACT(entries_[i],f)?RESULT::REPLAY:RESULT::CONFLICT;
        if(count_==N)return RESULT::FULL;
        entries_[count_++]=f;return RESULT::APPENDED;
    }
};
constexpr FINGERPRINT FIXTURE() noexcept {
    return {{1,2,3},{9,9,4,true,C::CHECK::PASS,C::CHECK::PASS},T::EYESNORTH,true};
}
constexpr bool VERIFY() noexcept {
    auto f=FIXTURE();auto g=f;g.identity.sequence=4;
    if(!VALID(f)||EXACT(f,g)||SAME(f.identity,g.identity))return false;
    const auto shell=ENCODE(f);
    if(ALONZ(f,shell,{})!=A::Verdict::Hold)return false;
    auto bad=shell;bad.bytes[1]^=1;
    if(ALONZ(f,bad,{A::JigEvidence::IndependentlyVerified,true})!=A::Verdict::Reject)return false;
    LEDGER<2> ledger;
    if(ledger.APPEND(f)!=RESULT::APPENDED||ledger.APPEND(f)!=RESULT::REPLAY)return false;
    auto conflict=f;conflict.continuity.next_input=8;
    if(ledger.APPEND(conflict)!=RESULT::CONFLICT||!EXACT(*ledger.AT(0),f))return false;
    if(ledger.APPEND(g)!=RESULT::APPENDED)return false;
    g.identity.sequence=5;
    return ledger.APPEND(g)==RESULT::FULL&&ledger.SIZE()==2&&ledger.APPEND({})==RESULT::HOLD;
}
struct ORG final {};
struct INT final {static constexpr bool VERIFY() noexcept{return swe::atomic_bond_custody::VERIFY();}};
using LOCAL=SWE::nullRPC<ORG,FINGERPRINT,INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::atomic_bond_custody
#endif
