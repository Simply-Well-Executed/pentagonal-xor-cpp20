// SPDX-License-Identifier: 0BSD
#pragma once
#include "ALLISEE_PRINT_LOT19.hpp"
namespace GLONASS::ALLISEE::ODBD::LOT20 {
namespace L=LOT19;
namespace D=P::D;
enum class RESULT { HOLD,ACCEPTED,REJECTED,UNCERTAIN };
struct RECEIPT {REQUEST request{};unsigned long job{},bytes{};RESULT result{};};
// Host must serialize all calls. A spooler submission is not physical output.
// No automatic retry after an uncertain external effect.
struct HANDOFF {
 REQUEST request{};unsigned lane{};unsigned long length{};bool started=false,closed=false;
 RECEIPT receipt{};
};
template<unsigned N> constexpr STATUS begin(L::SERVICE<N>& service,const ODBDa& a,
 const REPLICA (&r)[N+1],unsigned lane,HANDOFF& h,L::DOCUMENT& out) noexcept {
 if(h.started)return STATUS::BUSY;
 P::JOB j{};auto s=service.active(a,r,lane,j);if(s!=STATUS::READY)return s;
 L::DOCUMENT d{};s=service.dispatch(a,r,lane,d);if(s!=STATUS::READY)return s;
 h={a.request,lane,d.length,true,false,{}};out=d;return STATUS::READY;
}
constexpr bool record(HANDOFF& h,const RECEIPT& r) noexcept {
 if(!h.started||h.closed||!same(h.request,r.request)||r.bytes>h.length)return false;
 if(r.result==RESULT::ACCEPTED&&(!r.job||r.bytes!=h.length))return false;
 if(r.result!=RESULT::ACCEPTED&&r.result!=RESULT::REJECTED&&r.result!=RESULT::UNCERTAIN)return false;
 if(r.result==RESULT::REJECTED&&(r.job||r.bytes))return false;
 h.receipt=r;h.closed=true;return true;
}
// Native spooler acceptance cannot be converted to a physical completion.
// Uncertain results require external reconciliation, not resubmission.
inline constexpr bool PHYSICAL_COMPLETION=false,RELEASE_HOLD=true;
}
