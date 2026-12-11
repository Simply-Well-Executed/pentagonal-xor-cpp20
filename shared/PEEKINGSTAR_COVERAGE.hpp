// SPDX-License-Identifier: 0BSD
#pragma once
#include "PEEKINGSTAR.hpp"
namespace GLONASS::PEEKINGSTAR {
enum class ADMISSION:U8{ACCEPTED,INVALID,SOURCE_MISMATCH,DUPLICATE,CONTRADICTION,CAPACITY_HOLD,FROZEN};
struct INTERVAL{U64 begin,end;};
struct COVERAGE_REPORT{
 bool valid=false;U64 source_length=0,observations=0,unique_bytes=0,unobserved_bytes=0,redundant_bytes=0;bool redundancy_overflow=false;
 constexpr RATIONAL coverage()const noexcept{return valid?reduce(unique_bytes,source_length):RATIONAL{0,0};}
 constexpr RATIONAL loss()const noexcept{return valid?reduce(unobserved_bytes,source_length):RATIONAL{0,0};}
};
constexpr bool valid_witness(const WITNESS& w)noexcept{
 const auto& p=w.provenance;
 return w.state==STATE::MATCH&&w.source_length&&w.matched&&w.offset<=w.source_length&&w.matched<=w.source_length-w.offset&&p.source_id&&p.pattern_id&&p.observer_id&&p.session_id&&p.observation_id;
}
constexpr bool same_identity(const WITNESS&a,const WITNESS&b)noexcept{
 return a.provenance.observer_id==b.provenance.observer_id&&a.provenance.session_id==b.provenance.session_id&&a.provenance.observation_id==b.provenance.observation_id;
}
constexpr bool same_record(const WITNESS&a,const WITNESS&b)noexcept{
 return same_identity(a,b)&&a.provenance.source_id==b.provenance.source_id&&a.provenance.pattern_id==b.provenance.pattern_id&&a.state==b.state&&a.offset==b.offset&&a.matched==b.matched&&a.source_length==b.source_length;
}
template<unsigned CAPACITY>class COVERAGE_UNION final{
 static_assert(CAPACITY>0);
 const U64 source_id_,source_length_;WITNESS ledger_[CAPACITY]{};unsigned count_=0;bool frozen_=false,contradiction_=false;
public:
 constexpr COVERAGE_UNION(U64 s,U64 n)noexcept:source_id_(s),source_length_(n){}
 constexpr unsigned count()const noexcept{return count_;}
 constexpr bool frozen()const noexcept{return frozen_;}
 constexpr ADMISSION admit(const WITNESS&w)noexcept{
 if(frozen_)return ADMISSION::FROZEN;
 if(contradiction_)return ADMISSION::CONTRADICTION;
 if(!valid_witness(w))return ADMISSION::INVALID;
 for(unsigned i=0;i<count_;++i)if(same_identity(ledger_[i],w)){
 if(same_record(ledger_[i],w))return ADMISSION::DUPLICATE;
 contradiction_=true;return ADMISSION::CONTRADICTION;}
 if(w.provenance.source_id!=source_id_||w.source_length!=source_length_)return ADMISSION::SOURCE_MISMATCH;
 if(count_==CAPACITY)return ADMISSION::CAPACITY_HOLD;
 ledger_[count_++]=w;return ADMISSION::ACCEPTED;}
 constexpr bool observe(unsigned i,WITNESS&out)const noexcept{if(i>=count_)return false;out=ledger_[i];return true;}
 constexpr COVERAGE_REPORT report()const noexcept{
 if(!source_id_||!source_length_||contradiction_)return {};
 INTERVAL d[CAPACITY]{};
 for(unsigned i=0;i<count_;++i)d[i]={ledger_[i].offset,ledger_[i].offset+ledger_[i].matched};
 for(unsigned i=1;i<count_;++i){auto k=d[i];unsigned j=i;while(j&&d[j-1].begin>k.begin){d[j]=d[j-1];--j;}d[j]=k;}
 U64 unique=0,redundant=0,frontier=0;bool overflow=false;
 for(unsigned i=0;i<count_;++i){auto x=d[i];U64 start=x.begin>frontier?x.begin:frontier;
 U64 fresh=x.end>start?x.end-start:0;unique+=fresh;U64 repeated=x.end-x.begin-fresh;
 if(!overflow){if(repeated>~0ULL-redundant){overflow=true;redundant=0;}else redundant+=repeated;}
 if(x.end>frontier)frontier=x.end;}
 return {true,source_length_,count_,unique,source_length_-unique,redundant,overflow};}
 constexpr bool freeze()noexcept{auto r=report();if(frozen_||!count_||!r.valid||r.redundancy_overflow)return false;frozen_=true;return true;}
};
}
