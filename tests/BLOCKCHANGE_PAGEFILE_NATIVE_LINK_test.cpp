// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_PAGEFILE_NATIVE_INSPECT.hpp"
#include "../shared/BLOCKCHANGE_PAGEFILE_NATIVE_BATCH_INSPECT.hpp"
#include "../shared/BLOCKCHANGE_THAIZARKEEPERS_NATIVE_ARCHIVE.hpp"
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
 namespace S=P::PERSISTENCE;
 namespace A=S::ARCHIVE;
 S::OBSERVATION o{};
 S::REQUEST q{};
 if(S::observe_native(nullptr,q,batch,o)!=C::STATUS::CONTRADICTED)return 6;
 if(A::publish_new(nullptr,o)!=A::PUBLICATION::INVALID)return 7;
 if(A::read_existing(nullptr,q,o)!=A::PUBLICATION::INVALID)return 8;
 return N::REOPEN_WRITE_AUTHORIZED||P::EVICTION_AUTHORIZED?5:0;
}
