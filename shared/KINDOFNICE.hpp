// SPDX-License-Identifier: 0BSD
#pragma once
#include "KIND.hpp"
#include "sigma_form_area_q62.hpp"
#include "right_triangle_f123_original.hpp"
#include "sigma_f_redaxualchoice.hpp"
#include "four_pyramid_reduxualchoice.hpp"
#include "u_circle_fit.hpp"
namespace SWE::physical_sciences::TWERKY::NONLINEAR::KINDOFNICE {
namespace G=swe::u_circle_fit;
using U=G::u64;
inline constexpr char SERIALIZED[]=
 "KINDOFNICE/CLEAVED|SOURCE>CONSENT>SAFETY>VALID_GEOMETRY>FIT>ADAPT_ENVIRONMENT>REVIEW";
inline constexpr char PROVENANCE[]=
 "KIND|shared/KIND.hpp|60d5c5ca3b28774ab74143964f8e0c75c09d3c42\n"
 "NICE|shared/u_circle_fit.hpp|3775373323e1032e9f8b4372a215db8e7d750f71\n"
 "METHOD|docs/U_CIRCLE_FIT.md|d66daa41dc5868271020047d7fa71d9c5580d810\n"
 "CONTEXT|shared/TWERKY.hpp|c755e195e80d4240ceb111d73834cfd55b40adc2\n";
enum class FIT : unsigned char { INVALID, OUTSIDE, INSIDE };
enum class ROUTE : unsigned char { HOLD, STOP, REVIEW_FIT, ADAPT_ENVIRONMENT };
struct INPUT {
 G::Triangle2 shape;
 G::CircleU environment;
 KIND::CONDITIONS conduct;
 U source_id;
};
struct RECEIPT {
 INPUT original;
 FIT geometry;
 KIND::RANK conduct;
 ROUTE proposed;
 bool transformation_authorized;
};
constexpr FIT GEOMETRY(G::Triangle2 t,G::CircleU c) noexcept {
 if(!G::point_valid(t.a)||!G::point_valid(t.b)||!G::point_valid(t.c)||
    !G::circle_valid(c)||!G::DOUBLE_AREA(t))return FIT::INVALID;
 return G::VALIDATE(t,c)==G::U::Nice?FIT::INSIDE:FIT::OUTSIDE;
}
constexpr RECEIPT REVIEW(INPUT in) noexcept {
 RECEIPT r{in,GEOMETRY(in.shape,in.environment),KIND::VALIDATE(in.conduct),ROUTE::HOLD,false};
 if(in.conduct.withdrawn||in.conduct.consent==KIND::EVIDENCE::NO||
    in.conduct.safe==KIND::EVIDENCE::NO){r.proposed=ROUTE::STOP;return r;}
 if(!in.source_id||r.conduct!=KIND::RANK::SAFEST||r.geometry==FIT::INVALID)return r;
 r.proposed=r.geometry==FIT::OUTSIDE?ROUTE::ADAPT_ENVIRONMENT:ROUTE::REVIEW_FIT;
 return r;
}
// CLEAVED is a bounded feedback edge, not a forced transformation.
// A fresh review retains both witnesses; the caller supplies the new environment.
namespace CLEAVED {
 inline constexpr unsigned WIRE_REVISION=2;
 inline constexpr char FEEDBACK[]="ADAPT_ENVIRONMENT>REVIEW>FIT";
 struct FOLD { RECEIPT before,after; bool comparable,fit_resolved; };
 constexpr FOLD RECHECK(const RECEIPT& prior,G::CircleU environment,
                        KIND::CONDITIONS fresh,U source) noexcept {
  const auto before=REVIEW(prior.original);
  auto next=prior.original;
  next.environment=environment;
  next.conduct=fresh;
  next.source_id=source;
  const auto after=REVIEW(next);
  const bool comparable=before.proposed==ROUTE::ADAPT_ENVIRONMENT&&
   source&&source!=before.original.source_id;
  return {before,after,comparable,comparable&&after.proposed==ROUTE::REVIEW_FIT};
 }
 inline constexpr bool AUTOMATIC_REPEAT=false;
 inline constexpr bool SHAPE_MUTATION_AUTHORIZED=false;
}
using E=KIND::EVIDENCE;
inline constexpr KIND::CONDITIONS EXAMPLE{E::YES,E::YES,E::YES,E::YES,E::YES,false};
static_assert(REVIEW({G::FACE,G::HEIGHT_CIRCLE,EXAMPLE,1}).proposed==ROUTE::ADAPT_ENVIRONMENT);
static_assert(REVIEW({G::FACE,G::ENCLOSING_CIRCLE,EXAMPLE,1}).proposed==ROUTE::REVIEW_FIT);
static_assert(REVIEW({G::DEGENERATE,G::ENCLOSING_CIRCLE,EXAMPLE,1}).geometry==FIT::INVALID);
static_assert(REVIEW({G::FACE,G::ENCLOSING_CIRCLE,{},1}).proposed==ROUTE::HOLD);
static_assert(REVIEW({G::FACE,G::ENCLOSING_CIRCLE,{E::YES,E::YES,E::YES,E::NO,E::YES,false},1}).proposed==ROUTE::STOP);
static_assert(!REVIEW({G::FACE,G::ENCLOSING_CIRCLE,EXAMPLE,1}).transformation_authorized);
static_assert(CLEAVED::RECHECK(REVIEW({G::FACE,G::HEIGHT_CIRCLE,EXAMPLE,1}),
 G::ENCLOSING_CIRCLE,EXAMPLE,2).fit_resolved);
static_assert(!CLEAVED::RECHECK(REVIEW({G::FACE,G::HEIGHT_CIRCLE,EXAMPLE,1}),
 G::ENCLOSING_CIRCLE,EXAMPLE,1).fit_resolved);
static_assert(!CLEAVED::RECHECK(REVIEW({G::FACE,G::HEIGHT_CIRCLE,EXAMPLE,1}),
 G::ENCLOSING_CIRCLE,{},2).fit_resolved);
inline constexpr bool GEOMETRY_MEASURES_HUMAN_WORTH=false;
inline constexpr bool CONDUCT_LABEL_IS_PERSON_CLASSIFICATION=false;
inline constexpr bool AUTOMATIC_INTERVENTION_AUTHORIZED=false;
}
