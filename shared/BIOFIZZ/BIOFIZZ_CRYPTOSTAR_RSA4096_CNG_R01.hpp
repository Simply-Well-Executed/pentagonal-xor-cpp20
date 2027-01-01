/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../GLONASS/GLONASS_UNICORN_PENTIBIT_FRAME.hpp"
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows MSVC required
#endif
#include <windows.h>
#include <bcrypt.h>
#pragma comment(lib,"bcrypt.lib")
namespace SWE::BIOFIZZ::CRYPTOSTAR_RSA4096_CNG_R01 {
namespace F=GLONASS::UNICORN::PENTIBIT_FRAME;
using U=unsigned long long;
inline constexpr U KEY_BYTES=539ULL,SIG_BYTES=512ULL;
struct Pin {U source{},session{};unsigned char key[KEY_BYTES]{};};
struct Signature {unsigned char bytes[SIG_BYTES]{};};
constexpr bool pin_ok(const Pin& pin) noexcept {
 const auto* k=pin.key;
 return pin.source&&pin.session&&F::get(k,4)==BCRYPT_RSAPUBLIC_MAGIC&&
 F::get(k+4,4)==4096ULL&&F::get(k+8,4)==3ULL&&F::get(k+12,4)==512ULL&&
 !F::get(k+16,4)&&!F::get(k+20,4)&&k[24]==1&&k[25]==0&&k[26]==1&&
 (k[27]&0x80U)&&(k[538]&1U);
}
// Trusted, externally provisioned public pin only; explicit RSA4096 profile.
// No automatic downgrade/fallback, pin adoption, replay consumption or publication.
inline bool verify(const Pin& pin,F::ID id,const F::FRAME& frame,const Signature& sig) noexcept {
 if(!pin_ok(pin)||!F::valid(id)||pin.source!=id.source||pin.session!=id.session||
 frame.size<F::HEADER||frame.size>F::MAX)return false;
 const auto* d=frame.data;
 if(d[0]!=1||d[2]||d[3]||(d[1]!=1&&d[1]!=2)||
 F::get(d+4,4)!=U(frame.size)-U(F::HEADER)||
 !F::same(id,{F::get(d+8,8),F::get(d+16,8),F::get(d+24,8),
 F::get(d+32,8),F::get(d+40,8),F::get(d+48,8)}))return false;
 BCRYPT_ALG_HANDLE sha=nullptr,rsa=nullptr;BCRYPT_KEY_HANDLE key=nullptr;
 unsigned char digest[32]{};
 BCRYPT_PSS_PADDING_INFO pad{BCRYPT_SHA256_ALGORITHM,32};
 bool ok=false;
 if(BCryptOpenAlgorithmProvider(&sha,BCRYPT_SHA256_ALGORITHM,nullptr,0)>=0&&
 BCryptHash(sha,nullptr,0,const_cast<PUCHAR>(d),frame.size,digest,32)>=0&&
 BCryptOpenAlgorithmProvider(&rsa,BCRYPT_RSA_ALGORITHM,nullptr,0)>=0&&
 BCryptImportKeyPair(rsa,nullptr,BCRYPT_RSAPUBLIC_BLOB,&key,
 const_cast<PUCHAR>(pin.key),static_cast<ULONG>(KEY_BYTES),0)>=0&&
 BCryptVerifySignature(key,&pad,digest,32,const_cast<PUCHAR>(sig.bytes),
 static_cast<ULONG>(SIG_BYTES),BCRYPT_PAD_PSS)>=0)ok=true;
 if(key)BCryptDestroyKey(key);
 if(rsa)BCryptCloseAlgorithmProvider(rsa,0);
 if(sha)BCryptCloseAlgorithmProvider(sha,0);
 return ok;
}
inline constexpr bool NATIVE_QUALIFIED=false,PROVIDER_REVIEWED=false,
 PRIVATE_KEY_RECOVERY=false,DURABLE_REPLAY=false,RELEASE_HOLD=true;
}
