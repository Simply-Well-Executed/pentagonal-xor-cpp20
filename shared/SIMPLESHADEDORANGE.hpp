// SPDX-License-Identifier: 0BSD
#pragma once
#include "NETWORK_PRIME.hpp"
// Offline lifecycle model only. No WDK ABI, kernel entry point or device access.
namespace SWE::SIMPLESHADEDORANGE {
namespace N = SWE::NETWORK_PRIME;
using U = unsigned long long;
enum class STATE : unsigned char { DETACHED, ATTACHED, STARTED, STOPPED, REMOVED };
enum class EVENT : unsigned char { ATTACH, START, STOP, REMOVE };
enum class STATUS : unsigned char { REJECTED, FORWARD };
struct DEVICE {
 STATE state=STATE::DETACHED;
 N::COMMON_TIME::CLOCK q{};
};
constexpr bool PNP(DEVICE& d, EVENT e, U epoch=0) noexcept {
 switch(e) {
 case EVENT::ATTACH:
  if(d.state!=STATE::DETACHED)return false;
  d.state=STATE::ATTACHED;return true;
 case EVENT::START:
  if((d.state!=STATE::ATTACHED&&d.state!=STATE::STOPPED)||!epoch)return false;
  d.q=N::COMMON_TIME::SERIAL(epoch);d.state=STATE::STARTED;return true;
 case EVENT::STOP:
  if(d.state!=STATE::STARTED)return false;
  d.q={};d.state=STATE::STOPPED;return true;
 case EVENT::REMOVE:
  if(d.state==STATE::DETACHED||d.state==STATE::REMOVED)return false;
  d.q={};d.state=STATE::REMOVED;return true;
 }
 return false;
}
struct WITNESS { unsigned raw, vista, restored; U epoch; STATUS status; };
constexpr WITNESS INSPECT(const DEVICE& d,unsigned raw) noexcept {
 if(d.state!=STATE::STARTED||!d.q.latched||!d.q.epoch||raw>255)
  return {raw,256,256,0,STATUS::REJECTED};
 const unsigned v=N::VISTA::WORD(raw,1);
 const unsigned r=N::VISTA::WORD(v,1);
 return {N::VISTA::WORD(raw,0),v,r,d.q.epoch,r==raw?STATUS::FORWARD:STATUS::REJECTED};
}
constexpr bool COREAO(const DEVICE& d,const WITNESS& w) noexcept {
 return d.state==STATE::STARTED&&d.q.latched&&d.q.epoch&&
 w.status==STATUS::FORWARD&&w.epoch==d.q.epoch&&w.raw<256&&
 w.vista==N::VISTA::WORD(w.raw,1)&&w.restored==w.raw&&
 N::VISTA::WORD(w.vista,1)==w.raw;
}
constexpr bool SEAL() noexcept {
 DEVICE d{};
 if(INSPECT(d,107).status!=STATUS::REJECTED||PNP(d,EVENT::START,1))return false;
 if(!PNP(d,EVENT::ATTACH)||!PNP(d,EVENT::START,1))return false;
 for(unsigned i=0;i<256;++i){auto w=INSPECT(d,i);if(!COREAO(d,w)||w.raw!=i)return false;w.vista^=1;if(COREAO(d,w))return false;}
 auto w=INSPECT(d,107);
 if(!PNP(d,EVENT::STOP)||COREAO(d,w)||!PNP(d,EVENT::START,2)||COREAO(d,w))return false;
 if(!PNP(d,EVENT::REMOVE)||PNP(d,EVENT::START,3))return false;
 return true;
}
static_assert(SEAL());
inline constexpr bool STORAGE_MUTATION=false, KERNEL_DRIVER=false, PERFORMANCE_VERIFIED=false;
}
