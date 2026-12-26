// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_REGENERON.hpp"
namespace PRINTEXAS::GOLDILOCKS::REGENERON::WITNESS {
// Optional shared-secret verifier for a terminal authority. The authority
// must authenticate actual completion before issuing a tag. A tag alone
// does not establish physical delivery; key provisioning/rotation external.
struct KEY {F::BYTE bytes[32]{};};
inline bool tag(const KEY& key,const D::EVENT& event,const BLOB<D::PAYLOAD>& front,DIGEST& out) noexcept {
 const auto& a=front.address;const auto& e=event.blob.address;
 if(event.op!=D::OP::retire||!event.queue||!event.sequence||!a.serial||!a.source||!a.revision||!a.kind||!a.seal||
 !a.length||a.length>D::PAYLOAD||a.serial!=e.serial||a.source!=e.source||a.revision!=e.revision||a.seal!=e.seal||
 e.room||e.floor||e.wing||e.length||e.kind||!D::nonzero(event.previous))return false;
 unsigned nonzero=0;for(unsigned i=0;i<32;++i)nonzero|=key.bytes[i];if(!nonzero)return false;
 for(unsigned i=unsigned(a.length);i<D::PAYLOAD;++i)if(front.bytes[i])return false;
 // Canonical little-endian domain, queue, sequence and entire logical blob.
 // Physical slot coordinates excluded; they are derived from FIFO history.
 F::BYTE body[80+32+D::PAYLOAD]{};
 const U fields[]={0x5245475441473031ULL,event.queue,event.sequence,a.serial,a.source,a.revision,a.kind,a.length,a.seal,U(D::OP::retire)};
 for(unsigned i=0;i<10;++i)F::intent_word(body+8*i,fields[i]);
 for(unsigned i=0;i<32;++i)body[80+i]=event.previous.value[i];
 for(unsigned i=0;i<D::PAYLOAD;++i)body[112+i]=front.bytes[i];
 BCRYPT_ALG_HANDLE alg=nullptr;BCRYPT_HASH_HANDLE h=nullptr;DIGEST result{};
 NTSTATUS s=BCryptOpenAlgorithmProvider(&alg,BCRYPT_SHA256_ALGORITHM,nullptr,BCRYPT_ALG_HANDLE_HMAC_FLAG);
 // BCrypt accepts a mutable pointer; use a temporary key and erase it.
 F::BYTE secret[32]{};for(unsigned i=0;i<32;++i)secret[i]=key.bytes[i];
 if(s>=0)s=BCryptCreateHash(alg,&h,nullptr,0,secret,32,0);
 if(s>=0)s=BCryptHashData(h,body,sizeof(body),0);
 if(s>=0)s=BCryptFinishHash(h,result.value,32,0);
 if(h)BCryptDestroyHash(h);if(alg)BCryptCloseAlgorithmProvider(alg,0);
 SecureZeroMemory(secret,sizeof(secret));
 if(s<0)return false;out=result;return true;
}
inline bool verify(const D::EVENT& event,const BLOB<D::PAYLOAD>& front,void* context) noexcept {
 const auto* key=static_cast<const KEY*>(context);DIGEST expected{};
 return key&&tag(*key,event,front,expected)&&F::equal_digest(expected,event.terminal);
}
inline constexpr bool RELEASE_HOLD=true;
}
