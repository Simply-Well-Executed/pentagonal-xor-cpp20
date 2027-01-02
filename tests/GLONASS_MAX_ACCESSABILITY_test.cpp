// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_MAX_ACCESSABILITY.hpp"
namespace A=GLONASS::MAX_ACCESSABILITY;
namespace H=HUALAO_ACCESSIBILITY;
int main() {
    for(unsigned lot=0;lot<A::LOTS;++lot) {
        for(unsigned action=0;action<A::ACTIONS;++action) {
            A::STATE s{};
            for(unsigned i=0;i<A::LOTS;++i)
                s.lot[i]={A::STATUS::HOLD,i+1ULL};
            if(!A::select(s,lot)) return 1;
            const auto generation=s.generation;
            const auto a=static_cast<A::ACTION>(action);
            if(A::complete(s,a,generation,false)) return 2;
            if(A::complete(s,a,generation-1,true)) return 3;
            if(!A::complete(s,a,generation,true)||!s.root||
               !s.has_completed||s.completed!=1||s.last!=a) return 4;
            if(A::complete(s,a,generation,true)) return 5;
            for(unsigned i=0;i<A::LOTS;++i)
                if(s.lot[i].status!=A::STATUS::HOLD||
                   s.lot[i].receipt!=i+1ULL) return 6;
        }
    }
    for(unsigned code=0;code<6561;++code) {
        H::STREAM h{};
        unsigned value=code;
        for(unsigned i=0;i<H::COUNT;++i) {
            h.hints[i]={static_cast<H::HINT>(i),
                        static_cast<H::STATE>(value%3),i+1ULL};
            value/=3;
        }
        if(A::accessibility_ready(h)!=(code==3280)) return 7;
    }
    H::STREAM h{};
    for(unsigned i=0;i<H::COUNT;++i)
        h.hints[i]={static_cast<H::HINT>(i),H::STATE::PASS,i+1ULL};
    h.hints[1].provenance=h.hints[0].provenance;
    if(A::accessibility_ready(h)) return 8;
    h.hints[1].provenance=0;
    if(A::accessibility_ready(h)) return 9;
    A::STATE s{};
    if(A::select(s,A::LOTS)) return 10;
    if(!A::select(s,0)) return 11;
    if(A::complete(s,static_cast<A::ACTION>(A::ACTIONS),s.generation,true)) return 12;
    s.generation=~0ULL;
    if(A::reset(s)||A::select(s,1)||A::complete(s,A::ACTION::READ_STATUS,s.generation,true)) return 13;
    return 0;
}
// Model regression only; no actual GUI or assistive-technology receipt.
