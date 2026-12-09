// SPDX-License-Identifier: 0BSD
// One translation unit per probe ID. No private-access macro or copied algorithm.
// Full-block update invokes the original stream compression implementation.
// These entry points measure update + compression, not compression alone.
#include "../include/BOOLEANSTAR_SHA256.hpp"
#include "../include/BOOLEANSTAR_SHA512.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native MSVC x64 required.
#endif
#if BOOLEANSTAR_PROBE_ID == 1
extern "C" __declspec(noinline) bool BSTAR_SHA256_REFERENCE(JSTAR::IndependentSHA256::Stream* s,const unsigned char* block) noexcept {return s->update(block,64);}
#elif BOOLEANSTAR_PROBE_ID == 2
extern "C" __declspec(noinline) bool BSTAR_SHA256_CANDIDATE(BOOLEANSTAR::SHA256::Stream* s,const unsigned char* block) noexcept {return s->update(block,64);}
#elif BOOLEANSTAR_PROBE_ID == 3
extern "C" __declspec(noinline) bool BSTAR_SHA512_REFERENCE(BOOLEANSTAR::SHA512::Reference* s,const unsigned char* block) noexcept {return s->update(block,128);}
#elif BOOLEANSTAR_PROBE_ID == 4
extern "C" __declspec(noinline) bool BSTAR_SHA512_CANDIDATE(BOOLEANSTAR::SHA512::Stream* s,const unsigned char* block) noexcept {return s->update(block,128);}
#else
#error Exactly one probe ID required.
#endif
