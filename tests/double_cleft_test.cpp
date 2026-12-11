// SPDX-License-Identifier: 0BSD
#include "../shared/DOUBLE_CLEFT.hpp"
namespace D=GLONASS::DOUBLE_CLEFT;
namespace H=D::H;namespace T=D::T;
constexpr bool geometry_fixture(){
 D::M::Point p{D::C::make(3,2),D::C::make(-5,3),D::C::make(0,1)};
 for(unsigned m=0;m<4;++m){
  D::M::Point f{},r{};
  if(!D::fold(p,m,f)||!D::unfold(f,m,r)||!D::M::equal(p,r))return false;
  for(unsigned q=0;q<4;++q){
   if(D::slot(D::slot(q,m),m)!=q)return false;
   for(unsigned rev=0;rev<2;++rev)for(unsigned step=0;step<=8;++step){
    D::A::MINZA::VIEW out{};auto t=D::A::TORQUE{q,rev!=0};
    auto base=D::A::MINZA::view(step,t);
    if(!D::automation_view(t,step,D::config(m),out)||out.station!=base.station||
       out.diamond!=base.diamond||out.point.x!=base.point.x||out.point.y!=base.point.y||out.point.z!=base.point.z)return false;
   }
   for(unsigned a=1;a<=24;++a){
    T::ROUTE route{a,{1,2,3},4,5,3,{q,false}},back{};
    D::ROUTE_VIEW v{};
    if(!D::route(route,D::config(m),v)||!D::recover(v,route,D::config(m),back)||!T::same(route,back))return false;
    v.folded_slot^=1;if(D::recover(v,route,D::config(m),back))return false;
   }
  }
 }
 return true;
}
static_assert(geometry_fixture());
bool spectral_fixture(){
 H::WINDOW w{};w.period_ns=1000000000ULL;w.sync_record=99;
 for(unsigned i=0;i<H::N;++i){
  auto& e=w.ecg[i];e.provenance={1,2,3,4,5,100+i,6,i,i*w.period_ns};
  for(unsigned j=0;j<8;++j)e.channel[j]={static_cast<H::H::LEAD>(j),e.provenance,static_cast<H::I>(i)-static_cast<H::I>(j),true,false};
  w.respiration[i]={{7,8,3,9,10,200+i,11,i,i*w.period_ns},12,13,99,static_cast<H::I>(i%3),true,false};
 }
 for(unsigned ch=0;ch<H::CHANNELS;++ch){
  H::I in[4][H::N]{};H::SPECTRUM expected{},out[4]{};
  for(auto& v:in)if(!D::samples(w,ch,v))return false;
  if(H::spectrum(in[0],expected)!=H::STATUS::EXACT)return false;
  for(unsigned m=0;m<4;++m){
   D::STATS s{};if(D::batch(in,D::config(m),out,s)!=D::STATUS::EXACT)return false;
   const unsigned count=m==0?4:m==3?1:2;
   if(s.evaluations!=count||s.hits!=4-count)return false;
   for(auto& v:out)if(!D::same_spectrum(v,expected))return false;
  }
  in[3][0]++;
  D::STATS s{};H::SPECTRUM different{};
  if(H::spectrum(in[3],different)!=H::STATUS::EXACT||
     D::batch(in,D::config(3),out,s)!=D::STATUS::EXACT||s.evaluations!=2||
     !D::same_spectrum(out[3],different))return false;
  in[3][0]=H::INPUT_BOUND+1;
  if(D::batch(in,D::config(3),out,s)!=D::STATUS::INVALID||
     !D::same_spectrum(out[3],different)||s.evaluations!=2)return false;
 }
 w.respiration[0].artifact=true;H::I samples[H::N]{};
 return !D::samples(w,14,samples);
}
int main(){return geometry_fixture()&&spectral_fixture()?0:1;}
