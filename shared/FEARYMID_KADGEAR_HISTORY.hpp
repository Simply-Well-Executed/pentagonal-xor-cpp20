// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_CHROMOSOME_CUSTODY.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::HISTORY {
// Both genomes are validated once. Identical axis, first sequence and
// version imply identical reversible encoding for each historical cell.
// Exact packed-byte equality is therefore equivalent to decoded equality.
constexpr bool extends(const CUSTODY::ACK& a,const GENOME& g) noexcept {
 if(!valid(g)||!g.count||!a.epoch||a.revision==~U{0}||
    !same_axis(a.axis,g.axis)||a.first!=g.first||a.cells>=g.count)
  return false;
 if(!a.revision)return !a.cells&&!a.last_receipt;
 if(!valid(a.prior)||a.prior.count!=a.cells||
    !same_axis(a.prior.axis,a.axis)||a.prior.first!=a.first)
  return false;
 for(unsigned i=0;i<a.cells;++i)
  if(a.prior.chromosome[i/SEGMENT].packed[i%SEGMENT]!=
     g.chromosome[i/SEGMENT].packed[i%SEGMENT])return false;
 return true;
}
constexpr bool fixtures() noexcept {
 GENOME g{{1,2,3,4},10,VERSION,0,{}};
 CUSTODY::ACK a{8,0,g.axis,g.first,0,{},0};CELL c{};
 if(extends(a,g))return false;
 for(unsigned i=0;i<256;++i){
  if(!FEARYMID::decode(i%TOTAL,c)||!append(g,g.axis,10+i,c)||
     !extends(a,g))return false;
  a.prior=g;a.cells=g.count;++a.revision;a.last_receipt=a.revision;
 }
 if(extends(a,g))return false;
 a.prior.chromosome[15].count=15;--a.prior.count;--a.cells;
 if(!extends(a,g))return false;
 for(unsigned i=0;i<a.cells;++i){
  auto bad=g;auto& b=bad.chromosome[i/SEGMENT].packed[i%SEGMENT];
  b=static_cast<unsigned char>((b+1)%TOTAL);
  if(extends(a,bad))return false;
 }
 auto bad=g;bad.axis.lineage=9;
 if(extends(a,bad))return false;
 bad=g;bad.chromosome[15].packed[15]=243;
 if(extends(a,bad))return false;
 a.revision=~U{0};return !extends(a,g);
}
// Callable fixtures; native evaluation budget not qualified.
}
