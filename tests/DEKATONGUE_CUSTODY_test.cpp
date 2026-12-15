// SPDX-License-Identifier: 0BSD
#include "../hendecadi/DEKATONGUE_CUSTODY.hpp"
namespace R=SWE::HENDECADI;
namespace D=R::DEKATONGUE;
namespace C=D::CUSTODY;
template<unsigned N> constexpr R::RECORD rec(const char (&s)[N]) noexcept {return {s,N-1};}
constexpr R::RECORD records[9]={
 rec("1|2|3|A|LONG|4|5|6"),rec("2|3|4|B|SHORT|5|6|7"),
 rec("3|4|5|C|LONG|6|7|8"),rec("4|5|6|D|SHORT|7|8|9"),
 rec("5|6|7|E|LONG|8|9|0"),rec("6|7|8|F|SHORT|9|0|1"),
 rec("7|8|9|G|LONG|0|1|2"),rec("8|9|0|H|SHORT|1|2|3"),
 rec("9|0|1|I|LONG|2|3|4")
};
enum class FAULT { NONE, BEGIN, TORN, FLUSH, STAGED_READ, STAGED_HASH, COLLISION, FINAL_READ, FINAL_HASH };
struct MOCK {
 char bytes[32768]{};
 unsigned used{},calls{};
 FAULT fault{};
 bool opened{},closed{},published{},existing{};
 bool begin_new() noexcept {
  if(opened||closed||existing||fault==FAULT::BEGIN)return false;
  opened=true;return true;
 }
 bool append(const char* p,unsigned n) noexcept {
  if(!opened||closed||n>sizeof(bytes)-used)return false;
  ++calls;
  const bool torn=fault==FAULT::TORN&&calls==3;
  const unsigned take=torn?n/2:n;
  for(unsigned i=0;i<take;++i)bytes[used++]=p[i];
  return !torn;
 }
 bool flush_close() noexcept {
  if(!opened||closed||fault==FAULT::FLUSH)return false;
  closed=true;return true;
 }
 bool read(C::MANIFEST& m) noexcept {
  C::H::Stream h;C::MANIFEST v{};
  if(!h.update(reinterpret_cast<const C::H::Byte*>(bytes),used)||!h.finish(v.digest))return false;
  v.extent=used;v.ready=true;m=v;return true;
 }
 bool read_staged(C::MANIFEST& m) noexcept {
  if(!closed||fault==FAULT::STAGED_READ||!read(m))return false;
  if(fault==FAULT::STAGED_HASH)m.digest.bytes[0]^=1;
  return true;
 }
 bool publish_no_replace() noexcept {
  if(!closed||existing||fault==FAULT::COLLISION)return false;
  published=true;existing=true;return true;
 }
 bool read_final(C::MANIFEST& m) noexcept {
  if(!published||fault==FAULT::FINAL_READ||!read(m))return false;
  if(fault==FAULT::FINAL_HASH)m.digest.bytes[0]^=1;
  return true;
 }
};
bool success() noexcept {
 MOCK b{};C::MANIFEST m{};
 if(!C::publish(records,b,m)||!m.ready||!b.published||m.extent!=b.used||b.calls!=256)return false;
 auto r=C::inspect(records,b.bytes,b.used);
 if(r.state!=C::STATE::EXACT||r.rows!=255||r.bytes!=b.used)return false;
 if(C::inspect(records,b.bytes,0).state!=C::STATE::HOLD)return false;
 const unsigned header=sizeof(D::HEADER)-1;
 for(unsigned i=0;i<header;++i)
  if(C::inspect(records,b.bytes,i).state!=C::STATE::HOLD)return false;
 unsigned offset=header;
 for(unsigned lap=1;lap<=255;++lap){
  D::ROW row{};if(!D::serialize(records,lap,row))return false;
  auto prefix=C::inspect(records,b.bytes,offset);
  if(prefix.state!=C::STATE::VERIFIED_PREFIX||prefix.rows!=lap-1||prefix.bytes!=offset)return false;
  auto torn=C::inspect(records,b.bytes,offset+row.size-1);
  if(torn.state!=C::STATE::VERIFIED_PREFIX||torn.rows!=lap-1||torn.bytes!=offset)return false;
  b.bytes[offset]^=1;
  auto corrupt=C::inspect(records,b.bytes,b.used);
  b.bytes[offset]^=1;
  if(corrupt.state!=C::STATE::CONTRADICTED||corrupt.rows!=lap-1)return false;
  offset+=row.size;
 }
 b.bytes[b.used]='X';
 if(C::inspect(records,b.bytes,b.used+1).state!=C::STATE::CONTRADICTED)return false;
 return offset==b.used;
}
bool failures() noexcept {
 constexpr FAULT faults[]={FAULT::BEGIN,FAULT::TORN,FAULT::FLUSH,FAULT::STAGED_READ,FAULT::STAGED_HASH,FAULT::COLLISION,FAULT::FINAL_READ,FAULT::FINAL_HASH};
 for(auto f:faults){
  MOCK b{};b.fault=f;C::MANIFEST m{};m.extent=777;m.digest.bytes[0]=123;
  if(C::publish(records,b,m)||m.ready||m.extent!=777||m.digest.bytes[0]!=123)return false;
  const bool after_publish=f==FAULT::FINAL_READ||f==FAULT::FINAL_HASH;
  if(b.published!=after_publish)return false;
  if(f==FAULT::TORN){
   auto r=C::inspect(records,b.bytes,b.used);
   if(r.state!=C::STATE::VERIFIED_PREFIX||r.rows!=1)return false;
  }
  if(f!=FAULT::BEGIN){
   const auto used=b.used,calls=b.calls;
   if(C::publish(records,b,m)||b.used!=used||b.calls!=calls)return false;
  }
 }
 return true;
}
int main(){return success()&&failures()?0:1;}
