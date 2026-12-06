// SPDX-License-Identifier: 0BSD
#pragma once
#include "physics_lab_formulium.hpp"
// HINTS represent interface barriers, not physical wind or fluid samples.
namespace HUALAO_ACCESSIBILITY {
enum class STATE : unsigned char { UNKNOWN, PASS, FAIL };
enum class HINT : unsigned { KEYBOARD, FOCUS, SCREEN_READER, TEXT_ALTERNATIVE,
    CONTRAST, REFLOW, REDUCED_MOTION, EXIT, COUNT };
inline constexpr unsigned COUNT=static_cast<unsigned>(HINT::COUNT);
inline constexpr unsigned FULL=(1u<<COUNT)-1u;
struct SAMPLE { HINT id; STATE state; unsigned long long provenance; };
struct STREAM { SAMPLE hints[COUNT]; };
struct WITNESS { unsigned seen, passed, failed, unknown; bool valid; };
constexpr WITNESS SCAN(const STREAM& s,bool reverse) noexcept {
    WITNESS w{0,0,0,0,true};
    for(unsigned i=0;i<COUNT;++i) {
        const auto h=s.hints[reverse?COUNT-1-i:i];
        const unsigned id=static_cast<unsigned>(h.id);
        if(id>=COUNT) { w.valid=false; continue; }
        const unsigned bit=1u<<id;
        if(w.seen&bit) { w.valid=false; continue; }
        w.seen|=bit;
        if(!h.provenance||h.state==STATE::UNKNOWN) w.unknown|=bit;
        else if(h.state==STATE::PASS) w.passed|=bit;
        else if(h.state==STATE::FAIL) w.failed|=bit;
        else { w.unknown|=bit; w.valid=false; }
    }
    w.valid=w.valid&&w.seen==FULL;
    return w;
}
struct RECEIPT { WITNESS backward,forward; unsigned long long shell,standard; bool ready; };
constexpr RECEIPT COREAOING(const STREAM& s) noexcept {
    const auto b=SCAN(s,true), f=SCAN(s,false);
    // Pack disjoint evidence classes; compare XOR shell before OR envelope.
    const unsigned l=b.passed|(b.failed<<COUNT)|(b.unknown<<(2*COUNT));
    const unsigned r=f.passed|(f.failed<<COUNT)|(f.unknown<<(2*COUNT));
    const auto c=SWE::PHYSICS_LAB::FORMULIUM::SILVERHAND_JUSTICE::COREAO(l,r,0,FULL);
    return {b,f,c.shell,c.standard,b.valid&&f.valid&&c.shell==0&&
        b.passed==FULL&&f.passed==FULL};
}
}
