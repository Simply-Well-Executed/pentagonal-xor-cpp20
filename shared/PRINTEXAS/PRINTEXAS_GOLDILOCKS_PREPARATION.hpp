// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_GOLDILOCKS_HOPSCOTCH.hpp"
namespace PRINTEXAS::GOLDILOCKS::PREPARATION {
namespace H=HOPSCOTCH;
static_assert(ROOMS==128&&sizeof(unsigned)==4&&sizeof(U)==8);
// One full FLAT preparation window. The external serialized owner must
// bind a real queue snapshot and unique first serial; this value type
// does not authenticate either. No payload, thread, dispatch, retirement,
// restart, allocation or durable receipt is created by this ledger.
struct KEY {U queue{},first_serial{};};
struct TICKET {KEY key{};U serial{};H::ROUTE route{};};
class WINDOW {
 KEY key_{};unsigned bits_[4]{},next_{},pending_{};
 constexpr bool matches(const TICKET& t) const noexcept {
  unsigned schedule{};
  return key_.queue&&t.key.queue==key_.queue&&t.key.first_serial==key_.first_serial&&
   H::reverse(t.route,schedule)&&t.serial==key_.first_serial+t.route.source;
 }
 constexpr bool ready(unsigned source) const noexcept {
  return (bits_[source/32]&(1u<<(source%32)))!=0;
 }
public:
 WINDOW()=default;WINDOW(const WINDOW&)=delete;WINDOW& operator=(const WINDOW&)=delete;
 // One-shot binding, no rollover. Overflow is rejected before arithmetic.
 constexpr bool bind(KEY key) noexcept {
  if(key_.queue||!key.queue||!key.first_serial||key.first_serial>~U{0}-(ROOMS-1))return false;
  key_=key;return true;
 }
 constexpr unsigned handed_off() const noexcept{return next_;}
 constexpr unsigned pending() const noexcept{return pending_;}
 constexpr bool conserved() const noexcept {
  if(next_>ROOMS||pending_>ROOMS-next_)return false;
  unsigned count=0;
  for(unsigned i=0;i<ROOMS;++i)if(ready(i)){if(i<next_)return false;++count;}
  return count==pending_;
 }
 constexpr bool ticket(unsigned schedule,TICKET& out) const noexcept {
  H::ROUTE r{};
  if(!key_.queue||!H::plan(schedule,r))return false;
  out={key_,key_.first_serial+r.source,r};return true;
 }
 // Record logical preparation only. All methods are externally serialized.
 // A matching ticket is not an authenticated completion witness.
 constexpr STATUS mark(const TICKET& t) noexcept {
  if(!key_.queue||!conserved())return STATUS::HOLD;
  if(!matches(t)||t.route.source<next_||ready(t.route.source))return STATUS::CONTRADICTED;
  bits_[t.route.source/32]|=1u<<(t.route.source%32);++pending_;return STATUS::ACCEPTED;
 }
 // Only the next canonical source ordinal can be handed off. A gap
 // applies backpressure even if every later ordinal has been prepared.
 constexpr STATUS peek(TICKET& out) const noexcept {
  if(!key_.queue||!conserved())return STATUS::HOLD;
  if(next_==ROOMS)return STATUS::EMPTY;
  if(!ready(next_))return STATUS::HOLD;
  H::ROUTE r{};if(!H::from_source(next_,r))return STATUS::HOLD;
  out={key_,key_.first_serial+next_,r};return STATUS::ACCEPTED;
 }
 constexpr STATUS take(const TICKET& expected) noexcept {
  if(!key_.queue||!conserved())return STATUS::HOLD;
  if(next_==ROOMS)return STATUS::EMPTY;
  if(!matches(expected)||expected.route.source!=next_)return STATUS::CONTRADICTED;
  if(!ready(next_))return STATUS::HOLD;
  bits_[next_/32]&=~(1u<<(next_%32));++next_;--pending_;return STATUS::ACCEPTED;
 }
};
static_assert(sizeof(WINDOW)<=64); // metadata only, not a second FIFO
inline constexpr bool RELEASE_HOLD=true;
}
