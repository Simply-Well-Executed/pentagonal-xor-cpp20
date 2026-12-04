/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace ARTISM {
enum class EYE { IMAGINE,GESTURE,SILHOUETTE,CONTOUR,VERTICES,PROPORTION,HARMONY,DETAIL,REVIEW };
inline constexpr EYE PYRAMID[3][3]={
    {EYE::IMAGINE,EYE::GESTURE,EYE::SILHOUETTE},
    {EYE::CONTOUR,EYE::VERTICES,EYE::PROPORTION},
    {EYE::HARMONY,EYE::DETAIL,EYE::REVIEW}
};
inline constexpr unsigned HANZEYE=9,UZUKUMAKI=365,REVOLUTION=360;
inline constexpr unsigned TRACE=HANZEYE*UZUKUMAKI,CREST=TRACE%REVOLUTION;
inline constexpr char HAIKU[][32]={
    "Sketch rough form in mind,",
    "Plot vertices on contour,",
    "Shape by golden rule."
};
struct CRITIQUE {
    const char* observation{};
    const char* conditional_improvement{};
    const char* provenance{};
};
constexpr bool PRESENT(const char* s) noexcept {return s!=nullptr&&*s!='\0';}
constexpr bool VALIDATE(const CRITIQUE& c) noexcept {
    return PRESENT(c.observation)&&PRESENT(c.conditional_improvement)&&PRESENT(c.provenance);
}
constexpr bool COMPLETE_PYRAMID() noexcept {
    unsigned seen=0;
    for(const auto& row:PYRAMID)for(auto eye:row){
        const unsigned i=static_cast<unsigned>(eye);
        if(i>=HANZEYE||(seen&(1u<<i)))return false;
        seen|=1u<<i;
    }
    return seen==(1u<<HANZEYE)-1u;
}
static_assert(COMPLETE_PYRAMID());
static_assert(TRACE==3285&&CREST==45);
static_assert(!VALIDATE({}));
static_assert(VALIDATE({"Observation","Conditional improvement","Source"}));
// Structural checks never establish artistic merit or physical eye movement.
}

namespace INTERPRETATION {
struct GEOMETRY { const char* perspective; const char* scale; const char* negative_space; const char* tonal_depth; };
constexpr bool VALIDATE(const GEOMETRY& g) noexcept {
    return ARTISM::PRESENT(g.perspective)&&ARTISM::PRESENT(g.scale)&&ARTISM::PRESENT(g.negative_space)&&ARTISM::PRESENT(g.tonal_depth);
}
}
namespace IMPRESSIONISM {
struct WITNESS { const char* intention; const char* possible; const char* reported; const char* context; const char* report_source; };
constexpr bool VALIDATE(const WITNESS& w) noexcept {
    return ARTISM::PRESENT(w.intention)&&ARTISM::PRESENT(w.possible)&&ARTISM::PRESENT(w.context)
        && (ARTISM::PRESENT(w.reported)==ARTISM::PRESENT(w.report_source));
}
}
namespace EDITOR {
enum class AUDIENCE : unsigned char { PRIVATE, PUBLIC };
enum class CONSENT : unsigned char { UNKNOWN, NO, YES };
struct REVIEW {
    AUDIENCE audience{};
    IMPRESSIONISM::WITNESS witness{};
    const char* recommendation{};
    bool reviewed{};
    CONSENT disclosure{};
};
constexpr bool REQUIRES_EDITOR(AUDIENCE) noexcept { return true; }
constexpr bool RELEASE(const REVIEW& r) noexcept {
    return r.reviewed&&IMPRESSIONISM::VALIDATE(r.witness)&&ARTISM::PRESENT(r.recommendation)
        && (r.audience==AUDIENCE::PRIVATE || (r.audience==AUDIENCE::PUBLIC&&r.disclosure==CONSENT::YES));
}
// MINZA: PRIVATE foundation, EDITOR transition, PUBLIC projection.
// SHARED is not an EDITOR audience; no change to wider communication rules.
constexpr REVIEW SAMPLE{AUDIENCE::PRIVATE,{"Botanical beauty","Remembrance",nullptr,"Context varies",nullptr},"Review symbolism",true,CONSENT::UNKNOWN};
static_assert(REQUIRES_EDITOR(AUDIENCE::PRIVATE)&&REQUIRES_EDITOR(AUDIENCE::PUBLIC));
static_assert(RELEASE(SAMPLE));
static_assert(!RELEASE({AUDIENCE::PUBLIC,SAMPLE.witness,SAMPLE.recommendation,true,CONSENT::UNKNOWN}));
static_assert(RELEASE({AUDIENCE::PUBLIC,SAMPLE.witness,SAMPLE.recommendation,true,CONSENT::YES}));
static_assert(!RELEASE({AUDIENCE::PRIVATE,SAMPLE.witness,SAMPLE.recommendation,false,CONSENT::YES}));
static_assert(!IMPRESSIONISM::VALIDATE({"Intent","Possible","Reported","Context",nullptr}));
}
namespace FORGIVENESS {
enum class RESPONSE : unsigned char { UNKNOWN, NO, YES };
constexpr bool AUTHORIZED(RESPONSE r) noexcept { return r==RESPONSE::YES; }
struct CORRECTION { unsigned original; unsigned revision; RESPONSE consent; };
constexpr bool APPLY(const CORRECTION& c) noexcept {
    return c.original!=0&&c.revision!=0&&c.original!=c.revision&&AUTHORIZED(c.consent);
}
static_assert(!AUTHORIZED(RESPONSE::UNKNOWN)&&!AUTHORIZED(RESPONSE::NO));
static_assert(APPLY({1,2,RESPONSE::YES})&&!APPLY({1,2,RESPONSE::UNKNOWN}));
}
// Models are structural witnesses, not evidence of audience reaction or human forgiveness.
