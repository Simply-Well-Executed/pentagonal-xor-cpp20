#pragma once
// SPDX-License-Identifier: 0BSD
#include "WAL_R07.hpp"
#include "../../include/BOOLEANSTAR_SHA256.hpp"
namespace milletstoned::lot19 {
namespace M=milletstoned::lot18;
namespace Q=BOOLEANSTAR::SHA256;
struct ChainReport {unsigned verified{};bool complete{};};
// Independent byte-oriented verifier: no R07 encode/decode or linked call.
// Manifest supplies expected sealed body bytes; neither hash is a signature.
template<unsigned N> constexpr ChainReport verify_chain(const M::Journal (&logs)[N],
 const M::Wire (&manifest)[N],unsigned count){
 ChainReport report{};if(!count||count>N)return report;
 M::H::Digest prev{};M::U last=0;
 for(unsigned i=0;i<count;++i){
 const auto* p=logs[i].bytes;
 if(M::get(p)!=0x4d494c4c45540007ULL||M::get(p+8)!=M::U(i)+1||
 !M::get(p+16)||M::get(p+16)<last||!M::get(p+24)||!M::get(p+32)||
 M::get(p+48)!=31||M::get(p+56)!=15)return report;
 for(unsigned j=64;j<104;++j)if(!((p[j]>='0'&&p[j]<='9')||(p[j]>='a'&&p[j]<='f')))return report;
 bool build=false,tests=false;
 for(unsigned j=0;j<32;++j){if(p[104+j]!=prev.bytes[j])return report;build|=p[136+j]!=0;tests|=p[168+j]!=0;}
 if(!build||!tests)return report;
 Q::Stream h;M::H::Digest d{};
 if(!h.update(p,M::BODY)||!h.finish(d))return report;
 for(unsigned j=0;j<32;++j)if(p[M::BODY+j]!=d.bytes[j]||p[M::SIZE+j]!=d.bytes[j])return report;
 for(unsigned j=0;j<M::SIZE;++j)if(p[j]!=manifest[i].bytes[j])return report;
 prev=d;last=M::get(p+16);++report.verified;
 }
 report.complete=true;return report;
}
}
