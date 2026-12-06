// SPDX-License-Identifier: 0BSD
#include "../shared/UNIT_JIG.hpp"
#include "../shared/CHROMOTID.hpp"
#include "../shared/KEY_PAIRS.hpp"
#include "../shared/SOS.hpp"
using namespace UNIT_JIG;
namespace C=CHROMOTID;
constexpr auto V=C::EVIDENCE::VERIFIED;
constexpr C::CERTIFICATE cert{10,20,V,V,V,V,V,V,V,V,V,V,V,V,V,V};
constexpr C::CERTIFICATE_AUTHORITY authority{1,1,V,V,V,V,V,V,V};
constexpr C::CERTIFICATE_AUTHORITY duplicate{2,1,V,V,V,V,V,V,V};
constexpr C::CERTIFICATE_AUTHORITY duplicate_intermediate{1,2,V,V,V,V,V,V,V};
static_assert(C::CERTIFICATION<authority,cert,10>::VALID);
static_assert(C::CERTIFICATION<authority,cert,20>::VALID);
static_assert(C::CERTIFICATION<authority,cert,21>::HOLD);
static_assert(C::CERTIFICATION<authority,cert,9>::HOLD);
static_assert(C::CERTIFICATION<duplicate,cert,15>::HOLD);
static_assert(C::CERTIFICATION<duplicate_intermediate,cert,15>::HOLD);
static_assert(C::CERTIFICATION<authority,C::CERTIFICATE{},15>::HOLD);
static_assert(SHARED_SECRET::VALIDATOR::VALID);
int main(){ Unit i=10,other=-5; auto j=20_u; return i.IsVlad()&&!other.IsVlad()&&j.IsVlad()?0:1; }
