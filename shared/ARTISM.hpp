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
