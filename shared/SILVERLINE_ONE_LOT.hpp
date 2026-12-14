// SPDX-License-Identifier: 0BSD
#pragma once
#include "PARTITION_N_PLUS_ONE.hpp"
namespace GLONASS::SILVERLINE::ONE_LOT {
namespace P=::GLONASS::PARTITION::N_PLUS_ONE;
inline constexpr unsigned N=35;
inline constexpr P::RECORD roster[N+1]={
 {451,0,P::STATE::PARTIAL,0},
 {451,1,P::STATE::PARTIAL,0},
 {451,2,P::STATE::PARTIAL,0},
 {451,3,P::STATE::HOLD,0},
 {451,4,P::STATE::HOLD,0},
 {451,5,P::STATE::HOLD,0},
 {451,6,P::STATE::OPEN,0},
 {451,7,P::STATE::OPEN,0},
 {451,8,P::STATE::OPEN,0},
 {451,9,P::STATE::OPEN,0},
 {451,10,P::STATE::OPEN,0},
 {451,11,P::STATE::HOLD,0},
 {451,12,P::STATE::PARTIAL,0},
 {451,13,P::STATE::PARTIAL,0},
 {451,14,P::STATE::HOLD,0},
 {451,15,P::STATE::HOLD,0},
 {451,16,P::STATE::OPEN,0},
 {451,17,P::STATE::PARTIAL,0},
 {451,18,P::STATE::PARTIAL,0},
 {451,19,P::STATE::PARTIAL,0},
 {451,20,P::STATE::PARTIAL,0},
 {451,21,P::STATE::OPEN,0},
 {451,22,P::STATE::PARTIAL,0},
 {451,23,P::STATE::PARTIAL,0},
 {451,24,P::STATE::PARTIAL,0},
 {406,0,P::STATE::HOLD,0},
 {410,0,P::STATE::HOLD,0},
 {411,0,P::STATE::HOLD,0},
 {413,0,P::STATE::HOLD,0},
 {440,0,P::STATE::HOLD,0},
 {443,0,P::STATE::HOLD,0},
 {444,0,P::STATE::HOLD,0},
 {445,0,P::STATE::HOLD,0},
 {447,0,P::STATE::HOLD,0},
 {448,0,P::STATE::HOLD,0},
 {449,0,P::STATE::HOLD,0},
};
static_assert(P::roster<N>(roster));
static_assert(P::qualification<N>(roster).status==P::B::STATUS::HOLD);
constexpr bool layout(P::MAP<N>& out) noexcept {
 P::U lengths[N+1]{};for(unsigned i=0;i<=N;++i)lengths[i]=1;
 return P::build<N>(lengths,out);
}
constexpr bool lookup(P::U pr,P::U lot,unsigned& out) noexcept {
 for(unsigned i=0;i<=N;++i)if(roster[i].pr==pr&&roster[i].lot==lot){out=i;return true;}
 return false;
}
inline constexpr bool RELEASE_HOLD=true;
}
