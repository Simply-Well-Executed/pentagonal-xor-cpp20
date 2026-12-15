// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_PAGEFILE_MULTIPAGE.hpp"
namespace C=GLONASS::BLOCKCHANGE;
namespace P=C::PAGEFILE;
struct STORE {
 unsigned calls{};bool fail=false;
 bool persist_new(const P::RECORD&,const P::WIRE&) noexcept {++calls;return !fail;}
 bool write_flush_read(C::U,const P::BLOCK& b,P::BLOCK& out) noexcept {++calls;out=b;return true;}
};
int main(){
 P::SESSION<3> s{};STORE store{};
 C::F::FRAME f{};C::H::Digest d{};
 if(!C::F::encode({{4,3},8,12,34},f)||!C::F::digest(f.bytes,f.size,d))return 1;
 P::RECORD r{P::KIND::INTENT,1,{{1,2,3,4},0,f.size,1,d,C::STATE::WRITEBACK_PENDING}};
 if(s.append(store,r,f)!=P::WRITEBACK::OBSERVED||s.committed()!=1||store.calls!=3)return 2;
 r.sequence=2;r.page.offset=4096;
 if(s.append(store,r,f)!=P::WRITEBACK::CONFLICT||store.calls!=3)return 3;
 r.page.key.object=3;
 if(s.append(store,r,f)!=P::WRITEBACK::OBSERVED||s.committed()!=2||store.calls!=6)return 4;
 r.sequence=3;r.page.offset=8192;r.page.key.object=4;store.fail=true;
 if(s.append(store,r,f)!=P::WRITEBACK::INTENT_UNCERTAIN||!s.blocked()||!s.reserved(8192))return 5;
 if(s.append(store,r,f)!=P::WRITEBACK::HOLD||store.calls!=7)return 6;
 return 0;
}
