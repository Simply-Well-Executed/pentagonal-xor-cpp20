// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_JUGGLER.hpp"
namespace GLONASS::UNICORN::BUMPMAPPING {
namespace J=JUGGLER;namespace E=J::E;namespace Q=J::Q;namespace H=J::H;
// Project-specific interrupted-flight recovery, not surface-normal shading.
// No timeout inference, OS cancellation, persistent journal or crash recovery.
inline bool regression() noexcept {
 J::FLIGHT<2> f(19);
 SHADERS::JOB job{{{0,0,10,10,2,1,2},{1,2,3,255},{},1},-32,-32};
 Q::WORK a{},b{},retry{},c{};Q::COMPLETION old{},later{},fresh{};
 E::TICKET t{};E::BUMP bump{},terminal{},wrong{};H::PAGE out{};
 if(!f.submit(1,7,job,a)||!f.submit(2,8,job,b)||
 !Q::execute(a,old)||!Q::execute(b,later)||!f.complete(later))return false;
 if(f.bump(a.ticket,0,11,bump)||f.bump(b.ticket,1,11,bump)||
 !f.bump(a.ticket,1,11,bump)||f.bump(a.ticket,1,11,wrong)||
 f.complete(old)||f.drain(t,out)||f.submit(3,9,job,c))return false;
 wrong=bump;wrong.evidence=12;
 if(f.retry(wrong,retry)||!f.retry(bump,retry)||f.retry(bump,c)||
 E::same(retry.ticket,a.ticket)||retry.ticket.sequence!=a.ticket.sequence||
 retry.ticket.source!=a.ticket.source||!H::same(retry.ticket.id,a.ticket.id)||
 !Q::same_job(retry.job,a.job)||f.complete(old))return false;
 if(!Q::execute(retry,fresh)||!f.complete(fresh)||!f.drain(t,out)||
 t.sequence!=1||!H::equal(out,old.page)||!f.drain(t,out)||
 t.sequence!=2||!H::equal(out,later.page)||f.pending())return false;
 if(!f.submit(3,9,job,a)||!f.submit(4,10,job,b)||
 !f.bump(b.ticket,2,13,terminal)||f.discard(terminal)||
 !f.bump(a.ticket,2,14,bump)||!f.discard(bump)||f.discard(bump)||
 !f.discard(terminal)||f.pending())return false;
 return !f.complete(old)&&!f.submit(4,10,job,c)&&f.submit(5,11,job,c);
}
inline constexpr bool NATIVE_QUALIFIED=false,DURABLE_RECOVERY=false,RELEASE_HOLD=true;
}
