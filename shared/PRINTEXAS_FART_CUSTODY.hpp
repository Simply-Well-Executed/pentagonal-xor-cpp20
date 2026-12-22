// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_FART_ACQUIRE.hpp"
namespace PRINTEXAS::FART_RX {
using BYTE=unsigned char;
struct DIGEST { BYTE value[32]{}; };
constexpr bool equal_digest(const DIGEST& a,const DIGEST& b) noexcept {
 unsigned diff=0;
 for(unsigned i=0;i<32;++i)diff|=unsigned(a.value[i]^b.value[i]);
 return diff==0;
}
struct ORIGINAL {
 U64 acquisition{},length{}; FORMAT format{};
 DIGEST digest{}; bool hashed{},persisted{},readback{};
};
constexpr bool custody(const REQUEST& request,const RECEIPT& transfer,
 const ORIGINAL& original,const ORIGINAL& observed) noexcept {
 return complete(request,transfer)&&original.acquisition==request.acquisition&&
 observed.acquisition==original.acquisition&&original.length==transfer.bytes&&
 observed.length==original.length&&original.format!=FORMAT::UNKNOWN&&
 observed.format==original.format&&original.hashed&&original.persisted&&
 observed.hashed&&observed.readback&&equal_digest(original.digest,observed.digest);
}
// Receipts are caller-supplied witnesses; no hashing, durable store,
// authenticated identity or independent readback is implemented here.
}
