// SPDX-License-Identifier: 0BSD
#include "../../shared/sociology/CATS_CRADLE_TEMPORAL_R03.hpp"
namespace A=SWE::sociology::CRADLE_R03;
namespace C=A::C;
namespace X=A::X;
namespace H=C::H;
constexpr X::RECORD record(A::U sec,A::U fs,A::U rev=1) noexcept {
 return {{{1,2,rev,3},4,rev,X::ROLE::OBSERVATION},{5,6,7,X::SCALE::LOGICAL_ELAPSED},{sec,fs},true};
}
int main() {
 int ms=77;
 const auto a=record(7,999000000000000ULL),b=record(8,0,2);
 if(A::interval(a,b,ms)!=A::Status::exact||ms!=1)return 1;
 if(A::interval(b,a,ms)!=A::Status::exact||ms!=-1)return 2;
 auto bad=b;bad.basis.origin=9;
 if(A::interval(a,bad,ms)!=A::Status::incomparable||ms!=-1)return 3;
 bad=b;bad.elapsed.femtoseconds=1;
 if(A::interval(a,bad,ms)!=A::Status::rejected||ms!=-1)return 4;
 if(A::interval(a,record(10,0),ms)!=A::Status::hold||ms!=-1)return 5;
 C::State start{},next{},restored{};
 if(A::advance(start,a,b,next)!=A::Status::exact||
 next.rhythm.crocodile!=600||next.rhythm.aligator!=720||
 A::advance(next,b,a,restored)!=A::Status::exact||!C::equal(start,restored))return 6;
 A::T::CLOCK duration{};
 if(!A::contractual_duration({A::L::CLOCK::CIESTA,1,1},duration)||
 duration.seconds!=33177600ULL||duration.femtoseconds)return 7;
 start.rhythm.base_bpm=120;start.nub=100;start.fold=100;
 const auto s=C::tick(start,1000);
 if(!s.valid||s.state.rhythm.crocodile!=1200000||s.state.rhythm.aligator!=1440000)return 8;
 H::PAGE page{},copy{};char hex[A::text_size+1]{};
 if(!C::pack(s.state,page)||!A::hex_page(page,hex)||!A::unhex_page(hex,copy)||!H::equal(page,copy))return 9;
 const H::U expected[24]={0x435241444c450002ULL,22,1000000000,1000000000,1000000000,1000000180,
 999999985,1000000090,1000000100,1000000000,1000000000,1000000000,1000000040,1000000060,
 1001200000,1001440000,1000000120,1000000001,1000000000,1000000000,1000000000,1000000000,1000000100,1000000100};
 for(unsigned i=0;i<512;++i)if(copy.word[i]!=(i<24?expected[i]:0))return 10;
 hex[8191]='1';if(A::unhex_page(hex,copy)||!H::equal(page,copy))return 11;
 hex[8191]='0';hex[0]='G';if(A::unhex_page(hex,copy)||!H::equal(page,copy))return 12;
 if(!C::roundtrip(start,s.state,{454,1},{454,2},{454,3}))return 13;
 return 0;
}
