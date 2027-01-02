// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_PENTIBIT_FRAME.hpp"
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows MSVC required
#endif
#include <windows.h>
#include <bcrypt.h>
#pragma comment(lib,"bcrypt.lib")
namespace GLONASS::UNICORN::PENTIBIT_AUTH {
namespace F=PENTIBIT_FRAME;
using U=F::U;
// Trusted local provisioning only; never populate from incoming frames.
// RSA public blob: 24-byte CNG header, 3-byte exponent, 256-byte modulus.
inline constexpr unsigned KEY_BYTES=283,SIG_BYTES=256,SLOTS=16;
struct PIN {U source{},session{};unsigned char key[KEY_BYTES]{};};
inline bool verify(const PIN& pin,F::ID expected,const F::FRAME& frame,
 const unsigned char (&signature)[SIG_BYTES]) noexcept {
 if(!F::valid(expected)||pin.source!=expected.source||pin.session!=expected.session||
 frame.size<F::HEADER||frame.size>F::MAX)return false;
 const auto* d=frame.data;
 if(d[0]!=1||d[2]||d[3]||(d[1]!=1&&d[1]!=2)||
 F::get(d+4,4)!=frame.size-F::HEADER||
 !F::same(expected,{F::get(d+8,8),F::get(d+16,8),F::get(d+24,8),
 F::get(d+32,8),F::get(d+40,8),F::get(d+48,8)}))return false;
 // Restrict to RSA-2048 public keys with exponent 65537.
 if(F::get(pin.key,4)!=BCRYPT_RSAPUBLIC_MAGIC||F::get(pin.key+4,4)!=2048||
 F::get(pin.key+8,4)!=3||F::get(pin.key+12,4)!=256||
 F::get(pin.key+16,4)||F::get(pin.key+20,4)||
 pin.key[24]!=1||pin.key[25]!=0||pin.key[26]!=1)return false;
 BCRYPT_ALG_HANDLE sha=nullptr,rsa=nullptr;BCRYPT_KEY_HANDLE key=nullptr;
 unsigned char digest[32]{};
 BCRYPT_PSS_PADDING_INFO pad{BCRYPT_SHA256_ALGORITHM,32};
 bool ok=false;
 if(BCryptOpenAlgorithmProvider(&sha,BCRYPT_SHA256_ALGORITHM,nullptr,0)>=0&&
 BCryptHash(sha,nullptr,0,const_cast<PUCHAR>(d),frame.size,digest,32)>=0&&
 BCryptOpenAlgorithmProvider(&rsa,BCRYPT_RSA_ALGORITHM,nullptr,0)>=0&&
 BCryptImportKeyPair(rsa,nullptr,BCRYPT_RSAPUBLIC_BLOB,&key,
 const_cast<PUCHAR>(pin.key),KEY_BYTES,0)>=0&&
 BCryptVerifySignature(key,&pad,digest,32,const_cast<PUCHAR>(signature),
 SIG_BYTES,BCRYPT_PAD_PSS)>=0)ok=true;
 if(key)BCryptDestroyKey(key);
 if(rsa)BCryptCloseAlgorithmProvider(rsa,0);
 if(sha)BCryptCloseAlgorithmProvider(sha,0);
 return ok;
}
// Strict high-water sequence per source/session, no eviction or automatic reset.
// External serialization required. Durable atomic publication belongs to R03.12.
struct ENTRY {U source{},session{},last{};};
class REPLAY {
 ENTRY entries[SLOTS]{};
public:
 REPLAY()=default;
 REPLAY(const REPLAY&)=delete;
 REPLAY& operator=(const REPLAY&)=delete;
 constexpr bool admissible(F::ID id) const noexcept {
  if(!F::valid(id))return false;
  bool free=false;
  for(const auto& e:entries){
   if(e.source==id.source&&e.session==id.session)return id.sequence>e.last;
   if(!e.source)free=true;
  }
  return free;
 }
 // Only call in externally serialized publication transaction, after signature
 // verification and all other gates. This is volatile, not crash-safe.
 bool consume(const PIN& pin,F::ID id,const F::FRAME& frame,
 const unsigned char (&sig)[SIG_BYTES]) noexcept {
  if(!admissible(id)||!verify(pin,id,frame,sig))return false;
  for(auto& e:entries)if(e.source==id.source&&e.session==id.session){
   e.last=id.sequence;return true;
  }
  for(auto& e:entries)if(!e.source){e={id.source,id.session,id.sequence};return true;}
  return false;
 }
};
// Local ephemeral key fixture; no network or persistent private key.
// Independent known-answer vector and native execution still required.
inline bool regression() noexcept {
 F::ID id{1,2,9,1,2,3};F::H::PAGE a{},b{};b.word[0]=7;
 F::FRAME frame{};if(!F::encode(id,a,b,frame))return false;
 PIN pin{};pin.source=1;pin.session=2;
 unsigned char sig[SIG_BYTES]{},digest[32]{};
 BCRYPT_ALG_HANDLE rsa=nullptr,sha=nullptr;BCRYPT_KEY_HANDLE key=nullptr;
 BCRYPT_PSS_PADDING_INFO pad{BCRYPT_SHA256_ALGORITHM,32};
 ULONG n=0;bool ok=false;
 if(BCryptOpenAlgorithmProvider(&rsa,BCRYPT_RSA_ALGORITHM,nullptr,0)>=0&&
 BCryptGenerateKeyPair(rsa,&key,2048,0)>=0&&BCryptFinalizeKeyPair(key,0)>=0&&
 BCryptExportKey(key,nullptr,BCRYPT_RSAPUBLIC_BLOB,pin.key,KEY_BYTES,&n,0)>=0&&n==KEY_BYTES&&
 BCryptOpenAlgorithmProvider(&sha,BCRYPT_SHA256_ALGORITHM,nullptr,0)>=0&&
 BCryptHash(sha,nullptr,0,frame.data,frame.size,digest,32)>=0&&
 BCryptSignHash(key,&pad,digest,32,sig,SIG_BYTES,&n,BCRYPT_PAD_PSS)>=0&&n==SIG_BYTES){
  REPLAY replay;
  auto wrong=id;++wrong.session;
  sig[0]^=1;bool bad=!replay.consume(pin,id,frame,sig);sig[0]^=1;
  frame.data[F::HEADER]^=1;bad=bad&&!verify(pin,id,frame,sig);frame.data[F::HEADER]^=1;
  ok=bad&&!verify(pin,wrong,frame,sig)&&replay.admissible(id)&&
  replay.consume(pin,id,frame,sig)&&!replay.admissible(id)&&
  !replay.consume(pin,id,frame,sig);
 }
 if(key)BCryptDestroyKey(key);
 if(sha)BCryptCloseAlgorithmProvider(sha,0);
 if(rsa)BCryptCloseAlgorithmProvider(rsa,0);
 return ok;
}
inline constexpr bool NATIVE_QUALIFIED=false,DURABLE_REPLAY=false,RELEASE_HOLD=true;
}
