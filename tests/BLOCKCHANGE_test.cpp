// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE.hpp"
namespace C=GLONASS::BLOCKCHANGE;
constexpr bool fixtures(){
 C::F::VALUE v{{4,3},8,12,34};
 C::F::FRAME f{};C::H::Digest d{};
 if(!C::F::encode(v,f)||!C::F::digest(f.bytes,f.size,d))return false;
 C::PAGE p{{1,2,3,4},0,f.size,1,d,C::STATE::RESIDENT};
 C::TABLE<2> t{};unsigned slot=99;
 if(!C::insert(t,p)||C::insert(t,p)||!C::locate(t,p.key,slot)||slot!=0)return false;
 auto q=p;q.key.datum=5;
 if(C::insert(t,q))return false;
 q.offset=p.extent;
 if(!C::insert(t,q))return false;
 C::F::FRAME prepared{};
 if(!C::prepare(p,v,prepared)||!C::begin_writeback(p,prepared))return false;
 if(C::acknowledge_persistence(p,1)!=C::STATUS::HOLD||
 C::evict(p)!=C::STATUS::HOLD||p.state!=C::STATE::WRITEBACK_PENDING)return false;
 return C::qualification(nullptr,nullptr,nullptr,nullptr)==C::STATUS::HOLD&&C::RELEASE_HOLD;
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
