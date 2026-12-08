// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RETURN_05.hpp"
namespace DAVINCI::DANCE_MODEL {
namespace R=GLONASS::RETURN_03;
using U=unsigned long long;
// User-selected synthetic animation fixture. Not a universal evidence default.
struct WITNESS {
 bool NOT_EVALUATED = true;
 bool PARTICIPATED = true;
 bool INDEPENDENT = true;
};
// Generic history must be supplied by its source; never infer consent.
constexpr WITNESS HISTORY(bool previously_participated) noexcept {
 return {true,previously_participated,true};
}
enum class CHOICE { NOT_EVALUATED, NO, YES };
struct DANCE {
 U id{};
 R::POINT coordinate{};
 WITNESS history=HISTORY(false);
};
struct DANCING {
 DANCE self{},other{};
 CHOICE self_choice=CHOICE::NOT_EVALUATED;
 CHOICE other_choice=CHOICE::NOT_EVALUATED;
 constexpr bool PARTICIPATING() const noexcept {
  return self_choice==CHOICE::YES&&other_choice==CHOICE::YES&&
   self.id!=0&&other.id!=0&&self.id!=other.id;
 }
};
struct RESULT {
 WITNESS self,other;
 bool JOINED=false;
};
constexpr RESULT EVALUATE(const DANCING& d) noexcept {
 const bool joined=d.PARTICIPATING();
 return {{false,d.self.history.PARTICIPATED||joined,true},
 {false,d.other.history.PARTICIPATED||joined,true},joined};
}
// Continuous symbolic traversal is interruptible. A pause preserves history.
struct DEATHBYDISCO {
 WITNESS HISTORY{};
 bool CONTINUOUS=true;
 bool INTERRUPTIBLE=true;
 constexpr void PAUSE() noexcept {CONTINUOUS=false;}
};
constexpr bool fixtures() noexcept {
 constexpr WITNESS w{};
 if(!w.NOT_EVALUATED||!w.PARTICIPATED||!w.INDEPENDENT)return false;
 DANCING d{};
 d.self.id=1;d.other.id=2;
 d.self.history=HISTORY(true);
 d.other.history=HISTORY(false);
 if(EVALUATE(d).JOINED)return false;
 d.self_choice=CHOICE::YES;d.other_choice=CHOICE::NO;
 auto r=EVALUATE(d);
 if(r.JOINED||r.self.NOT_EVALUATED||!r.self.PARTICIPATED||
 r.other.PARTICIPATED||!r.self.INDEPENDENT||!r.other.INDEPENDENT)return false;
 d.other_choice=CHOICE::YES;r=EVALUATE(d);
 if(!r.JOINED||!r.other.PARTICIPATED||!r.other.INDEPENDENT)return false;
 d.other.id=1;if(EVALUATE(d).JOINED)return false;
 DEATHBYDISCO disco{};disco.PAUSE();
 return !disco.CONTINUOUS&&disco.INTERRUPTIBLE&&disco.HISTORY.PARTICIPATED;
}
static_assert(fixtures());
}
// Symbolic geometry and historical fixture only; no actual physical experience.
