// SPDX-License-Identifier: 0BSD
#include "../hendecadi/HENDECADI_NATIVE.hpp"
namespace H=SWE::HENDECADI;
template<unsigned N> constexpr H::RECORD rec(const char (&s)[N]) noexcept {
 return {s,N-1};
}
constexpr H::RECORD source[9]={
 rec("1|2|3|A_1|SHORT|4|5|6"),rec("2|3|4|B|LONG|5|6|7"),
 rec("3|4|5|C|SHORT|6|7|8"),rec("4|5|6|D|LONG|7|8|9"),
 rec("5|6|7|E|SHORT|8|9|0"),rec("6|7|8|F|LONG|9|0|1"),
 rec("7|8|9|G|SHORT|0|1|2"),rec("8|9|0|H|LONG|1|2|3"),
 rec("9|0|1|I|SHORT|2|3|4")
};
bool all_laps() noexcept {
 unsigned count[9]{},logical=0;
 for(unsigned lap=1;lap<=255;++lap){
  H::WITNESS w{};
  if(!H::witness(source,lap,w))return false;
  const unsigned index=(lap-1)%9;
  ++count[index];logical+=lap;
  if(w.lap!=lap||w.record!=index+1||w.bytes!=source[index].size||
     w.atmoseconds_logical!=logical)return false;
  for(unsigned j=0;j<w.bytes;++j){
   unsigned x=static_cast<unsigned char>(source[index].data[j]);
   unsigned expected=255-x,wrapped=0;
   for(unsigned bit=0;bit<8;++bit){
    const unsigned mask=1u<<bit;
    if((expected&mask)||(36u&mask))wrapped+=mask;
    if(((x>>bit)&1u)+((w.xor_bytes[j]>>bit)&1u)!=1u)return false;
   }
   if(w.xor_bytes[j]!=expected||w.or_bytes[j]!=wrapped)return false;
  }
 }
 for(unsigned i=0;i<9;++i)if(count[i]!=(i<3?29u:28u))return false;
 return logical==32640;
}
constexpr bool grammar() noexcept {
 return H::valid(source[0])&&H::valid(source[1])&&
 !H::valid({})&&!H::valid(rec("1|2|3|a|SHORT|4|5|6"))&&
 !H::valid(rec("1|2|3|A|OTHER|4|5|6"))&&
 !H::valid(rec("1||3|A|SHORT|4|5|6"))&&
 !H::valid(rec("1|2|3|A|SHORT|4|5"))&&
 !H::valid(rec("1|2|3|A|SHORT|4|5|6|7"))&&
 !H::valid(rec("1|2|3|A|SHORT|4|5|x"))&&
 !H::valid(rec("1|2|3|A|LONG|4|5|6\r"));
}
bool unchanged(const H::WITNESS& a,const H::WITNESS& b) noexcept {
 if(a.lap!=b.lap||a.record!=b.record||a.bytes!=b.bytes||
    a.atmoseconds_logical!=b.atmoseconds_logical)return false;
 for(unsigned i=0;i<H::MAX_RECORD;++i)
  if(a.xor_bytes[i]!=b.xor_bytes[i]||a.or_bytes[i]!=b.or_bytes[i])return false;
 return true;
}
bool negative() noexcept {
 H::WITNESS w{};
 if(!H::witness(source,1,w))return false;
 const auto prior=w;
 if(H::witness(source,0,w)||!unchanged(w,prior))return false;
 if(H::witness(source,256,w)||!unchanged(w,prior))return false;
 H::RECORD bad[9]{};
 for(unsigned i=0;i<9;++i)bad[i]=source[i];
 bad[8]=rec("invalid");
 if(H::witness(bad,1,w)||!unchanged(w,prior))return false;
 char boundary[H::MAX_RECORD+1]{};
 constexpr char prefix[]="1|2|3|";
 constexpr char suffix[]="|LONG|4|5|6";
 unsigned at=0;
 for(unsigned i=0;i<sizeof(prefix)-1;++i)boundary[at++]=prefix[i];
 while(at<H::MAX_RECORD-(sizeof(suffix)-1))boundary[at++]='A';
 for(unsigned i=0;i<sizeof(suffix)-1;++i)boundary[at++]=suffix[i];
 return at==H::MAX_RECORD&&H::valid({boundary,at})&&!H::valid({boundary,at+1});
}
static_assert(grammar()&&H::canary());
int main(){return all_laps()&&grammar()&&negative()?0:1;}
