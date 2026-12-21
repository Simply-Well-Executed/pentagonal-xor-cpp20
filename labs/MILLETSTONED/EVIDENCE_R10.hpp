#pragma once
// SPDX-License-Identifier: 0BSD
#include "COREAO_LIFECYCLE_R10.hpp"
#include "TRANSACTION_R09.hpp"
namespace milletstoned::lot21 {
namespace M=lot18;
struct Binding {M::H::Digest candidate{},tests{},receipt{};};
constexpr bool bind(const M::Evidence& e,const M::H::Digest& candidate,Binding& out){
 M::Wire w{};if(!M::encode(e,w)||!M::nonzero(candidate)||M::H::equal(candidate,e.tests))return false;
 out={candidate,e.tests,M::seal(w)};return true;
}
constexpr bool encode_binding(const Binding& b,M::B (&out)[136]){
 if(!M::nonzero(b.candidate)||!M::nonzero(b.tests)||!M::nonzero(b.receipt)||M::H::equal(b.candidate,b.tests))return false;
 M::B bytes[136]{};M::put(bytes,0x4d4c5442494e0010ULL);
 for(unsigned i=0;i<32;++i){bytes[8+i]=b.candidate.bytes[i];bytes[40+i]=b.tests.bytes[i];bytes[72+i]=b.receipt.bytes[i];}
 M::H::Digest seal{};if(!M::hash(bytes,104,seal))return false;
 for(unsigned i=0;i<32;++i)bytes[104+i]=seal.bytes[i];
 for(unsigned i=0;i<136;++i)out[i]=bytes[i];return true;
}
inline bool publish_bound(const wchar_t* dir,const lot20::Request& r,const M::Evidence& e,const Binding& expected,leronz_equadox::Lifecycle& s){
 using namespace leronz_equadox;
 if(s.phase!=Phase::reconciled||!s.candidate.revision||s.candidate.revision!=e.sequence)return false;
 Lifecycle fresh{};fresh.published=s.published;
 if(!stage(r,fresh)||!reconcile(fresh))return false;
 M::H::Digest d{},actual{};Binding b{};
 if(!lot20::candidate_digest(r,fresh.candidate,d)||!lot20::candidate_digest(r,s.candidate,actual)||!M::H::equal(d,actual)||!bind(e,d,b))return false;
 if(!M::H::equal(b.candidate,expected.candidate)||!M::H::equal(b.tests,expected.tests)||!M::H::equal(b.receipt,expected.receipt))return false;
 if(M::observe(dir,e)!=M::Publication::observed)return false;
 return publish_observed(s);
}
// Binding must come from trusted external manifest; no durable sidecar yet.
}
