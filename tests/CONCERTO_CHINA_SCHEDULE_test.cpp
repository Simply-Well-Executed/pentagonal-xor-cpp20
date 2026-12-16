// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_CHINA_SCHEDULE.hpp"
namespace C=GLONASS::CONCERTO;
namespace G=C::GREGORIAN;
namespace X=C::TEMPORAL;
namespace S=C::CHINA_SCHEDULE;
int main(){
 // Synthetic only: no claim about actual Chinese calendar dates or holidays.
 C::U start=0;if(!G::ordinal({2026,1,1},start))return 1;
 S::ROW rows[]={{start,29,1,1,false,{}},{start+29,30,1,1,true,{}},
 {start+59,29,1,2,false,{}}};
 S::TABLE t{S::KIND::LUNISOLAR_MONTHS,1,2,3,4,5,rows,3};
 S::H::Digest seal{};if(!S::digest(t,seal)||S::admit(t,nullptr)!=S::STATUS::HOLD)return 2;
 X::IDENTITY id{{1,2,3,4},5,6,X::ROLE::EVENT};
 X::BASIS basis{7,8,9,X::SCALE::LOGICAL_ELAPSED};
 G::EPOCH epoch{basis,{2026,1,1},10,11};
 X::RECORD r{id,basis,{29*86400ULL,1},true},back{};
 S::VIEW v{};
 if(S::project(r,epoch,t,&seal,v)!=S::STATUS::EXACT||!v.intercalary||v.day!=1||
 S::recover(v,epoch,t,&seal,back)!=S::STATUS::EXACT||!X::same(back.elapsed,r.elapsed))return 3;
 auto wrong=v;wrong.day=2;
 if(S::recover(wrong,epoch,t,&seal,back)!=S::STATUS::REJECTED||!X::same(back.elapsed,r.elapsed))return 4;
 rows[1].start++;
 if(S::admit(t,&seal)!=S::STATUS::REJECTED)return 5;
 rows[1].start--;
 t.revision++;
 if(S::admit(t,&seal)!=S::STATUS::REJECTED)return 6;
 t.revision--;
 r.elapsed.seconds=88*86400ULL;
 if(S::project(r,epoch,t,&seal,v)!=S::STATUS::HOLD)return 7;
 S::ROW work[]={{start,1,0,0,false,S::WORK::REST},{start+1,1,0,0,false,S::WORK::WORKING}};
 S::TABLE w{S::KIND::WORK_DAYS,6,2,3,4,5,work,2};
 S::H::Digest ws{};if(!S::digest(w,ws))return 8;
 r.elapsed={86400,0};
 if(S::project(r,epoch,w,&ws,v)!=S::STATUS::EXACT||v.work!=S::WORK::WORKING||
 S::recover(v,epoch,w,&ws,back)!=S::STATUS::EXACT||!X::same(r.elapsed,back.elapsed))return 9;
 work[0].intercalary=true;
 if(S::valid(w))return 10;
 return S::SOURCE_DATA_VERIFIED||!S::RELEASE_HOLD?11:0;
}
