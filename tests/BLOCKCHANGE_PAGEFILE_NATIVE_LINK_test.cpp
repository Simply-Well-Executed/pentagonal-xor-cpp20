// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_PAGEFILE_NATIVE_INSPECT.hpp"
#include "../shared/BLOCKCHANGE_PAGEFILE_NATIVE_BATCH_INSPECT.hpp"
namespace C=GLONASS::BLOCKCHANGE;
namespace P=C::PAGEFILE;
namespace N=P::NATIVE;
int main(){
 // Invalid inputs only: no files created or inspected.
 P::RECORD r{};C::F::FRAME f{};
 if(N::create_first(nullptr,r,f)!=N::RESULT::INVALID)return 1;
 if(N::create_batch(nullptr,nullptr,0).state!=N::RESULT::INVALID)return 2;
 static P::INVENTORY first{};
 static P::BATCH_SCAN batch{};
 if(N::inspect_first(nullptr,first).state!=P::SCAN::HOLD)return 3;
 if(N::inspect_batch(nullptr,batch)!=P::SCAN::HOLD)return 4;
 return N::REOPEN_WRITE_AUTHORIZED||P::EVICTION_AUTHORIZED?5:0;
}
