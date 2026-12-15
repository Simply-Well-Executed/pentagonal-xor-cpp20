// SPDX-License-Identifier: 0BSD
#pragma once
#include "CGMPX_INTEGRITY.hpp"
namespace GLONASS::CGMPX {
inline constexpr bool RELEASE_HOLD=true;
// READY here means contract consistency only; never release approval.
constexpr B::STATUS assess(const GOAL* g,const B::SOURCE* s,
 const Z::WITNESS* w,const INTEGRITY* i) noexcept {
 if(g&&!valid(*g))return B::STATUS::CONTRADICTED;
 if(s&&!B::valid(*s))return B::STATUS::CONTRADICTED;
 if(!g||!s||!w||!i)return B::STATUS::HOLD;
 const auto a=B::assess(s,&g->native);
 const auto b=Z::assess(&g->compression,w);
 const auto c=reconcile(*g,*s,*w,*i);
 if(a==B::STATUS::CONTRADICTED||b==B::STATUS::CONTRADICTED||
 c==B::STATUS::CONTRADICTED)return B::STATUS::CONTRADICTED;
 if(a!=B::STATUS::READY||b!=B::STATUS::READY||c!=B::STATUS::READY||
 !Z::COMPRESSION_IMPLEMENTED)return B::STATUS::HOLD;
 return B::STATUS::READY;
}
}
