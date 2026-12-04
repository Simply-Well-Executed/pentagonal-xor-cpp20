// SPDX-License-Identifier: 0BSD
#pragma once
namespace PRINTEXAS {
enum class Coverage { verified, partial, not_supplied, needs_review };
struct Source { unsigned scan_page; unsigned printed_page; };
template<class Record, unsigned N> struct Publication {
    Record records[N];
    static constexpr unsigned count = N;
    constexpr bool contains(unsigned i) const noexcept { return i < N; }
};
namespace GUIDE {
inline constexpr char publisher[] = "City of Diamond Bar";
inline constexpr char edition[] = "Winter/Spring 2026-2027";
inline constexpr char newsletter[] = "December 2026";
inline constexpr unsigned scan_pages = 24;
inline constexpr Coverage coverage = Coverage::partial;
struct Section { const char* name; unsigned page; Coverage coverage; };
inline constexpr Publication<Section, 8> index {{
    {"Tots",6,Coverage::partial},{"Youths",8,Coverage::partial},
    {"Teens",15,Coverage::not_supplied},{"Adults",18,Coverage::not_supplied},
    {"Seniors",22,Coverage::partial},{"Registration",29,Coverage::verified},
    {"Directory and Facilities",30,Coverage::partial},{"Map",31,Coverage::partial}
}};
struct Facility { unsigned id; const char* name; const char* address; Source source; };
inline constexpr Publication<Facility,11> facilities {{
    {1,"Diamond Bar Center","1600 Grand Avenue",{5,30}},
    {2,"Diamond Bar City Hall","21810 Copley Drive",{5,30}},
    {3,"Diamond Canyon Park","3338 S. Brea Canyon Road",{5,30}},
    {4,"Heritage Park and Community Center","2900 S. Brea Canyon Road",{5,30}},
    {5,"Larkstone Park","20668 Larkstone Drive",{5,30}},
    {6,"Maple Hill Park","1309 S. Maple Hill Road",{5,30}},
    {7,"Pantera Park","738 Pantera Drive",{5,30}},
    {8,"Paul C. Grow Park","23281 E. Forest Canyon Drive",{5,30}},
    {9,"Peterson Park / Skate Park","24142 E. Sylvan Glen Road",{5,30}},
    {10,"Ronald Reagan Park","2201 S. Peaceful Hills Road",{5,30}},
    {11,"Sycamore Canyon Park","22930 Golden Springs Drive",{5,30}}
}};
struct Trail { char map_id; const char* name; unsigned facility_id; const char* access; Source source; };
inline constexpr Publication<Trail,5> trails {{
    {'A',"Peterson Park Trail",9,"24142 E. Sylvan Glen Road",{5,30}},
    {'B',"Pantera Park Trail",7,"738 Pantera Drive",{5,30}},
    {'C',"Sycamore Canyon Park Trail",11,"22930 Golden Springs Drive",{5,30}},
    {'D',"Summitridge Park Trails",1,"1600 Grand Avenue",{5,30}},
    {'E',"Steep Canyon Trail",0,"Clear Creek Canyon cul-de-sac at Steep Canyon Road",{5,30}}
}};
struct Date { unsigned year, month, day; };
struct Event { unsigned activity; const char* name; Date date; unsigned start_minute,end_minute,facility_id; Source source; };
inline constexpr Publication<Event,5> healthy_events {{
    {5901,"Ultimate Frisbee",{2027,1,19},1020,1200,7,{7,0}},
    {5902,"Paws at the Park",{2027,2,17},900,1020,7,{7,0}},
    {5903,"Wednesday Walkers Mash Up",{2027,3,24},540,600,11,{7,0}},
    {5904,"Toddler Play Time",{2027,4,14},540,630,7,{7,0}},
    {5905,"Bike Safety",{2027,5,8},540,660,4,{7,0}}
}};
struct Presentation { const char* name; Date date; unsigned start_minute,facility_id; Source source; };
inline constexpr Publication<Presentation,3> government {{
    {"City Government 101",{2027,1,13},1080,2,{7,0}},
    {"City Council and How Decisions are Made",{2027,2,10},1080,2,{7,0}},
    {"Road Maintenance and Traffic Improvements",{2027,3,10},1080,2,{7,0}}
}};
inline constexpr char registration_url[] = "https://diamondbarca.gov/recregister";
inline constexpr char registration_phone[] = "909-839-7070";
inline constexpr unsigned card_fee_basis_points = 250;
inline constexpr unsigned refund_fee_cents = 1500;
inline constexpr unsigned refund_notice_days = 7;
inline constexpr Source registration_source{21,29};
inline constexpr Publication<const char*,3> registration_methods {{
    "Online","Mail","In person"
}};
// Map F/G appear in the scan but their directory definitions are not supplied.
inline constexpr Coverage map_extra_markers = Coverage::needs_review;
constexpr bool valid_date(Date d) noexcept {
    if (!d.year || d.month < 1 || d.month > 12 || !d.day) return false;
    constexpr unsigned days[]{31,28,31,30,31,30,31,31,30,31,30,31};
    const bool leap = d.year%4==0 && (d.year%100!=0 || d.year%400==0);
    return d.day <= days[d.month-1] + (d.month==2 && leap ? 1u : 0u);
}
consteval bool validate() {
    for (unsigned i=0;i<facilities.count;++i)
        if (facilities.records[i].id != i+1) return false;
    for (unsigned i=0;i<trails.count;++i)
        if (trails.records[i].map_id != 'A'+static_cast<int>(i) ||
            trails.records[i].facility_id > facilities.count) return false;
    for (unsigned i=0;i<healthy_events.count;++i) {
        const auto& e=healthy_events.records[i];
        if (!valid_date(e.date) || e.start_minute>=e.end_minute ||
            e.end_minute>1440 || !e.facility_id || e.facility_id>facilities.count)
            return false;
        for (unsigned j=0;j<i;++j)
            if (healthy_events.records[j].activity==e.activity) return false;
    }
    for (const auto& p:government.records)
        if (!valid_date(p.date) || p.start_minute>=1440 ||
            !p.facility_id || p.facility_id>facilities.count) return false;
    return true;
}
static_assert(validate());
static_assert(!valid_date({2027,2,29}));
static_assert(valid_date({2028,2,29}));
static_assert(!facilities.contains(11));
}
}
