// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_BANJO.hpp"
#include "../BIOFIZZ/BIOFIZZ_TRICENTENNIAL_FICTION.hpp"
namespace PRINTEXAS::NORP {
namespace J=PRINTEXAS::BANJO;
namespace B=GLONASS::BIOFIZZ::TRICENTENNIAL;
// FICTION ONLY: a BANJO geometry annotation on a chosen story event.
// No biological intervention, injection, medical inference or flight use.
// Preserve original archive, event, independent frame and every witness.
struct RECORD {
 B::ARCHIVE before{},after{};B::EVENT event{};
 B::WITNESS witnesses[5]{};J::RESULT geometry{};
};
constexpr B::STATUS annotate(const B::ARCHIVE& old,const B::EVENT& event,
 const B::WITNESS (&w)[5],const J::INPUT& input,RECORD& out) noexcept {
 if(event.magic!=B::MAGIC::PRECISION)return B::STATUS::REJECTED;
 RECORD r{};r.before=old;r.event=event;
 const auto status=B::append(old,event,w,r.after);
 if(status!=B::STATUS::STORY_EVENT)return status;
 if(!J::solve(input,r.geometry))return B::STATUS::HOLD;
 for(unsigned i=0;i<5;++i)r.witnesses[i]=w[i];
 out=r;return B::STATUS::STORY_EVENT;
}
constexpr bool same_archive(B::ARCHIVE a,B::ARCHIVE b) noexcept {
 return a.story_subject==b.story_subject&&a.revision==b.revision&&
 a.story_tick==b.story_tick&&a.events==b.events;
}
constexpr bool validate(const RECORD& r) noexcept {
 B::ARCHIVE expected{};
 return r.event.magic==B::MAGIC::PRECISION&&
 B::append(r.before,r.event,r.witnesses,expected)==B::STATUS::STORY_EVENT&&
 same_archive(expected,r.after)&&J::validate(r.geometry.input,r.geometry);
}
// Additive signed elevation annotation; the original RECORD is unchanged.
struct ELEVATION_RECORD {
 B::ARCHIVE before{},after{};B::EVENT event{};
 B::WITNESS witnesses[5]{};J::ELEVATION::RESULT geometry{};
};
constexpr B::STATUS annotate_elevation(const B::ARCHIVE& old,const B::EVENT& event,
 const B::WITNESS (&w)[5],const J::ELEVATION::INPUT& input,ELEVATION_RECORD& out) noexcept {
 if(event.magic!=B::MAGIC::PRECISION)return B::STATUS::REJECTED;
 ELEVATION_RECORD r{};r.before=old;r.event=event;
 const auto status=B::append(old,event,w,r.after);
 if(status!=B::STATUS::STORY_EVENT)return status;
 if(!J::ELEVATION::solve(input,r.geometry))return B::STATUS::HOLD;
 for(unsigned i=0;i<5;++i)r.witnesses[i]=w[i];
 out=r;return B::STATUS::STORY_EVENT;
}
constexpr bool validate_elevation(const J::ELEVATION::INPUT& expected,const ELEVATION_RECORD& r) noexcept {
 B::ARCHIVE after{};
 return r.event.magic==B::MAGIC::PRECISION&&
 B::append(r.before,r.event,r.witnesses,after)==B::STATUS::STORY_EVENT&&
 same_archive(after,r.after)&&J::ELEVATION::validate(expected,r.geometry);
}
// Story subject and frame source are different namespaces. Association
// in this record is a caller-supplied annotation, not identity or consent.
inline constexpr auto CLASSIFICATION=B::REGISTER::FICTION;
inline constexpr bool CLINICAL_USE=false,FLIGHT_AUTHORIZED=false,RELEASE_HOLD=true;
}
