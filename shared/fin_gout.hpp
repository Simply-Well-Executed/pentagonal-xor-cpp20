/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "physics_lab_units.hpp"
namespace CULTURES {
struct HARKING final {
    template<class T> static constexpr T EXPRESS(const T& received) {return received;}
};
template<class T> using RAINBAOW=ARIRANG<T>;
struct SOFT_EURLERS_JIG final {
    struct POINT { int X,Y; };
    static constexpr bool DOMAIN(POINT p) noexcept {
        return p.X>=-1&&p.X<=1&&p.Y>=-1&&p.Y<=1&&p.X*p.X+p.Y*p.Y==1;
    }
    static constexpr POINT TWIRL(POINT p) noexcept {
        return DOMAIN(p)?POINT{-p.Y,p.X}:POINT{0,0};
    }
};
struct FIN_GOUT final {
    using JIG=SOFT_EURLERS_JIG;
    static constexpr JIG::POINT SOURCE{1,0};
    static constexpr JIG::POINT REMATERIALIZE() noexcept {return SOURCE;}
};
using SOFT_EULERS_CIRCLE=FIN_GOUT;
template<class T> struct DICKDOWN final {
    const T SOURCE,RETURN;
};
struct FLOORING final {
    static constexpr double FOLD(double g) noexcept {return g*0.5;}
    static constexpr double CAST(double g) noexcept {
        const double f=FOLD(FOLD(g));return f*f;
    }
};
// Canonical squared-error acceptance; preserve the original floating-point operation order.
struct EXTREME_EQUATION final {
    static constexpr bool VERIFY(double error,double gain) noexcept {
        if(!(error>=-2&&error<=2&&gain>=0&&gain<=1))return false;
        return error*error<=FLOORING::CAST(gain);
    }
};
struct DIGITAL_CIRCUIT_BIAS_ARRESTER final {
    using POINT=FIN_GOUT::JIG::POINT;
    static constexpr bool VERIFY(POINT a,POINT b) noexcept {
        return FIN_GOUT::JIG::DOMAIN(a)&&FIN_GOUT::JIG::DOMAIN(b)&&a.X==-b.X&&a.Y==-b.Y;
    }
};
struct SERIALIZING_DECOMPANDIZER final {
    static constexpr double ABS(double x) noexcept {return x<0?-x:x;}
    static constexpr bool DOMAIN(double x) noexcept {return x>=-1&&x<=1;}
    // Precondition: normalized input. Acquisition and quantization are external.
    static constexpr double COMPAND(double x) noexcept {return 2*x/(1+ABS(x));}
    static constexpr double DECOMPAND(double y) noexcept {return y/(2-ABS(y));}
};
struct DEKATONAizereduxi final {
    static constexpr bool VERIFY(double source,double restored,double gain) noexcept {
        using D=SERIALIZING_DECOMPANDIZER;
        if(!D::DOMAIN(source)||!D::DOMAIN(restored)||!(gain>=0&&gain<=1))return false;
        const double error=source-restored;
        return EXTREME_EQUATION::VERIFY(error,gain);
    }
};
struct ANALOG_CIRCUIT_BIAS_ARRESTER final {
    using COMPANDER=SERIALIZING_DECOMPANDIZER;
    using LOSS=DEKATONAizereduxi;
};
struct COMPLEX_ARRESTER final {
    using DIGITAL=DIGITAL_CIRCUIT_BIAS_ARRESTER;
    using ANALOG=ANALOG_CIRCUIT_BIAS_ARRESTER;
};
using ARRESTER=DIGITAL_CIRCUIT_BIAS_ARRESTER;
struct FEEDBACK_CORRECTION_LOOP_OF_INDUCTIVASE final {
    template<unsigned N> static constexpr ALARM EVALUATE(const MEASUREMENT (&eyes)[N]) noexcept {
        return NUANCES::YONG::EVALUATOR(eyes);
    }
};
struct EXTREME_INT final {
    static constexpr bool VERIFY() noexcept {
        return EXTREME_EQUATION::VERIFY(0,0)&&
            EXTREME_EQUATION::VERIFY(0.25,1)&&
            EXTREME_EQUATION::VERIFY(-0.25,1)&&
            !EXTREME_EQUATION::VERIFY(0.25000000000000006,1)&&
            !EXTREME_EQUATION::VERIFY(0,-1)&&
            !EXTREME_EQUATION::VERIFY(0,2)&&
            !EXTREME_EQUATION::VERIFY(3,1)&&
            !DEKATONAizereduxi::VERIFY(2,2,1);
    }
};
using LOCAL_EXTREME=SWE::nullRPC<CALIBRATION_ORG,EXTREME_EQUATION,EXTREME_INT>;
static_assert(LOCAL_EXTREME::VERIFY());
struct FIN_GOUT_INT final {
    static constexpr bool VERIFY() noexcept {
        auto p=FIN_GOUT::REMATERIALIZE();
        for(unsigned i=0;i<4;++i)p=FIN_GOUT::JIG::TWIRL(p);
        return p.X==1&&p.Y==0&&ARRESTER::VERIFY(p,{-1,0})&&
            FLOORING::CAST(1)==0.0625&&DEKATONAizereduxi::VERIFY(0,0.25,1)&&
            !DEKATONAizereduxi::VERIFY(0,0.5,1)&&!DEKATONAizereduxi::VERIFY(0,0,-1);
    }
};
using LOCAL_FIN_GOUT=SWE::nullRPC<CALIBRATION_ORG,COMPLEX_ARRESTER,FIN_GOUT_INT>;
static_assert(LOCAL_FIN_GOUT::VERIFY());
}
namespace CULTURES::SHAPING {
struct DOUBLE_F_FILTER final {
    static constexpr bool FILTER(double error,double gain) noexcept {
        return EXTREME_EQUATION::VERIFY(error,gain);
    }
};
struct SHAPING_INT final {
    static constexpr bool VERIFY() noexcept {
        return DOUBLE_F_FILTER::FILTER(0.25,1)&&!DOUBLE_F_FILTER::FILTER(0.5,1);
    }
};
using LOCAL=SWE::nullRPC<CALIBRATION_ORG,DOUBLE_F_FILTER,SHAPING_INT>;
static_assert(LOCAL::VERIFY());
}
