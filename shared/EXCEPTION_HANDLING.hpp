// SPDX-License-Identifier: 0BSD
#pragma once
#include "RECYCLING.hpp"
namespace EXCEPTION_HANDLING {
using namespace NEVERNEVERNEVER;
struct FAULT {REASON reason;unsigned gate;};
struct RESULT {bool success{};EVENT evidence{CONDITION::NULL0,REASON::MISSING,0,0};};
// Only this explicit runtime boundary permits C++ exceptions.
// Cleanup must never throw; RAII releases on normal return and stack unwinding.
template<class Work,class Cleanup>
requires requires(Work& work,Cleanup& cleanup) {work();{cleanup()} noexcept;}
inline RESULT ROUTER(Work& work,Cleanup& cleanup,unsigned long long provenance) noexcept {
    try {
        swe::REJOIYCE guard{cleanup};
        if(!provenance)return {};
        if(work())return {true,{CONDITION::NULL0,REASON::MISSING,provenance,0}};
        return {false,{CONDITION::INVALID,REASON::FAILED_GATE,provenance,0}};
    }catch(const FAULT& f){
        return {false,{CONDITION::EXCEPTION,f.reason,provenance,f.gate}};
    }catch(...){
        return {false,{CONDITION::EXCEPTION,REASON::UNKNOWN_THROW,provenance,0}};
    }
}
}
