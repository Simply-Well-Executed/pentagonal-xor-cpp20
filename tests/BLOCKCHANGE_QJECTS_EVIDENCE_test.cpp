// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_QJECTS.hpp"
namespace C=GLONASS::BLOCKCHANGE;
namespace P=C::PAGEFILE;
namespace A=P::ACCOUNTING;
bool pair(const P::RECORD& r,P::OBSERVED& i,P::OBSERVED& c) noexcept {
 auto commit=r;commit.kind=P::KIND::COMMIT;
 if(!P::encode(r,i.wire)||!P::encode(commit,c.wire))return false;
 i.state=c.state=P::PRESENCE::PRESENT;return true;
}
int main(){
 C::F::FRAME f{};C::H::Digest d{};
 if(!C::F::encode({{4,3},8,12,34},f)||!C::F::digest(f.bytes,f.size,d))return 1;
 P::RECORD r{P::KIND::INTENT,1,{{1,2,3,4},0,f.size,1,d,C::STATE::WRITEBACK_PENDING}};
 P::BLOCK b{};P::OBSERVED i{},c{},missing{};
 if(!P::build_block(r,f,b)||!pair(r,i,c))return 2;
 static P::BATCH_SCAN s{};
 s.observe(1,i,c,&b);
 s.observe(2,missing,missing,nullptr);
 r.sequence=3;r.page.offset=8192;r.page.key.object=3;
 if(!pair(r,i,c))return 3;
 s.observe(3,i,missing,nullptr);
 r.sequence=4;r.page.offset=12288;
 if(!pair(r,i,c))return 4;
 s.observe(4,i,c,&b); // repeated canonical identity
 A::LEDGER l{};
 if(!A::derive(s,true,l)||l.account.observed!=4||l.account.accepted!=1||
 l.account.quarentines!=1||l.account.quagmires!=1||l.account.quandries!=1||
 l.account.variance()!=3||!l.account.conserved()||l.verified_prefix!=1||
 l.reserved_bytes!=12288||s.result(true)!=P::SCAN::CONTRADICTED)return 5;
 r.sequence=5;r.page.offset=P::W::PAGEFILE_BYTES;
 P::WIRE invalid{};
 if(P::encode(r,invalid))return 6;
 // Recompute checksum on an otherwise canonical journal with illegal offset.
 auto forged=i.wire;C::F::put(forged.bytes+56,P::W::PAGEFILE_BYTES);
 C::H::Digest seal{};if(!C::F::digest(forged.bytes,P::BODY,seal))return 7;
 for(unsigned j=0;j<32;++j)forged.bytes[P::BODY+j]=seal.bytes[j];
 P::RECORD decoded{};if(P::decode(forged,decoded))return 8;
 return 0;
}
