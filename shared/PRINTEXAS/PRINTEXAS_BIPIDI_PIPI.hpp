// SPDX-License-Identifier: 0BSD
#pragma once
#include "../BOND.hpp"
#include "../ISOLATED_PIPI.hpp"
#include "PRINTEXAS_QEASER_DRIVER.hpp"
namespace PRINTEXAS::BIPIDI_PIPI {
enum class STATUS { HOLD, CONTRADICTED, PASS };
struct RECEIPT { STATUS status; unsigned completed; unsigned long bytes; };
constexpr unsigned char PI(unsigned char x) noexcept {
    return static_cast<unsigned char>((x>>4)|(x<<4));
}
// BiPi observes actual equality; BiDi visits both directions;
// PiPi independently applies an isolated nibble-swap involution.
constexpr RECEIPT inspect(const char* source,unsigned long source_size,
    const char* observed,unsigned long observed_size) noexcept {
    if(!source || !observed || !source_size || !observed_size)
        return {STATUS::HOLD,0,0};
    if(!swe::BiPi(source_size,observed_size))
        return {STATUS::CONTRADICTED,0,0};
    for(unsigned long i=0;i<source_size;++i)
        if(!swe::BiPi(static_cast<unsigned char>(source[i]),
                     static_cast<unsigned char>(observed[i])))
            return {STATUS::CONTRADICTED,0,0};
    for(unsigned long i=source_size;i!=0;--i)
        if(!swe::BiPi(static_cast<unsigned char>(source[i-1]),
                     static_cast<unsigned char>(observed[i-1])))
            return {STATUS::CONTRADICTED,1,0};
    for(unsigned long i=0;i<source_size;++i) {
        const auto x=static_cast<unsigned char>(source[i]);
        const auto y=PI(x);
        if(PI(y)!=x || PI(static_cast<unsigned char>(observed[i]))!=y)
            return {STATUS::CONTRADICTED,2,0};
    }
    return {STATUS::PASS,3,source_size};
}
constexpr bool fixture() {
    for(unsigned i=0;i<256;++i)
        if(PI(PI(static_cast<unsigned char>(i)))!=i) return false;
    return inspect("ABC",3,"ABC",3).completed==3 &&
           inspect("ABC",3,"ABD",3).status==STATUS::CONTRADICTED &&
           inspect("ABC",3,"AB",2).status==STATUS::CONTRADICTED &&
           inspect("ABC",3,nullptr,0).status==STATUS::HOLD;
}
static_assert(fixture());
// Shared inputs mean these are related structural witnesses, not independent
// empirical observations. This is not Unicode bidi rendering or authentication.
}
