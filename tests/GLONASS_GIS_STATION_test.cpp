// SPDX-License-Identifier: 0BSD
#include "../include/GLONASS_GIS_STATION.hpp"
namespace S=GLONASS::GIS::STATION;
constexpr bool qualify() {
 S::Postal p{};
 if(!S::postal("01234",5,"0007",4,p)||p.digits[0]!='0'||p.digits[8]!='7'||p.digits[9])return false;
 if(S::postal("1234",4,"0007",4,p)||S::postal("12345",5,"00X7",4,p)||p.digits[0]!='0')return false;
 S::Rights rights{};
 if(S::admit(rights,S::Use::view,false))return false;
 rights.terms_revision=1;rights.permission[0]=S::Right::permitted;
 if(!S::admit(rights,S::Use::view,false)||S::admit(rights,S::Use::query,false)||S::admit(rights,S::Use::view,true))return false;
 rights.permission[5]=S::Right::permitted;
 if(!S::admit(rights,S::Use::view,true)||S::admit(rights,static_cast<S::Use>(6),false))return false;
 S::Witness a{1,2,3,4,S::Relation::original,true},b{1,2,5,4,S::Relation::mirror,true};
 if(!S::same_observation(a,b)||!S::same_revision(a,b))return false;
 b.revision=5;if(!S::same_observation(a,b)||S::same_revision(a,b))return false;
 b.lineage_verified=false;if(S::same_observation(a,b))return false;
 S::Batch batch{};S::Receipt r{1,0,1,1,1,1};
 if(!batch.append(r)||batch.append(r)||batch.rows[0].state!=S::State::hold)return false;
 r.record=2;if(batch.append(r))return false;
 for(S::U64 i=2;i<=64;++i){r.record=i;r.receipt=i;if(!batch.append(r))return false;}
 r.record=65;r.receipt=65;if(batch.append(r)||batch.count!=64)return false;
 return !batch.rows[0].geometry_verified&&!batch.rows[0].hydraulic_verified;
}
static_assert(qualify());
int main(){return qualify()?0:1;}
