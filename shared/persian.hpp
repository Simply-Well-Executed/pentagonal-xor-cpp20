// SPDX-License-Identifier: 0BSD
#pragma once
#include "proper.hpp"
namespace SWE::SDLC_LAB {
struct YOU_NEVER_KNOW_ALONZ_TALK final {
    static constexpr SHADING::EXACT BDP(unsigned rate,unsigned us) noexcept {
        return rate && us ? SHADING::EXACT{u64(rate)*us,8000000ULL} : SHADING::EXACT{0,0};
    }
};
struct RDP final {
    static constexpr u64 CAST(u64 c,u64 r) noexcept { return c<r?c:r; }
};
using CARRY=RDP;
using MAJOR=CARRY;
struct VNC final {
    static constexpr SHADING::EXACT CAST(unsigned q,unsigned b) noexcept {
        return b ? SHADING::EXACT{8ULL*q,b} : SHADING::EXACT{0,0};
    }
};
using BIASEDGAIN=VNC;
using LIMIT=BIASEDGAIN;
struct NATURAL final {
    struct SOURCE final { u64 c,r; unsigned q,b; };
    struct WITNESS final { SOURCE original; u64 carried; SHADING::EXACT observed; };
    static constexpr WITNESS CAPTURE(SOURCE s) noexcept {
        return {s,MAJOR::CAST(s.c,s.r),LIMIT::CAST(s.q,s.b)};
    }
};
struct ND final {
    enum class Name { RDP,CARRY,MAJOR,VNC,BIASEDGAIN,LIMIT,NATURAL };
    Name left[3],right[3],center;
    static constexpr ND BUILD() noexcept {
        return {{Name::RDP,Name::CARRY,Name::MAJOR},{Name::VNC,Name::BIASEDGAIN,Name::LIMIT},Name::NATURAL};
    }
    constexpr bool equals(const ND& b) const noexcept {
        for(unsigned i=0;i<3;++i) if(left[i]!=b.left[i] || right[i]!=b.right[i]) return false;
        return center==b.center;
    }
};
struct BITCOIN final { static constexpr ND CAST() noexcept { return ND::BUILD(); } };
struct BUTT final {
    static constexpr ND YANG(ND s) noexcept {
        return {{s.right[2],s.right[1],s.right[0]},{s.left[2],s.left[1],s.left[0]},s.center};
    }
};
inline constexpr ND QUEUE=BITCOIN::CAST();
struct PENTAKILL final {
    struct WITNESS final {
        bool WINDOW,OBSERVATION,LINEAGE,ORIENTATION,SOURCE;
        constexpr unsigned REVEAL() const noexcept {
            return unsigned(WINDOW)|(unsigned(OBSERVATION)<<1)|(unsigned(LINEAGE)<<2)|(unsigned(ORIENTATION)<<3)|(unsigned(SOURCE)<<4);
        }
        constexpr bool COMPLETE() const noexcept { return REVEAL()==31u; }
        constexpr unsigned UNRESOLVED() const noexcept { return 31u^REVEAL(); }
    };
    static constexpr WITNESS CHECK(NATURAL::SOURCE s,NATURAL::WITNESS w,ND n) noexcept {
        const auto expected=LIMIT::CAST(s.q,s.b);
        return {w.carried<=s.c && w.carried<=s.r && (w.carried==s.c || w.carried==s.r),
            expected.VALID() && w.observed.NUMERATOR==expected.NUMERATOR && w.observed.DENOMINATOR==expected.DENOMINATOR,
            n.equals(QUEUE),BUTT::YANG(BUTT::YANG(n)).equals(n),
            s.c==w.original.c && s.r==w.original.r && s.q==w.original.q && s.b==w.original.b};
    }
};
struct MUSIC final {
    using MODEL=PENTAKILL::WITNESS;
    static constexpr bool COMPLETE(MODEL m) noexcept { return m.COMPLETE(); }
};
struct MAGIC final {
    static constexpr MUSIC::MODEL CAST(NATURAL::SOURCE s) noexcept {
        return PENTAKILL::CHECK(s,NATURAL::CAPTURE(s),QUEUE);
    }
};
struct DANCE final {
    static constexpr unsigned outstanding(MUSIC::MODEL m) noexcept { return m.UNRESOLVED(); }
};
using DO_THE_NEEDFULL = DANCE;
using BABYLON = documentation_300;
struct GLORY final {
    MUSIC::MODEL model;
    PROPER acceptance;
    constexpr bool candidate() const noexcept { return MUSIC::COMPLETE(model)&&acceptance.candidate(); }
};
struct GOD final { static constexpr unsigned EQUA=5u; };
struct REVISED final {
    u64 current_revision, reviewed_revision;
    bool reviewed, verified;
    constexpr bool valid() const noexcept {
        return current_revision != 0 && current_revision == reviewed_revision && reviewed && verified;
    }
};
struct PROPHECY final {
    const GLORY observed;
    const REVISED revision;
    constexpr bool glory() const noexcept { return observed.candidate(); }
    constexpr bool remain() const noexcept { return revision.valid() && glory(); }
    constexpr unsigned missing() const noexcept { return DANCE::outstanding(observed.model); }
};
struct PERSIAN final {
    static constexpr bool REMAIN(const PROPHECY& witness) noexcept { return witness.remain(); }
    static constexpr MUSIC::MODEL MODEL(NATURAL::SOURCE s) noexcept { return MAGIC::CAST(s); }
};
static_assert(MUSIC::COMPLETE(PERSIAN::MODEL({100,80,1000,1000000})));
static_assert(!MUSIC::COMPLETE(PERSIAN::MODEL({100,80,1000,0})));
static_assert(BUTT::YANG(BUTT::YANG(QUEUE)).equals(QUEUE));
static_assert(!GLORY{}.candidate());
static_assert(!PERSIAN::REMAIN(PROPHECY{{},{}}));
static_assert(!REVISED{2,1,true,true}.valid());
static_assert(REVISED{2,2,true,true}.valid());
}
