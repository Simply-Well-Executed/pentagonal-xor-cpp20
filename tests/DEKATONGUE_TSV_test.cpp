// SPDX-License-Identifier: 0BSD
#include "../hendecadi/DEKATONGUE_TSV.hpp"
namespace H=SWE::HENDECADI;
namespace D=H::DEKATONGUE;
template<unsigned N> constexpr H::RECORD rec(const char (&s)[N]) noexcept{return {s,N-1};}
constexpr H::RECORD records[9]={
 rec("1|2|3|A|LONG|4|5|6"),rec("2|3|4|B|SHORT|5|6|7"),
 rec("3|4|5|C|LONG|6|7|8"),rec("4|5|6|D|SHORT|7|8|9"),
 rec("5|6|7|E|LONG|8|9|0"),rec("6|7|8|F|SHORT|9|0|1"),
 rec("7|8|9|G|LONG|0|1|2"),rec("8|9|0|H|SHORT|1|2|3"),
 rec("9|0|1|I|LONG|2|3|4")
};
constexpr bool golden() noexcept {
 D::ROW row{};
 constexpr char expected[]="1\t1\t18\tce83cd83cc83be83b3b0b1b883cb83ca83c9\teea7eda7eca7bea7b7b4b5bca7efa7eea7ed\t1\tNA\tPASS\n";
 if(!D::serialize(records,1,row)||row.size!=sizeof(expected)-1)return false;
 for(unsigned i=0;i<row.size;++i)if(row.data[i]!=expected[i])return false;
 return true;
}
bool laps() noexcept {
 for(unsigned lap=1;lap<=255;++lap){
  D::ROW row{};
  if(!D::serialize(records,lap,row)||!D::verify_row(records,lap,row))return false;
  unsigned tabs=0;
  for(unsigned j=0;j<row.size;++j)if(row.data[j]=='\t')++tabs;
  if(tabs!=7||row.data[row.size-1]!='\n')return false;
  for(unsigned j=0;j<row.size;++j){
   auto bad=row;bad.data[j]=char(bad.data[j]^1);
   if(D::verify_row(records,lap,bad))return false;
  }
  auto bad=row;--bad.size;if(D::verify_row(records,lap,bad))return false;
  bad=row;bad.size=D::CAP+1;if(D::verify_row(records,lap,bad))return false;
  if(lap<255&&D::verify_row(records,lap+1,row))return false;
 }
 return true;
}
bool negative() noexcept {
 D::ROW row{};
 if(!D::serialize(records,1,row))return false;
 auto prior=row;
 if(D::serialize(records,0,row)||D::serialize(records,256,row))return false;
 if(row.size!=prior.size)return false;
 for(unsigned i=0;i<D::CAP;++i)if(row.data[i]!=prior.data[i])return false;
 char max[H::MAX_RECORD]{};
 constexpr char prefix[]="1|2|3|",suffix[]="|LONG|4|5|6";
 unsigned at=0;
 for(unsigned i=0;i<sizeof(prefix)-1;++i)max[at++]=prefix[i];
 while(at<H::MAX_RECORD-(sizeof(suffix)-1))max[at++]='A';
 for(unsigned i=0;i<sizeof(suffix)-1;++i)max[at++]=suffix[i];
 H::RECORD wide[9]{};
 for(unsigned i=0;i<9;++i)wide[i]=records[i];
 wide[0]={max,at};
 return D::serialize(wide,1,row)&&row.size<=D::CAP&&D::verify_row(wide,1,row);
}
static_assert(golden());
int main(){return golden()&&laps()&&negative()?0:1;}
