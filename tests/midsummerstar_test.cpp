// SPDX-License-Identifier: 0BSD
#include "../shared/MIDSUMMERSTAR.hpp"
namespace {
namespace S=GLONASS::SUMSTAR;
namespace M=GLONASS::SUMMARIZATION;
namespace F=GLONASS::MIDSUMMERSTAR;
constexpr void copy(char(&out)[41],const char* in)noexcept{for(unsigned i=0;i<41;++i)out[i]=in[i];}
constexpr S::CONTEXT context()noexcept{
 S::CONTEXT c{};copy(c.head,"64a5c34a8ca0f0a0fbc1b9ff5034bb30885f49ad");
 copy(c.execution,"83e2e12f10d9ec44cbe95ef866f281838551817f");
 copy(c.tree,"e16d40701d09f1f0f52c3f42af4b9d2421d474c1");
 c.transaction=1;c.revision=1;c.protocol=1;return c;
}
// Synthetic provider only. The deliberately artificial tree/context is
// not a claim about the actual execution tree or native qualification.
struct VERIFY{
 bool evidence=true,summary=true,independent_check=true;
 constexpr bool verify(const S::WITNESS&)const noexcept{return evidence;}
 constexpr bool verify_summary(const S::WITNESS&,const M::RECORD&)const noexcept{return summary;}
 constexpr bool independent(const S::CONTEXT&,const S::WITNESS*,unsigned)const noexcept{return independent_check;}
};
constexpr void setup(S::WITNESS(&w)[5],const S::CONTEXT&c)noexcept{
 for(unsigned i=0;i<5;++i){w[i].context=c;w[i].face=static_cast<S::FACE>(i);w[i].state=S::STATE::PASS;
 w[i].source=i+1;w[i].observer=i+10;w[i].sequence=i+1;
 copy(w[i].evidence,"e69de29bb2d1d6434b8b29ae775ad8c2e48c5391");w[i].evidence[0]=static_cast<char>('a'+i);}
}
constexpr bool regression()noexcept{
 const auto c=context();S::WITNESS w[5]{};setup(w,c);VERIFY v{};M::RECORD summary{};
 if(!M::derive(c,w,4,v,summary)||summary.passed!=15)return false;
 if(S::evaluate(c,nullptr,0,v).state!=S::STATE::HOLD||S::evaluate(c,w,4,v).state!=S::STATE::HOLD)return false;
 if(F::qualify(c,w,5,summary,v)!=S::STATE::PASS)return false;
 if(F::qualify(c,w,4,summary,v)!=S::STATE::HOLD)return false;
 w[1].state=S::STATE::REJECTED;if(F::qualify(c,w,5,summary,v)!=S::STATE::REJECTED)return false;setup(w,c);
 w[1].source=w[0].source;if(F::qualify(c,w,5,summary,v)!=S::STATE::REJECTED)return false;setup(w,c);
 w[1].face=w[0].face;if(F::qualify(c,w,5,summary,v)!=S::STATE::REJECTED)return false;setup(w,c);
 w[1].context.execution[0]='0';if(F::qualify(c,w,5,summary,v)!=S::STATE::REJECTED)return false;setup(w,c);
 w[1].context.revision++;if(F::qualify(c,w,5,summary,v)!=S::STATE::REJECTED)return false;setup(w,c);
 w[1].sequence=10;if(F::qualify(c,w,5,summary,v)!=S::STATE::REJECTED)return false;setup(w,c);
 w[4].observer=w[0].observer;if(F::qualify(c,w,5,summary,v)!=S::STATE::REJECTED)return false;setup(w,c);
 auto bad=summary;bad.passed=7;if(F::qualify(c,w,5,bad,v)!=S::STATE::REJECTED)return false;
 v.independent_check=false;if(F::qualify(c,w,5,summary,v)!=S::STATE::HOLD)return false;v.independent_check=true;
 v.summary=false;if(F::qualify(c,w,5,summary,v)!=S::STATE::HOLD)return false;v.summary=true;
 v.evidence=false;if(F::qualify(c,w,5,summary,v)!=S::STATE::REJECTED)return false;
 return GLONASS::SUMTINGSTAR::index({4,1})==9&&GLONASS::SUMTINGSTAR::index({5,0})==10&&
 GLONASS::SUMDINGTINGSTAR::adjacent(0,4)&&!GLONASS::SUMDINGTINGSTAR::adjacent(0,2);
}
static_assert(regression());
static_assert(F::RELEASE_HOLD&&S::RELEASE_HOLD);
}
int main(){return regression()?0:1;}
