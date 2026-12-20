// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_PENTIBIT_AUTH.hpp"
#include "GLONASS_UNICORN_DECASTAR.hpp"
#include "GLONASS_MEMORYGON_UNIFIED.hpp"
namespace GLONASS::UNICORN::PENTIBIT_PUBLICATION {
namespace A=PENTIBIT_AUTH;
namespace F=PENTIBIT_FRAME;
namespace D=DECASTAR;
namespace M=::GLONASS::MEMORYGON_UNIFIED;
using U=F::U;
// Serialized, volatile single-route publication candidate. No escaped mutable
// page references. Caller must serialize ALL operations including snapshots.
// No persistent WAL, concurrent-reader atomicity or OS memory measurement.
class OWNER {
 F::H::PAGE page_{},stage_{};
 A::REPLAY replay_{};
 A::PIN pin_{};
 U route_{},revision_{},transaction_{},charged_{};
public:
 OWNER()=default;
 OWNER(const OWNER&)=delete;
 OWNER& operator=(const OWNER&)=delete;
 bool initialize(const A::PIN& pin,U route,U revision,const F::H::PAGE& page,
 U external_and_stack) noexcept {
  U total{};
  if(route_||!pin.source||!pin.session||!route||!revision||
     !M::aggregate({sizeof(OWNER),0,0,external_and_stack},total))return false;
  pin_=pin;route_=route;revision_=revision;page_=page;charged_=total;return true;
 }
 U charged() const noexcept{return charged_;}
 U revision() const noexcept{return revision_;}
 U transaction() const noexcept{return transaction_;}
 bool snapshot(F::H::PAGE& out) const noexcept {
  if(!route_)return false;
  out=page_;return true;
 }
 bool publish(F::ID id,U transaction,const F::FRAME& frame,
 const unsigned char (&sig)[A::SIG_BYTES],const D::CLAIM (&claims)[5]) noexcept {
  D::REPORT report{};
  if(!route_||id.source!=pin_.source||id.session!=pin_.session||
     id.route!=route_||id.base!=revision_||id.next<=revision_||
     !transaction||transaction<=transaction_||!replay_.admissible(id)||
     !D::reconcile(id,transaction,claims,report)||!D::eligible(report))return false;
  // Claims are independently supplied local receipts, not proof by themselves.
  // Actual signature verification and reconstruction cannot be bypassed by claims.
  if(!A::verify(pin_,id,frame,sig)||
     !F::decode(frame.data,frame.size,id,page_,stage_))return false;
  // Last fallible operation. No callbacks or allocations after replay mutation.
  // All visible state changes occur within caller's serialization boundary.
  if(!replay_.consume(pin_,id,frame,sig))return false;
  page_=stage_;revision_=id.next;transaction_=transaction;return true;
 }
};
// Negative fixtures plus native signed success and replay/stale rejection.
inline bool regression() noexcept {
 F::H::PAGE a{},b{},out{};a.word[0]=3;b.word[0]=7;
 F::ID id{1,2,9,1,2,3};F::FRAME frame{};
 if(!F::encode(id,a,b,frame))return false;
 A::PIN pin{};pin.source=1;pin.session=2;
 unsigned char sig[A::SIG_BYTES]{},digest[32]{};
 BCRYPT_ALG_HANDLE rsa=nullptr,sha=nullptr;BCRYPT_KEY_HANDLE key=nullptr;
 BCRYPT_PSS_PADDING_INFO pad{BCRYPT_SHA256_ALGORITHM,32};
 ULONG n=0;bool ok=false;
 if(BCryptOpenAlgorithmProvider(&rsa,BCRYPT_RSA_ALGORITHM,nullptr,0)>=0&&
 BCryptGenerateKeyPair(rsa,&key,2048,0)>=0&&BCryptFinalizeKeyPair(key,0)>=0&&
 BCryptExportKey(key,nullptr,BCRYPT_RSAPUBLIC_BLOB,pin.key,A::KEY_BYTES,&n,0)>=0&&n==A::KEY_BYTES&&
 BCryptOpenAlgorithmProvider(&sha,BCRYPT_SHA256_ALGORITHM,nullptr,0)>=0&&
 BCryptHash(sha,nullptr,0,frame.data,frame.size,digest,32)>=0&&
 BCryptSignHash(key,&pad,digest,32,sig,A::SIG_BYTES,&n,BCRYPT_PAD_PSS)>=0&&n==A::SIG_BYTES){
  OWNER owner;
  D::CLAIM claims[5]{};
  for(unsigned i=0;i<5;++i)claims[i]={static_cast<D::GATE>(i),id,7,i+1,D::STATE::ACCEPTED};
  if(!owner.initialize(pin,9,1,a,M::O::BANK)&&
     owner.initialize(pin,9,1,a,65536)){
   U charged=owner.charged();
   claims[3].state=D::STATE::REJECTED;
   bool rejected=!owner.publish(id,7,frame,sig,claims);
   claims[3].state=D::STATE::ACCEPTED;
   sig[0]^=1;rejected=rejected&&!owner.publish(id,7,frame,sig,claims);sig[0]^=1;
   rejected=rejected&&owner.snapshot(out)&&F::H::equal(out,a)&&
     owner.revision()==1&&owner.transaction()==0&&owner.charged()==charged;
   ok=rejected&&owner.publish(id,7,frame,sig,claims)&&
     owner.snapshot(out)&&F::H::equal(out,b)&&owner.revision()==2&&owner.transaction()==7&&
     !owner.publish(id,7,frame,sig,claims)&&owner.charged()==charged;
   for(auto& c:claims)c.transaction=8;
   ok=ok&&!owner.publish(id,8,frame,sig,claims)&&owner.snapshot(out)&&
     F::H::equal(out,b)&&owner.revision()==2&&owner.transaction()==7&&owner.charged()==charged;
  }
 }
 if(key)BCryptDestroyKey(key);
 if(sha)BCryptCloseAlgorithmProvider(sha,0);
 if(rsa)BCryptCloseAlgorithmProvider(rsa,0);
 return ok;
}
inline constexpr bool NATIVE_QUALIFIED=false,DURABLE_ATOMIC=false,
 CONCURRENT_ATOMIC=false,PROCESS_CAP_ENFORCED=false,RELEASE_HOLD=true;
}
