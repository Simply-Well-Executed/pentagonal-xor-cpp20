/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_CRYPTOSTAR_RSA4096_CNG_R01.hpp"
namespace {
namespace A=SWE::BIOFIZZ::CRYPTOSTAR_RSA4096_CNG_R01;namespace F=A::F;
using U=A::U;
// Provider-owned ephemeral key handles only. Export public blobs, never private
// material. The second key is independently generated; no recovery or derivation.
bool make(BCRYPT_ALG_HANDLE rsa,BCRYPT_KEY_HANDLE& key,A::Pin& pin) noexcept {
 ULONG n=0;
 return BCryptGenerateKeyPair(rsa,&key,4096,0)>=0&&
 BCryptFinalizeKeyPair(key,0)>=0&&
 BCryptExportKey(key,nullptr,BCRYPT_RSAPUBLIC_BLOB,pin.key,
 static_cast<ULONG>(A::KEY_BYTES),&n,0)>=0&&U(n)==A::KEY_BYTES&&A::pin_ok(pin);
}
bool sign(BCRYPT_KEY_HANDLE key,unsigned char (&digest)[32],A::Signature& s) noexcept {
 ULONG n=0;BCRYPT_PSS_PADDING_INFO pad{BCRYPT_SHA256_ALGORITHM,32};
 return BCryptSignHash(key,&pad,digest,32,s.bytes,static_cast<ULONG>(A::SIG_BYTES),
 &n,BCRYPT_PAD_PSS)>=0&&U(n)==A::SIG_BYTES;
}
bool fixture() noexcept {
 F::ID id{1,2,9,1,2,3};F::H::PAGE a{},b{};b.word[0]=7;
 F::FRAME frame{};if(!F::encode(id,a,b,frame))return false;
 A::Pin old{},fresh{};old.source=fresh.source=id.source;old.session=fresh.session=id.session;
 A::Signature s{},t{};unsigned char digest[32]{};
 BCRYPT_ALG_HANDLE rsa=nullptr,sha=nullptr;BCRYPT_KEY_HANDLE first=nullptr,second=nullptr;
 bool ok=false;
 if(BCryptOpenAlgorithmProvider(&rsa,BCRYPT_RSA_ALGORITHM,nullptr,0)>=0&&
 BCryptOpenAlgorithmProvider(&sha,BCRYPT_SHA256_ALGORITHM,nullptr,0)>=0&&
 make(rsa,first,old)&&make(rsa,second,fresh)&&
 BCryptHash(sha,nullptr,0,frame.data,frame.size,digest,32)>=0&&
 sign(first,digest,s)&&sign(second,digest,t)){
  bool different=false;
  for(U i=27ULL;i<A::KEY_BYTES;++i)if(old.key[i]!=fresh.key[i])different=true;
  auto wrong=id;++wrong.session;
  auto bad=old;bad.key[4]=0;bad.key[5]=8; // claim 2048, not 4096
  ok=different&&A::verify(old,id,frame,s)&&A::verify(fresh,id,frame,t)&&
   !A::verify(old,id,frame,t)&&!A::verify(fresh,id,frame,s)&&
   !A::verify(old,wrong,frame,s)&&!A::verify(bad,id,frame,s);
  s.bytes[0]^=1U;ok=ok&&!A::verify(old,id,frame,s);s.bytes[0]^=1U;
  frame.data[F::HEADER]^=1U;ok=ok&&!A::verify(old,id,frame,s);
  frame.data[F::HEADER]^=1U;ok=ok&&A::verify(old,id,frame,s);
 }
 if(second)BCryptDestroyKey(second);
 if(first)BCryptDestroyKey(first);
 if(sha)BCryptCloseAlgorithmProvider(sha,0);
 if(rsa)BCryptCloseAlgorithmProvider(rsa,0);
 return ok;
}
}
int main(){return fixture()?0:1;}
