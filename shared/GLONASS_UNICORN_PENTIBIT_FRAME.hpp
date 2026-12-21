// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_PENTIBIT.hpp"
namespace GLONASS::UNICORN::PENTIBIT_FRAME {
namespace P=PENTIBIT;
namespace H=HAODA;
using U=H::U;
// Candidate v1: version, mode, two reserved zero bytes, body length LE32,
// source/session/route/base revision/next revision/sequence LE64.
// Raw body is target page, sparse body is ordered PENTIBIT XOR groups.
// Identity fields are labels, not authentication or replay evidence.
inline constexpr unsigned HEADER=56,PAGE=4096,MAX=HEADER+PAGE;
enum class MODE:unsigned char {SPARSE=1,RAW=2};
struct ID {U source{},session{},route{},base{},next{},sequence{};};
struct FRAME {unsigned char data[MAX]{};unsigned size{};};
static_assert(sizeof(U)==8&&sizeof(H::PAGE)==PAGE);
constexpr bool valid(ID id) noexcept {
 return id.source&&id.session&&id.sequence&&H::valid({id.route,id.base},{id.route,id.next});
}
constexpr bool same(ID a,ID b) noexcept {
 return a.source==b.source&&a.session==b.session&&a.route==b.route&&
 a.base==b.base&&a.next==b.next&&a.sequence==b.sequence;
}
constexpr void put(unsigned char* p,U v,unsigned n) noexcept {
 for(unsigned i=0;i<n;++i)p[i]=static_cast<unsigned char>(v>>(8*i));
}
constexpr U get(const unsigned char* p,unsigned n) noexcept {
 U v=0;for(unsigned i=0;i<n;++i)v|=U(p[i])<<(8*i);return v;
}
constexpr bool encode(ID id,const H::PAGE& base,const H::PAGE& next,FRAME& out) noexcept {
 if(!valid(id))return false;
 FRAME f{};unsigned body=P::body_bytes(base,next);
 if(!body||body>PAGE)return false;
 f.data[0]=1;f.data[1]=static_cast<unsigned char>(body<PAGE?MODE::SPARSE:MODE::RAW);
 put(f.data+4,body,4);put(f.data+8,id.source,8);put(f.data+16,id.session,8);
 put(f.data+24,id.route,8);put(f.data+32,id.base,8);put(f.data+40,id.next,8);
 put(f.data+48,id.sequence,8);
 unsigned pos=HEADER;
 if(body==PAGE){
  for(unsigned i=0;i<H::WORDS;++i){put(f.data+pos,next.word[i],8);pos+=8;}
 }else{
  for(unsigned i=0;i<P::GROUPS;++i){
   P::GROUP g{};P::WIRE w{};
   if(!P::deflate(base,next,i,g)||!P::serialize(g,i,w)||w.size>MAX-pos)return false;
   for(unsigned j=0;j<w.size;++j)f.data[pos++]=w.data[j];
  }
 }
 if(pos!=HEADER+body)return false;
 f.size=pos;out=f;return true;
}
// Structural decoding only. Caller supplies immutable expected identity and
// baseline. Output is staged locally and assigned only after canonical checks.
// No publication, authentication or allocation; scratch must be accounted.
constexpr bool decode(const unsigned char* data,unsigned size,ID expected,
 const H::PAGE& base,H::PAGE& out) noexcept {
 if(!data||size<HEADER||size>MAX||data[0]!=1||data[2]||data[3]||!valid(expected))return false;
 auto mode=static_cast<MODE>(data[1]);U body=get(data+4,4);
 ID id{get(data+8,8),get(data+16,8),get(data+24,8),get(data+32,8),get(data+40,8),get(data+48,8)};
 if(!same(id,expected)||body!=size-HEADER)return false;
 H::PAGE staged{};unsigned pos=HEADER;
 if(mode==MODE::RAW){
  if(body!=PAGE)return false;
  for(unsigned i=0;i<H::WORDS;++i){staged.word[i]=get(data+pos,8);pos+=8;}
 }else if(mode==MODE::SPARSE){
  if(body<P::GROUPS||body>=PAGE)return false;
  for(unsigned i=0;i<P::GROUPS;++i){
   if(pos>=size||data[pos]>=32)return false;
   P::WIRE w{};unsigned mask=data[pos],n=1;
   for(unsigned j=0;j<P::WIDTH;++j)if(mask&(1U<<j))n+=8;
   if(n>size-pos)return false;
   w.size=n;for(unsigned j=0;j<n;++j)w.data[j]=data[pos++];
   P::GROUP g{};if(!P::deserialize(w,i,g))return false;
   for(unsigned j=0;j<P::WIDTH;++j){
    unsigned index=i*P::WIDTH+j;
    if(index<H::WORDS)staged.word[index]=base.word[index]^g.delta[j];
   }
  }
 }else return false;
 if(pos!=size||P::body_bytes(base,staged)!=body)return false;
 out=staged;return true;
}
inline bool regression() noexcept {
 ID id{1,2,9,1,2,3};H::PAGE a{},b{},out{};FRAME f{};
 a.word[0]=7;b=a;b.word[0]=3;b.word[4]=9;b.word[511]=99;
 if(!encode(id,a,b,f)||f.size!=HEADER+127||f.data[1]!=1||
 !decode(f.data,f.size,id,a,out)||!H::equal(out,b))return false;
 auto wrong=id;++wrong.session;
 if(decode(f.data,f.size,wrong,a,out)||decode(f.data,f.size-1,id,a,out)||
 !H::equal(out,b))return false;
 f.data[2]=1;if(decode(f.data,f.size,id,a,out))return false;f.data[2]=0;
 auto saved=f.data[HEADER];f.data[HEADER]=32;
 if(decode(f.data,f.size,id,a,out))return false;f.data[HEADER]=saved;
 // A marked zero delta is noncanonical.
 for(unsigned i=0;i<8;++i)f.data[HEADER+1+i]=0;
 if(decode(f.data,f.size,id,a,out)||!H::equal(out,b))return false;
 if(!encode(id,a,a,f)||f.size!=HEADER+103||!decode(f.data,f.size,id,a,out)||!H::equal(a,out))return false;
 for(unsigned i=0;i<H::WORDS;++i)b.word[i]=~a.word[i];
 if(!encode(id,a,b,f)||f.size!=MAX||f.data[1]!=2||
 !decode(f.data,f.size,id,a,out)||!H::equal(out,b))return false;
 for(unsigned i=0;i<PAGE;++i)f.data[HEADER+i]=0;
 return !decode(f.data,f.size,id,a,out)&&H::equal(out,b)&&
 !decode(nullptr,MAX,id,a,out)&&!decode(f.data,MAX+1,id,a,out);
}
inline constexpr bool NATIVE_QUALIFIED=false,AUTHENTICATED=false,RELEASE_HOLD=true;
}
