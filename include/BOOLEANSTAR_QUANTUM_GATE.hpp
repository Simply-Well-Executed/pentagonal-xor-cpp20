// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_X64_Diophantine.hpp"
// Classical reversible logical oracle, not a quantum circuit or encryption.
// Unknown predicates are rejected without modifying the target.
namespace BOOLEANSTAR::QUANTUM_GATE {
namespace D=Diophantine;
using D::Progression;using D::Footprint;
enum class Status:unsigned {hold,applied};
struct Target {bool q{};};
constexpr Status intersection(const Progression& a,const Progression& b,Target& target) noexcept {
    const auto f=D::intersect(a,b);
    if(f==D::Answer::unknown)return Status::hold;
    target.q=target.q!=(f==D::Answer::yes);
    return Status::applied;
}
// Reversible oracle for existence of byte overlap in the represented sets.
// A conservative MAY_OVERLAP alone is not a true predicate witness.
template<unsigned Budget=4096>
constexpr Status byte_overlap(const Footprint& a,const Footprint& b,Target& target) noexcept {
    const auto f=D::overlap<Budget>(a,b);
    if(!f.exact||f.classification==D::Alias::unknown)return Status::hold;
    target.q=target.q!=(f.classification!=D::Alias::disjoint);
    return Status::applied;
}
constexpr bool witness() noexcept {
    constexpr Progression a{0,48,6,true},b{2,50,8,true},c{1,49,8,true};
    Target t{};
    return intersection(a,b,t)==Status::applied&&t.q&&
        intersection(a,b,t)==Status::applied&&!t.q&&
        intersection(a,c,t)==Status::applied&&!t.q&&
        intersection(a,{},t)==Status::hold&&!t.q;
}
static_assert(witness());
}
