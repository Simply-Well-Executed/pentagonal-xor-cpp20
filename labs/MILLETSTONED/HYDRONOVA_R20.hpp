#pragma once
// SPDX-License-Identifier: 0BSD
#include "PHASESTAR_R19.hpp"
#include "CUSTODY_R11.hpp"
namespace milletstoned::lot31 {
namespace F=lot22;namespace M=lot18;
struct Child {unsigned id{};F::Model model{};};
struct Model {Child children[5]{};unsigned zed{};long long radians_n{},radians_d{};};
constexpr bool valid(const Model& m){
 if(m.zed||m.radians_n!=99||m.radians_d!=1)return false;
 for(unsigned i=0;i<5;++i)if(m.children[i].id!=i+1||!F::qualified(m.children[i].model))return false;
 return true;
}
constexpr bool fuse(const Child (&children)[5],Model& out){
 Model z{};z.radians_n=99;z.radians_d=1;
 for(unsigned i=0;i<5;++i)z.children[i]=children[i];
 if(!valid(z))return false;out=z;return true;
}
constexpr bool unfuse(const Model& m,Child (&out)[5]){
 if(!valid(m))return false;
 for(unsigned i=0;i<5;++i)out[i]=m.children[i];return true;
}
struct Address {unsigned child{},star{};F::Polarity polarity{};};
constexpr bool leaf(const Model& m,Address a,F::Head& out){
 if(!valid(m)||a.child<1||a.child>5||a.star<1||a.star>5||
 (a.polarity!=F::Polarity::p&&a.polarity!=F::Polarity::q))return false;
 const auto& pair=m.children[a.child-1].model.stars[a.star-1];
 out=a.polarity==F::Polarity::p?pair.p:pair.q;return true;
}
constexpr bool digest(const Model& m,M::H::Digest& out){
 if(!valid(m))return false;
 M::B b[232]{};M::put(b,0x485944524f0020ULL);M::put(b+8,m.zed);
 M::put(b+16,99);M::put(b+24,1);
 for(unsigned i=0;i<5;++i){M::H::Digest d{};if(!F::digest(m.children[i].model,d))return false;
 M::put(b+32+40*i,m.children[i].id);for(unsigned j=0;j<32;++j)b[40+40*i+j]=d.bytes[j];}
 return M::hash(b,232,out);
}
inline constexpr unsigned LEAVES=50;
inline constexpr bool RELEASE_HOLD=true;
// Recursive computational topology, not a molecular model of H2O.
}
