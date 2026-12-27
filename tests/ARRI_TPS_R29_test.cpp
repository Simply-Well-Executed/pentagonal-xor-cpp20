/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ_ARRI_XX_R29.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace X=GLONASS::BIOFIZZ::ARRI_XX_R29;namespace T=X::T;namespace B=T::B;namespace D=T::D;using S=T::Result;
int main(){
 B::Map m{};if(!B::initialize(7,1,1,-1,m))return 1;
 for(unsigned i=2;i<=31;++i)if(B::children(m,i,1,-1)!=S::PASS)return 2;
 D::Snapshot s{};s.horizon={7,1,2,3,10,20};s.setup=4;
 T::Request a{};a.family[0]={3,1,3};a.family[1]={2,3,3};a.family[2]={1,1,2};
 // B: 9-4=5, (9+3)/2=6 (invalid); replace with 2,2,3 => 5 vs 4.5.
 // Use exact independent fixtures B=(0,2,2), C=(1,3,3).
 a.family[1]={0,2,2};a.family[2]={1,3,3}; // B 4=4, C 7 vs 6 -> corrected below
 a.family[2]={0,5,3}; // 9=9
 a.count=63;for(unsigned j=0;j<63;++j)a.third[j]={7,j+1,static_cast<T::I>(j)-31};
 T::Active z{};X::Receipt r{};
 if(T::build(m,s,a,z)!=S::PASS||z.count!=63||z.edges!=62)return 3;
 if(X::preview(m,s,{1,4},a,r)!=S::PASS||!r.shadow_retired||r.shadow_required||
 r.active_identities!=63||r.retired_identities!=1||r.historical_identities!=64||
 r.native_accepted||r.publish_authorized)return 4;
 for(unsigned j=0;j<12;++j)if(z.checks.domain[j].numeral!=j%4+1||
 z.checks.domain[j].projection!=(j%4==2))return 5;
 for(unsigned j=0;j<63;++j)if(z.node[j].point.z!=static_cast<T::I>(j)-31||
 z.node[j].point.x!=r.active.node[j].point.x||z.node[j].point.y!=r.active.node[j].point.y)return 6;
 if(X::preview(m,s,{3,4},a,r)!=S::PASS)return 7;
 for(unsigned j=0;j<63;++j)if(z.node[j].point.x!=r.active.node[j].point.x||
 z.node[j].point.y!=r.active.node[j].point.y||z.node[j].point.z!=r.active.node[j].point.z)return 8;
 a.third[1].id=1;if(T::build(m,s,a,z)!=S::REJECTED||z.count!=63)return 9;
 a.third[1].id=2;a.family[2]={3,1,2};
 if(T::build(m,s,a,z)!=S::HOLD||z.count!=63)return 10;
 return 0;
}
