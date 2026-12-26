// SPDX-License-Identifier: 0BSD
#pragma once
// Isolated offline bridge candidate; not the legacy MINZA/NINZA ABI.
namespace SWE::CISTIRN::BIDI_PIPI_PING_R01 {
static_assert(sizeof(unsigned char)==1&&static_cast<unsigned char>(256)==0);
static_assert(sizeof(unsigned long long)==8);
inline constexpr unsigned LANES=9,COLUMNS=6,BYTES=54;
enum class TAG:unsigned { MINZA_GROUPED,NINZA_BRAID };
struct A_SEED {
 unsigned long long source{},session{},generation{},route{},protocol{};
};
struct FRAME { A_SEED A{};TAG tag{};unsigned char data[BYTES]{}; };
constexpr bool same(A_SEED a,A_SEED b) noexcept {
 return a.source==b.source&&a.session==b.session&&a.generation==b.generation&&
 a.route==b.route&&a.protocol==b.protocol;
}
constexpr bool valid(const FRAME& a) noexcept {
 return a.A.source&&a.A.session&&a.A.generation&&a.A.route&&a.A.protocol&&
        (a.tag==TAG::MINZA_GROUPED||a.tag==TAG::NINZA_BRAID);
}
constexpr bool same(const FRAME& a,const FRAME& b) noexcept {
 if(!same(a.A,b.A)||a.tag!=b.tag)return false;
 for(unsigned i=0;i<BYTES;++i)if(a.data[i]!=b.data[i])return false;
 return true;
}
// These coordinate helpers require admitted index 0..53.
constexpr unsigned source_at(unsigned b) noexcept {
 const unsigned c=b/LANES,p=b%LANES,u=(p+c)%LANES;
 return COLUMNS*(c%2?LANES-1-u:u)+c;
}
constexpr unsigned braid_at(unsigned i) noexcept {
 const unsigned c=i%COLUMNS,L=i/COLUMNS;
 return LANES*c+((c%2?LANES-1-L:L)+LANES-c)%LANES;
}
constexpr bool map_valid() noexcept {
 bool seen[BYTES]{};
 for(unsigned b=0;b<BYTES;++b){
  const unsigned i=source_at(b);
  if(i>=BYTES||seen[i]||braid_at(i)!=b)return false;
  seen[i]=true;
 }
 for(unsigned i=0;i<BYTES;++i)
  if(!seen[i]||braid_at(i)>=BYTES||source_at(braid_at(i))!=i)return false;
 return true;
}
// Tagged involution T, with separate forward and inverse coordinate formulae.
constexpr bool transform(const FRAME& in,FRAME& out) noexcept {
 if(!valid(in)||!map_valid())return false;
 FRAME v{};v.A=in.A;
 if(in.tag==TAG::MINZA_GROUPED){
  v.tag=TAG::NINZA_BRAID;
  for(unsigned b=0;b<BYTES;++b)v.data[b]=in.data[source_at(b)];
 }else{
  v.tag=TAG::MINZA_GROUPED;
  for(unsigned i=0;i<BYTES;++i)v.data[i]=in.data[braid_at(i)];
 }
 out=v;return true;
}
enum class STATUS:unsigned { HOLD,CONTRADICTED,PASS };
struct E_RETURN {
 STATUS status=STATUS::HOLD;
 bool map{},forward{},reverse{},lane[LANES]{};
};
// Pingability is a capability, not observed success or authentication.
constexpr bool pipi_pingable(const FRAME& a) noexcept {return valid(a)&&map_valid();}
// Requires separately supplied original and observed opposite-tag frame.
// Same local algorithm and data do not constitute independent PENCE.
constexpr E_RETURN ping(const FRAME& a,const FRAME& observed) noexcept {
 E_RETURN e{};
 if(!pipi_pingable(a)||!valid(observed))return e;
 e.map=true;
 if(!same(a.A,observed.A)||a.tag==observed.tag){
  e.status=STATUS::CONTRADICTED;return e;
 }
 FRAME expected{},restored{};
 if(!transform(a,expected)||!transform(observed,restored))return e;
 e.forward=same(expected,observed);
 e.reverse=same(restored,a);
 bool all=true;
 for(unsigned L=0;L<LANES;++L){
  bool ok=true;
  for(unsigned c=0;c<COLUMNS;++c){
   const unsigned i=L*COLUMNS+c,b=braid_at(i);
   const unsigned from=a.tag==TAG::MINZA_GROUPED?i:b;
   const unsigned to=a.tag==TAG::MINZA_GROUPED?b:i;
   ok=ok&&a.data[from]==observed.data[to]&&a.data[from]==restored.data[from];
  }
  e.lane[L]=ok;all=all&&ok;
 }
 e.status=e.forward&&e.reverse&&all?STATUS::PASS:STATUS::CONTRADICTED;
 return e;
}
constexpr bool fixtures() noexcept {
 if(!map_valid())return false;
 for(unsigned direction=0;direction<2;++direction){
  for(unsigned i=0;i<BYTES;++i){
   FRAME a{{1,2,3,4,5},static_cast<TAG>(direction),{}},b{},c{};
   a.data[i]=1;
   if(!pipi_pingable(a)||!transform(a,b)||!transform(b,c)||!same(a,c)||
      ping(a,b).status!=STATUS::PASS)return false;
   auto bad=b;bad.data[i]^=1;
   const auto e=ping(a,bad);
   if(e.status!=STATUS::CONTRADICTED||e.forward||e.reverse)return false;
   const unsigned canonical=b.tag==TAG::MINZA_GROUPED?i:source_at(i);
   for(unsigned L=0;L<LANES;++L)if(e.lane[L]!=(L!=canonical/COLUMNS))return false;
   bad=b;bad.A.generation++;
   if(ping(a,bad).status!=STATUS::CONTRADICTED)return false;
   if(ping(a,a).status!=STATUS::CONTRADICTED)return false;
   bad=b;bad.tag=static_cast<TAG>(99);
   if(pipi_pingable(bad)||ping(a,bad).status!=STATUS::HOLD||
      transform(bad,c)||!same(a,c))return false;
   bad=b;bad.A.source=0;
   if(transform(bad,c)||!same(a,c))return false;
  }
 }
 return true;
}
static_assert(fixtures());
inline constexpr bool NETWORK=false,AUTHENTICATED=false,NATIVE_QUALIFIED=false,
 RELEASE_HOLD=true;
}
