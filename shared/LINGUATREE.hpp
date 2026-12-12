// SPDX-License-Identifier: 0BSD
#pragma once
namespace LINGUATREE {
inline constexpr bool RELEASE_HOLD=true;
enum class FAMILY:unsigned { INDO_EUROPEAN=1,TURKIC,MONGOLIC,TUNGUSIC,URALIC,
    SINO_TIBETAN,KRA_DAI,HMONG_MIEN,AUSTROASIATIC,KOREANIC,JAPONIC,AUSTronesian };
enum class EDGE:unsigned { DESCENT=1,BORROWING,CONTACT,DIVERGENCE,SCRIPT,
    MIGRATION,EXTINCTION,REVIVAL,RECONSTRUCTION };
enum class EVIDENCE:unsigned { DOCUMENTED=1,HYPOTHESIS,NEEDS_REVIEW };
struct NODE { unsigned id; FAMILY family; const char* label; };
inline constexpr NODE seed[]{
    {1,FAMILY::INDO_EUROPEAN,"Russian"},{2,FAMILY::INDO_EUROPEAN,"Ukrainian"},
    {3,FAMILY::INDO_EUROPEAN,"Lithuanian"},{4,FAMILY::INDO_EUROPEAN,"Latvian"},
    {5,FAMILY::URALIC,"Estonian"},{6,FAMILY::TURKIC,"Tatar"},
    {7,FAMILY::TURKIC,"Kazakh"},{8,FAMILY::TURKIC,"Uyghur"},
    {9,FAMILY::MONGOLIC,"Khalkha Mongolian"},{10,FAMILY::MONGOLIC,"Buryat"},
    {11,FAMILY::TUNGUSIC,"Manchu"},{12,FAMILY::TUNGUSIC,"Evenki"},
    {13,FAMILY::SINO_TIBETAN,"Mandarin"},{14,FAMILY::SINO_TIBETAN,"Yue"},
    {15,FAMILY::SINO_TIBETAN,"Wu"},{16,FAMILY::SINO_TIBETAN,"Min"},
    {17,FAMILY::SINO_TIBETAN,"Tibetan"},{18,FAMILY::KRA_DAI,"Zhuang"},
    {19,FAMILY::HMONG_MIEN,"Hmong"},{20,FAMILY::AUSTROASIATIC,"Vietnamese"},
    {21,FAMILY::KOREANIC,"Korean"},{22,FAMILY::JAPONIC,"Japanese"},
    {23,FAMILY::KRA_DAI,"Thai"},{24,FAMILY::AUSTronesian,"Amis"},
    {25,FAMILY::TURKIC,"Crimean Tatar"},{26,FAMILY::INDO_EUROPEAN,"Tajik"},
    {27,FAMILY::TURKIC,"Sakha"},{28,FAMILY::SINO_TIBETAN,"Hakka"},
    {29,FAMILY::SINO_TIBETAN,"Burmese"}
};
inline constexpr unsigned COUNT=sizeof(seed)/sizeof(seed[0]);
constexpr const NODE* find(unsigned id){
    for(const auto& n:seed)if(n.id==id)return &n;
    return nullptr;
}
struct RELATION { unsigned from{},to{}; EDGE kind{}; EVIDENCE evidence{}; unsigned source{}; };
// Structural admission only. A source ID must resolve to evidence externally.
// No automatic ancestry, identity, ethnicity or authority inference.
constexpr bool admissible(RELATION r){
    const auto a=find(r.from),b=find(r.to);
    if(!a||!b||!r.source||r.from==r.to)return false;
    const unsigned k=static_cast<unsigned>(r.kind),e=static_cast<unsigned>(r.evidence);
    if(k<1||k>9||e<1||e>3)return false;
    if(r.kind==EDGE::DESCENT||r.kind==EDGE::DIVERGENCE)
        return a->family==b->family&&r.evidence==EVIDENCE::DOCUMENTED;
    return true;
}
constexpr bool fixture(){
    for(unsigned i=0;i<COUNT;++i){
        if(!seed[i].id)return false;
        for(unsigned j=i+1;j<COUNT;++j)if(seed[i].id==seed[j].id)return false;
    }
    return !admissible({6,2,EDGE::DESCENT,EVIDENCE::DOCUMENTED,1})&&
        admissible({6,2,EDGE::CONTACT,EVIDENCE::HYPOTHESIS,1})&&
        !admissible({1,2,EDGE::DESCENT,EVIDENCE::HYPOTHESIS,1})&&
        !admissible({1,2,EDGE::CONTACT,EVIDENCE::DOCUMENTED,0});
}
static_assert(fixture());
// Seed classifications, not a complete family tree or evidence for any
// specific contact edge. No ancestor nodes or historical dates asserted.
// References: Dellert et al., NorthEuraLex, doi:10.1007/s10579-019-09480-6;
// Glottolog (https://glottolog.org/) for further classification review.
}
