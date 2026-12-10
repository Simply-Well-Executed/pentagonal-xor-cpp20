// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_PIPELINE_LOT16.hpp"
namespace GLONASS::PIPELINE::LOT18 {
namespace L=::GLONASS::PIPELINE::LOT16;
using L::I; using L::U; using L::POINT; using L::RECORD;
inline constexpr I LIMIT=1000000;
struct CRANE { RECORD anchor{}; };
struct JIGGER { I x{},y{}; };
struct YOYO { I extension{}; };
struct RIGGING {
 CRANE crane{}; JIGGER jigger{}; YOYO yoyo{};
 RECORD attachment{}; U revision{};
 bool preserve_provenance=true;
};
constexpr bool SAME_RECORD(RECORD a,RECORD b) noexcept {
 return L::SAME(a.custody,b.custody)&&L::SAME(a.point,b.point);
}
constexpr bool SAME(RIGGING a,RIGGING b) noexcept {
 return SAME_RECORD(a.crane.anchor,b.crane.anchor)&&
 a.jigger.x==b.jigger.x&&a.jigger.y==b.jigger.y&&
 a.yoyo.extension==b.yoyo.extension&&SAME_RECORD(a.attachment,b.attachment)&&
 a.revision==b.revision&&a.preserve_provenance==b.preserve_provenance;
}
constexpr bool VALID(RIGGING r) noexcept {
 if(!L::VALID(r.crane.anchor)||!L::VALID(r.attachment)||!r.revision||
 !r.preserve_provenance||!L::COMPATIBLE(r.crane.anchor.custody,r.attachment.custody)||
 (r.crane.anchor.custody.source==r.attachment.custody.source&&
 r.crane.anchor.custody.identity==r.attachment.custody.identity)||
 r.jigger.x< -LIMIT||r.jigger.x>LIMIT||r.jigger.y< -LIMIT||r.jigger.y>LIMIT||
 r.yoyo.extension<0||r.yoyo.extension>LIMIT)return false;
 const auto a=r.crane.anchor.point;
 // All operands bounded; sums/differences within +/-2000000.
 return L::BOUNDED({a.x+r.jigger.x,a.y+r.jigger.y,a.z-r.yoyo.extension});
}
struct VIEW { POINT hook{}; POINT object{}; bool valid{}; };
constexpr VIEW PROJECT(RIGGING r) noexcept {
 if(!VALID(r))return {};
 const auto a=r.crane.anchor.point;
 POINT h{a.x+r.jigger.x,a.y+r.jigger.y,a.z-r.yoyo.extension};
 // attachment.point is local offset, not an overwritten source coordinate.
 const auto p=r.attachment.point;
 POINT o{h.x+p.x,h.y+p.y,h.z+p.z};
 if(!L::BOUNDED(o))return {};
 return {h,o,true};
}
struct DELTA { I x{},y{},extension{}; };
constexpr bool VALID(DELTA d) noexcept {
 return L::BOUNDED({d.x,d.y,d.extension});
}
struct TRANSITION { RIGGING before{},after{}; DELTA delta{}; bool valid{}; };
constexpr TRANSITION MOVE(RIGGING r,DELTA d,U revision) noexcept {
 if(!PROJECT(r).valid||!VALID(d)||revision<=r.revision)return {};
 auto t=r;t.jigger.x+=d.x;t.jigger.y+=d.y;
 t.yoyo.extension+=d.extension;t.revision=revision;
 if(!PROJECT(t).valid)return {};
 return {r,t,d,true};
}
constexpr bool VERIFY(TRANSITION t) noexcept {
 if(!t.valid)return false;
 auto e=MOVE(t.before,t.delta,t.after.revision);
 return e.valid&&SAME(e.after,t.after);
}
// Reverse geometry only. Historical revision is not rolled back.
constexpr TRANSITION REVERSE(TRANSITION t,RIGGING current,U revision) noexcept {
 if(!VERIFY(t)||!SAME(t.after,current))return {};
 auto e=MOVE(current,{-t.delta.x,-t.delta.y,-t.delta.extension},revision);
 if(!e.valid)return {};
 auto expected=t.before;expected.revision=revision;
 if(!SAME(e.after,expected))return {};
 return e;
}
constexpr bool FIXTURES() noexcept {
 RIGGING r{{{{1,2,3,4,5,6},{100,200,300}}},{10,-20},{50},
 {{7,8,9,4,5,6},{1,2,3}},1,true};
 auto v=PROJECT(r);
 if(!v.valid||!L::SAME(v.hook,{110,180,250})||!L::SAME(v.object,{111,182,253}))return false;
 auto t=MOVE(r,{5,6,7},2);
 if(!VERIFY(t)||!L::SAME(PROJECT(t.after).object,{116,188,246}))return false;
 auto back=REVERSE(t,t.after,3);
 auto expected=r;expected.revision=3;
 if(!back.valid||!SAME(back.after,expected)||REVERSE(t,t.after,2).valid)return false;
 auto forged=t;forged.after.attachment.custody.source++;
 return !VERIFY(forged)&&!REVERSE(forged,forged.after,3).valid&&
 !MOVE(r,{0,0,-51},2).valid&&!MOVE(r,{LIMIT,0,0},2).valid;
}
static_assert(FIXTURES());
}
// Abstract game-grid geometry only; no real lifting, load or motor control.
