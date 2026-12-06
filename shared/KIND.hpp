// SPDX-License-Identifier: 0BSD
#pragma once
// KIND is a cooperative policy template; not a security sandbox or clinical test.
namespace KIND {
inline constexpr bool FREE_SHAPE=true,FREE_SIZE=true,FREE_FORM=true;
inline constexpr bool FORCED_TRANSFORMATION=false;
enum class RANK : unsigned char {HOLD,SAFEST};
enum class EVIDENCE : unsigned char {UNKNOWN,NO,YES};
struct CONDITIONS {
    EVIDENCE fair{},kind{},nice{},consent{},safe{};
    bool withdrawn{};
};
constexpr RANK VALIDATE(CONDITIONS c) noexcept {
    return !c.withdrawn&&c.fair==EVIDENCE::YES&&c.kind==EVIDENCE::YES&&
        c.nice==EVIDENCE::YES&&c.consent==EVIDENCE::YES&&c.safe==EVIDENCE::YES
        ?RANK::SAFEST:RANK::HOLD;
}
// Compatibility for historical four-input FAIR_PLAY calls. Safety is not inferred.
constexpr RANK VALIDATE(bool fair,bool kind,bool nice,bool consent) noexcept {
    return VALIDATE({fair?EVIDENCE::YES:EVIDENCE::NO,kind?EVIDENCE::YES:EVIDENCE::NO,
        nice?EVIDENCE::YES:EVIDENCE::NO,consent?EVIDENCE::YES:EVIDENCE::NO,EVIDENCE::UNKNOWN,false});
}
template<class MODEL>
struct TEMPLATE {
    static constexpr RANK APPLY(CONDITIONS c,MODEL& act) {
        if(VALIDATE(c)!=RANK::SAFEST)return RANK::HOLD;
        // MODEL describes the structure; ACT performs the operation.
        act();
        return RANK::SAFEST;
    }
};
static_assert(VALIDATE(CONDITIONS{})==RANK::HOLD);
}
namespace ROLEPLAY {namespace FAIR_PLAY=::KIND;}
