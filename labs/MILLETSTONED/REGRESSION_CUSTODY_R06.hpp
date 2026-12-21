#pragma once
// SPDX-License-Identifier: 0BSD
namespace milletstoned::lot17 {
// In-memory staged evidence publication; not durable WAL or authentication.
struct Receipt {unsigned long long sequence;unsigned mask;bool accepted;};
struct Custody {Receipt published;Receipt staged;bool pending;};
constexpr bool stage(Custody& c,Receipt r){
 if(c.pending||c.published.sequence==~0ULL||r.sequence!=c.published.sequence+1||
 r.mask!=15U||!r.accepted)return false;
 c.staged=r;c.pending=true;return true;
}
constexpr bool commit(Custody& c){
 if(!c.pending)return false;
 c.published=c.staged;c.staged={};c.pending=false;return true;
}
constexpr void rollback(Custody& c){c.staged={};c.pending=false;}
constexpr bool custody_witness(){
 Custody c{{1,15,true},{},false};
 if(stage(c,{2,7,true})||c.published.sequence!=1)return false;
 if(!stage(c,{2,15,true})||stage(c,{3,15,true}))return false;
 rollback(c);if(c.pending||c.published.sequence!=1||commit(c))return false;
 if(!stage(c,{2,15,true})||!commit(c)||c.published.sequence!=2)return false;
 return !stage(c,{2,15,true})&&!commit(c);
}
static_assert(custody_witness());
}
