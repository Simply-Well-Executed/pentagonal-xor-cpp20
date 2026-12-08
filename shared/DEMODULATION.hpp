// SPDX-License-Identifier: 0BSD
#pragma once
#include "REFACTOR.hpp"
namespace DEMODULATION {
using U=unsigned long long;using I=long long;
enum class STATE {HOLD,MODULATED,RESTING};
enum PERMISSION:U {READ_E=1,DEMODULATE=2,VERIFY=4};
struct SIGNAL {REFACTOR::TERM variant,invariant_x,invariant_y;bool valid;};
// Logical encapsulation only. Caller-supplied rights are not authentication.
// XOR is a diagnostic witness, not a cryptographic MAC.
class MASK final:private REFACTOR::E<> {
 using BASE=REFACTOR::E<>;
 U permissions,witness;
 STATE state;
 constexpr U xor_witness() const noexcept {
  return static_cast<U>(EX)^static_cast<U>(EY)^permissions;
 }
public:
 constexpr MASK(I ex,I ey,U rights) noexcept:BASE{ex,ey,true},permissions(rights),witness(0),
 state((rights&~7ULL)?STATE::HOLD:STATE::MODULATED){witness=xor_witness();}
 constexpr bool IAM(U required) const noexcept {
  return required&&!(required&~7ULL)&&(permissions&required)==required;
 }
 constexpr bool INTEGRITY() const noexcept {return valid&&witness==xor_witness();}
 constexpr SIGNAL MODULATE(I m) const noexcept {
  if(state!=STATE::MODULATED||!IAM(READ_E|VERIFY)||!INTEGRITY()||!REFACTOR::bounded(m))return {};
  return {{3*m,EX},{6,EX},{8,EY},true};
 }
 constexpr STATE DEMODULATE_E() noexcept {
  if(state!=STATE::MODULATED||!IAM(DEMODULATE|VERIFY)||!INTEGRITY()){
   state=STATE::HOLD;return state;
  }
  state=STATE::RESTING;return state;
 }
 constexpr STATE STATUS() const noexcept{return state;}
 struct RESTING_E {I EX,EY;bool valid;};
 constexpr RESTING_E REST() const noexcept {
  if(state!=STATE::RESTING||!IAM(READ_E|VERIFY)||!INTEGRITY())return {};
  return {EX,EY,true};
 }
};
constexpr bool test() noexcept {
 MASK e{3,-2,7};auto s=e.MODULATE(1);
 if(!s.valid||s.variant.coefficient!=3||s.invariant_x.coefficient!=6||s.invariant_y.coefficient!=8)return false;
 if(e.DEMODULATE_E()!=STATE::RESTING||e.MODULATE(1).valid)return false;
 auto r=e.REST();if(!r.valid||r.EX!=3||r.EY!=-2)return false;
 MASK denied{3,-2,READ_E};
 return denied.DEMODULATE_E()==STATE::HOLD&&!denied.REST().valid&&!denied.MODULATE(1).valid;
}
static_assert(test());
}
