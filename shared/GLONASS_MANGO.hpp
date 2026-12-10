// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_ORCHARD.hpp"
namespace GLONASS::MANGO {
namespace O=GLONASS::ORCHARD;
using O::U;
using O::STATUS;
enum class OP:unsigned { PLANT=1,FUSION };
struct SEASON {
 U epoch{},revision{},tick{},previous_receipt{},receipt{};
 OP operation=OP::PLANT;
 unsigned node{},left{},right{},extent{};
};
// Single-writer, in-memory revision journal. No mutable forest escape.
// One successful operation per revision; equal ticks permitted in order.
// Epoch and receipt IDs are caller-supplied labels, not authenticated IDs.
class TIMELINE {
 O::PARRING orchard_{};
 SEASON seasons_[63]{};
 U epoch_{};
 unsigned count_{};
 constexpr STATUS PREFLIGHT(U epoch,U revision,U tick,U previous,U receipt) const noexcept {
  if(!epoch_||epoch!=epoch_||!receipt||revision!=static_cast<U>(count_)+1||
     previous!=(count_?seasons_[count_-1].receipt:0)||
     (count_&&tick<seasons_[count_-1].tick))return STATUS::REJECTED;
  for(unsigned i=0;i<count_;++i)
   if(seasons_[i].receipt==receipt)return STATUS::REJECTED;
  return count_==63?STATUS::HOLD:STATUS::READY;
 }
 constexpr void RECORD(U tick,U receipt,OP op,unsigned node,unsigned left,unsigned right) noexcept {
  seasons_[count_]={epoch_,static_cast<U>(count_)+1,tick,
   count_?seasons_[count_-1].receipt:0,receipt,op,node,left,right,orchard_.COUNT()};
  ++count_;
 }
public:
 constexpr explicit TIMELINE(U epoch) noexcept:epoch_(epoch){}
 TIMELINE(const TIMELINE&)=delete;
 TIMELINE& operator=(const TIMELINE&)=delete;
 constexpr unsigned COUNT() const noexcept{return count_;}
 constexpr bool READ_SEASON(unsigned revision,SEASON& out) const noexcept {
  if(!revision||revision>count_)return false;
  out=seasons_[revision-1];return true;
 }
 constexpr STATUS PLANT(U epoch,U revision,U tick,U previous,U receipt,
                        const O::PAR& pair,unsigned& node) noexcept {
  auto s=PREFLIGHT(epoch,revision,tick,previous,receipt);
  if(s!=STATUS::READY)return s;
  unsigned next{};
  s=orchard_.PLANT(pair,next);if(s!=STATUS::READY)return s;
  RECORD(tick,receipt,OP::PLANT,next,0,0);
  node=next;return STATUS::READY;
 }
 constexpr STATUS FUSION(U epoch,U revision,U tick,U previous,U receipt,
                         unsigned left,unsigned right,unsigned& node) noexcept {
  auto s=PREFLIGHT(epoch,revision,tick,previous,receipt);
  if(s!=STATUS::READY)return s;
  unsigned next{};
  s=orchard_.FUSION(left,right,next);if(s!=STATUS::READY)return s;
  RECORD(tick,receipt,OP::FUSION,next,left,right);
  node=next;return STATUS::READY;
 }
 // Restore the historical parent field by excluding parents created later.
 // Other ORCHARD node fields are immutable after creation.
 constexpr bool READ_AT(unsigned revision,unsigned node,O::NODE& out) const noexcept {
  if(!revision||revision>count_||!node||node>seasons_[revision-1].extent)return false;
  O::NODE copy{};if(!orchard_.READ(node,copy))return false;
  if(copy.parent>seasons_[revision-1].extent)copy.parent=0;
  out=copy;return true;
 }
 constexpr bool HARVEST_AT(unsigned revision,unsigned root,unsigned ordinal,O::PAR& out) const noexcept {
  O::NODE n{};if(!READ_AT(revision,root,n)||ordinal>=n.leaves)return false;
  O::PAR copy{};if(!orchard_.HARVEST(root,ordinal,copy))return false;
  out=copy;return true;
 }
};
}
