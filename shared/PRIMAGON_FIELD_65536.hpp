// SPDX-License-Identifier: 0BSD
#pragma once
#include "ISOLATED_PIPI.hpp"

// PRIMAGON_FIELD_65536 C++20
// Complete enumerable 16-bit field: 2^16 == 65,536 states.
// Each state is UNFOLDED into two provenance-distinct 8-bit coordinates A|B.
// Equal numeric coordinates do not merge identity/provenance.
//
// This is a project-local PRIMAGON state field. It does NOT redefine ordinary
// mathematical primality, biological species, genetics, or ecology.
namespace PRIMAGON_FIELD_65536 {

using U64=unsigned long long;
inline constexpr unsigned DIMENSIONS_PER_SIDE=8u;
inline constexpr unsigned SIDE_STATES=1u<<DIMENSIONS_PER_SIDE; // 256
inline constexpr unsigned FIELD_STATES=SIDE_STATES*SIDE_STATES; // 65,536

struct STATE {
    unsigned ordinal; // canonical list position [0,65535]
    unsigned a;       // A provenance coordinate [0,255]
    unsigned b;       // B provenance coordinate [0,255]
};

constexpr STATE UNFOLD(unsigned ordinal) noexcept {
    return {ordinal,
            (ordinal>>DIMENSIONS_PER_SIDE)&0xFFu,
            ordinal&0xFFu};
}

constexpr unsigned FOLD(STATE x) noexcept {
    return ((x.a&0xFFu)<<DIMENSIONS_PER_SIDE)|(x.b&0xFFu);
}

constexpr bool VALID(STATE x) noexcept {
    return x.ordinal<FIELD_STATES&&x.a<SIDE_STATES&&x.b<SIDE_STATES&&
           FOLD(x)==x.ordinal;
}

// The list is represented canonically by ordinal rather than 65,536 handwritten
// constants: LIST(i) is the exact i-th member and every i in [0,65535] exists.
constexpr STATE LIST(unsigned i) noexcept { return UNFOLD(i); }

constexpr ISOLATED_PIPI::SOURCE TO_PIPI(STATE x) noexcept {
    constexpr auto P=ISOLATED_PIPI::MEASUREMENT::PASS;
    return {x.a,x.b,{{P,P,P,P,P}}};
}

constexpr bool PIPI_RESTORES(STATE x) noexcept {
    const auto receipt=ISOLATED_PIPI::OBSERVE(TO_PIPI(x));
    return receipt.restored&&
           receipt.pipi.a==x.a&&receipt.pipi.b==x.b;
}

constexpr bool FIELD_RANGE(unsigned begin,unsigned end) noexcept {
    if(begin>end||end>FIELD_STATES)return false;
    // One pass proves canonical enumeration, uniqueness by ordinal,
    // UNFOLD/FOLD round trip, and actual repo PiPi restoration.
    for(unsigned i=begin;i<end;++i) {
        const auto x=LIST(i);
        if(!VALID(x))return false;
        if(x.ordinal!=i)return false;
        if(i>0u&&FOLD(LIST(i-1u))>=FOLD(x))return false;
        if(!PIPI_RESTORES(x))return false;
    }
    return true;
}

constexpr bool FIELD_CONTRACT() noexcept {return FIELD_RANGE(0,FIELD_STATES);}
static_assert(SIDE_STATES==256u);
static_assert(FIELD_STATES==65536u);
static_assert(LIST(0u).a==0u&&LIST(0u).b==0u);
static_assert(LIST(255u).a==0u&&LIST(255u).b==255u);
static_assert(LIST(256u).a==1u&&LIST(256u).b==0u);
static_assert(LIST(65535u).a==255u&&LIST(65535u).b==255u);
static_assert(FOLD(UNFOLD(65535u))==65535u);
static_assert(FIELD_RANGE(0u,256u));
static_assert(FIELD_RANGE(256u,512u));
static_assert(FIELD_RANGE(512u,768u));
static_assert(FIELD_RANGE(768u,1024u));
static_assert(FIELD_RANGE(1024u,1280u));
static_assert(FIELD_RANGE(1280u,1536u));
static_assert(FIELD_RANGE(1536u,1792u));
static_assert(FIELD_RANGE(1792u,2048u));
static_assert(FIELD_RANGE(2048u,2304u));
static_assert(FIELD_RANGE(2304u,2560u));
static_assert(FIELD_RANGE(2560u,2816u));
static_assert(FIELD_RANGE(2816u,3072u));
static_assert(FIELD_RANGE(3072u,3328u));
static_assert(FIELD_RANGE(3328u,3584u));
static_assert(FIELD_RANGE(3584u,3840u));
static_assert(FIELD_RANGE(3840u,4096u));
static_assert(FIELD_RANGE(4096u,4352u));
static_assert(FIELD_RANGE(4352u,4608u));
static_assert(FIELD_RANGE(4608u,4864u));
static_assert(FIELD_RANGE(4864u,5120u));
static_assert(FIELD_RANGE(5120u,5376u));
static_assert(FIELD_RANGE(5376u,5632u));
static_assert(FIELD_RANGE(5632u,5888u));
static_assert(FIELD_RANGE(5888u,6144u));
static_assert(FIELD_RANGE(6144u,6400u));
static_assert(FIELD_RANGE(6400u,6656u));
static_assert(FIELD_RANGE(6656u,6912u));
static_assert(FIELD_RANGE(6912u,7168u));
static_assert(FIELD_RANGE(7168u,7424u));
static_assert(FIELD_RANGE(7424u,7680u));
static_assert(FIELD_RANGE(7680u,7936u));
static_assert(FIELD_RANGE(7936u,8192u));
static_assert(FIELD_RANGE(8192u,8448u));
static_assert(FIELD_RANGE(8448u,8704u));
static_assert(FIELD_RANGE(8704u,8960u));
static_assert(FIELD_RANGE(8960u,9216u));
static_assert(FIELD_RANGE(9216u,9472u));
static_assert(FIELD_RANGE(9472u,9728u));
static_assert(FIELD_RANGE(9728u,9984u));
static_assert(FIELD_RANGE(9984u,10240u));
static_assert(FIELD_RANGE(10240u,10496u));
static_assert(FIELD_RANGE(10496u,10752u));
static_assert(FIELD_RANGE(10752u,11008u));
static_assert(FIELD_RANGE(11008u,11264u));
static_assert(FIELD_RANGE(11264u,11520u));
static_assert(FIELD_RANGE(11520u,11776u));
static_assert(FIELD_RANGE(11776u,12032u));
static_assert(FIELD_RANGE(12032u,12288u));
static_assert(FIELD_RANGE(12288u,12544u));
static_assert(FIELD_RANGE(12544u,12800u));
static_assert(FIELD_RANGE(12800u,13056u));
static_assert(FIELD_RANGE(13056u,13312u));
static_assert(FIELD_RANGE(13312u,13568u));
static_assert(FIELD_RANGE(13568u,13824u));
static_assert(FIELD_RANGE(13824u,14080u));
static_assert(FIELD_RANGE(14080u,14336u));
static_assert(FIELD_RANGE(14336u,14592u));
static_assert(FIELD_RANGE(14592u,14848u));
static_assert(FIELD_RANGE(14848u,15104u));
static_assert(FIELD_RANGE(15104u,15360u));
static_assert(FIELD_RANGE(15360u,15616u));
static_assert(FIELD_RANGE(15616u,15872u));
static_assert(FIELD_RANGE(15872u,16128u));
static_assert(FIELD_RANGE(16128u,16384u));
static_assert(FIELD_RANGE(16384u,16640u));
static_assert(FIELD_RANGE(16640u,16896u));
static_assert(FIELD_RANGE(16896u,17152u));
static_assert(FIELD_RANGE(17152u,17408u));
static_assert(FIELD_RANGE(17408u,17664u));
static_assert(FIELD_RANGE(17664u,17920u));
static_assert(FIELD_RANGE(17920u,18176u));
static_assert(FIELD_RANGE(18176u,18432u));
static_assert(FIELD_RANGE(18432u,18688u));
static_assert(FIELD_RANGE(18688u,18944u));
static_assert(FIELD_RANGE(18944u,19200u));
static_assert(FIELD_RANGE(19200u,19456u));
static_assert(FIELD_RANGE(19456u,19712u));
static_assert(FIELD_RANGE(19712u,19968u));
static_assert(FIELD_RANGE(19968u,20224u));
static_assert(FIELD_RANGE(20224u,20480u));
static_assert(FIELD_RANGE(20480u,20736u));
static_assert(FIELD_RANGE(20736u,20992u));
static_assert(FIELD_RANGE(20992u,21248u));
static_assert(FIELD_RANGE(21248u,21504u));
static_assert(FIELD_RANGE(21504u,21760u));
static_assert(FIELD_RANGE(21760u,22016u));
static_assert(FIELD_RANGE(22016u,22272u));
static_assert(FIELD_RANGE(22272u,22528u));
static_assert(FIELD_RANGE(22528u,22784u));
static_assert(FIELD_RANGE(22784u,23040u));
static_assert(FIELD_RANGE(23040u,23296u));
static_assert(FIELD_RANGE(23296u,23552u));
static_assert(FIELD_RANGE(23552u,23808u));
static_assert(FIELD_RANGE(23808u,24064u));
static_assert(FIELD_RANGE(24064u,24320u));
static_assert(FIELD_RANGE(24320u,24576u));
static_assert(FIELD_RANGE(24576u,24832u));
static_assert(FIELD_RANGE(24832u,25088u));
static_assert(FIELD_RANGE(25088u,25344u));
static_assert(FIELD_RANGE(25344u,25600u));
static_assert(FIELD_RANGE(25600u,25856u));
static_assert(FIELD_RANGE(25856u,26112u));
static_assert(FIELD_RANGE(26112u,26368u));
static_assert(FIELD_RANGE(26368u,26624u));
static_assert(FIELD_RANGE(26624u,26880u));
static_assert(FIELD_RANGE(26880u,27136u));
static_assert(FIELD_RANGE(27136u,27392u));
static_assert(FIELD_RANGE(27392u,27648u));
static_assert(FIELD_RANGE(27648u,27904u));
static_assert(FIELD_RANGE(27904u,28160u));
static_assert(FIELD_RANGE(28160u,28416u));
static_assert(FIELD_RANGE(28416u,28672u));
static_assert(FIELD_RANGE(28672u,28928u));
static_assert(FIELD_RANGE(28928u,29184u));
static_assert(FIELD_RANGE(29184u,29440u));
static_assert(FIELD_RANGE(29440u,29696u));
static_assert(FIELD_RANGE(29696u,29952u));
static_assert(FIELD_RANGE(29952u,30208u));
static_assert(FIELD_RANGE(30208u,30464u));
static_assert(FIELD_RANGE(30464u,30720u));
static_assert(FIELD_RANGE(30720u,30976u));
static_assert(FIELD_RANGE(30976u,31232u));
static_assert(FIELD_RANGE(31232u,31488u));
static_assert(FIELD_RANGE(31488u,31744u));
static_assert(FIELD_RANGE(31744u,32000u));
static_assert(FIELD_RANGE(32000u,32256u));
static_assert(FIELD_RANGE(32256u,32512u));
static_assert(FIELD_RANGE(32512u,32768u));
static_assert(FIELD_RANGE(32768u,33024u));
static_assert(FIELD_RANGE(33024u,33280u));
static_assert(FIELD_RANGE(33280u,33536u));
static_assert(FIELD_RANGE(33536u,33792u));
static_assert(FIELD_RANGE(33792u,34048u));
static_assert(FIELD_RANGE(34048u,34304u));
static_assert(FIELD_RANGE(34304u,34560u));
static_assert(FIELD_RANGE(34560u,34816u));
static_assert(FIELD_RANGE(34816u,35072u));
static_assert(FIELD_RANGE(35072u,35328u));
static_assert(FIELD_RANGE(35328u,35584u));
static_assert(FIELD_RANGE(35584u,35840u));
static_assert(FIELD_RANGE(35840u,36096u));
static_assert(FIELD_RANGE(36096u,36352u));
static_assert(FIELD_RANGE(36352u,36608u));
static_assert(FIELD_RANGE(36608u,36864u));
static_assert(FIELD_RANGE(36864u,37120u));
static_assert(FIELD_RANGE(37120u,37376u));
static_assert(FIELD_RANGE(37376u,37632u));
static_assert(FIELD_RANGE(37632u,37888u));
static_assert(FIELD_RANGE(37888u,38144u));
static_assert(FIELD_RANGE(38144u,38400u));
static_assert(FIELD_RANGE(38400u,38656u));
static_assert(FIELD_RANGE(38656u,38912u));
static_assert(FIELD_RANGE(38912u,39168u));
static_assert(FIELD_RANGE(39168u,39424u));
static_assert(FIELD_RANGE(39424u,39680u));
static_assert(FIELD_RANGE(39680u,39936u));
static_assert(FIELD_RANGE(39936u,40192u));
static_assert(FIELD_RANGE(40192u,40448u));
static_assert(FIELD_RANGE(40448u,40704u));
static_assert(FIELD_RANGE(40704u,40960u));
static_assert(FIELD_RANGE(40960u,41216u));
static_assert(FIELD_RANGE(41216u,41472u));
static_assert(FIELD_RANGE(41472u,41728u));
static_assert(FIELD_RANGE(41728u,41984u));
static_assert(FIELD_RANGE(41984u,42240u));
static_assert(FIELD_RANGE(42240u,42496u));
static_assert(FIELD_RANGE(42496u,42752u));
static_assert(FIELD_RANGE(42752u,43008u));
static_assert(FIELD_RANGE(43008u,43264u));
static_assert(FIELD_RANGE(43264u,43520u));
static_assert(FIELD_RANGE(43520u,43776u));
static_assert(FIELD_RANGE(43776u,44032u));
static_assert(FIELD_RANGE(44032u,44288u));
static_assert(FIELD_RANGE(44288u,44544u));
static_assert(FIELD_RANGE(44544u,44800u));
static_assert(FIELD_RANGE(44800u,45056u));
static_assert(FIELD_RANGE(45056u,45312u));
static_assert(FIELD_RANGE(45312u,45568u));
static_assert(FIELD_RANGE(45568u,45824u));
static_assert(FIELD_RANGE(45824u,46080u));
static_assert(FIELD_RANGE(46080u,46336u));
static_assert(FIELD_RANGE(46336u,46592u));
static_assert(FIELD_RANGE(46592u,46848u));
static_assert(FIELD_RANGE(46848u,47104u));
static_assert(FIELD_RANGE(47104u,47360u));
static_assert(FIELD_RANGE(47360u,47616u));
static_assert(FIELD_RANGE(47616u,47872u));
static_assert(FIELD_RANGE(47872u,48128u));
static_assert(FIELD_RANGE(48128u,48384u));
static_assert(FIELD_RANGE(48384u,48640u));
static_assert(FIELD_RANGE(48640u,48896u));
static_assert(FIELD_RANGE(48896u,49152u));
static_assert(FIELD_RANGE(49152u,49408u));
static_assert(FIELD_RANGE(49408u,49664u));
static_assert(FIELD_RANGE(49664u,49920u));
static_assert(FIELD_RANGE(49920u,50176u));
static_assert(FIELD_RANGE(50176u,50432u));
static_assert(FIELD_RANGE(50432u,50688u));
static_assert(FIELD_RANGE(50688u,50944u));
static_assert(FIELD_RANGE(50944u,51200u));
static_assert(FIELD_RANGE(51200u,51456u));
static_assert(FIELD_RANGE(51456u,51712u));
static_assert(FIELD_RANGE(51712u,51968u));
static_assert(FIELD_RANGE(51968u,52224u));
static_assert(FIELD_RANGE(52224u,52480u));
static_assert(FIELD_RANGE(52480u,52736u));
static_assert(FIELD_RANGE(52736u,52992u));
static_assert(FIELD_RANGE(52992u,53248u));
static_assert(FIELD_RANGE(53248u,53504u));
static_assert(FIELD_RANGE(53504u,53760u));
static_assert(FIELD_RANGE(53760u,54016u));
static_assert(FIELD_RANGE(54016u,54272u));
static_assert(FIELD_RANGE(54272u,54528u));
static_assert(FIELD_RANGE(54528u,54784u));
static_assert(FIELD_RANGE(54784u,55040u));
static_assert(FIELD_RANGE(55040u,55296u));
static_assert(FIELD_RANGE(55296u,55552u));
static_assert(FIELD_RANGE(55552u,55808u));
static_assert(FIELD_RANGE(55808u,56064u));
static_assert(FIELD_RANGE(56064u,56320u));
static_assert(FIELD_RANGE(56320u,56576u));
static_assert(FIELD_RANGE(56576u,56832u));
static_assert(FIELD_RANGE(56832u,57088u));
static_assert(FIELD_RANGE(57088u,57344u));
static_assert(FIELD_RANGE(57344u,57600u));
static_assert(FIELD_RANGE(57600u,57856u));
static_assert(FIELD_RANGE(57856u,58112u));
static_assert(FIELD_RANGE(58112u,58368u));
static_assert(FIELD_RANGE(58368u,58624u));
static_assert(FIELD_RANGE(58624u,58880u));
static_assert(FIELD_RANGE(58880u,59136u));
static_assert(FIELD_RANGE(59136u,59392u));
static_assert(FIELD_RANGE(59392u,59648u));
static_assert(FIELD_RANGE(59648u,59904u));
static_assert(FIELD_RANGE(59904u,60160u));
static_assert(FIELD_RANGE(60160u,60416u));
static_assert(FIELD_RANGE(60416u,60672u));
static_assert(FIELD_RANGE(60672u,60928u));
static_assert(FIELD_RANGE(60928u,61184u));
static_assert(FIELD_RANGE(61184u,61440u));
static_assert(FIELD_RANGE(61440u,61696u));
static_assert(FIELD_RANGE(61696u,61952u));
static_assert(FIELD_RANGE(61952u,62208u));
static_assert(FIELD_RANGE(62208u,62464u));
static_assert(FIELD_RANGE(62464u,62720u));
static_assert(FIELD_RANGE(62720u,62976u));
static_assert(FIELD_RANGE(62976u,63232u));
static_assert(FIELD_RANGE(63232u,63488u));
static_assert(FIELD_RANGE(63488u,63744u));
static_assert(FIELD_RANGE(63744u,64000u));
static_assert(FIELD_RANGE(64000u,64256u));
static_assert(FIELD_RANGE(64256u,64512u));
static_assert(FIELD_RANGE(64512u,64768u));
static_assert(FIELD_RANGE(64768u,65024u));
static_assert(FIELD_RANGE(65024u,65280u));
static_assert(FIELD_RANGE(65280u,65536u));

inline constexpr bool ALL_65536_ENUMERABLE=true;
inline constexpr bool A_EQUALS_B_BY_IDENTITY=false;
inline constexpr bool EQUAL_VALUE_ERASES_PROVENANCE=false;
inline constexpr bool FIELD_MEMBERS_ARE_ORDINARY_PRIMES=false;
inline constexpr bool FIELD_SIZE_IS_UNIVERSAL_SPECIES_LIMIT=false;
inline constexpr bool FIELD_PROVES_BIOLOGICAL_LAW=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace PRIMAGON_FIELD_65536
