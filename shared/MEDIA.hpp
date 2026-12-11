// SPDX-License-Identifier: 0BSD
#pragma once
#include "COMPRESSED.hpp"
#include "DECOMPRESSED.hpp"
#include "MEDIA_HVEC.hpp"

// MEDIA C++20
//
// UNION of four independently configurable logical media steps:
//   ENCODE -> COMPRESS -> DECOMPRESS -> DECODE
//
// Each step selects a 4-bit HVEC mask. Each HVEC type may occur at most once
// within that step, giving 16 formations per step and 16^4 == 65,536 complete
// MEDIA configurations.
//
// Project H.NUMBER is a deterministic identifier for this finite superstate.
// It is NOT an ITU-T Recommendation number and does not claim H.264/H.265/etc.
// compatibility or conformance.
namespace MEDIA {

using WORD_VECTOR=MEDIA_HVEC::WORD_VECTOR;
inline constexpr unsigned STEP_FORMATIONS=MEDIA_HVEC::FORMATIONS;
inline constexpr unsigned LOGICAL_STEPS=4u;
inline constexpr unsigned SUPERSTATE_SIZE=
    STEP_FORMATIONS*STEP_FORMATIONS*STEP_FORMATIONS*STEP_FORMATIONS;

enum class STEP : unsigned char {
    ENCODE,
    COMPRESS,
    DECOMPRESS,
    DECODE
};

struct CONFIG final {
    unsigned ordinal;
    unsigned encode_mask;
    unsigned compress_mask;
    unsigned decompress_mask;
    unsigned decode_mask;
};

constexpr CONFIG UNFOLD(unsigned ordinal) noexcept {
    const unsigned d=ordinal&0xFu; ordinal>>=4u;
    const unsigned x=ordinal&0xFu; ordinal>>=4u;
    const unsigned c=ordinal&0xFu; ordinal>>=4u;
    const unsigned e=ordinal&0xFu;
    return {(e<<12u)|(c<<8u)|(x<<4u)|d,e,c,x,d};
}

constexpr unsigned FOLD(CONFIG x) noexcept {
    return ((x.encode_mask&0xFu)<<12u)|
           ((x.compress_mask&0xFu)<<8u)|
           ((x.decompress_mask&0xFu)<<4u)|
           (x.decode_mask&0xFu);
}

struct H_NUMBER final {
    unsigned project_number;
    CONFIG configuration;
};

constexpr H_NUMBER H(unsigned ordinal) noexcept {
    const auto c=UNFOLD(ordinal&0xFFFFu);
    return {c.ordinal,c};
}

struct UNION_WITNESS final {
    H_NUMBER h;
    MEDIA_HVEC::FORMATION encode;
    MEDIA_HVEC::FORMATION compress;
    MEDIA_HVEC::FORMATION decompress;
    MEDIA_HVEC::FORMATION decode;
    bool valid;
};

constexpr UNION_WITNESS UNIONIZE(unsigned ordinal,
                                 const WORD_VECTOR& from,
                                 const WORD_VECTOR& to) noexcept {
    const auto h=H(ordinal);
    const auto e=MEDIA_HVEC::MAKE(h.configuration.encode_mask,from,to);
    const auto c=MEDIA_HVEC::MAKE(h.configuration.compress_mask,from,to);
    const auto x=MEDIA_HVEC::MAKE(h.configuration.decompress_mask,from,to);
    const auto d=MEDIA_HVEC::MAKE(h.configuration.decode_mask,from,to);
    return {h,e,c,x,d,
            FOLD(h.configuration)==h.project_number&&
            e.valid&&c.valid&&x.valid&&d.valid};
}

constexpr bool SUPERSTATE_RANGE(unsigned begin,unsigned end) noexcept {
    if(begin>end||end>SUPERSTATE_SIZE)return false;
    constexpr WORD_VECTOR from{{1u,2u,3u,4u,5u,6u}};
    constexpr WORD_VECTOR to{{6u,5u,4u,3u,2u,1u}};
    for(unsigned i=begin;i<end;++i) {
        const auto w=UNIONIZE(i,from,to);
        if(!w.valid||w.h.project_number!=i)return false;
    }
    return true;
}

constexpr bool COMPLETE_SUPERSTATE() noexcept {return SUPERSTATE_RANGE(0,SUPERSTATE_SIZE);}
static_assert(STEP_FORMATIONS==16u);
static_assert(SUPERSTATE_SIZE==65536u);
static_assert(H(0u).project_number==0u);
static_assert(H(264u).project_number==264u);
static_assert(H(65535u).project_number==65535u);
static_assert(SUPERSTATE_RANGE(0u,128u));
static_assert(SUPERSTATE_RANGE(128u,256u));
static_assert(SUPERSTATE_RANGE(256u,384u));
static_assert(SUPERSTATE_RANGE(384u,512u));
static_assert(SUPERSTATE_RANGE(512u,640u));
static_assert(SUPERSTATE_RANGE(640u,768u));
static_assert(SUPERSTATE_RANGE(768u,896u));
static_assert(SUPERSTATE_RANGE(896u,1024u));
static_assert(SUPERSTATE_RANGE(1024u,1152u));
static_assert(SUPERSTATE_RANGE(1152u,1280u));
static_assert(SUPERSTATE_RANGE(1280u,1408u));
static_assert(SUPERSTATE_RANGE(1408u,1536u));
static_assert(SUPERSTATE_RANGE(1536u,1664u));
static_assert(SUPERSTATE_RANGE(1664u,1792u));
static_assert(SUPERSTATE_RANGE(1792u,1920u));
static_assert(SUPERSTATE_RANGE(1920u,2048u));
static_assert(SUPERSTATE_RANGE(2048u,2176u));
static_assert(SUPERSTATE_RANGE(2176u,2304u));
static_assert(SUPERSTATE_RANGE(2304u,2432u));
static_assert(SUPERSTATE_RANGE(2432u,2560u));
static_assert(SUPERSTATE_RANGE(2560u,2688u));
static_assert(SUPERSTATE_RANGE(2688u,2816u));
static_assert(SUPERSTATE_RANGE(2816u,2944u));
static_assert(SUPERSTATE_RANGE(2944u,3072u));
static_assert(SUPERSTATE_RANGE(3072u,3200u));
static_assert(SUPERSTATE_RANGE(3200u,3328u));
static_assert(SUPERSTATE_RANGE(3328u,3456u));
static_assert(SUPERSTATE_RANGE(3456u,3584u));
static_assert(SUPERSTATE_RANGE(3584u,3712u));
static_assert(SUPERSTATE_RANGE(3712u,3840u));
static_assert(SUPERSTATE_RANGE(3840u,3968u));
static_assert(SUPERSTATE_RANGE(3968u,4096u));
static_assert(SUPERSTATE_RANGE(4096u,4224u));
static_assert(SUPERSTATE_RANGE(4224u,4352u));
static_assert(SUPERSTATE_RANGE(4352u,4480u));
static_assert(SUPERSTATE_RANGE(4480u,4608u));
static_assert(SUPERSTATE_RANGE(4608u,4736u));
static_assert(SUPERSTATE_RANGE(4736u,4864u));
static_assert(SUPERSTATE_RANGE(4864u,4992u));
static_assert(SUPERSTATE_RANGE(4992u,5120u));
static_assert(SUPERSTATE_RANGE(5120u,5248u));
static_assert(SUPERSTATE_RANGE(5248u,5376u));
static_assert(SUPERSTATE_RANGE(5376u,5504u));
static_assert(SUPERSTATE_RANGE(5504u,5632u));
static_assert(SUPERSTATE_RANGE(5632u,5760u));
static_assert(SUPERSTATE_RANGE(5760u,5888u));
static_assert(SUPERSTATE_RANGE(5888u,6016u));
static_assert(SUPERSTATE_RANGE(6016u,6144u));
static_assert(SUPERSTATE_RANGE(6144u,6272u));
static_assert(SUPERSTATE_RANGE(6272u,6400u));
static_assert(SUPERSTATE_RANGE(6400u,6528u));
static_assert(SUPERSTATE_RANGE(6528u,6656u));
static_assert(SUPERSTATE_RANGE(6656u,6784u));
static_assert(SUPERSTATE_RANGE(6784u,6912u));
static_assert(SUPERSTATE_RANGE(6912u,7040u));
static_assert(SUPERSTATE_RANGE(7040u,7168u));
static_assert(SUPERSTATE_RANGE(7168u,7296u));
static_assert(SUPERSTATE_RANGE(7296u,7424u));
static_assert(SUPERSTATE_RANGE(7424u,7552u));
static_assert(SUPERSTATE_RANGE(7552u,7680u));
static_assert(SUPERSTATE_RANGE(7680u,7808u));
static_assert(SUPERSTATE_RANGE(7808u,7936u));
static_assert(SUPERSTATE_RANGE(7936u,8064u));
static_assert(SUPERSTATE_RANGE(8064u,8192u));
static_assert(SUPERSTATE_RANGE(8192u,8320u));
static_assert(SUPERSTATE_RANGE(8320u,8448u));
static_assert(SUPERSTATE_RANGE(8448u,8576u));
static_assert(SUPERSTATE_RANGE(8576u,8704u));
static_assert(SUPERSTATE_RANGE(8704u,8832u));
static_assert(SUPERSTATE_RANGE(8832u,8960u));
static_assert(SUPERSTATE_RANGE(8960u,9088u));
static_assert(SUPERSTATE_RANGE(9088u,9216u));
static_assert(SUPERSTATE_RANGE(9216u,9344u));
static_assert(SUPERSTATE_RANGE(9344u,9472u));
static_assert(SUPERSTATE_RANGE(9472u,9600u));
static_assert(SUPERSTATE_RANGE(9600u,9728u));
static_assert(SUPERSTATE_RANGE(9728u,9856u));
static_assert(SUPERSTATE_RANGE(9856u,9984u));
static_assert(SUPERSTATE_RANGE(9984u,10112u));
static_assert(SUPERSTATE_RANGE(10112u,10240u));
static_assert(SUPERSTATE_RANGE(10240u,10368u));
static_assert(SUPERSTATE_RANGE(10368u,10496u));
static_assert(SUPERSTATE_RANGE(10496u,10624u));
static_assert(SUPERSTATE_RANGE(10624u,10752u));
static_assert(SUPERSTATE_RANGE(10752u,10880u));
static_assert(SUPERSTATE_RANGE(10880u,11008u));
static_assert(SUPERSTATE_RANGE(11008u,11136u));
static_assert(SUPERSTATE_RANGE(11136u,11264u));
static_assert(SUPERSTATE_RANGE(11264u,11392u));
static_assert(SUPERSTATE_RANGE(11392u,11520u));
static_assert(SUPERSTATE_RANGE(11520u,11648u));
static_assert(SUPERSTATE_RANGE(11648u,11776u));
static_assert(SUPERSTATE_RANGE(11776u,11904u));
static_assert(SUPERSTATE_RANGE(11904u,12032u));
static_assert(SUPERSTATE_RANGE(12032u,12160u));
static_assert(SUPERSTATE_RANGE(12160u,12288u));
static_assert(SUPERSTATE_RANGE(12288u,12416u));
static_assert(SUPERSTATE_RANGE(12416u,12544u));
static_assert(SUPERSTATE_RANGE(12544u,12672u));
static_assert(SUPERSTATE_RANGE(12672u,12800u));
static_assert(SUPERSTATE_RANGE(12800u,12928u));
static_assert(SUPERSTATE_RANGE(12928u,13056u));
static_assert(SUPERSTATE_RANGE(13056u,13184u));
static_assert(SUPERSTATE_RANGE(13184u,13312u));
static_assert(SUPERSTATE_RANGE(13312u,13440u));
static_assert(SUPERSTATE_RANGE(13440u,13568u));
static_assert(SUPERSTATE_RANGE(13568u,13696u));
static_assert(SUPERSTATE_RANGE(13696u,13824u));
static_assert(SUPERSTATE_RANGE(13824u,13952u));
static_assert(SUPERSTATE_RANGE(13952u,14080u));
static_assert(SUPERSTATE_RANGE(14080u,14208u));
static_assert(SUPERSTATE_RANGE(14208u,14336u));
static_assert(SUPERSTATE_RANGE(14336u,14464u));
static_assert(SUPERSTATE_RANGE(14464u,14592u));
static_assert(SUPERSTATE_RANGE(14592u,14720u));
static_assert(SUPERSTATE_RANGE(14720u,14848u));
static_assert(SUPERSTATE_RANGE(14848u,14976u));
static_assert(SUPERSTATE_RANGE(14976u,15104u));
static_assert(SUPERSTATE_RANGE(15104u,15232u));
static_assert(SUPERSTATE_RANGE(15232u,15360u));
static_assert(SUPERSTATE_RANGE(15360u,15488u));
static_assert(SUPERSTATE_RANGE(15488u,15616u));
static_assert(SUPERSTATE_RANGE(15616u,15744u));
static_assert(SUPERSTATE_RANGE(15744u,15872u));
static_assert(SUPERSTATE_RANGE(15872u,16000u));
static_assert(SUPERSTATE_RANGE(16000u,16128u));
static_assert(SUPERSTATE_RANGE(16128u,16256u));
static_assert(SUPERSTATE_RANGE(16256u,16384u));
static_assert(SUPERSTATE_RANGE(16384u,16512u));
static_assert(SUPERSTATE_RANGE(16512u,16640u));
static_assert(SUPERSTATE_RANGE(16640u,16768u));
static_assert(SUPERSTATE_RANGE(16768u,16896u));
static_assert(SUPERSTATE_RANGE(16896u,17024u));
static_assert(SUPERSTATE_RANGE(17024u,17152u));
static_assert(SUPERSTATE_RANGE(17152u,17280u));
static_assert(SUPERSTATE_RANGE(17280u,17408u));
static_assert(SUPERSTATE_RANGE(17408u,17536u));
static_assert(SUPERSTATE_RANGE(17536u,17664u));
static_assert(SUPERSTATE_RANGE(17664u,17792u));
static_assert(SUPERSTATE_RANGE(17792u,17920u));
static_assert(SUPERSTATE_RANGE(17920u,18048u));
static_assert(SUPERSTATE_RANGE(18048u,18176u));
static_assert(SUPERSTATE_RANGE(18176u,18304u));
static_assert(SUPERSTATE_RANGE(18304u,18432u));
static_assert(SUPERSTATE_RANGE(18432u,18560u));
static_assert(SUPERSTATE_RANGE(18560u,18688u));
static_assert(SUPERSTATE_RANGE(18688u,18816u));
static_assert(SUPERSTATE_RANGE(18816u,18944u));
static_assert(SUPERSTATE_RANGE(18944u,19072u));
static_assert(SUPERSTATE_RANGE(19072u,19200u));
static_assert(SUPERSTATE_RANGE(19200u,19328u));
static_assert(SUPERSTATE_RANGE(19328u,19456u));
static_assert(SUPERSTATE_RANGE(19456u,19584u));
static_assert(SUPERSTATE_RANGE(19584u,19712u));
static_assert(SUPERSTATE_RANGE(19712u,19840u));
static_assert(SUPERSTATE_RANGE(19840u,19968u));
static_assert(SUPERSTATE_RANGE(19968u,20096u));
static_assert(SUPERSTATE_RANGE(20096u,20224u));
static_assert(SUPERSTATE_RANGE(20224u,20352u));
static_assert(SUPERSTATE_RANGE(20352u,20480u));
static_assert(SUPERSTATE_RANGE(20480u,20608u));
static_assert(SUPERSTATE_RANGE(20608u,20736u));
static_assert(SUPERSTATE_RANGE(20736u,20864u));
static_assert(SUPERSTATE_RANGE(20864u,20992u));
static_assert(SUPERSTATE_RANGE(20992u,21120u));
static_assert(SUPERSTATE_RANGE(21120u,21248u));
static_assert(SUPERSTATE_RANGE(21248u,21376u));
static_assert(SUPERSTATE_RANGE(21376u,21504u));
static_assert(SUPERSTATE_RANGE(21504u,21632u));
static_assert(SUPERSTATE_RANGE(21632u,21760u));
static_assert(SUPERSTATE_RANGE(21760u,21888u));
static_assert(SUPERSTATE_RANGE(21888u,22016u));
static_assert(SUPERSTATE_RANGE(22016u,22144u));
static_assert(SUPERSTATE_RANGE(22144u,22272u));
static_assert(SUPERSTATE_RANGE(22272u,22400u));
static_assert(SUPERSTATE_RANGE(22400u,22528u));
static_assert(SUPERSTATE_RANGE(22528u,22656u));
static_assert(SUPERSTATE_RANGE(22656u,22784u));
static_assert(SUPERSTATE_RANGE(22784u,22912u));
static_assert(SUPERSTATE_RANGE(22912u,23040u));
static_assert(SUPERSTATE_RANGE(23040u,23168u));
static_assert(SUPERSTATE_RANGE(23168u,23296u));
static_assert(SUPERSTATE_RANGE(23296u,23424u));
static_assert(SUPERSTATE_RANGE(23424u,23552u));
static_assert(SUPERSTATE_RANGE(23552u,23680u));
static_assert(SUPERSTATE_RANGE(23680u,23808u));
static_assert(SUPERSTATE_RANGE(23808u,23936u));
static_assert(SUPERSTATE_RANGE(23936u,24064u));
static_assert(SUPERSTATE_RANGE(24064u,24192u));
static_assert(SUPERSTATE_RANGE(24192u,24320u));
static_assert(SUPERSTATE_RANGE(24320u,24448u));
static_assert(SUPERSTATE_RANGE(24448u,24576u));
static_assert(SUPERSTATE_RANGE(24576u,24704u));
static_assert(SUPERSTATE_RANGE(24704u,24832u));
static_assert(SUPERSTATE_RANGE(24832u,24960u));
static_assert(SUPERSTATE_RANGE(24960u,25088u));
static_assert(SUPERSTATE_RANGE(25088u,25216u));
static_assert(SUPERSTATE_RANGE(25216u,25344u));
static_assert(SUPERSTATE_RANGE(25344u,25472u));
static_assert(SUPERSTATE_RANGE(25472u,25600u));
static_assert(SUPERSTATE_RANGE(25600u,25728u));
static_assert(SUPERSTATE_RANGE(25728u,25856u));
static_assert(SUPERSTATE_RANGE(25856u,25984u));
static_assert(SUPERSTATE_RANGE(25984u,26112u));
static_assert(SUPERSTATE_RANGE(26112u,26240u));
static_assert(SUPERSTATE_RANGE(26240u,26368u));
static_assert(SUPERSTATE_RANGE(26368u,26496u));
static_assert(SUPERSTATE_RANGE(26496u,26624u));
static_assert(SUPERSTATE_RANGE(26624u,26752u));
static_assert(SUPERSTATE_RANGE(26752u,26880u));
static_assert(SUPERSTATE_RANGE(26880u,27008u));
static_assert(SUPERSTATE_RANGE(27008u,27136u));
static_assert(SUPERSTATE_RANGE(27136u,27264u));
static_assert(SUPERSTATE_RANGE(27264u,27392u));
static_assert(SUPERSTATE_RANGE(27392u,27520u));
static_assert(SUPERSTATE_RANGE(27520u,27648u));
static_assert(SUPERSTATE_RANGE(27648u,27776u));
static_assert(SUPERSTATE_RANGE(27776u,27904u));
static_assert(SUPERSTATE_RANGE(27904u,28032u));
static_assert(SUPERSTATE_RANGE(28032u,28160u));
static_assert(SUPERSTATE_RANGE(28160u,28288u));
static_assert(SUPERSTATE_RANGE(28288u,28416u));
static_assert(SUPERSTATE_RANGE(28416u,28544u));
static_assert(SUPERSTATE_RANGE(28544u,28672u));
static_assert(SUPERSTATE_RANGE(28672u,28800u));
static_assert(SUPERSTATE_RANGE(28800u,28928u));
static_assert(SUPERSTATE_RANGE(28928u,29056u));
static_assert(SUPERSTATE_RANGE(29056u,29184u));
static_assert(SUPERSTATE_RANGE(29184u,29312u));
static_assert(SUPERSTATE_RANGE(29312u,29440u));
static_assert(SUPERSTATE_RANGE(29440u,29568u));
static_assert(SUPERSTATE_RANGE(29568u,29696u));
static_assert(SUPERSTATE_RANGE(29696u,29824u));
static_assert(SUPERSTATE_RANGE(29824u,29952u));
static_assert(SUPERSTATE_RANGE(29952u,30080u));
static_assert(SUPERSTATE_RANGE(30080u,30208u));
static_assert(SUPERSTATE_RANGE(30208u,30336u));
static_assert(SUPERSTATE_RANGE(30336u,30464u));
static_assert(SUPERSTATE_RANGE(30464u,30592u));
static_assert(SUPERSTATE_RANGE(30592u,30720u));
static_assert(SUPERSTATE_RANGE(30720u,30848u));
static_assert(SUPERSTATE_RANGE(30848u,30976u));
static_assert(SUPERSTATE_RANGE(30976u,31104u));
static_assert(SUPERSTATE_RANGE(31104u,31232u));
static_assert(SUPERSTATE_RANGE(31232u,31360u));
static_assert(SUPERSTATE_RANGE(31360u,31488u));
static_assert(SUPERSTATE_RANGE(31488u,31616u));
static_assert(SUPERSTATE_RANGE(31616u,31744u));
static_assert(SUPERSTATE_RANGE(31744u,31872u));
static_assert(SUPERSTATE_RANGE(31872u,32000u));
static_assert(SUPERSTATE_RANGE(32000u,32128u));
static_assert(SUPERSTATE_RANGE(32128u,32256u));
static_assert(SUPERSTATE_RANGE(32256u,32384u));
static_assert(SUPERSTATE_RANGE(32384u,32512u));
static_assert(SUPERSTATE_RANGE(32512u,32640u));
static_assert(SUPERSTATE_RANGE(32640u,32768u));
static_assert(SUPERSTATE_RANGE(32768u,32896u));
static_assert(SUPERSTATE_RANGE(32896u,33024u));
static_assert(SUPERSTATE_RANGE(33024u,33152u));
static_assert(SUPERSTATE_RANGE(33152u,33280u));
static_assert(SUPERSTATE_RANGE(33280u,33408u));
static_assert(SUPERSTATE_RANGE(33408u,33536u));
static_assert(SUPERSTATE_RANGE(33536u,33664u));
static_assert(SUPERSTATE_RANGE(33664u,33792u));
static_assert(SUPERSTATE_RANGE(33792u,33920u));
static_assert(SUPERSTATE_RANGE(33920u,34048u));
static_assert(SUPERSTATE_RANGE(34048u,34176u));
static_assert(SUPERSTATE_RANGE(34176u,34304u));
static_assert(SUPERSTATE_RANGE(34304u,34432u));
static_assert(SUPERSTATE_RANGE(34432u,34560u));
static_assert(SUPERSTATE_RANGE(34560u,34688u));
static_assert(SUPERSTATE_RANGE(34688u,34816u));
static_assert(SUPERSTATE_RANGE(34816u,34944u));
static_assert(SUPERSTATE_RANGE(34944u,35072u));
static_assert(SUPERSTATE_RANGE(35072u,35200u));
static_assert(SUPERSTATE_RANGE(35200u,35328u));
static_assert(SUPERSTATE_RANGE(35328u,35456u));
static_assert(SUPERSTATE_RANGE(35456u,35584u));
static_assert(SUPERSTATE_RANGE(35584u,35712u));
static_assert(SUPERSTATE_RANGE(35712u,35840u));
static_assert(SUPERSTATE_RANGE(35840u,35968u));
static_assert(SUPERSTATE_RANGE(35968u,36096u));
static_assert(SUPERSTATE_RANGE(36096u,36224u));
static_assert(SUPERSTATE_RANGE(36224u,36352u));
static_assert(SUPERSTATE_RANGE(36352u,36480u));
static_assert(SUPERSTATE_RANGE(36480u,36608u));
static_assert(SUPERSTATE_RANGE(36608u,36736u));
static_assert(SUPERSTATE_RANGE(36736u,36864u));
static_assert(SUPERSTATE_RANGE(36864u,36992u));
static_assert(SUPERSTATE_RANGE(36992u,37120u));
static_assert(SUPERSTATE_RANGE(37120u,37248u));
static_assert(SUPERSTATE_RANGE(37248u,37376u));
static_assert(SUPERSTATE_RANGE(37376u,37504u));
static_assert(SUPERSTATE_RANGE(37504u,37632u));
static_assert(SUPERSTATE_RANGE(37632u,37760u));
static_assert(SUPERSTATE_RANGE(37760u,37888u));
static_assert(SUPERSTATE_RANGE(37888u,38016u));
static_assert(SUPERSTATE_RANGE(38016u,38144u));
static_assert(SUPERSTATE_RANGE(38144u,38272u));
static_assert(SUPERSTATE_RANGE(38272u,38400u));
static_assert(SUPERSTATE_RANGE(38400u,38528u));
static_assert(SUPERSTATE_RANGE(38528u,38656u));
static_assert(SUPERSTATE_RANGE(38656u,38784u));
static_assert(SUPERSTATE_RANGE(38784u,38912u));
static_assert(SUPERSTATE_RANGE(38912u,39040u));
static_assert(SUPERSTATE_RANGE(39040u,39168u));
static_assert(SUPERSTATE_RANGE(39168u,39296u));
static_assert(SUPERSTATE_RANGE(39296u,39424u));
static_assert(SUPERSTATE_RANGE(39424u,39552u));
static_assert(SUPERSTATE_RANGE(39552u,39680u));
static_assert(SUPERSTATE_RANGE(39680u,39808u));
static_assert(SUPERSTATE_RANGE(39808u,39936u));
static_assert(SUPERSTATE_RANGE(39936u,40064u));
static_assert(SUPERSTATE_RANGE(40064u,40192u));
static_assert(SUPERSTATE_RANGE(40192u,40320u));
static_assert(SUPERSTATE_RANGE(40320u,40448u));
static_assert(SUPERSTATE_RANGE(40448u,40576u));
static_assert(SUPERSTATE_RANGE(40576u,40704u));
static_assert(SUPERSTATE_RANGE(40704u,40832u));
static_assert(SUPERSTATE_RANGE(40832u,40960u));
static_assert(SUPERSTATE_RANGE(40960u,41088u));
static_assert(SUPERSTATE_RANGE(41088u,41216u));
static_assert(SUPERSTATE_RANGE(41216u,41344u));
static_assert(SUPERSTATE_RANGE(41344u,41472u));
static_assert(SUPERSTATE_RANGE(41472u,41600u));
static_assert(SUPERSTATE_RANGE(41600u,41728u));
static_assert(SUPERSTATE_RANGE(41728u,41856u));
static_assert(SUPERSTATE_RANGE(41856u,41984u));
static_assert(SUPERSTATE_RANGE(41984u,42112u));
static_assert(SUPERSTATE_RANGE(42112u,42240u));
static_assert(SUPERSTATE_RANGE(42240u,42368u));
static_assert(SUPERSTATE_RANGE(42368u,42496u));
static_assert(SUPERSTATE_RANGE(42496u,42624u));
static_assert(SUPERSTATE_RANGE(42624u,42752u));
static_assert(SUPERSTATE_RANGE(42752u,42880u));
static_assert(SUPERSTATE_RANGE(42880u,43008u));
static_assert(SUPERSTATE_RANGE(43008u,43136u));
static_assert(SUPERSTATE_RANGE(43136u,43264u));
static_assert(SUPERSTATE_RANGE(43264u,43392u));
static_assert(SUPERSTATE_RANGE(43392u,43520u));
static_assert(SUPERSTATE_RANGE(43520u,43648u));
static_assert(SUPERSTATE_RANGE(43648u,43776u));
static_assert(SUPERSTATE_RANGE(43776u,43904u));
static_assert(SUPERSTATE_RANGE(43904u,44032u));
static_assert(SUPERSTATE_RANGE(44032u,44160u));
static_assert(SUPERSTATE_RANGE(44160u,44288u));
static_assert(SUPERSTATE_RANGE(44288u,44416u));
static_assert(SUPERSTATE_RANGE(44416u,44544u));
static_assert(SUPERSTATE_RANGE(44544u,44672u));
static_assert(SUPERSTATE_RANGE(44672u,44800u));
static_assert(SUPERSTATE_RANGE(44800u,44928u));
static_assert(SUPERSTATE_RANGE(44928u,45056u));
static_assert(SUPERSTATE_RANGE(45056u,45184u));
static_assert(SUPERSTATE_RANGE(45184u,45312u));
static_assert(SUPERSTATE_RANGE(45312u,45440u));
static_assert(SUPERSTATE_RANGE(45440u,45568u));
static_assert(SUPERSTATE_RANGE(45568u,45696u));
static_assert(SUPERSTATE_RANGE(45696u,45824u));
static_assert(SUPERSTATE_RANGE(45824u,45952u));
static_assert(SUPERSTATE_RANGE(45952u,46080u));
static_assert(SUPERSTATE_RANGE(46080u,46208u));
static_assert(SUPERSTATE_RANGE(46208u,46336u));
static_assert(SUPERSTATE_RANGE(46336u,46464u));
static_assert(SUPERSTATE_RANGE(46464u,46592u));
static_assert(SUPERSTATE_RANGE(46592u,46720u));
static_assert(SUPERSTATE_RANGE(46720u,46848u));
static_assert(SUPERSTATE_RANGE(46848u,46976u));
static_assert(SUPERSTATE_RANGE(46976u,47104u));
static_assert(SUPERSTATE_RANGE(47104u,47232u));
static_assert(SUPERSTATE_RANGE(47232u,47360u));
static_assert(SUPERSTATE_RANGE(47360u,47488u));
static_assert(SUPERSTATE_RANGE(47488u,47616u));
static_assert(SUPERSTATE_RANGE(47616u,47744u));
static_assert(SUPERSTATE_RANGE(47744u,47872u));
static_assert(SUPERSTATE_RANGE(47872u,48000u));
static_assert(SUPERSTATE_RANGE(48000u,48128u));
static_assert(SUPERSTATE_RANGE(48128u,48256u));
static_assert(SUPERSTATE_RANGE(48256u,48384u));
static_assert(SUPERSTATE_RANGE(48384u,48512u));
static_assert(SUPERSTATE_RANGE(48512u,48640u));
static_assert(SUPERSTATE_RANGE(48640u,48768u));
static_assert(SUPERSTATE_RANGE(48768u,48896u));
static_assert(SUPERSTATE_RANGE(48896u,49024u));
static_assert(SUPERSTATE_RANGE(49024u,49152u));
static_assert(SUPERSTATE_RANGE(49152u,49280u));
static_assert(SUPERSTATE_RANGE(49280u,49408u));
static_assert(SUPERSTATE_RANGE(49408u,49536u));
static_assert(SUPERSTATE_RANGE(49536u,49664u));
static_assert(SUPERSTATE_RANGE(49664u,49792u));
static_assert(SUPERSTATE_RANGE(49792u,49920u));
static_assert(SUPERSTATE_RANGE(49920u,50048u));
static_assert(SUPERSTATE_RANGE(50048u,50176u));
static_assert(SUPERSTATE_RANGE(50176u,50304u));
static_assert(SUPERSTATE_RANGE(50304u,50432u));
static_assert(SUPERSTATE_RANGE(50432u,50560u));
static_assert(SUPERSTATE_RANGE(50560u,50688u));
static_assert(SUPERSTATE_RANGE(50688u,50816u));
static_assert(SUPERSTATE_RANGE(50816u,50944u));
static_assert(SUPERSTATE_RANGE(50944u,51072u));
static_assert(SUPERSTATE_RANGE(51072u,51200u));
static_assert(SUPERSTATE_RANGE(51200u,51328u));
static_assert(SUPERSTATE_RANGE(51328u,51456u));
static_assert(SUPERSTATE_RANGE(51456u,51584u));
static_assert(SUPERSTATE_RANGE(51584u,51712u));
static_assert(SUPERSTATE_RANGE(51712u,51840u));
static_assert(SUPERSTATE_RANGE(51840u,51968u));
static_assert(SUPERSTATE_RANGE(51968u,52096u));
static_assert(SUPERSTATE_RANGE(52096u,52224u));
static_assert(SUPERSTATE_RANGE(52224u,52352u));
static_assert(SUPERSTATE_RANGE(52352u,52480u));
static_assert(SUPERSTATE_RANGE(52480u,52608u));
static_assert(SUPERSTATE_RANGE(52608u,52736u));
static_assert(SUPERSTATE_RANGE(52736u,52864u));
static_assert(SUPERSTATE_RANGE(52864u,52992u));
static_assert(SUPERSTATE_RANGE(52992u,53120u));
static_assert(SUPERSTATE_RANGE(53120u,53248u));
static_assert(SUPERSTATE_RANGE(53248u,53376u));
static_assert(SUPERSTATE_RANGE(53376u,53504u));
static_assert(SUPERSTATE_RANGE(53504u,53632u));
static_assert(SUPERSTATE_RANGE(53632u,53760u));
static_assert(SUPERSTATE_RANGE(53760u,53888u));
static_assert(SUPERSTATE_RANGE(53888u,54016u));
static_assert(SUPERSTATE_RANGE(54016u,54144u));
static_assert(SUPERSTATE_RANGE(54144u,54272u));
static_assert(SUPERSTATE_RANGE(54272u,54400u));
static_assert(SUPERSTATE_RANGE(54400u,54528u));
static_assert(SUPERSTATE_RANGE(54528u,54656u));
static_assert(SUPERSTATE_RANGE(54656u,54784u));
static_assert(SUPERSTATE_RANGE(54784u,54912u));
static_assert(SUPERSTATE_RANGE(54912u,55040u));
static_assert(SUPERSTATE_RANGE(55040u,55168u));
static_assert(SUPERSTATE_RANGE(55168u,55296u));
static_assert(SUPERSTATE_RANGE(55296u,55424u));
static_assert(SUPERSTATE_RANGE(55424u,55552u));
static_assert(SUPERSTATE_RANGE(55552u,55680u));
static_assert(SUPERSTATE_RANGE(55680u,55808u));
static_assert(SUPERSTATE_RANGE(55808u,55936u));
static_assert(SUPERSTATE_RANGE(55936u,56064u));
static_assert(SUPERSTATE_RANGE(56064u,56192u));
static_assert(SUPERSTATE_RANGE(56192u,56320u));
static_assert(SUPERSTATE_RANGE(56320u,56448u));
static_assert(SUPERSTATE_RANGE(56448u,56576u));
static_assert(SUPERSTATE_RANGE(56576u,56704u));
static_assert(SUPERSTATE_RANGE(56704u,56832u));
static_assert(SUPERSTATE_RANGE(56832u,56960u));
static_assert(SUPERSTATE_RANGE(56960u,57088u));
static_assert(SUPERSTATE_RANGE(57088u,57216u));
static_assert(SUPERSTATE_RANGE(57216u,57344u));
static_assert(SUPERSTATE_RANGE(57344u,57472u));
static_assert(SUPERSTATE_RANGE(57472u,57600u));
static_assert(SUPERSTATE_RANGE(57600u,57728u));
static_assert(SUPERSTATE_RANGE(57728u,57856u));
static_assert(SUPERSTATE_RANGE(57856u,57984u));
static_assert(SUPERSTATE_RANGE(57984u,58112u));
static_assert(SUPERSTATE_RANGE(58112u,58240u));
static_assert(SUPERSTATE_RANGE(58240u,58368u));
static_assert(SUPERSTATE_RANGE(58368u,58496u));
static_assert(SUPERSTATE_RANGE(58496u,58624u));
static_assert(SUPERSTATE_RANGE(58624u,58752u));
static_assert(SUPERSTATE_RANGE(58752u,58880u));
static_assert(SUPERSTATE_RANGE(58880u,59008u));
static_assert(SUPERSTATE_RANGE(59008u,59136u));
static_assert(SUPERSTATE_RANGE(59136u,59264u));
static_assert(SUPERSTATE_RANGE(59264u,59392u));
static_assert(SUPERSTATE_RANGE(59392u,59520u));
static_assert(SUPERSTATE_RANGE(59520u,59648u));
static_assert(SUPERSTATE_RANGE(59648u,59776u));
static_assert(SUPERSTATE_RANGE(59776u,59904u));
static_assert(SUPERSTATE_RANGE(59904u,60032u));
static_assert(SUPERSTATE_RANGE(60032u,60160u));
static_assert(SUPERSTATE_RANGE(60160u,60288u));
static_assert(SUPERSTATE_RANGE(60288u,60416u));
static_assert(SUPERSTATE_RANGE(60416u,60544u));
static_assert(SUPERSTATE_RANGE(60544u,60672u));
static_assert(SUPERSTATE_RANGE(60672u,60800u));
static_assert(SUPERSTATE_RANGE(60800u,60928u));
static_assert(SUPERSTATE_RANGE(60928u,61056u));
static_assert(SUPERSTATE_RANGE(61056u,61184u));
static_assert(SUPERSTATE_RANGE(61184u,61312u));
static_assert(SUPERSTATE_RANGE(61312u,61440u));
static_assert(SUPERSTATE_RANGE(61440u,61568u));
static_assert(SUPERSTATE_RANGE(61568u,61696u));
static_assert(SUPERSTATE_RANGE(61696u,61824u));
static_assert(SUPERSTATE_RANGE(61824u,61952u));
static_assert(SUPERSTATE_RANGE(61952u,62080u));
static_assert(SUPERSTATE_RANGE(62080u,62208u));
static_assert(SUPERSTATE_RANGE(62208u,62336u));
static_assert(SUPERSTATE_RANGE(62336u,62464u));
static_assert(SUPERSTATE_RANGE(62464u,62592u));
static_assert(SUPERSTATE_RANGE(62592u,62720u));
static_assert(SUPERSTATE_RANGE(62720u,62848u));
static_assert(SUPERSTATE_RANGE(62848u,62976u));
static_assert(SUPERSTATE_RANGE(62976u,63104u));
static_assert(SUPERSTATE_RANGE(63104u,63232u));
static_assert(SUPERSTATE_RANGE(63232u,63360u));
static_assert(SUPERSTATE_RANGE(63360u,63488u));
static_assert(SUPERSTATE_RANGE(63488u,63616u));
static_assert(SUPERSTATE_RANGE(63616u,63744u));
static_assert(SUPERSTATE_RANGE(63744u,63872u));
static_assert(SUPERSTATE_RANGE(63872u,64000u));
static_assert(SUPERSTATE_RANGE(64000u,64128u));
static_assert(SUPERSTATE_RANGE(64128u,64256u));
static_assert(SUPERSTATE_RANGE(64256u,64384u));
static_assert(SUPERSTATE_RANGE(64384u,64512u));
static_assert(SUPERSTATE_RANGE(64512u,64640u));
static_assert(SUPERSTATE_RANGE(64640u,64768u));
static_assert(SUPERSTATE_RANGE(64768u,64896u));
static_assert(SUPERSTATE_RANGE(64896u,65024u));
static_assert(SUPERSTATE_RANGE(65024u,65152u));
static_assert(SUPERSTATE_RANGE(65152u,65280u));
static_assert(SUPERSTATE_RANGE(65280u,65408u));
static_assert(SUPERSTATE_RANGE(65408u,65536u));

inline constexpr bool UNIONIZES_CODEC_COMPRESSOR_DECOMPRESSOR_DECODER=true;
inline constexpr bool ALL_65536_MEDIA_CONFIGURATIONS_ENUMERATED=true;
inline constexpr bool H_NUMBERS_ARE_PROJECT_LOCAL=true;
inline constexpr bool PROJECT_H264_EXISTS_AS_ORDINAL=true;
inline constexpr bool PROJECT_H264_EQUALS_ITU_H264=false;
inline constexpr bool ITU_H_SERIES_CONFORMANCE=false;
inline constexpr bool MPEG_CONFORMANCE_CLAIM=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace MEDIA
