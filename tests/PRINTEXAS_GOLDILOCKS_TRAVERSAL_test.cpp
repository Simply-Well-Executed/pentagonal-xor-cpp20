// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_GOLDILOCKS_TRAVERSAL.hpp"
#include "../shared/PRINTEXAS/PRINTEXAS_ERROR_MARK.hpp"
#include "../shared/PRINTEXAS/PRINTEXAS_GOLDILOCKS_HOPSCOTCH.hpp"
namespace G=PRINTEXAS::GOLDILOCKS;namespace T=G::TRAVERSAL;
static_assert(G::ROOMS==128);
static_assert(G::capacity(G::LEVEL::FLAT)==128);
static_assert(G::capacity(G::LEVEL::HOUSE)==16384);
static_assert(G::capacity(G::LEVEL::MANSION)==2097152);
// Independent nested-loop odometer (no division/modulo coordinate oracle).
bool full(G::LEVEL level,unsigned floors,unsigned wings){
 T::CURSOR c{};T::BATCH b{};const unsigned end=128*floors*wings;
 if(!T::start(level,0,end,c))return false;
 unsigned room=0,floor=0,wing=0,index=0;
 while(index<end){
  if(T::step(c,127,b)!=G::STATUS::ACCEPTED||b.first!=index||!b.count||b.count>127)return false;
  for(unsigned i=0;i<b.count;++i){
   const auto& v=b.coordinates[i];unsigned back=~0u;
   if(v.room!=room||v.floor!=floor||v.wing!=wing||v.serial||v.source||v.revision||v.length||v.kind||v.seal||
    !G::ordinal(level,v,back)||back!=index)return false;
   ++index;if(++room==128){room=0;if(++floor==floors){floor=0;++wing;}}
  }
 }
 return wing==wings&&c.next==end&&T::step(c,1,b)==G::STATUS::EMPTY;
}
constexpr bool boundaries(){
 T::CURSOR c{};T::BATCH b{};
 if(!T::start(G::LEVEL::MANSION,16383,16385,c)||T::step(c,128,b)!=G::STATUS::ACCEPTED||
  b.count!=2||b.coordinates[0].room!=127||b.coordinates[0].floor!=127||
  b.coordinates[1].wing!=1||b.coordinates[1].room||b.coordinates[1].floor)return false;
 if(T::step(c,1,b)!=G::STATUS::EMPTY||b.count!=2)return false;
 if(T::start(G::LEVEL::FLAT,0,129,c)||T::start(G::LEVEL::HOUSE,2,1,c)||c.next!=16385)return false;
 if(T::step(c,129,b)!=G::STATUS::CONTRADICTED||b.count!=2)return false;
 return true;
}
static_assert(boundaries());
namespace E=PRINTEXAS::ERROR_MARK;namespace H=G::HOPSCOTCH;
constexpr bool error_mark_witness(){
 const E::MATRIX b{{{1,0,0,1},{0,1,1,0},{1,0,1,0},{0,1,0,1}}};
 const auto report=E::inspect(b);
 if(report.determinant||report.marks!=(E::EM01_CAPACITY|E::EM02_INFORMATION|E::EM03_NO_INVERSE))return false;
 for(auto maximum:report.maximum)if(maximum!=510)return false;
 // Independent ordinary product oracle for the frozen 4x4 example.
 const unsigned expected[4][4]={{4,6,5,5},{12,14,13,13},{20,22,21,21},{28,30,29,29}};
 for(unsigned i=0;i<4;++i){
  const unsigned a=4*i+1,c=a+1,d=a+2,e=a+3;
  const unsigned row[]={a+d,c+e,c+d,a+e};
  for(unsigned j=0;j<4;++j)if(row[j]!=expected[i][j])return false;
 }
 // Independent collision witness: both row vectors map to (2,2,2,2).
 const unsigned u[]={1,1,1,1},v[]={2,2,0,0};
 for(unsigned j=0;j<4;++j){
  unsigned a=0,c=0;for(unsigned i=0;i<4;++i){a+=u[i]*b.a[i][j];c+=v[i]*b.a[i][j];}
  if(a!=c)return false;
 }
 E::VECTOR sentinel{{99,98,97,96}},out=sentinel,in{{1,2,3,4}};
 if(E::tx(b,in,out)!=report.marks||!E::equal(out,sentinel)||
    E::rx(b,in,out)!=report.marks||!E::equal(out,sentinel))return false;
 const E::MATRIX p{{{0,1,0,0},{0,0,1,0},{0,0,0,1},{1,0,0,0}}};
 E::VECTOR encoded{},decoded{};
 if(E::tx(p,in,encoded)||!E::equal(encoded,{{4,1,2,3}})||
    E::rx(p,encoded,decoded)||E::reconcile(in,decoded))return false;
 if(E::tx(p,{{256,0,0,0}},out)!=E::EM01_CAPACITY||!E::equal(out,sentinel))return false;
 auto invalid=p;invalid.a[0][0]=2;
 return E::inspect(invalid).marks==E::INVALID_DOMAIN&&E::reconcile(in,encoded)==E::EM04_RECONCILIATION;
}
static_assert(error_mark_witness());
// Independent full binary-operator census. Count one 1 per row/column
// without using determinant or the implementation's qualification proof.
bool matrix_census(){
 unsigned passed=0;
 for(unsigned mask=0;mask<65536;++mask){
  E::MATRIX m{};unsigned rows[4]{},cols[4]{};
  for(unsigned i=0;i<4;++i)for(unsigned j=0;j<4;++j){
   const unsigned bit=(mask>>(4*i+j))&1u;m.a[i][j]=bit;rows[i]+=bit;cols[j]+=bit;
  }
  bool expected=true;for(unsigned i=0;i<4;++i)if(rows[i]!=1||cols[i]!=1)expected=false;
  const auto r=E::inspect(m);
  if((r.marks==0)!=expected)return false;
  if(expected){
   ++passed;E::VECTOR in{{0,1,254,255}},a{},b{};
   if(E::tx(m,in,a)||E::rx(m,a,b)||!E::equal(in,b))return false;
  }
 }
 return passed==24;
}
constexpr bool hopscotch_witness(){
 const unsigned order[]={0,3,6,1,4,7,2,5};
 bool seen[128]{};unsigned cells[4]{},yin[4]{},yang[4]{};
 for(unsigned i=0;i<128;++i){
  H::ROUTE r{},back{};unsigned k=999;
  const unsigned slot=i/16,c=slot%4,p=order[slot],source=16*p+i%16;
  if(!H::plan(i,r)||r.partition!=p||r.offset!=i%16||
     r.source!=source||static_cast<unsigned>(r.cell)!=c||seen[source]||
     !H::reverse(r,k)||k!=i||!H::from_source(source,back)||
     back.cell!=r.cell||back.partition!=r.partition||back.offset!=r.offset||back.source!=source)return false;
  seen[source]=true;++cells[c];if(p<4)++yin[c];else ++yang[c];
 }
 for(bool s:seen)if(!s)return false;
 for(unsigned i=0;i<4;++i)if(cells[i]!=32||yin[i]!=16||yang[i]!=16)return false;
 H::ROUTE r{};if(!H::plan(127,r))return false;
 if(H::plan(128,r)||H::from_source(128,r)||r.source!=95)return false;
 unsigned sentinel=777;auto bad=r;bad.source^=1;
 if(H::reverse(bad,sentinel)||sentinel!=777)return false;
 bad=r;bad.cell=static_cast<H::CELL>(4);
 if(H::reverse(bad,sentinel)||sentinel!=777)return false;
 bad=r;bad.partition=8;if(H::reverse(bad,sentinel)||sentinel!=777)return false;
 bad=r;bad.offset=16;return !H::reverse(bad,sentinel)&&sentinel==777;
}
static_assert(hopscotch_witness());
int main(){
 if(!full(G::LEVEL::FLAT,1,1)||!full(G::LEVEL::HOUSE,128,1)||!full(G::LEVEL::MANSION,128,128))return 1;
 return matrix_census()&&hopscotch_witness()?0:2;
}
