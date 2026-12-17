// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_REEL_TIME.hpp"
namespace R=GLONASS::CONCERTO::REEL_TIME;
namespace C=GLONASS::CONCERTO;
struct V {bool yes{};constexpr bool verify(const R::PREFIX&,C::U)const noexcept{return yes;}};
int main(){
 R::ROOT a{1,{}},b{2,{}};a.seal.bytes[0]=1;b.seal.bytes[0]=2;
 R::STATE initial{};initial.current=a;
 R::RECORD log[3]={{7,1,R::OP::BEGIN,a,a},{7,2,R::OP::REDO,a,b},{7,3,R::OP::COMMIT,b,b}};
 R::Byte bytes[3*R::SIZE]{};
 for(unsigned i=0;i<3;++i){R::FRAME f{};if(!R::encode(log[i],f))return 1;
 for(C::U j=0;j<R::SIZE;++j)bytes[i*R::SIZE+j]=f.bytes[j];}
 R::PREFIX p{};R::RECORD undo{};
 if(R::scan(bytes,2*R::SIZE,log,3,initial,p)!=R::STATUS::HOLD||p.verified_lsn!=2||
 R::propose_undo(p,undo)!=R::STATUS::EXACT||!R::same(undo.after,a))return 2;
 auto s=p.state;if(R::replay(undo,s)!=R::STATUS::EXACT||s.active||!R::same(s.current,a))return 3;
 for(C::U n=1;n<R::SIZE;++n)
 if(R::scan(bytes,2*R::SIZE+n,log,3,initial,p)!=R::STATUS::HOLD||p.tail!=n||p.verified_lsn!=2||R::propose_undo(p,undo)!=R::STATUS::HOLD)return 4;
 if(R::scan(bytes,sizeof(bytes),log,3,initial,p)!=R::STATUS::EXACT||p.verified_lsn!=3||
 R::admit(p,2,b,V{true})!=R::STATUS::HOLD||R::admit(p,3,b,V{})!=R::STATUS::HOLD||
 R::admit(p,3,b,V{true})!=R::STATUS::EXACT)return 5;
 for(C::U i=0;i<sizeof(bytes);++i){bytes[i]^=1;
 if(R::scan(bytes,sizeof(bytes),log,3,initial,p)!=R::STATUS::REJECTED||p.verified_lsn!=3)return 6;
 bytes[i]^=1;}
 R::RECORD decoded{};if(!R::decode(bytes,R::SIZE,decoded)||decoded.lsn!=1||
 !R::same(decoded.before,a))return 7;
 return R::RELEASE_HOLD&&!R::NATIVE_WRITE_PERMITTED&&!R::DURABLE?0:8;
}
