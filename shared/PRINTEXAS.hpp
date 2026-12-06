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
inline constexpr unsigned scan_pages = 33;
inline constexpr Coverage coverage = Coverage::partial;
struct Section { const char* name; unsigned page; Coverage coverage; };
inline constexpr Publication<Section, 8> index {{
    {"Tots",6,Coverage::partial},{"Youths",8,Coverage::partial},
    {"Teens",15,Coverage::partial},{"Adults",18,Coverage::partial},
    {"Seniors",22,Coverage::partial},{"Registration",29,Coverage::verified},
    {"Directory and Facilities",30,Coverage::partial},{"Map",31,Coverage::partial}
}};
struct Facility { unsigned id; const char* name; const char* address; Source source; };
inline constexpr Publication<Facility,11> facilities {{
    {1,"Diamond Bar Center","1600 Grand Avenue",{30,30}},
    {2,"Diamond Bar City Hall","21810 Copley Drive",{30,30}},
    {3,"Diamond Canyon Park","3338 S. Brea Canyon Road",{30,30}},
    {4,"Heritage Park and Community Center","2900 S. Brea Canyon Road",{30,30}},
    {5,"Larkstone Park","20668 Larkstone Drive",{30,30}},
    {6,"Maple Hill Park","1309 S. Maple Hill Road",{30,30}},
    {7,"Pantera Park","738 Pantera Drive",{30,30}},
    {8,"Paul C. Grow Park","23281 E. Forest Canyon Drive",{30,30}},
    {9,"Peterson Park / Skate Park","24142 E. Sylvan Glen Road",{30,30}},
    {10,"Ronald Reagan Park","2201 S. Peaceful Hills Road",{30,30}},
    {11,"Sycamore Canyon Park","22930 Golden Springs Drive",{30,30}}
}};
struct Trail { char map_id; const char* name; unsigned facility_id; const char* access; Source source; };
inline constexpr Publication<Trail,5> trails {{
    {'A',"Peterson Park Trail",9,"24142 E. Sylvan Glen Road",{30,30}},
    {'B',"Pantera Park Trail",7,"738 Pantera Drive",{30,30}},
    {'C',"Sycamore Canyon Park Trail",11,"22930 Golden Springs Drive",{30,30}},
    {'D',"Summitridge Park Trails",1,"1600 Grand Avenue",{30,30}},
    {'E',"Steep Canyon Trail",0,"Clear Creek Canyon cul-de-sac at Steep Canyon Road",{30,30}}
}};
struct Date { unsigned year, month, day; };
struct Event { unsigned activity; const char* name; Date date; unsigned start_minute,end_minute,facility_id; Source source; };
inline constexpr Publication<Event,5> healthy_events {{
    {5901,"Ultimate Frisbee",{2027,1,19},1020,1200,7,{32,0}},
    {5902,"Paws at the Park",{2027,2,17},900,1020,7,{32,0}},
    {5903,"Wednesday Walkers Mash Up",{2027,3,24},540,600,11,{32,0}},
    {5904,"Toddler Play Time",{2027,4,14},540,630,7,{32,0}},
    {5905,"Bike Safety",{2027,5,8},540,660,4,{32,0}}
}};
struct Presentation { const char* name; Date date; unsigned start_minute,facility_id; Source source; };
inline constexpr Publication<Presentation,3> government {{
    {"City Government 101",{2027,1,13},1080,2,{32,0}},
    {"City Council and How Decisions are Made",{2027,2,10},1080,2,{32,0}},
    {"Road Maintenance and Traffic Improvements",{2027,3,10},1080,2,{32,0}}
}};
inline constexpr char registration_url[] = "https://diamondbarca.gov/recregister";
inline constexpr char registration_phone[] = "909-839-7070";
inline constexpr unsigned card_fee_basis_points = 250;
inline constexpr unsigned refund_fee_cents = 1500;
inline constexpr unsigned refund_notice_days = 7;
inline constexpr Source registration_source{29,29};
inline constexpr Publication<const char*,3> registration_methods {{
    "Online","Mail","In person"
}};
// Map F/G appear on page 31 but have no definitions on page 30.
inline constexpr Coverage map_extra_markers = Coverage::needs_review;
// Source revision 2: complete physical guide, duplicate back-cover scan retained as evidence.
inline constexpr unsigned source_revision = 2;
inline constexpr unsigned unique_pages = 32;
inline constexpr unsigned duplicate_scan_page = 33;
inline constexpr unsigned duplicate_of_scan_page = 32;
enum class Category { special, news, tots, youth, teens, adults, seniors };
struct Listing { Category category; const char* title; Source source; Coverage detail; };
// Heading-level catalog, not a claim that every session or fee has been transcribed.
inline constexpr Publication<Listing,164> catalog {{
    {Category::special,"Breakfast with the Bunny",{2,2},Coverage::partial},
    {Category::special,"City Celebration: Windmill Hunt",{2,2},Coverage::partial},
    {Category::special,"Pop-Up Rec",{2,2},Coverage::partial},
    {Category::news,"Through My Lens Photo Contest Winners Named",{3,3},Coverage::partial},
    {Category::news,"December City Meetings",{3,3},Coverage::partial},
    {Category::news,"State Law Ban on Irrigation of Non-Functional Turf",{4,4},Coverage::partial},
    {Category::news,"City Seeks Contract Instructors for Summer Classes",{4,4},Coverage::partial},
    {Category::news,"Winter Street Sweeping",{4,4},Coverage::partial},
    {Category::news,"Free Extra Trash Pickups After the Holidays",{4,4},Coverage::partial},
    {Category::news,"Free Holiday Tree Pickup Starts After Christmas",{4,4},Coverage::partial},
    {Category::news,"Bradford Pear Removal Underway, New Trees Coming in Spring",{5,5},Coverage::partial},
    {Category::news,"Holiday Shopping in Town",{5,5},Coverage::partial},
    {Category::tots,"Princess Ballet",{6,6},Coverage::partial},
    {Category::tots,"Fairytale Ballet & Tap",{6,6},Coverage::partial},
    {Category::tots,"Butterfly Ballet",{6,6},Coverage::partial},
    {Category::tots,"New Ballerina Beginnings",{6,6},Coverage::partial},
    {Category::tots,"Basketball Skillz",{6,6},Coverage::partial},
    {Category::tots,"Baby Ballers - Youth Evolution",{6,6},Coverage::partial},
    {Category::tots,"Basketball Level 1 - Youth Evolution",{6,6},Coverage::partial},
    {Category::tots,"Baby Kickers Soccer",{7,7},Coverage::partial},
    {Category::tots,"Soccer Level 1",{7,7},Coverage::partial},
    {Category::tots,"Brit West Soccer's Parent and Me",{7,7},Coverage::partial},
    {Category::tots,"Brit West Soccer Tiny Pros",{7,7},Coverage::partial},
    {Category::tots,"Junior Olympians",{7,7},Coverage::partial},
    {Category::tots,"Multi-Sport",{7,7},Coverage::partial},
    {Category::tots,"Tumble Bugs",{7,7},Coverage::partial},
    {Category::tots,"Biddy Tee Ball League",{8,8},Coverage::partial},
    {Category::tots,"Pee Wee Tennis",{8,8},Coverage::partial},
    {Category::youth,"DB 4Youth",{8,8},Coverage::partial},
    {Category::youth,"Spring Mini Camp",{8,8},Coverage::partial},
    {Category::youth,"Kids Night Out",{8,8},Coverage::partial},
    {Category::youth,"Summer Day Camp",{9,9},Coverage::partial},
    {Category::youth,"Butterfly Ballet",{9,9},Coverage::partial},
    {Category::youth,"Young Classical Guitar Orchestra",{9,9},Coverage::partial},
    {Category::youth,"Intro to Classical Guitar",{9,9},Coverage::partial},
    {Category::youth,"Advanced Classical Guitar",{9,9},Coverage::partial},
    {Category::youth,"Intro to K-Pop",{10,10},Coverage::partial},
    {Category::youth,"Young Speakers: Improv, Humor & Confidence",{10,10},Coverage::partial},
    {Category::youth,"Fun Acrylic Painting for Kids",{10,10},Coverage::partial},
    {Category::youth,"Masterpieces with Pencils and Pastels",{10,10},Coverage::partial},
    {Category::youth,"Basics in Watercolor Painting",{10,10},Coverage::partial},
    {Category::youth,"Kids Art Class: Drawing and Painting",{10,10},Coverage::partial},
    {Category::youth,"Kids Clay Art",{10,10},Coverage::partial},
    {Category::youth,"Basics of Elementary and Cartoon Drawing",{11,11},Coverage::partial},
    {Category::youth,"Robotics 101",{11,11},Coverage::partial},
    {Category::youth,"Build Your City in Roblox",{11,11},Coverage::partial},
    {Category::youth,"Game Makers: Microsoft MakeCode",{11,11},Coverage::partial},
    {Category::youth,"Intro to Web Development",{11,11},Coverage::partial},
    {Category::youth,"Young Engineers",{11,11},Coverage::partial},
    {Category::youth,"Human Body: From Head to Toes",{11,11},Coverage::partial},
    {Category::youth,"Insects: Bug Me If You Dare",{11,11},Coverage::partial},
    {Category::youth,"Marine Animal: Amazing Waterworld",{12,12},Coverage::partial},
    {Category::youth,"Golf",{12,12},Coverage::partial},
    {Category::youth,"Cartwheel-N-Kids",{12,12},Coverage::partial},
    {Category::youth,"Jammin' Gymnastics",{12,12},Coverage::partial},
    {Category::youth,"Bootcamp Kids - Strength, Fitness & Fun",{12,12},Coverage::partial},
    {Category::youth,"Basketball Skillz",{13,13},Coverage::partial},
    {Category::youth,"Basketball Level 2 - Youth Evolution",{13,13},Coverage::partial},
    {Category::youth,"Basketball Level 3 - Youth Evolution",{13,13},Coverage::partial},
    {Category::youth,"Soccer Level 2 - Youth Evolution",{13,13},Coverage::partial},
    {Category::youth,"Soccer Level 3 - Youth Evolution",{13,13},Coverage::partial},
    {Category::youth,"Brit West Soccer Club Pros (5-7)",{13,13},Coverage::partial},
    {Category::youth,"Brit West - Soccer Club Pros (7-11)",{13,13},Coverage::partial},
    {Category::youth,"Advanced Swim and Stroke Development",{14,14},Coverage::partial},
    {Category::youth,"Biddy Tee Ball League",{14,14},Coverage::partial},
    {Category::youth,"Youth Shaolin Kung Fu",{14,14},Coverage::partial},
    {Category::youth,"Jr. Tennis Academy Beginner-Intermediate",{14,14},Coverage::partial},
    {Category::youth,"Jr Tennis Academy Intermediate/Advanced",{14,14},Coverage::partial},
    {Category::youth,"Small Group Jr. Tennis Clinic",{15,15},Coverage::partial},
    {Category::youth,"Jr. Pickleball Lessons",{15,15},Coverage::partial},
    {Category::teens,"Volunteens 2027",{15,15},Coverage::partial},
    {Category::teens,"DB 4Youth",{15,15},Coverage::partial},
    {Category::teens,"Mastering Math - The Essential Toolkit",{15,15},Coverage::partial},
    {Category::teens,"Beyond Words - Mastering Reading Essentials with Confidence",{15,15},Coverage::partial},
    {Category::teens,"Intro to Classical Guitar",{16,16},Coverage::partial},
    {Category::teens,"Advanced Classical Guitar",{16,16},Coverage::partial},
    {Category::teens,"Basics in Watercolor Painting",{16,16},Coverage::partial},
    {Category::teens,"Kids Art Class: Drawing and Painting",{16,16},Coverage::partial},
    {Category::teens,"Kids Clay Art",{16,16},Coverage::partial},
    {Category::teens,"Intro to Wire Jewelry Making",{17,17},Coverage::partial},
    {Category::teens,"Advanced Swim and Stroke Development",{17,17},Coverage::partial},
    {Category::teens,"Kajukenbo Karate",{17,17},Coverage::partial},
    {Category::teens,"Golf",{17,17},Coverage::partial},
    {Category::teens,"Family Support Group",{17,17},Coverage::partial},
    {Category::adults,"Winter Wonderland Cookie Creations",{18,18},Coverage::partial},
    {Category::adults,"Patriotic and Valentine Cookie Creations",{18,18},Coverage::partial},
    {Category::adults,"Spring Cupcake Designs",{18,18},Coverage::partial},
    {Category::adults,"Easter Cookie and Spring Designs",{18,18},Coverage::partial},
    {Category::adults,"Stand Up Cookie Creations",{18,18},Coverage::partial},
    {Category::adults,"Mother's Day Cookie Creations",{18,18},Coverage::partial},
    {Category::adults,"Adult Coed Volleyball",{18,18},Coverage::partial},
    {Category::adults,"Senior Coed Softball",{18,18},Coverage::partial},
    {Category::adults,"30 Minute Strength & Cardio Express",{19,19},Coverage::partial},
    {Category::adults,"Chair Yoga",{19,19},Coverage::partial},
    {Category::adults,"Evening Yoga",{19,19},Coverage::partial},
    {Category::adults,"Morning Yoga",{19,19},Coverage::partial},
    {Category::adults,"Zen Meditation",{19,19},Coverage::partial},
    {Category::adults,"Zumba",{19,19},Coverage::partial},
    {Category::adults,"Pound Rockout Workout",{20,20},Coverage::partial},
    {Category::adults,"Adult Pickleball Beg/Int",{20,20},Coverage::partial},
    {Category::adults,"Adult Pickleball Int/Adv",{20,20},Coverage::partial},
    {Category::adults,"Zumba Gold",{20,20},Coverage::partial},
    {Category::adults,"Kajukenbo Karate",{20,20},Coverage::partial},
    {Category::adults,"Adult Tennis Lessons - All Levels",{20,20},Coverage::partial},
    {Category::adults,"Golf",{20,20},Coverage::partial},
    {Category::special,"Wedding & Event Expo",{21,21},Coverage::partial},
    {Category::special,"Senior Health Day",{21,21},Coverage::partial},
    {Category::seniors,"Santa Monica Downtown",{22,22},Coverage::partial},
    {Category::seniors,"The Huntington: Art Museum and Garden",{22,22},Coverage::partial},
    {Category::seniors,"Fantasy Springs Resort Casino",{22,22},Coverage::partial},
    {Category::seniors,"Academy Museum of Motion Pictures",{22,22},Coverage::partial},
    {Category::seniors,"City's Senior Services",{23,23},Coverage::partial},
    {Category::seniors,"Diamond Ride",{23,23},Coverage::partial},
    {Category::seniors,"Essential Community Services in Los Angeles County",{23,23},Coverage::partial},
    {Category::seniors,"California Connect",{23,23},Coverage::partial},
    {Category::seniors,"Talk with the Attorney",{23,23},Coverage::partial},
    {Category::seniors,"AARP Safe Drivers Program",{23,23},Coverage::partial},
    {Category::seniors,"AARP Tax Preparation",{23,23},Coverage::partial},
    {Category::seniors,"Understanding Your Social Security Options",{24,24},Coverage::partial},
    {Category::seniors,"Emergency Preparedness: Earthquake and Fire Safety",{24,24},Coverage::partial},
    {Category::seniors,"Horticulture Therapy: Seeds of Strength",{24,24},Coverage::partial},
    {Category::seniors,"AEP Is Over - Now What?",{24,24},Coverage::partial},
    {Category::seniors,"The History of Rock and Roll for Older Adults",{24,24},Coverage::partial},
    {Category::seniors,"Understanding the Benefit of Preplanning Options When Planning Ahead for a Funeral Service",{24,24},Coverage::partial},
    {Category::seniors,"Back Health General Strengthening to Support Functional Awareness",{24,24},Coverage::partial},
    {Category::seniors,"Horticulture Therapy: Learning Nurture from Nature",{24,24},Coverage::partial},
    {Category::seniors,"Horticulture Therapy: Plants and Intergenerational Connection",{24,24},Coverage::partial},
    {Category::seniors,"Know the Scams Don't Be a Victim",{25,25},Coverage::partial},
    {Category::seniors,"Top 10 Estate Planning Mistakes and How to Avoid Making Them",{25,25},Coverage::partial},
    {Category::seniors,"Trusts vs Wills",{25,25},Coverage::partial},
    {Category::seniors,"Investments in Retirement",{25,25},Coverage::partial},
    {Category::seniors,"Living Trusts",{25,25},Coverage::partial},
    {Category::seniors,"Roth Conversions",{25,25},Coverage::partial},
    {Category::seniors,"Enhance Your Retirement with Reverse Mortgage",{25,25},Coverage::partial},
    {Category::seniors,"Photo Club",{25,25},Coverage::partial},
    {Category::seniors,"Movie Matinee",{25,25},Coverage::partial},
    {Category::seniors,"Senior Coed Softball",{26,26},Coverage::partial},
    {Category::seniors,"Wednesday Walkers",{26,26},Coverage::partial},
    {Category::seniors,"Bingo",{26,26},Coverage::partial},
    {Category::seniors,"Valentine's Dance",{26,26},Coverage::partial},
    {Category::seniors,"Out of This World Dance",{26,26},Coverage::partial},
    {Category::seniors,"70s Dance",{26,26},Coverage::partial},
    {Category::seniors,"Cinco de Mayo Dance",{26,26},Coverage::partial},
    {Category::seniors,"Evergreen Senior Club",{26,26},Coverage::partial},
    {Category::seniors,"Diamond Age Seniors",{26,26},Coverage::partial},
    {Category::seniors,"Diamond Bar Senior Citizens Club",{26,26},Coverage::partial},
    {Category::seniors,"Sunshine Seniors",{26,26},Coverage::partial},
    {Category::seniors,"Super Diamond Age",{27,27},Coverage::partial},
    {Category::seniors,"Federation of Hindus Association",{27,27},Coverage::partial},
    {Category::seniors,"Mt. San Antonio College Classes",{27,27},Coverage::partial},
    {Category::seniors,"Local Food Communities",{27,27},Coverage::partial},
    {Category::seniors,"Regenerative Gardening",{27,27},Coverage::partial},
    {Category::seniors,"Sewing and Design",{27,27},Coverage::partial},
    {Category::seniors,"Sewing and Tailoring 1",{27,27},Coverage::partial},
    {Category::seniors,"Sewing and Tailoring 2",{27,27},Coverage::partial},
    {Category::seniors,"Artisan Quilting for Retail Sales",{27,27},Coverage::partial},
    {Category::seniors,"Mobile Information Technology for the Beginner",{27,27},Coverage::partial},
    {Category::seniors,"Principles of Posture and Flexibility",{28,28},Coverage::partial},
    {Category::seniors,"Principles of Slow Movement",{28,28},Coverage::partial},
    {Category::seniors,"Healthy Aging",{28,28},Coverage::partial},
    {Category::seniors,"Write Your Life Story",{28,28},Coverage::partial},
    {Category::seniors,"Drawing - Beginning Through Advanced",{28,28},Coverage::partial},
    {Category::seniors,"Watercolor Painting",{28,28},Coverage::partial},
    {Category::seniors,"G.R.O.W. Grief Recovery Outreach Workshop",{28,28},Coverage::partial}
}};
consteval bool validate_catalog() {
    for (const auto& item : catalog.records)
        if (!item.title || !item.title[0] || item.source.scan_page < 2 ||
            item.source.scan_page > 28 || item.source.scan_page != item.source.printed_page)
            return false;
    return unique_pages + 1 == scan_pages &&
        duplicate_scan_page == scan_pages && duplicate_of_scan_page == unique_pages;
}
static_assert(validate_catalog());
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

namespace PRINTEXAS::MAGAZINE {
enum class EYE : unsigned {
    PAGE, ODD, EVEN, SPREAD, REVERSE, IMAGE, TYPOGRAPHY, EMOTION, RECONCILE
};
enum class VOICE : unsigned { AUTHOR, EDITOR, ADVERTISER, CAPTION, UNKNOWN };
struct TRACE {
    unsigned page;
    EYE eye;
    VOICE voice;
    unsigned evidence_id;
};
inline constexpr char YAGi[] = "YAGi";
inline constexpr unsigned EYES = 9;
inline constexpr Coverage coverage = Coverage::partial;
constexpr EYE HANZEYE(unsigned lap) noexcept {
    return static_cast<EYE>(lap % EYES);
}
consteval bool validate_YAGi() {
    for (unsigned i = 0; i < EYES; ++i)
        if (static_cast<unsigned>(HANZEYE(i)) != i ||
            HANZEYE(i + EYES) != HANZEYE(i)) return false;
    return true;
}
static_assert(validate_YAGi());
static_assert(HANZEYE(9) == EYE::PAGE);
}
