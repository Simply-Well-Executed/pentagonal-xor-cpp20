// SPDX-License-Identifier: 0BSD
#include "../octadi/G_SHARP.hpp"
namespace G=SWE::OCTADI::G_SHARP;
constexpr bool byte_fixture(){
 for(int x=0;x<256;++x){
  for(int y=0;y<256;++y)
   if(G::QUALIFY(x,y)!=(x+y==255))return false;
 }
 return !G::QUALIFY(-1,0)&&!G::QUALIFY(256,0)&&!G::QUALIFY(0,-1);
}
constexpr bool wide_fixture(){
 G::WIDE<2> a{{0x123456789abcdef0ULL,1}},b{},c{};
 if(!G::LADDERDI(a,65,b)||b.limb[1]!=0||!G::LADDERDI(b,65,c))return false;
 if(c.limb[0]!=a.limb[0]||c.limb[1]!=a.limb[1])return false;
 const auto restored=G::UNORIENT(G::ORIENT(b,true));
 if(restored.limb[0]!=b.limb[0]||restored.limb[1]!=b.limb[1])return false;
 a.limb[1]=2;
 return !G::LADDERDI(a,65,b)&&!G::LADDERDI(a,64,b);
}
bool layouts(){
 constexpr char source[]=
 "a|b|c|d|SHORT|f|g|h\n"
 "b|b|c|d|LONG|f|g|h\n"
 "c|b|c|d|SHORT|f|g|h\n"
 "d|b|c|d|LONG|f|g|h\n"
 "e|b|c|d|SHORT|f|g|h\n"
 "f|b|c|d|LONG|f|g|h\n"
 "g|b|c|d|SHORT|f|g|h\n"
 "h|b|c|d|LONG|f|g|h\n"
 "i|b|c|d|SHORT|f|g|h\n";
 G::RECORD rows[9]{};
 if(!G::parse(source,sizeof(source)-1,rows))return false;
 const auto r=G::inspect(rows);
 if(!r.valid)return false;
 unsigned total=2166136261u,count=0;
 for(unsigned i=0;i<8;++i){
  unsigned fold=2166136261u;
  for(unsigned lap=0;lap<255;++lap){
   const auto row=rows[lap%9];
   for(unsigned j=0;j<row.size;++j)
    for(unsigned k=0;k<(i<2?2u:3u);++k){
     const unsigned complement=255u-static_cast<unsigned char>(row.data[j]);
     fold=(fold^complement)*16777619u;++count;
    }
  }
  if(r.folds[i]!=fold)return false;
  total=(total^fold)*16777619u;
 }
 return r.total==total&&r.transformations==count&&
 !G::parse(source,sizeof(source)-20,rows)&&
 !G::shape({"a|b|c|d|OTHER|f|g|h",17});
}
static_assert(wide_fixture());
int main(){return byte_fixture()&&wide_fixture()&&layouts()?0:1;}
