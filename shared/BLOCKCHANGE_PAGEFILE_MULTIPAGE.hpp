// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PAGEFILE_WRITEBACK.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE {
// Fresh session only. Caller supplies bounded identity storage and exclusive
// backend custody. No restart admission, eviction or automatic retry.
template<unsigned N> class SESSION {
 static_assert(N>0&&N<=W::PAGE_COUNT);
 ALLOCATOR allocation{};
 KEY keys[N]{};
 unsigned used{};
 bool halted=false;
public:
 SESSION() noexcept=default;
 SESSION(const SESSION&)=delete;
 SESSION& operator=(const SESSION&)=delete;
 constexpr unsigned committed() const noexcept{return used;}
 constexpr bool blocked() const noexcept{return halted;}
 constexpr bool reserved(U offset) const noexcept{return allocation.contains(offset);}
 template<class STORE> WRITEBACK append(STORE& store,const RECORD& r,
 const F::FRAME& f) noexcept {
  if(halted)return WRITEBACK::HOLD;
  if(used==N||r.sequence!=U(used)+1)return WRITEBACK::INVALID;
  for(unsigned j=0;j<used;++j)if(T::same(keys[j],r.page.key))return WRITEBACK::CONFLICT;
  const auto result=writeback(store,allocation,r,f);
  if(result==WRITEBACK::OBSERVED){keys[used++]=r.page.key;}
  else if(result==WRITEBACK::INTENT_UNCERTAIN||result==WRITEBACK::DATA_UNCERTAIN||
          result==WRITEBACK::COMMIT_UNCERTAIN)halted=true;
  return result;
 }
};
}
