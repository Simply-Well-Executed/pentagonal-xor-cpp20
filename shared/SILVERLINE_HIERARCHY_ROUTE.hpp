// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERLINE_ROSE_ONE_LOT.hpp"
#include "BLOCKCHANGE.hpp"
namespace GLONASS::SILVERLINE::ROSE::HIERARCHY {
namespace O=ONE_LOT;
namespace C=::GLONASS::BLOCKCHANGE;
namespace M=C::MP;
// Explicit source association; PR/LOT identity is not a magazine key.
struct BINDING {
 U pr{},lot{},catalog{},object{},revision{};
};
struct REPORT {
 O::ROUTE route{};
 BINDING source{};
 C::ACCOUNT bytes{};
};
template<unsigned N,unsigned K> constexpr C::STATUS inspect(
 const TOPOLOGY<O::COUNT>& topology,const O::BINDING (&areas)[O::COUNT],
 const BINDING& source,const M::OBJECT<N>& magazine,
 const C::H::Digest* independent,REPORT& out) noexcept {
 O::ROUTE route{};
 if(!O::resolve(topology,areas,source.pr,source.lot,route)||
 !source.catalog||!source.object||!source.revision)return C::STATUS::CONTRADICTED;
 const auto& key=magazine.metadata.group.key;
 if(key.catalog!=source.catalog||key.object!=source.object||
 key.revision!=source.revision)return C::STATUS::CONTRADICTED;
 const auto state=M::verify(magazine,independent);
 if(state==::GLONASS::BOOK::STATUS::CONTRADICTED)return C::STATUS::CONTRADICTED;
 if(state!=::GLONASS::BOOK::STATUS::READY)return C::STATUS::HOLD;
 C::ACCOUNT bytes{};
 if(!C::account<N,K>(magazine,bytes))return C::STATUS::CONTRADICTED;
 out={route,source,bytes};
 // READY refers to metadata/manifest agreement only.
 return C::STATUS::READY;
}
inline constexpr bool RELEASE_HOLD=true;
}
