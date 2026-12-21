#pragma once
// SPDX-License-Identifier: 0BSD
#include "../../shared/GLONASS_COOKING11_T_MEMORYGON_PREFIX.hpp"
#include "../../shared/BLOCKCHANGE_THAIZARKEEPERS_NATIVE_ARCHIVE.hpp"
namespace milletstoned::lot19 {
namespace V=GLONASS::COOKING11::T::REEL_TIME::RECOVERY;
namespace P=V::PREFIX;
namespace A=GLONASS::BLOCKCHANGE::PAGEFILE::PERSISTENCE::ARCHIVE;
// Preserve native types and status; no conversion of receipt bytes into
// unrelated legacy records or promotion of HOLD into READY.
template<unsigned N,unsigned B> constexpr P::REPORT memorygon_scan(
 const P::J::U8 (&bytes)[B],unsigned length,const V::ITEM (&items)[N],
 unsigned count,V::C::CONTEXT c,const V::T::ESSENCE& e,V::T::G::CLOCK origin,V::U base){
 return P::SCAN(bytes,length,items,count,c,e,origin,base);
}
template<unsigned N> constexpr V::STATUS reel_resume(
 V::R::RECORD& proposal,const V::ITEM (&items)[N],unsigned count,
 V::C::CONTEXT c,const V::T::ESSENCE& e,V::T::G::CLOCK origin,V::U base,V::INTENT intent){
 return V::RESUME(proposal,items,count,c,e,origin,base,intent);
}
inline A::PUBLICATION thaizar_read(const wchar_t* dir,const A::REQUEST& expected,A::OBSERVATION& out){
 return A::read_existing(dir,expected,out);
}
inline A::PUBLICATION thaizar_publish(const wchar_t* dir,const A::OBSERVATION& observation){
 return A::publish_new(dir,observation);
}
inline constexpr bool RELEASE_HOLD=true;
}
