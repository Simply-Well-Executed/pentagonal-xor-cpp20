/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R09_LISP_MATRIX.hpp"
#include "BIOFIZZ_FLEC_R06_MATH.hpp"
// Additive note-frame custody, not a change to R09 matrices or FLC4 wire.
namespace GLONASS::BIOFIZZ::FLEC_R09::SAVON {
namespace B=FLEC_R01;namespace X=FLEC_R09::LISP_MATRIX;namespace H=FLEC_R06;
using B::U;using B::L;using Byte=unsigned char;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
enum class CHANNEL:unsigned {A_REAR_LEFT,B_FRONT_RIGHT,C_CENTER_MIX,D_SUBWOOFER,E_EULER,F_FRONT_LEFT,G_REAR_RIGHT};
// Mathematical e is not an audio sample; the historical JIG is independent.
inline constexpr H::INTERVAL E{{543656365691809ULL,200000000000000ULL},{1359140914229523ULL,500000000000000ULL}};
static_assert(24*24+32*32==40*40);
struct MIRROR {B::FRAME primary{};L front_left{},rear_right{};};
constexpr bool mirror(B::FRAME x,MIRROR& out) noexcept {
 if(!B::valid(x))return false;
 // Proposed identity-amplitude routing only; not a phase inversion or independent channel.
 out={x,x.x[0],x.x[1]};return true;
}
struct KEY {U note{},source{},bank{},revision{},frame{},generation{};};
constexpr bool valid(KEY k) noexcept {return k.note&&k.source&&k.bank&&k.revision&&k.generation;}
constexpr bool same(KEY a,KEY b) noexcept {
 return a.note==b.note&&a.source==b.source&&a.bank==b.bank&&a.revision==b.revision&&a.frame==b.frame&&a.generation==b.generation;
}
struct NOTE_FRAME {KEY key{};H::Q pitch_hz{};unsigned sample_rate{};B::FRAME audio{};};
constexpr bool valid(const NOTE_FRAME& n) noexcept {
 return valid(n.key)&&H::valid(n.pitch_hz)&&n.pitch_hz.n&&n.pitch_hz.n<=0xffffffffULL&&n.pitch_hz.d<=0xffffffffULL&&
 n.sample_rate&&n.sample_rate<=384000&&2*n.pitch_hz.n<U(n.sample_rate)*n.pitch_hz.d&&B::valid(n.audio);
}
constexpr bool clocks(const NOTE_FRAME& n,H::Q& time_seconds,H::Q& pitch_period_seconds) noexcept {
 H::Q t{},p{};
 if(!valid(n)||!H::make(n.key.frame,n.sample_rate,t)||!H::div({1,1},n.pitch_hz,p))return false;
 time_seconds=t;pitch_period_seconds=p;return true;
}
inline constexpr unsigned DATA=3,COUNT=5,WIDTH=24,BYTES=72,ALL=31;
struct PAYLOAD {Byte byte[BYTES]{};};
constexpr void put(PAYLOAD& p,unsigned offset,unsigned width,U value) noexcept {
 if(width>8||offset>BYTES||width>BYTES-offset)return;
 for(unsigned j=0;j<width;++j)p.byte[offset+j]=static_cast<Byte>((value>>(8*j))&255);
}
constexpr U get(const PAYLOAD& p,unsigned offset,unsigned width) noexcept {
 if(width>8||offset>BYTES||width>BYTES-offset)return 0;
 U v=0;for(unsigned j=0;j<width;++j)v|=U(p.byte[offset+j])<<(8*j);return v;
}
constexpr bool same(const PAYLOAD& a,const PAYLOAD& b) noexcept {
 for(unsigned i=0;i<BYTES;++i)if(a.byte[i]!=b.byte[i])return false;
 return true;
}
constexpr bool pack(const NOTE_FRAME& n,PAYLOAD& out) noexcept {
 if(!valid(n))return false;PAYLOAD p{};
 p.byte[0]='F';p.byte[1]='L';p.byte[2]='N';p.byte[3]=1;
 put(p,4,8,n.key.note);put(p,12,8,n.key.source);put(p,20,8,n.key.bank);
 put(p,28,8,n.key.revision);put(p,36,8,n.key.frame);put(p,44,8,n.key.generation);
 put(p,52,4,n.pitch_hz.n);put(p,56,4,n.pitch_hz.d);put(p,60,4,n.sample_rate);
 for(unsigned i=0;i<4;++i)put(p,64+2*i,2,U(n.audio.x[i]+65536)&65535);
 out=p;return true;
}
constexpr bool unpack(const PAYLOAD& p,NOTE_FRAME& out) noexcept {
 if(p.byte[0]!='F'||p.byte[1]!='L'||p.byte[2]!='N'||p.byte[3]!=1)return false;
 NOTE_FRAME n{{get(p,4,8),get(p,12,8),get(p,20,8),get(p,28,8),get(p,36,8),get(p,44,8)},
 {get(p,52,4),get(p,56,4)},static_cast<unsigned>(get(p,60,4)),{}};
 for(unsigned i=0;i<4;++i){const L v=static_cast<L>(get(p,64+2*i,2));n.audio.x[i]=v>=32768?v-65536:v;}
 if(!valid(n))return false;out=n;return true;
}
// GF(256), polynomial 0x11d, independent P and Q. XOR is field addition.
constexpr Byte mul(Byte a,Byte b) noexcept {
 unsigned x=a,y=b,z=0;
 for(unsigned i=0;i<8;++i){if(y&1u)z^=x;y>>=1;x<<=1;if(x&256u)x^=0x11du;}
 return static_cast<Byte>(z);
}
constexpr Byte inverse(Byte a) noexcept {
 if(!a)return 0;
 Byte z=1,b=a;unsigned n=254;
 while(n){if(n&1u)z=mul(z,b);b=mul(b,b);n>>=1;}
 return z;
}
inline constexpr Byte GENERATOR[COUNT][DATA]={{1,0,0},{0,1,0},{0,0,1},{1,1,1},{1,2,4}};
struct SHARD {KEY key{};unsigned index{};Byte byte[WIDTH]{};};
struct SET {unsigned present{};SHARD shard[COUNT]{};};
constexpr bool same(const SHARD& a,const SHARD& b) noexcept {
 if(!same(a.key,b.key)||a.index!=b.index)return false;
 for(unsigned j=0;j<WIDTH;++j)if(a.byte[j]!=b.byte[j])return false;
 return true;
}
constexpr bool encode(const NOTE_FRAME& n,SET& out) noexcept {
 PAYLOAD p{};if(!pack(n,p))return false;
 SET s{};s.present=ALL;
 for(unsigned i=0;i<COUNT;++i){
  auto& v=s.shard[i];v.key=n.key;v.index=i;
  for(unsigned j=0;j<WIDTH;++j)for(unsigned k=0;k<DATA;++k)
   v.byte[j]=static_cast<Byte>(v.byte[j]^mul(GENERATOR[i][k],p.byte[k*WIDTH+j]));
 }
 out=s;return true;
}
constexpr unsigned count(unsigned mask) noexcept {
 unsigned n=0;for(unsigned i=0;i<COUNT;++i)if(mask&(1u<<i))++n;return n;
}
constexpr bool inverse_rows(const unsigned (&row)[DATA],Byte (&out)[DATA][DATA]) noexcept {
 Byte a[DATA][2*DATA]{};
 for(unsigned i=0;i<DATA;++i){
  if(row[i]>=COUNT||(i&&row[i]<=row[i-1]))return false;
  for(unsigned j=0;j<DATA;++j)a[i][j]=GENERATOR[row[i]][j];
  a[i][i+DATA]=1;
 }
 for(unsigned i=0;i<DATA;++i){
  unsigned p=i;while(p<DATA&&!a[p][i])++p;if(p==DATA)return false;
  for(unsigned j=0;j<2*DATA;++j){const Byte tmp=a[i][j];a[i][j]=a[p][j];a[p][j]=tmp;}
  const Byte scale=inverse(a[i][i]);
  for(unsigned j=0;j<2*DATA;++j)a[i][j]=mul(a[i][j],scale);
  for(unsigned k=0;k<DATA;++k)if(k!=i){
   const Byte v=a[k][i];
   for(unsigned j=0;j<2*DATA;++j)a[k][j]=static_cast<Byte>(a[k][j]^mul(v,a[i][j]));
  }
 }
 for(unsigned i=0;i<DATA;++i)for(unsigned j=0;j<DATA;++j)out[i][j]=a[i][j+DATA];
 return true;
}
enum class STATUS:unsigned {INSUFFICIENT,CONTRADICTED,INTACT_CANDIDATE,RECOVERED_CANDIDATE,INTACT_MATCH,SAMPLED_MATCH};
struct REPORT {unsigned missing{},survivors{};STATUS status{};NOTE_FRAME frame{};};
constexpr bool recover(KEY key,const SET& in,const NOTE_FRAME* expected,REPORT& out) noexcept {
 if(!valid(key)||in.present>ALL||(expected&&(!valid(*expected)||!same(key,expected->key))))return false;
 REPORT r{};r.missing=ALL^in.present;r.survivors=count(in.present);
 unsigned rows[DATA]{},n=0;
 for(unsigned i=0;i<COUNT;++i)if(in.present&(1u<<i)){
  if(!same(key,in.shard[i].key)||in.shard[i].index!=i){r.status=STATUS::CONTRADICTED;out=r;return true;}
  if(n<DATA)rows[n++]=i;
 }
 if(n<DATA){out=r;return true;}
 Byte inv[DATA][DATA]{};if(!inverse_rows(rows,inv))return false;
 PAYLOAD p{};
 for(unsigned i=0;i<DATA;++i)for(unsigned j=0;j<WIDTH;++j)for(unsigned k=0;k<DATA;++k)
  p.byte[i*WIDTH+j]=static_cast<Byte>(p.byte[i*WIDTH+j]^mul(inv[i][k],in.shard[rows[k]].byte[j]));
 NOTE_FRAME decoded{};SET replay{};
 if(!unpack(p,decoded)||!same(key,decoded.key)||!encode(decoded,replay)){
  r.status=STATUS::CONTRADICTED;out=r;return true;
 }
 for(unsigned i=0;i<COUNT;++i)if((in.present&(1u<<i))&&!same(in.shard[i],replay.shard[i])){
  r.status=STATUS::CONTRADICTED;out=r;return true;
 }
 if(expected){PAYLOAD original{};if(!pack(*expected,original)||!same(original,p)){r.status=STATUS::CONTRADICTED;out=r;return true;}}
 r.frame=decoded;
 r.status=expected?(r.missing?STATUS::SAMPLED_MATCH:STATUS::INTACT_MATCH):
  (r.missing?STATUS::RECOVERED_CANDIDATE:STATUS::INTACT_CANDIDATE);
 out=r;return true;
}
constexpr bool fixture() noexcept {
 const NOTE_FRAME n{{1,2,3,4,48000,5},{440,1},48000,{{4,7,7,7}}};
 SET s{};REPORT r{};MIRROR m{};H::Q t{},p{};X::COORD y{};L e=0;
 if(!encode(n,s)||!mirror(n.audio,m)||m.front_left!=4||m.rear_right!=7||
 !clocks(n,t,p)||!H::same(t,{1,1})||!H::same(p,{1,440})||
 !X::mix(B::MODE::GOLDEN,n.audio,y)||!X::energy(n.audio,y,e)||e!=1984)return false;
 for(unsigned mask=0;mask<=ALL;++mask){
  s.present=mask;if(!recover(n.key,s,&n,r))return false;
  if(r.status!=(count(mask)<3?STATUS::INSUFFICIENT:mask==ALL?STATUS::INTACT_MATCH:STATUS::SAMPLED_MATCH))return false;
 }
 return true;
}
static_assert(sizeof(unsigned)==4&&sizeof(SET)<4096&&sizeof(REPORT)<4096);
static_assert(mul(0x80,2)==0x1d&&mul(0xff,0)==0&&mul(0xff,1)==0xff);
// Fixture separately authored; no native compile or runtime receipt.
} // GLONASS::BIOFIZZ::FLEC_R09::SAVON
