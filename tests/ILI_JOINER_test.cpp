// SPDX-License-Identifier: 0BSD
#include "../shared/ZODIARA_ILI_JOINER.hpp"
#include "../shared/SUNGMISTAR_ILI_JOINER.hpp"
namespace J=GLONASS::ILI_JOINER;
namespace S=GLONASS::SUMINSTAR::JOINER;
namespace Z=GLONASS::ZODIARA::JOINER;
namespace G=PRINTEXAS::SUNGMISTAR::JOINER;
constexpr bool fixture(){
 J::EVENT prior{1,1,35,1,0,{1,8},{1,35},J::KIND::PARENT,J::STATE::INFERRED,0};
 auto reviewed=prior;reviewed.revision=2;reviewed.source=2;reviewed.review=1;reviewed.state=J::STATE::ATTESTED;
 J::EVENT marriage{2,1,36,3,0,{1,27},{1,3},J::KIND::MARRIAGE,J::STATE::ATTESTED,0};
 J::EVENT rows[]{reviewed,marriage,prior};
 S::INDEX<3> db{};if(!db.load(rows,3))return false;
 J::EVENT got{};if(!db.find(1,2,got)||!J::same(got,reviewed))return false;
 Z::QUERY q{{1,8},{1,35},J::KIND::PARENT,0};
 Z::ANSWER<3> a{};if(!Z::execute(db,q,a)||a.count!=2||!Z::verify(db,q,a))return false;
 auto bad=a;bad.count=1;if(Z::verify(db,q,bad))return false;
 bad=a;bad.rows[0].state=J::STATE::ATTESTED;if(Z::verify(db,q,bad))return false;
 q={{1,35},{1,8},J::KIND::PARENT,0};if(!Z::execute(db,q,a)||a.count)return false;
 q={{1,3},{1,27},J::KIND::MARRIAGE,0};if(!Z::execute(db,q,a)||a.count!=1||!Z::verify(db,q,a))return false;
 q={{2,3},{1,27},J::KIND::MARRIAGE,0};if(!Z::execute(db,q,a)||a.count)return false;
 G::FOLD f{};if(!G::fold(reviewed,f)||!G::restore(f,reviewed,got)||!J::same(got,reviewed))return false;
 for(unsigned i=0;i<J::WIDTH;++i){auto t=f;t.lane[i]^=1;if(G::restore(t,reviewed,got)||!J::same(got,reviewed))return false;}
 auto t=f;t.protocol^=1;if(G::restore(t,reviewed,got))return false;
 J::WIRE w{};if(!J::encode(reviewed,w)||!J::decode(w,got)||!J::same(got,reviewed))return false;
 w.lane[10]=0x100000001ULL;if(J::decode(w,got))return false;
 auto invalid=prior;invalid.right=invalid.left;if(J::encode(invalid,w))return false;
 S::INDEX<3> duplicate{};rows[1]=rows[0];if(duplicate.load(rows,3))return false;
 return J::GLYPH[1]==U'\u0141'&&J::UTF8[2]==0x81&&PRINTEXAS::SUNGMISTAR::B::GLYPH[1]==U'\u0142';
}
static_assert(fixture());
int main(){return fixture()?0:1;}
