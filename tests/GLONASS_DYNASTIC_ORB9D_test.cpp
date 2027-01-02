// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_DYNASTIC_ORB9D.hpp"
namespace D=GLONASS::DYNASTIC_ORB;
constexpr bool witness() {
    for(unsigned i=1;i<=10;++i) {
        const auto expected=i<=7?D::REGION::EUROPE:i==8?
            D::REGION::MIDDLE_EAST_SUBSAHARAN_AFRICA:D::REGION::ASIA;
        if(D::region(i)!=expected)return false;
    }
    if(D::region(0)!=D::REGION::UNKNOWN||D::region(11)!=D::REGION::UNKNOWN)return false;
    // Synthetic IDs and coordinates; not verified historical observations.
    constexpr D::NODE west{6000000,50000000,1,800,0,1,1,101,D::EVIDENCE::PROPOSED,1,true};
    constexpr D::NODE east{103000000,47000000,1,1200,0,2,2,102,D::EVIDENCE::PROPOSED,9,true};
    auto pair=D::pair(west,east);
    if(!D::verify(pair)||D::pair(west,west).valid)return false;
    pair.orb.prime.residual[0]+=1;
    if(D::verify(pair))return false;
    D::GRID<3,3> grid{};
    if(!grid.add(west)||!grid.add(east)||grid.add(west))return false;
    auto hinge=west;hinge.person=3;hinge.slot=8;hinge.source=103;
    hinge.longitude=0;hinge.latitude=0;hinge.location_known=false;
    if(!grid.add(hinge)||!D::verify(D::pair(west,hinge)))return false;
    const D::EDGE e{1,3,201,D::RELATION::MARRIAGE,D::EVIDENCE::PROPOSED};
    if(!grid.connect(e)||grid.connect(e)||grid.connect({1,1,201,D::RELATION::PARENT,D::EVIDENCE::PROPOSED})||
       grid.connect({1,4,201,D::RELATION::PARENT,D::EVIDENCE::PROPOSED}))return false;
    if(!grid.connect({3,2,202,D::RELATION::HALF_SIBLING,D::EVIDENCE::UNKNOWN}))return false;
    if(grid.links!=2||grid.count!=3)return false;
    auto bad=west;bad.longitude=180000001;
    if(D::valid(bad))return false;
    bad=west;bad.location_known=false;
    if(D::valid(bad))return false;
    bad=west;bad.slot=11;
    return !D::valid(bad)&&grid.nodes[0].person==1&&grid.nodes[1].person==2;
}
static_assert(witness());
int main(){return witness()?0:1;}
