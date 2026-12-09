// SPDX-License-Identifier: 0BSD
#pragma once
// Canonical pointer-free wire format, independent of OPTIMAL V2 game scope.
// Physical byte offsets are bounded native addresses, never LONGA values.
// Serialization is not primality, factorization, provenance or durability proof.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::CLEO::TOPAZ::LASAGNA {
    using U8=unsigned char;
    using U32=unsigned int;
    using SIZE=decltype(sizeof(0));
    static_assert(sizeof(U32)==4);
    static_assert(static_cast<U8>(255)==255&&static_cast<U8>(256)==0);
    enum class STATUS { INVALID, CAPACITY, READY };
    enum class PHASE : U8 { NUMERATOR=1, DENOMINATOR=2, COMPLETE=3, ZERO=4 };
    // Each magnitude: repeated 01 + little-endian U32, terminated by 00.
    // Zero is empty; nonzero last limb must be nonzero.
    // Field order is versioned. Factor entries: side 01/02, prime, exponent.
    // End of factors: 00. No addresses, padding, or host-endian dumps.
    enum FIELD : unsigned { LINEAGE, GENERATION, PREDECESSOR, REVISION,
        ORIGINAL_N, ORIGINAL_D, REMAINING_N, REMAINING_D,
        CANDIDATE, WORK_USED, WORK_LEFT, DISTINCT_COUNT, FACTOR_COUNT, FIELD_COUNT };
    struct MAG { const U32* words=nullptr; SIZE count=0; };
    struct FACTOR { U8 side=0; MAG prime,exponent; };
    struct INPUT {
        MAG field[FIELD_COUNT];
        const FACTOR* factors=nullptr;
        SIZE entries=0;
        PHASE phase=PHASE::NUMERATOR;
        bool positive=true;
    };
    struct SPAN { SIZE begin=0,end=0; };
    struct RECORD {
        SPAN field[FIELD_COUNT];
        SIZE factors_begin=0,factors_end=0;
        PHASE phase=PHASE::NUMERATOR;
        bool positive=true;
        STATUS status=STATUS::INVALID;
    };
    struct WRITER {
        U8* bytes=nullptr; SIZE capacity=0,pos=0;
        constexpr bool put(U8 x) noexcept {
            if(!bytes||pos>=capacity)return false;
            bytes[pos++]=x;return true;
        }
        constexpr bool mag(MAG m) noexcept {
            if(m.count&&(!m.words||m.words[m.count-1]==0))return false;
            for(SIZE i=0;i<m.count;++i){
                if(!put(1))return false;
                for(unsigned j=0;j<4;++j)
                    if(!put(static_cast<U8>(m.words[i]>>(8*j))))return false;
            }
            return put(0);
        }
    };
    struct READER {
        const U8* bytes=nullptr; SIZE size=0,pos=0;
        constexpr bool get(U8& x) noexcept {
            if(!bytes||pos>=size)return false;
            x=bytes[pos++];return true;
        }
        constexpr bool mag(SPAN& out) noexcept {
            const SIZE begin=pos;U32 last=0;bool any=false;
            while(true){
                U8 marker=0;if(!get(marker))return false;
                if(marker==0){
                    if(any&&last==0)return false;
                    out.begin=begin;out.end=pos-1;return true;
                }
                if(marker!=1)return false;
                last=0;
                for(unsigned j=0;j<4;++j){
                    U8 x=0;if(!get(x))return false;
                    last|=static_cast<U32>(x)<<(8*j);
                }
                any=true;
            }
        }
    };
    constexpr U32 word(const U8* b,SIZE p) noexcept {
        U32 x=0;for(unsigned j=0;j<4;++j)x|=static_cast<U32>(b[p+1+j])<<(8*j);
        return x;
    }
    constexpr int compare(const U8* b,SPAN a,SPAN c) noexcept {
        const SIZE n=a.end-a.begin,m=c.end-c.begin;
        if(n!=m)return n<m?-1:1;
        int order=0;
        for(SIZE i=0;i<n;i+=5){
            U32 x=word(b,a.begin+i),y=word(b,c.begin+i);
            if(x<y)order=-1;if(x>y)order=1;
        }
        return order;
    }
    constexpr bool zero(SPAN s) noexcept{return s.begin==s.end;}
    constexpr bool one(const U8* b,SPAN s) noexcept {
        return s.end-s.begin==5&&word(b,s.begin)==1;
    }
    constexpr bool at_least_two(const U8* b,SPAN s) noexcept {
        return !zero(s)&&!one(b,s);
    }
    // Compare a declared LONGA count to the physical number of entries
    // without narrowing the declared magnitude. SIZE is address accounting.
    constexpr bool count_matches(const U8* b,SPAN s,SIZE count) noexcept {
        for(SIZE i=s.begin;i<s.end;i+=5){
            if(word(b,i)!=static_cast<U32>(count))return false;
            if constexpr(sizeof(SIZE)>4) count=static_cast<SIZE>(
                static_cast<unsigned long long>(count)>>32);
            else count=0;
        }
        return count==0;
    }
    constexpr RECORD decode(const U8* bytes,SIZE size) noexcept {
        READER r;r.bytes=bytes;r.size=size;
        RECORD out;U8 x=0;
        constexpr U8 magic[5]={'T','P','Z','L',1};
        for(unsigned i=0;i<5;++i)if(!r.get(x)||x!=magic[i])return RECORD();
        if(!r.get(x)||x<1||x>4)return RECORD();
        out.phase=static_cast<PHASE>(x);
        if(!r.get(x)||x>1)return RECORD();
        out.positive=x==1;
        for(unsigned i=0;i<FIELD_COUNT;++i)
            if(!r.mag(out.field[i]))return RECORD();
        const auto& f=out.field;
        if(zero(f[LINEAGE])||zero(f[GENERATION])||zero(f[REVISION])||
            compare(bytes,f[GENERATION],f[PREDECESSOR])<=0||
            zero(f[ORIGINAL_D])||zero(f[REMAINING_D]))return RECORD();
        if(out.phase==PHASE::ZERO){
            if(!out.positive||!zero(f[ORIGINAL_N])||
                !one(bytes,f[ORIGINAL_D])||!zero(f[REMAINING_N])||
                !one(bytes,f[REMAINING_D])||!zero(f[CANDIDATE])||
                !zero(f[DISTINCT_COUNT])||!zero(f[FACTOR_COUNT]))return RECORD();
        }else{
            if(zero(f[ORIGINAL_N])||zero(f[REMAINING_N])||
                !at_least_two(bytes,f[CANDIDATE]))return RECORD();
            if(compare(bytes,f[REMAINING_N],f[ORIGINAL_N])>0||
                compare(bytes,f[REMAINING_D],f[ORIGINAL_D])>0)return RECORD();
            if(out.phase==PHASE::COMPLETE&&
                (!one(bytes,f[REMAINING_N])||!one(bytes,f[REMAINING_D])))return RECORD();
        }
        out.factors_begin=r.pos;
        U8 prior_side=0;SPAN prior_prime;SIZE entries=0;
        while(true){
            if(!r.get(x))return RECORD();
            if(x==0)break;
            if(x>2||out.phase==PHASE::ZERO||x<prior_side)return RECORD();
            SPAN prime,exponent;
            if(!r.mag(prime)||!r.mag(exponent)||
                !at_least_two(bytes,prime)||zero(exponent))return RECORD();
            if(x==prior_side&&compare(bytes,prior_prime,prime)>=0)return RECORD();
            prior_side=x;prior_prime=prime;++entries;
        }
        out.factors_end=r.pos;
        if(r.pos!=size||!count_matches(bytes,f[DISTINCT_COUNT],entries))return RECORD();
        // Factor multiplicity is preserved as LONGA, independently reconciled
        // during arithmetic admission. This codec does not prove its sum.
        out.status=STATUS::READY;return out;
    }
    struct ENCODE_RESULT { SIZE written=0; STATUS status=STATUS::INVALID; };
    // Caller supplies separate scratch storage, disjoint from inputs.
    // On failure no bytes are published (written remains zero); scratch
    // may contain an incomplete frame and must not replace committed data.
    constexpr ENCODE_RESULT encode(const INPUT& in,U8* scratch,SIZE capacity) noexcept {
        WRITER w;w.bytes=scratch;w.capacity=capacity;
        if(in.entries&&!in.factors)return ENCODE_RESULT();
        for(unsigned i=0;i<FIELD_COUNT;++i){
            MAG m=in.field[i];if(m.count&&(!m.words||m.words[m.count-1]==0))
                return ENCODE_RESULT();
        }
        for(SIZE i=0;i<in.entries;++i){
            const auto& e=in.factors[i];
            if(!e.prime.count||!e.prime.words||!e.exponent.count||!e.exponent.words||
                !e.prime.words[e.prime.count-1]||!e.exponent.words[e.exponent.count-1])
                return ENCODE_RESULT();
        }
        ENCODE_RESULT failed;failed.status=STATUS::CAPACITY;
        constexpr U8 magic[5]={'T','P','Z','L',1};
        for(unsigned i=0;i<5;++i)if(!w.put(magic[i]))return failed;
        if(!w.put(static_cast<U8>(in.phase))||!w.put(in.positive?1:0))return failed;
        for(unsigned i=0;i<FIELD_COUNT;++i)if(!w.mag(in.field[i]))return failed;
        for(SIZE i=0;i<in.entries;++i){
            const auto& e=in.factors[i];
            if(!w.put(e.side)||!w.mag(e.prime)||!w.mag(e.exponent))return failed;
        }
        if(!w.put(0))return failed;
        if(decode(scratch,w.pos).status!=STATUS::READY)return ENCODE_RESULT();
        ENCODE_RESULT ok;ok.written=w.pos;ok.status=STATUS::READY;return ok;
    }
    constexpr bool fixture() noexcept {
        U32 one_word=1,two=2,three=3,seven=7,wide[3]={0,0,1};
        INPUT in;
        in.field[LINEAGE]={&one_word,1};in.field[GENERATION]={wide,3};
        in.field[PREDECESSOR]={&seven,1};in.field[REVISION]={wide,3};
        in.field[ORIGINAL_N]={&seven,1};in.field[ORIGINAL_D]={&one_word,1};
        in.field[REMAINING_N]={&one_word,1};in.field[REMAINING_D]={&one_word,1};
        in.field[CANDIDATE]={&three,1};in.field[DISTINCT_COUNT]={&one_word,1};
        in.field[FACTOR_COUNT]={&one_word,1};in.phase=PHASE::COMPLETE;
        FACTOR factor;factor.side=1;factor.prime={&seven,1};factor.exponent={&one_word,1};
        in.factors=&factor;in.entries=1;
        U8 bytes[256]={};auto e=encode(in,bytes,sizeof(bytes));
        if(e.status!=STATUS::READY)return false;
        auto d=decode(bytes,e.written);
        bool ok=true;
        ok &= d.status==STATUS::READY&&d.phase==PHASE::COMPLETE;
        ok &= d.field[GENERATION].end-d.field[GENERATION].begin==15;
        ok &= word(bytes,d.field[GENERATION].begin+10)==1;
        for(SIZE i=0;i<e.written;++i)ok &= decode(bytes,i).status==STATUS::INVALID;
        bytes[e.written]=0;ok &= decode(bytes,e.written+1).status==STATUS::INVALID;
        bytes[4]=2;ok &= decode(bytes,e.written).status==STATUS::INVALID;bytes[4]=1;
        ok &= encode(in,bytes,e.written-1).written==0;
        factor.prime={&one_word,1};ok &= encode(in,bytes,sizeof(bytes)).status==STATUS::INVALID;
        factor.prime={&seven,1};in.field[ORIGINAL_D]={};
        ok &= encode(in,bytes,sizeof(bytes)).status==STATUS::INVALID;
        return ok;
    }
    static_assert(fixture());
}
// Physical scratch capacity is explicit; no allocation or raw pointer bytes.
// Arithmetic reconciliation, prime certificates, canonical rational reduction,
// authenticated provenance, native publication and ACK remain independent HOLD.
