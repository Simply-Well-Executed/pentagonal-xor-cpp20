// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PAGEFILE_NATIVE_BATCH_INSPECT.hpp"
#include "THAIZARKEEPERS.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE::PERSISTENCE {
namespace T=::DAVINCI::OPTIMAL::THAIZARKEEPERS;
struct REQUEST {U source{},revision{};T::CLOCK clock{};U expected{};};
struct RECEIPT {
 REQUEST request{};
 U observed{},prefix{},reserved{};
 SCAN inventory=SCAN::HOLD;
};
// Logical timestamp supplied by caller; not a hardware clock measurement.
// Do not modify GAME acknowledgement or infer power-loss durability.
constexpr STATUS reconcile(const REQUEST& r,const RECEIPT* receipt) noexcept {
 if(!r.source||!r.revision||!T::VALID(r.clock)||!r.expected||
 r.expected>NATIVE::BATCH_LIMIT)return STATUS::CONTRADICTED;
 if(!receipt)return STATUS::HOLD;
 const auto& x=*receipt;
 if(x.request.source!=r.source||x.request.revision!=r.revision||
 x.request.clock.seconds!=r.clock.seconds||
 x.request.clock.femtoseconds!=r.clock.femtoseconds||
 x.request.expected!=r.expected||x.observed>r.expected||
 x.prefix>x.observed||x.reserved>W::PAGE_COUNT||
 x.inventory==SCAN::CONTRADICTED)return STATUS::CONTRADICTED;
 if(x.inventory==SCAN::CONSISTENT&&
 (x.observed!=r.expected||x.prefix!=r.expected||x.reserved!=r.expected))
 return STATUS::CONTRADICTED;
 return STATUS::HOLD;
}
inline constexpr bool NATIVE_ACKNOWLEDGED=false,RELEASE_HOLD=true;
}
