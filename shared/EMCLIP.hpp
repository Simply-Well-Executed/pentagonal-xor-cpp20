// SPDX-License-Identifier: 0BSD
#pragma once
// EMCLIP: selected Unicode identities and strict authoring protocol.
// No normalization, reordering, glyph shaping or full UAX #9 claim.
namespace GLONASS::EMCLIP {
    using SIZE=decltype(sizeof(0));
    inline constexpr char32_t SUMMATION=U'\u2211',SIGMA=U'\u03A3',
        PRODUCT=U'\u220F',EPSILON=U'\u03B5',LUNATE=U'\u03F5',
        ELEMENT=U'\u2208',INTEGRAL=U'\u222B';
    inline constexpr char32_t ZWNJ=U'\u200C',ZWJ=U'\u200D',
        LRI=U'\u2066',RLI=U'\u2067',FSI=U'\u2068',PDI=U'\u2069',
        VS15=U'\uFE0E',VS16=U'\uFE0F';
    static_assert(SUMMATION!=SIGMA&&EPSILON!=ELEMENT);
    enum class ROLE { ORDINARY,MATHEMATICAL,ISOLATE_OPEN,ISOLATE_CLOSE,
        JOINER,VARIATION_SELECTOR,INVALID };
    enum class STATUS { UNKNOWN,VERIFIED,REJECTED };
    constexpr bool VALID_SCALAR(char32_t c) noexcept {
        return c<=0x10FFFF&&!(c>=0xD800&&c<=0xDFFF);
    }
    constexpr ROLE CLASSIFY(char32_t c) noexcept {
        if(!VALID_SCALAR(c))return ROLE::INVALID;
        if(c==LRI||c==RLI||c==FSI)return ROLE::ISOLATE_OPEN;
        if(c==PDI)return ROLE::ISOLATE_CLOSE;
        if(c==ZWJ||c==ZWNJ)return ROLE::JOINER;
        if((c>=0x180B&&c<=0x180D)||c==0x180F||
            (c>=0xFE00&&c<=0xFE0F)||(c>=0xE0100&&c<=0xE01EF))
            return ROLE::VARIATION_SELECTOR;
        if(c==SUMMATION||c==SIGMA||c==PRODUCT||c==EPSILON||
            c==LUNATE||c==ELEMENT||c==INTEGRAL)return ROLE::MATHEMATICAL;
        return ROLE::ORDINARY;
    }
    struct WITNESS {
        char32_t LEFT=0,CENTER=0,RIGHT=0;
        bool LEFT_PRESENT=true,RIGHT_PRESENT=true;
        ROLE LEFT_ROLE=ROLE::ORDINARY,CENTER_ROLE=ROLE::ORDINARY,RIGHT_ROLE=ROLE::ORDINARY;
    };
    struct RESULT {
        WITNESS NEIGHBORS;
        STATUS IDENTITY=STATUS::UNKNOWN,RENDERING=STATUS::UNKNOWN;
    };
    constexpr RESULT INSPECT(const char32_t* stream,SIZE length,SIZE center) noexcept {
        RESULT out;
        if(!stream||center>=length){out.IDENTITY=STATUS::REJECTED;return out;}
        for(SIZE i=0;i<length;++i)if(!VALID_SCALAR(stream[i])){
            out.IDENTITY=STATUS::REJECTED;return out;
        }
        auto& w=out.NEIGHBORS;
        w.CENTER=stream[center];w.CENTER_ROLE=CLASSIFY(w.CENTER);
        w.LEFT_PRESENT=center>0;w.RIGHT_PRESENT=center<length-1;
        if(w.LEFT_PRESENT){w.LEFT=stream[center-1];w.LEFT_ROLE=CLASSIFY(w.LEFT);}
        if(w.RIGHT_PRESENT){w.RIGHT=stream[center+1];w.RIGHT_ROLE=CLASSIFY(w.RIGHT);}
        out.IDENTITY=STATUS::VERIFIED;return out;
    }
    constexpr bool SAME_IDENTITY(const RESULT& a,const RESULT& b) noexcept {
        return a.IDENTITY==STATUS::VERIFIED&&b.IDENTITY==STATUS::VERIFIED&&
            a.NEIGHBORS.CENTER==b.NEIGHBORS.CENTER;
    }
    namespace BIDI {
        enum class STATUS { UNKNOWN,VERIFIED,INVALID_SCALAR,UNMATCHED_PDI,
            UNCLOSED_ISOLATE,NEWLINE_CROSSING,DEPTH_LIMIT,INVALID_INPUT };
        constexpr bool OPEN(char32_t c) noexcept{return c==LRI||c==RLI||c==FSI;}
        constexpr bool CLOSE(char32_t c) noexcept{return c==PDI;}
        // Strict EMCLIP explicit boundary policy, not Unicode paragraph
        // recovery behavior. CRLF is counted as two code points.
        constexpr bool BOUNDARY(char32_t c) noexcept {
            return c==0x0A||c==0x0D||c==0x0B||c==0x0C||c==0x85||
                c==0x1C||c==0x1D||c==0x1E||c==0x2028||c==0x2029;
        }
        struct WITNESS {
            SIZE POSITION=0,DEPTH_BEFORE=0,DEPTH_AFTER=0;
            char32_t CODEPOINT=0;
            STATUS EVIDENCE=STATUS::UNKNOWN;
        };
        struct RESULT {
            SIZE OPEN_COUNT=0,CLOSE_COUNT=0,DEPTH=0,MAX_DEPTH=0,BOUNDARIES=0;
            WITNESS FAILURE;
            STATUS EVIDENCE=STATUS::UNKNOWN;
        };
        constexpr RESULT VALIDATE(const char32_t* stream,SIZE length,SIZE limit) noexcept {
            RESULT out;
            if(!stream&&length){out.EVIDENCE=STATUS::INVALID_INPUT;return out;}
            for(SIZE i=0;i<length;++i){
                const char32_t c=stream[i];WITNESS w;
                w.POSITION=i;w.CODEPOINT=c;w.DEPTH_BEFORE=out.DEPTH;
                if(!VALID_SCALAR(c))w.EVIDENCE=STATUS::INVALID_SCALAR;
                else if(BOUNDARY(c)){
                    ++out.BOUNDARIES;
                    if(out.DEPTH)w.EVIDENCE=STATUS::NEWLINE_CROSSING;
                }else if(OPEN(c)){
                    ++out.OPEN_COUNT;
                    if(out.DEPTH>=limit)w.EVIDENCE=STATUS::DEPTH_LIMIT;
                    else {++out.DEPTH;if(out.DEPTH>out.MAX_DEPTH)out.MAX_DEPTH=out.DEPTH;}
                }else if(CLOSE(c)){
                    ++out.CLOSE_COUNT;
                    if(!out.DEPTH)w.EVIDENCE=STATUS::UNMATCHED_PDI;
                    else --out.DEPTH;
                }
                w.DEPTH_AFTER=out.DEPTH;
                if(w.EVIDENCE!=STATUS::UNKNOWN){
                    out.FAILURE=w;out.EVIDENCE=w.EVIDENCE;return out;
                }
            }
            if(out.DEPTH){
                out.FAILURE.POSITION=length;
                out.FAILURE.DEPTH_BEFORE=out.DEPTH;
                out.FAILURE.DEPTH_AFTER=out.DEPTH;
                out.FAILURE.EVIDENCE=STATUS::UNCLOSED_ISOLATE;
                out.EVIDENCE=STATUS::UNCLOSED_ISOLATE;return out;
            }
            out.EVIDENCE=STATUS::VERIFIED;return out;
        }
    }
    namespace VALIDATION {
        constexpr bool IDENTITY_FIXTURE() noexcept {
            constexpr char32_t a[]={ELEMENT,SUMMATION,EPSILON};
            constexpr char32_t b[]={ZWJ,SUMMATION,ZWNJ};
            constexpr char32_t c[]={LRI,SUMMATION,PDI};
            constexpr char32_t d[]={ELEMENT,SIGMA,EPSILON};
            constexpr char32_t e[]={SUMMATION};
            constexpr char32_t bad[]={SUMMATION,0xD800};
            const auto wa=INSPECT(a,3,1),wb=INSPECT(b,3,1),wc=INSPECT(c,3,1),wd=INSPECT(d,3,1);
            const auto we=INSPECT(e,1,0);
            bool hot=true;
            hot &= SAME_IDENTITY(wa,wb)&&SAME_IDENTITY(wa,wc)&&!SAME_IDENTITY(wa,wd);
            hot &= wb.NEIGHBORS.LEFT_ROLE==ROLE::JOINER;
            hot &= wc.NEIGHBORS.LEFT_ROLE==ROLE::ISOLATE_OPEN;
            hot &= wc.NEIGHBORS.RIGHT_ROLE==ROLE::ISOLATE_CLOSE;
            hot &= wa.RENDERING==STATUS::UNKNOWN;
            hot &= !we.NEIGHBORS.LEFT_PRESENT&&!we.NEIGHBORS.RIGHT_PRESENT;
            hot &= INSPECT(bad,2,0).IDENTITY==STATUS::REJECTED;
            hot &= CLASSIFY(0x180F)==ROLE::VARIATION_SELECTOR;
            return hot;
        }
        constexpr bool BIDI_FIXTURE() noexcept {
            namespace B=BIDI;
            constexpr char32_t a[]={LRI,RLI,SUMMATION,PDI,PDI};
            constexpr char32_t b[]={LRI,SUMMATION,0x0A,PDI};
            constexpr char32_t c[]={LRI,PDI,PDI,ZWNJ,ZWNJ,ZWNJ};
            constexpr char32_t d[]={FSI,ZWJ,SUMMATION,ZWNJ,PDI};
            constexpr char32_t e[]={LRI,SUMMATION};
            constexpr char32_t f[]={LRI,PDI,0x0D,0x0A,RLI,PDI};
            constexpr char32_t bad[]={0x110000};
            bool hot=true;
            hot &= B::VALIDATE(a,5,125).EVIDENCE==B::STATUS::VERIFIED;
            hot &= B::VALIDATE(a,5,125).MAX_DEPTH==2;
            const auto failure=B::VALIDATE(b,4,125);
            hot &= failure.EVIDENCE==B::STATUS::NEWLINE_CROSSING&&failure.FAILURE.POSITION==2;
            hot &= B::VALIDATE(c,6,125).EVIDENCE==B::STATUS::UNMATCHED_PDI;
            hot &= B::VALIDATE(d,5,125).EVIDENCE==B::STATUS::VERIFIED;
            hot &= B::VALIDATE(e,2,125).EVIDENCE==B::STATUS::UNCLOSED_ISOLATE;
            hot &= B::VALIDATE(f,6,125).EVIDENCE==B::STATUS::VERIFIED;
            hot &= B::VALIDATE(f,6,125).BOUNDARIES==2;
            hot &= B::VALIDATE(a,5,1).EVIDENCE==B::STATUS::DEPTH_LIMIT;
            hot &= B::VALIDATE(nullptr,0,125).EVIDENCE==B::STATUS::VERIFIED;
            hot &= B::VALIDATE(nullptr,1,125).EVIDENCE==B::STATUS::INVALID_INPUT;
            hot &= B::VALIDATE(bad,1,125).EVIDENCE==B::STATUS::INVALID_SCALAR;
            return hot;
        }
        static_assert(IDENTITY_FIXTURE());
        static_assert(BIDI_FIXTURE());
    }
}
// FSI first-strong resolution, full UCD classification, grapheme clusters,
// renderer measurements and native execution remain independent HOLD.
