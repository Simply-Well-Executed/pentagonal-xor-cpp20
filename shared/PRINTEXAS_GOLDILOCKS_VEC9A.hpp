// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_FART_WIDTHS.hpp"
namespace PRINTEXAS::GOLDILOCKS {
using U=unsigned long long;
inline constexpr unsigned ROOMS=FART_WIDTHS::MAX_BATCH;
enum class LEVEL:unsigned { FLAT=1,HOUSE=2,MANSION=3 };
constexpr unsigned capacity(LEVEL l) noexcept {
 switch(l){case LEVEL::FLAT:return ROOMS;case LEVEL::HOUSE:return ROOMS*ROOMS;
 case LEVEL::MANSION:return ROOMS*ROOMS*ROOMS;default:return 0;}
}
// Queue-local value projection, not an alias or replacement of DONBASS::Vec9a.
// Nine integer fields; no timing field, self-pointer or process address.
struct Vec9a { U room{},floor{},wing{},serial{},source{},revision{},length{},kind{},seal{}; };
constexpr bool coordinate(LEVEL l,unsigned index,Vec9a& v) noexcept {
 if(index>=capacity(l))return false;
 v.room=index%ROOMS;v.floor=(index/ROOMS)%ROOMS;v.wing=index/(ROOMS*ROOMS);
 return true;
}
constexpr bool ordinal(LEVEL l,const Vec9a& v,unsigned& out) noexcept {
 if(v.room>=ROOMS||v.floor>=ROOMS||v.wing>=ROOMS)return false;
 const U n=(v.wing*ROOMS+v.floor)*ROOMS+v.room;
 if(n>=capacity(l))return false;out=static_cast<unsigned>(n);return true;
}
// Explicit hypothetical relative cost only; not elapsed latency.
constexpr unsigned cost_factor(LEVEL l) noexcept {
 switch(l){case LEVEL::FLAT:return 1;case LEVEL::HOUSE:return 3;case LEVEL::MANSION:return 9;default:return 0;}
}
enum class STATUS { HOLD, ACCEPTED, FULL, EMPTY, CONTRADICTED };
template<unsigned BYTES>struct BLOB {Vec9a address{};unsigned char bytes[BYTES]{};};
// One flat seal, owned fixed-size blobs; externally serialized.
// Nested address space does not authorize additional allocation or dispatch.
// No pointers/hash map in records, no implicit expansion, no durable claim.
template<unsigned BYTES>class FIFO {
 static_assert(BYTES>0&&BYTES<=4096);
 BLOB<BYTES> rooms_[ROOMS]{};
 unsigned head_{},used_{};U serial_{},retired_{};
public:
 FIFO()=default;
 FIFO(const FIFO&)=delete;FIFO& operator=(const FIFO&)=delete;
 constexpr unsigned pending()const noexcept{return used_;}
 constexpr U admitted()const noexcept{return serial_;}
 constexpr U retired()const noexcept{return retired_;}
 constexpr bool conserved()const noexcept{return retired_<=serial_&&serial_-retired_==used_&&used_<=ROOMS;}
 constexpr STATUS append(const BLOB<BYTES>& in) noexcept {
  const auto& a=in.address;
  if(!conserved()||serial_==~U{0})return STATUS::HOLD;
  if(used_==ROOMS)return STATUS::FULL;
  if(!a.source||!a.revision||!a.kind||!a.seal||!a.length||a.length>BYTES||
    a.room||a.floor||a.wing||a.serial)return STATUS::CONTRADICTED;
  for(unsigned i=static_cast<unsigned>(a.length);i<BYTES;++i)
   if(in.bytes[i])return STATUS::CONTRADICTED;
  auto candidate=in;
  const unsigned slot=(head_+used_)%ROOMS;
  coordinate(LEVEL::FLAT,slot,candidate.address);
  candidate.address.serial=serial_+1;
  rooms_[slot]=candidate;++used_;++serial_;return STATUS::ACCEPTED;
 }
 constexpr STATUS peek(BLOB<BYTES>& out)const noexcept {
  if(!conserved())return STATUS::HOLD;
  if(!used_)return STATUS::EMPTY;
  out=rooms_[head_];return STATUS::ACCEPTED;
 }
 // Removal only after an explicit matching terminal witness; no physical effect inferred.
 constexpr STATUS retire(U serial,U source,U revision,U seal,bool terminal,BLOB<BYTES>& out) noexcept {
  if(!conserved()||!terminal)return STATUS::HOLD;
  if(!used_)return STATUS::EMPTY;
  const auto& a=rooms_[head_].address;
  if(a.serial!=serial||a.source!=source||a.revision!=revision||a.seal!=seal)return STATUS::CONTRADICTED;
  out=rooms_[head_];rooms_[head_]={};head_=(head_+1)%ROOMS;--used_;++retired_;
  return STATUS::ACCEPTED;
 }
};
inline constexpr bool RELEASE_HOLD=true;
}
