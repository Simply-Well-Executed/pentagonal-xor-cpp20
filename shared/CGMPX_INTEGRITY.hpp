// SPDX-License-Identifier: 0BSD
#pragma once
#include "CGMPX_GOAL.hpp"
namespace GLONASS::CGMPX {
namespace H=Z::H;
// Receipt identifiers are references, not authentication.
struct INTEGRITY {
 U goal{},revision{},protocol{},source{},source_revision{},encoded{},recovered{};
 U structure_receipt{},measurement_receipt{},recovery_receipt{},integrity_receipt{};
 bool independently_reviewed=false;
};
constexpr B::STATUS reconcile(const GOAL& g,const B::SOURCE& s,
 const Z::WITNESS& w,const INTEGRITY& i) noexcept {
 if(!valid(g)||!B::valid(s))return B::STATUS::CONTRADICTED;
 if(!i.goal||!i.revision||!i.protocol||!i.source||!i.source_revision||
 !i.encoded||!i.recovered)return B::STATUS::HOLD;
 if(i.goal!=g.id||i.revision!=g.revision||i.protocol!=g.protocol||
 i.source!=s.record||i.source_revision!=s.revision||
 i.source!=w.source_record||i.encoded!=w.encoded_record||
 i.recovered!=w.recovery_record)return B::STATUS::CONTRADICTED;
 if(!i.structure_receipt||!i.measurement_receipt||!i.recovery_receipt||
 !i.integrity_receipt||!i.independently_reviewed)return B::STATUS::HOLD;
 return B::STATUS::READY;
}
}
