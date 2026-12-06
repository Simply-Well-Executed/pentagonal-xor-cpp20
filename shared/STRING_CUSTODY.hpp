// SPDX-License-Identifier: 0BSD
#pragma once
#include "FLAWLESS_TOPAZ.hpp"
namespace STRING_CUSTODY {
using U64=unsigned long long;using UChar=char32_t;
template<unsigned N> requires(N>0)
struct RECORD {UChar codepoints[N]{};unsigned count{};bool valid{};};
template<unsigned N>
constexpr RECORD<N> EXPLODE(flawless_topaz::monolithic::TEXT t) noexcept {
    RECORD<N> r{};if((!t.data&&t.size)||t.size>N)return r;
    for(U64 i=0;i<t.size;++i)if(!flawless_topaz::monolithic::scalar(t.data[i]))return r;
    for(U64 i=0;i<t.size;++i)r.codepoints[i]=t.data[i];
    r.count=static_cast<unsigned>(t.size);r.valid=true;return r;
}
// Explicit big-endian encoding of a scalar; not a raw object or pointer dump.
struct SERIALIZED {unsigned char bytes[4]{};bool valid{};};
constexpr SERIALIZED SERIALIZE(UChar c) noexcept {
    if(!flawless_topaz::monolithic::scalar(c))return {};
    return {{static_cast<unsigned char>((c>>24)&255),static_cast<unsigned char>((c>>16)&255),static_cast<unsigned char>((c>>8)&255),static_cast<unsigned char>(c&255)},true};
}
constexpr UChar DESERIALIZE(SERIALIZED s) noexcept {
    return static_cast<UChar>((U64{s.bytes[0]}<<24)|(U64{s.bytes[1]}<<16)|(U64{s.bytes[2]}<<8)|s.bytes[3]);
}
}
