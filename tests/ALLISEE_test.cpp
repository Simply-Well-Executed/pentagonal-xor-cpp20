// SPDX-License-Identifier: 0BSD
#include "../shared/ALLISEE_BLOB.hpp"
namespace A=GLONASS::ALLISEE;
namespace B=A::BINARY;
constexpr bool fixture(){
 A::S::ROW row{{8,35,2,17,0},1,2,3,0,0,0,false};
 A::T::CLOCK clock{4,A::T::FS_PER_SECOND-1};
 A::FRAME f{};if(!A::present(row,1,2,clock,3,f)||!A::verify(f,row,1,2,clock,3))return false;
 unsigned seen=0;
 for(unsigned p=0;p<5;++p)for(unsigned i=0;i<A::COUNT[p];++i){
  unsigned axis=A::AXIS[p][i];if(seen&(1u<<axis))return false;seen|=1u<<axis;
 }
 if(seen!=2047)return false;
 for(unsigned p=0;p<6;++p)for(unsigned i=0;i<3;++i){auto bad=f;bad.face[p].lane[i]^=1;
  if(A::verify(bad,row,1,2,clock,3))return false;}
 if(!A::T::ADD(clock,1)||clock.seconds!=5||clock.femtoseconds)return false;
 if(A::verify(f,row,1,2,clock,3))return false;
 if(A::present(row,1,2,{0,A::T::FS_PER_SECOND},3,f))return false;
 A::S::I::WITNESS w[7]{};for(unsigned i=0;i<7;++i)w[i]={true,true};
 unsigned char bytes[]{0,255,0,42};
 A::BLOB_VIEW v{{1,2,3,4,5,8,4,A::VALUE::PRESENT},bytes};
 B::BLOB<8> b{};if(!B::copy(v,w,b))return false;
 for(unsigned i=0;i<7;++i){w[i].present=false;if(A::admit(v,w)!=A::STATUS::HOLD)return false;
  w[i].present=true;w[i].value=false;if(A::admit(v,w)!=A::STATUS::CONTRADICTED)return false;w[i].value=true;}
 unsigned char part[2]{};if(!B::read(b,1,2,part,2)||part[0]!=255||part[1]!=0||!B::verify_read(b,1,part,2))return false;
 if(B::read(b,3,2,part,2)||B::read(b,0,2,part,1))return false;
 B::FOLD<8> fold{};B::BLOB<8> restored{};
 if(!B::fold(b,fold)||!B::restore(fold,b,restored)||!B::exact(b,restored))return false;
 for(unsigned i=0;i<4;++i){auto bad=fold;bad.value.bytes[i]^=1;if(B::restore(bad,b,restored))return false;}
 v.type.length=0;v.bytes=nullptr;
 if(!B::copy(v,w,b)||!B::fold(b,fold)||!B::restore(fold,b,restored))return false;
 v.type.value=A::VALUE::SQL_NULL;if(A::admit(v,w)!=A::STATUS::HOLD)return false;
 v.type.value=A::VALUE::MISSING;if(A::admit(v,w)!=A::STATUS::HOLD)return false;
 v.type.value=A::VALUE::PRESENT;v.type.length=9;if(A::admit(v,w)!=A::STATUS::INVALID)return false;
 A::SHORTCUT s{1,2,3,4,5};auto t=s;t.generation++;if(A::same(s,t)||!A::same(s,s))return false;
 return true;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
