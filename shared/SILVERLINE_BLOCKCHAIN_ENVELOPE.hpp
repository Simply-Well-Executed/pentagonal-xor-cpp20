// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERLINE_BLOCKCHAIN_COMPARTMENTS.hpp"
#include "DIMEPIECE_CHAIN.hpp"
namespace GLONASS::SILVERLINE::BLOCKCHAIN::ENVELOPE {
inline constexpr U SCHEMA=0x534c424345000001ULL,BODY=280,SIZE=312;
struct FRAME {C::H::Byte bytes[SIZE]{};};
struct CONTENT {
 WIRE::FRAME composite{};
 C::H::Digest compartments{};
 U ledger{},count{},pages{},reserved{},payload{};
};
constexpr bool valid(const CONTENT& x) noexcept {
 WIRE::CONTENT base{};
 return WIRE::decode(x.composite,base)&&WIRE::present(x.compartments)&&
 x.ledger&&x.count&&x.count<=4096&&x.pages&&
 x.pages<=C::PAGEFILE::NATIVE::BATCH_LIMIT&&
 x.reserved==x.pages*C::PAGEFILE::W::PAGE_BYTES&&
 x.payload==base.hierarchy.bytes.payload.value;
}
constexpr bool encode(const CONTENT& x,FRAME& out) noexcept {
 if(!valid(x))return false;
 FRAME f{};C::F::put(f.bytes,SCHEMA);
 for(U j=0;j<WIRE::SIZE;++j)f.bytes[8+j]=x.composite.bytes[j];
 for(unsigned j=0;j<32;++j)f.bytes[208+j]=x.compartments.bytes[j];
 const U words[]={x.ledger,x.count,x.pages,x.reserved,x.payload};
 for(unsigned j=0;j<5;++j)C::F::put(f.bytes+240+8*j,words[j]);
 C::H::Digest d{};if(!C::F::digest(f.bytes,BODY,d))return false;
 for(unsigned j=0;j<32;++j)f.bytes[BODY+j]=d.bytes[j];
 out=f;return true;
}
constexpr bool decode(const FRAME& f,CONTENT& out) noexcept {
 C::H::Digest seal{},observed{};
 for(unsigned j=0;j<32;++j)seal.bytes[j]=f.bytes[BODY+j];
 if(C::F::get(f.bytes)!=SCHEMA||!C::F::digest(f.bytes,BODY,observed)||
 !C::H::equal(seal,observed))return false;
 CONTENT x{};
 for(U j=0;j<WIRE::SIZE;++j)x.composite.bytes[j]=f.bytes[8+j];
 for(unsigned j=0;j<32;++j)x.compartments.bytes[j]=f.bytes[208+j];
 x.ledger=C::F::get(f.bytes+240);x.count=C::F::get(f.bytes+248);
 x.pages=C::F::get(f.bytes+256);x.reserved=C::F::get(f.bytes+264);
 x.payload=C::F::get(f.bytes+272);
 if(!valid(x))return false;
 out=x;return true;
}
// Detached agreement with separately reviewed reports. Reports are values,
// not authentication tokens: caller must retain the underlying evidence.
constexpr C::STATUS verify(const FRAME& f,const C::H::Digest* independent,
 const C::H::Digest* composite_seal,const COMPARTMENTS::REPORT* compartments,
 const D::CHAIN::REPORT* chain,CONTENT& out) noexcept {
 CONTENT x{};if(!decode(f,x))return C::STATUS::CONTRADICTED;
 WIRE::CONTENT base{};
 const auto status=WIRE::verify(x.composite,composite_seal,base);
 if(status!=C::STATUS::READY)return status;
 if(compartments&&(!C::H::equal(compartments->commitment,x.compartments)||
 compartments->verified!=x.pages||compartments->payload!=x.payload||
 compartments->reserved!=x.reserved))return C::STATUS::CONTRADICTED;
 if(chain&&(chain->ledger!=x.ledger||chain->count!=x.count||
 !C::H::equal(chain->tip,base.custody)))return C::STATUS::CONTRADICTED;
 if(!independent||!compartments||!chain)return C::STATUS::HOLD;
 C::H::Digest seal{};for(unsigned j=0;j<32;++j)seal.bytes[j]=f.bytes[BODY+j];
 if(!C::H::equal(seal,*independent))return C::STATUS::CONTRADICTED;
 out=x;return C::STATUS::READY;
}
inline constexpr bool RELEASE_HOLD=true;
}
