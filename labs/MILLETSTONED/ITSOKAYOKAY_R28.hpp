#pragma once
// SPDX-License-Identifier: 0BSD
#include "ZORQPUTINA_R27.hpp"
namespace milletstoned::lot39 {
namespace H=lot38;namespace S=lot37;namespace K=lot28;namespace O=lot26;
using Ratio=H::Ratio;using U=H::U;
inline constexpr char PROJECT[]="ITSOKAYOKAY";
inline constexpr char REQUESTED_INSCRIPTION[]="zeroonetwothreefourfivesixseveneight";
enum class Kind {line,quadratic};
struct Point{long long x{},y{};};
struct Command{Kind kind{};Point control{},end{};};
inline constexpr Point START{9,178};
inline constexpr unsigned COUNT=52;
inline constexpr Command SIGNATURE[COUNT]={
 {Kind::quadratic,{20,146},{38,152}},
 {Kind::line,{16,180},{16,180}},
 {Kind::quadratic,{28,189},{39,173}},
 {Kind::line,{47,180},{47,180}},
 {Kind::quadratic,{52,162},{64,163}},
 {Kind::quadratic,{79,165},{70,180}},
 {Kind::quadratic,{56,190},{55,174}},
 {Kind::line,{73,179},{73,179}},
 {Kind::line,{80,170},{80,170}},
 {Kind::line,{85,180},{85,180}},
 {Kind::quadratic,{92,152},{96,164}},
 {Kind::line,{92,180},{92,180}},
 {Kind::quadratic,{106,160},{112,169}},
 {Kind::line,{114,179},{114,179}},
 {Kind::quadratic,{126,159},{136,165}},
 {Kind::quadratic,{145,176},{134,182}},
 {Kind::quadratic,{122,188},{122,175}},
 {Kind::line,{139,163},{139,163}},
 {Kind::quadratic,{129,199},{150,183}},
 {Kind::line,{161,172},{161,172}},
 {Kind::quadratic,{169,155},{176,164}},
 {Kind::quadratic,{182,176},{168,179}},
 {Kind::line,{164,166},{164,166}},
 {Kind::line,{159,195},{159,195}},
 {Kind::line,{176,183},{176,183}},
 {Kind::line,{184,173},{184,173}},
 {Kind::quadratic,{178,189},{191,181}},
 {Kind::line,{202,164},{202,164}},
 {Kind::quadratic,{192,188},{206,181}},
 {Kind::line,{215,172},{215,172}},
 {Kind::line,{226,151},{226,151}},
 {Kind::quadratic,{215,184},{225,182}},
 {Kind::line,{239,170},{239,170}},
 {Kind::line,{246,157},{246,157}},
 {Kind::line,{233,157},{233,157}},
 {Kind::line,{255,157},{255,157}},
 {Kind::line,{246,180},{246,180}},
 {Kind::quadratic,{255,185},{262,171}},
 {Kind::line,{271,162},{271,162}},
 {Kind::quadratic,{260,186},{274,181}},
 {Kind::line,{283,170},{283,170}},
 {Kind::quadratic,{290,158},{294,171}},
 {Kind::line,{289,182},{289,182}},
 {Kind::quadratic,{306,158},{312,171}},
 {Kind::line,{305,182},{305,182}},
 {Kind::line,{320,169},{320,169}},
 {Kind::quadratic,{334,155},{339,170}},
 {Kind::quadratic,{342,181},{329,183}},
 {Kind::quadratic,{317,182},{323,171}},
 {Kind::line,{340,163},{340,163}},
 {Kind::line,{334,182},{334,182}},
 {Kind::line,{351,173},{351,173}}
};
struct Path{Point start{};Command command[COUNT]{};};
constexpr bool equal(Point a,Point b){return a.x==b.x&&a.y==b.y;}
constexpr bool signature(Path& out){Path z{};z.start=START;for(unsigned i=0;i<COUNT;++i)z.command[i]=SIGNATURE[i];out=z;return true;}
constexpr bool inside(Point p){return p.x>=9&&p.x<=351&&p.y>=138&&p.y<=208;}
constexpr bool canonical(const Path& p){
 if(!equal(p.start,START)||!inside(p.start))return false;
 Point prev=p.start;
 for(unsigned i=0;i<COUNT;++i){const auto& a=p.command[i];const auto& b=SIGNATURE[i];
 if(a.kind!=b.kind||!equal(a.control,b.control)||!equal(a.end,b.end)||!inside(a.control)||!inside(a.end)||equal(prev,a.end))return false;
 prev=a.end;}
 return equal(prev,{351,173});
}
// Centerline containment follows from convexity of line/quadratic control hulls.
// Positive-width stroke containment is separate: the frozen endpoints lie on the envelope.
struct Material{Ratio blob_unit{},blue_total{},shader_trace{},processor_trace{};};
constexpr bool material(Ratio u,Ratio trace,Material& out){
 if(!K::positive(u)||!K::positive(trace))return false;Material z{};
 if(!O::reduce(u,z.blob_unit)||!O::reduce(trace,z.shader_trace)||!K::multiply(u,{9,1},z.blue_total))return false;
 z.processor_trace=z.shader_trace;out=z;return true;
}
constexpr bool conservation(const Material& m){
 Ratio sum{0,1};if(!K::positive(m.blob_unit)||!K::positive(m.shader_trace)||!O::equal(m.shader_trace,m.processor_trace))return false;
 for(unsigned i=0;i<9;++i)if(!K::add(sum,m.blob_unit,sum))return false;
 return O::equal(sum,m.blue_total);
}
struct Model{H::Model shader{};Path processor{};Material budget{};};
constexpr bool calci(Ratio u,Ratio trace,Model& out){
 Model z{};if(!H::reconcile(u,z.shader)||!signature(z.processor)||!material(u,trace,z.budget))return false;out=z;return true;
}
constexpr bool calcu(const Model& m){
 return H::calcu(m.budget.blob_unit,m.shader)&&canonical(m.processor)&&conservation(m.budget)&&O::equal(m.shader.total,m.budget.blue_total);
}
struct Step{Model design{};S::Result workload{};};
constexpr bool advance(const Model& m,const S::State& a,const S::Request& r,Step& out){
 if(!calcu(m))return false;Step z{};z.design=m;if(!S::gruvernor(a,r,z.workload)||!calcu(z.design))return false;out=z;return true;
}
// The preserved signature has no validated mapping to the requested 36 letters.
// Do not substitute font rendering or silently alter the frozen carving.
inline constexpr bool REQUESTED_INSCRIPTION_QUALIFIED=false;
inline constexpr bool STROKE_ENVELOPE_QUALIFIED=false;
inline constexpr bool PHYSICAL_MATERIAL_QUALIFIED=false;
inline constexpr bool PHYSICAL_BINNING_QUALIFIED=false;
inline constexpr bool RELEASE_HOLD=true;
}
