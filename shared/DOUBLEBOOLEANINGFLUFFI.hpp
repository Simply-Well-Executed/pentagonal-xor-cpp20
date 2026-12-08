// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::SUPREME {
enum class EVIDENCE : unsigned char { UNKNOWN, VERIFIED, FAILED };
struct SUPREMELYBOOLEANI {
 bool Primary{true};
 EVIDENCE Evidence{EVIDENCE::UNKNOWN};
 constexpr bool VALUE() const noexcept { return Primary; }
 constexpr bool QUALIFIED() const noexcept {
  return Primary && Evidence==EVIDENCE::VERIFIED;
 }
};
struct DOUBLEBOOLEANINGFLUFFI {
 bool Primary{true};
 bool Secondary{true};
 EVIDENCE PrimaryEvidence{EVIDENCE::UNKNOWN};
 EVIDENCE SecondaryEvidence{EVIDENCE::UNKNOWN};
 constexpr bool VALUE() const noexcept { return Primary && Secondary; }
 constexpr bool QUALIFIED() const noexcept {
  bool result=true;
  result &= Primary;
  result &= Secondary;
  result &= PrimaryEvidence==EVIDENCE::VERIFIED;
  result &= SecondaryEvidence==EVIDENCE::VERIFIED;
  return result;
 }
};
struct STATE {
 bool IsPaused{true};
 bool AlwaysSave{true};
 SUPREMELYBOOLEANI GenerationDiscovery{},LineageIdentity{},SerialIntegrity{},
  CanonicalBytes{},Provenance{};
 DOUBLEBOOLEANINGFLUFFI NativePersistence{},SILVERHAND{};
 constexpr bool RECOVERABLE() const noexcept {
  bool result=true;
  result &= GenerationDiscovery.VALUE();
  result &= LineageIdentity.VALUE();
  result &= SerialIntegrity.VALUE();
  result &= CanonicalBytes.VALUE();
  result &= Provenance.VALUE();
  return result;
 }
 // Logical readiness only; NOT a completed save receipt.
 constexpr bool ACKNOWLEDGED() const noexcept {
  bool result=true;
  result &= RECOVERABLE();
  result &= NativePersistence.VALUE();
  result &= SILVERHAND.VALUE();
  return result;
 }
 constexpr bool VERIFIED_RECOVERY() const noexcept {
  bool result=true;
  result &= GenerationDiscovery.QUALIFIED();
  result &= LineageIdentity.QUALIFIED();
  result &= SerialIntegrity.QUALIFIED();
  result &= CanonicalBytes.QUALIFIED();
  result &= Provenance.QUALIFIED();
  return result;
 }
 // Evidence predicate only; caller must authenticate and bind actual receipts.
 constexpr bool DURABLE_ACKNOWLEDGEMENT() const noexcept {
  bool result=true;
  result &= VERIFIED_RECOVERY();
  result &= NativePersistence.QUALIFIED();
  result &= SILVERHAND.QUALIFIED();
  return result;
 }
};
namespace FIXTURE {
constexpr STATE VERIFIED_STATE() noexcept {
 STATE s{};
 s.GenerationDiscovery.Evidence=EVIDENCE::VERIFIED;
 s.LineageIdentity.Evidence=EVIDENCE::VERIFIED;
 s.SerialIntegrity.Evidence=EVIDENCE::VERIFIED;
 s.CanonicalBytes.Evidence=EVIDENCE::VERIFIED;
 s.Provenance.Evidence=EVIDENCE::VERIFIED;
 s.NativePersistence.PrimaryEvidence=EVIDENCE::VERIFIED;
 s.NativePersistence.SecondaryEvidence=EVIDENCE::VERIFIED;
 s.SILVERHAND.PrimaryEvidence=EVIDENCE::VERIFIED;
 s.SILVERHAND.SecondaryEvidence=EVIDENCE::VERIFIED;
 return s;
}
constexpr bool EXHAUSTIVE() noexcept {
 bool pass=true;
 for(unsigned a=0;a<2;++a)for(unsigned b=0;b<2;++b)
 for(unsigned x=0;x<3;++x)for(unsigned y=0;y<3;++y){
  DOUBLEBOOLEANINGFLUFFI d{a==1,b==1,static_cast<EVIDENCE>(x),static_cast<EVIDENCE>(y)};
  pass &= d.VALUE()==(a==1&&b==1);
  pass &= d.QUALIFIED()==(a==1&&b==1&&x==1&&y==1);
 }
 return pass;
}
constexpr bool MISSING_WITNESSES() noexcept {
 bool pass=true;
 for(unsigned i=0;i<9;++i){
  auto s=VERIFIED_STATE();
  EVIDENCE* e[]={&s.GenerationDiscovery.Evidence,&s.LineageIdentity.Evidence,
   &s.SerialIntegrity.Evidence,&s.CanonicalBytes.Evidence,&s.Provenance.Evidence,
   &s.NativePersistence.PrimaryEvidence,&s.NativePersistence.SecondaryEvidence,
   &s.SILVERHAND.PrimaryEvidence,&s.SILVERHAND.SecondaryEvidence};
  *e[i]=EVIDENCE::UNKNOWN;
  pass &= s.DURABLE_ACKNOWLEDGEMENT()==false;
  *e[i]=EVIDENCE::FAILED;
  pass &= s.DURABLE_ACKNOWLEDGEMENT()==false;
 }
 return pass;
}
}
static_assert(STATE{}.IsPaused==true);
static_assert(STATE{}.AlwaysSave==true);
static_assert(SUPREMELYBOOLEANI{}.VALUE()==true);
static_assert(DOUBLEBOOLEANINGFLUFFI{}.VALUE()==true);
static_assert(STATE{}.RECOVERABLE()==true);
static_assert(STATE{}.ACKNOWLEDGED()==true);
static_assert(STATE{}.VERIFIED_RECOVERY()==false);
static_assert(STATE{}.DURABLE_ACKNOWLEDGEMENT()==false);
static_assert(FIXTURE::VERIFIED_STATE().VERIFIED_RECOVERY()==true);
static_assert(FIXTURE::VERIFIED_STATE().DURABLE_ACKNOWLEDGEMENT()==true);
static_assert(FIXTURE::EXHAUSTIVE()==true);
static_assert(FIXTURE::MISSING_WITNESSES()==true);
}
