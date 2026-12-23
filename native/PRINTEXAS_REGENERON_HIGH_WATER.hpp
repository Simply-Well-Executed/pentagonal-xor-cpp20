// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_REGENERON_RECOVERY.hpp"
namespace PRINTEXAS::GOLDILOCKS::REGENERON::HIGH_WATER {
namespace C=RECOVERY;
// Separate authority key and externally retained monotone receipt.
// A caller must obtain the expected receipt from an independent protected
// custody domain. Signing a stale state is not anti-rollback protection.
// No local file, wall clock or generated default is an authority.
struct ASSERTION {U queue{},receipt{};C::TRUST trust{};DIGEST tag{};};
inline bool tag(const WITNESS::KEY& key,const ASSERTION& a,DIGEST& out) noexcept {
 unsigned nz=0;for(unsigned i=0;i<32;++i)nz|=key.bytes[i];
 if(!nz||!a.queue||!a.receipt||!C::valid(a.trust))return false;
 F::BYTE body[104]{};
 const U fields[]={0x5245474857413031ULL,a.queue,a.receipt,a.trust.floor.sequence,a.trust.current.sequence};
 for(unsigned i=0;i<5;++i)F::intent_word(body+8*i,fields[i]);
 for(unsigned i=0;i<32;++i){body[40+i]=a.trust.floor.seal.value[i];body[72+i]=a.trust.current.seal.value[i];}
 F::BYTE secret[32]{};for(unsigned i=0;i<32;++i)secret[i]=key.bytes[i];
 BCRYPT_ALG_HANDLE alg=nullptr;BCRYPT_HASH_HANDLE hash=nullptr;DIGEST candidate{};
 NTSTATUS s=BCryptOpenAlgorithmProvider(&alg,BCRYPT_SHA256_ALGORITHM,nullptr,BCRYPT_ALG_HANDLE_HMAC_FLAG);
 if(s>=0)s=BCryptCreateHash(alg,&hash,nullptr,0,secret,32,0);
 if(s>=0)s=BCryptHashData(hash,body,sizeof(body),0);
 if(s>=0)s=BCryptFinishHash(hash,candidate.value,32,0);
 if(hash)BCryptDestroyHash(hash);if(alg)BCryptCloseAlgorithmProvider(alg,0);
 SecureZeroMemory(secret,sizeof(secret));if(s<0)return false;out=candidate;return true;
}
inline bool verify(const WITNESS::KEY& key,const ASSERTION& a,U queue,U expected_receipt,
 const ANCHOR& retained_floor,const C::TRUST& claimed) noexcept {
 DIGEST expected{};
 return queue&&expected_receipt&&a.queue==queue&&a.receipt==expected_receipt&&
 same_anchor(a.trust.floor,retained_floor)&&same_anchor(a.trust.floor,claimed.floor)&&
 same_anchor(a.trust.current,claimed.current)&&tag(key,a,expected)&&F::equal_digest(expected,a.tag);
}
// Adaptor to existing recovery contract; external source must freshly supply
// assertion, receipt and floor for each review. Key is caller-owned.
struct CONTEXT {
 const WITNESS::KEY* key{};const ASSERTION* assertion{};U receipt{};ANCHOR retained_floor{};
};
inline bool verify_trust(U queue,const C::TRUST& claimed,void* context) noexcept {
 const auto* c=static_cast<const CONTEXT*>(context);
 return c&&c->key&&c->assertion&&verify(*c->key,*c->assertion,queue,c->receipt,c->retained_floor,claimed);
}
// Fresh observations for every recovery verification, including after
// explicit repair approval. Fetch must obtain all three fields from the
// independent authority, not reconstruct them from local recovery state.
using FETCH=bool (*)(U,ASSERTION&,U&,ANCHOR&,void*) noexcept;
struct LIVE_CONTEXT {const WITNESS::KEY* key{};FETCH fetch{};void* authority{};};
inline bool verify_live(U queue,const C::TRUST& claimed,void* context) noexcept {
 const auto* c=static_cast<const LIVE_CONTEXT*>(context);
 ASSERTION a{};U expected=0;ANCHOR floor{};
 return c&&c->key&&c->fetch&&c->fetch(queue,a,expected,floor,c->authority)&&
 verify(*c->key,a,queue,expected,floor,claimed);
}
inline constexpr bool RELEASE_HOLD=true;
}
