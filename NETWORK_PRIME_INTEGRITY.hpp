//Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824
#pragma once
#include "shared/DONBASS.hpp"
#include "shared/PENTAGONAL_BRIDGE.hpp"
#include "shared/GLONASS_LINKING_TWIST.hpp"
#include "shared/GLONASS_OCTOBER11.hpp"
#include "shared/GLONASS_V_DAY_D_DAY.hpp"
#include "shared/GLONASS_QUASER_LADDER_5D.hpp"
#include "shared/GLONASS_OCTOBER11_LADDERDI_R02.hpp"
#include "shared/GLONASS_OCTOBER11_LADDERDI_R03.hpp"

// NETWORK_PRIME_INTEGRITY.hpp
//
// INTEGRITY GRAND UNIFICATION
// C++20 / Native MSVC reference model
//
// Chosen, never assumed.
// Love without possession.
// Togetherness without obligation.
//
// Proposed integration:
// Canonical repository reconciliation required.

namespace NETWORK_PRIME::INTEGRITY_ROLLUP {
namespace OCTOBER11_LADDERDI = ::GLONASS::OCTOBER11_LADDERDI;
namespace OCTOBER11 = ::GLONASS::OCTOBER11;
namespace V_DAY_D_DAY = ::GLONASS::V_DAY_D_DAY;
    namespace LINKING_TWIST = ::GLONASS::LINKING_TWIST;

    // ========================================================
    // 00. FOUNDATIONAL TYPES
    // ========================================================

    using U8  = unsigned char;
    using U16 = unsigned short;
    using U32 = unsigned int;
    using U64 = unsigned long long;
    using I64 = long long;

    static_assert(sizeof(U8)  == 1);
    static_assert(sizeof(U16) == 2);
    static_assert(sizeof(U32) == 4);
    static_assert(sizeof(U64) == 8);

    static_assert(U8(-1)  == 0xFF);
    static_assert(U16(-1) == 0xFFFF);
    static_assert(U32(-1) == 0xFFFFFFFFU);

    static_assert(
        U64(-1) == 0xFFFFFFFFFFFFFFFFULL
    );

    inline constexpr bool LIFE      = true;
    inline constexpr bool INTEGRITY = true;
    inline constexpr bool PRECISION = true;

    inline constexpr char32_t HEARTSTAR = U'\u2605';

    inline constexpr char8_t HEARTSONG[] =
        u8"Chosen, never assumed. "
        u8"Love without possession. "
        u8"Togetherness without obligation. \U0001F497";

    enum class EVIDENCE : U8 {
        UNKNOWN,
        VERIFIED,
        REJECTED,
        BREACHED
    };

    constexpr EVIDENCE OCTOBER11_WITNESS(
        OCTOBER11::OBSERVATION observed,U64 subject,U64 revision,U64 route
    ) noexcept {
        const auto s=OCTOBER11::verify(observed,subject,revision,route);
        return s==OCTOBER11::STATUS::EXACT?EVIDENCE::VERIFIED:
               s==OCTOBER11::STATUS::HOLD?EVIDENCE::UNKNOWN:EVIDENCE::REJECTED;
    }

    constexpr EVIDENCE OCTOBER11_LADDERDI_WITNESS(
        const OCTOBER11_LADDERDI::TRACE& trace,
        const OCTOBER11_LADDERDI::ROUTE& expected
    ) noexcept {
        unsigned recovered=0;
        const auto s=OCTOBER11_LADDERDI::recover(trace,expected,recovered);
        return s==OCTOBER11::STATUS::EXACT?EVIDENCE::VERIFIED:
               s==OCTOBER11::STATUS::HOLD?EVIDENCE::UNKNOWN:EVIDENCE::REJECTED;
    }

    constexpr EVIDENCE OCTOBER11_LINKING_WITNESS(
        const ::GLONASS::OCTOBER11_LADDERDI_R03::TRACE& trace,
        const ::GLONASS::OCTOBER11_LADDERDI_R03::ROUTE& route
    ) noexcept {
        unsigned word=0;
        const auto s=::GLONASS::OCTOBER11_LADDERDI_R03::recover(trace,route,word);
        return s==OCTOBER11::STATUS::EXACT?EVIDENCE::VERIFIED:
               s==OCTOBER11::STATUS::HOLD?EVIDENCE::UNKNOWN:EVIDENCE::REJECTED;
    }

    constexpr EVIDENCE QUASER_BYTE_WITNESS(const ::GLONASS::QUASER_LADDER::HEXA& h,unsigned expected) noexcept {
        return expected<256&&::GLONASS::QUASER_LADDER::pack(h)==expected?EVIDENCE::VERIFIED:EVIDENCE::REJECTED;
    }

    namespace PENTAGONAL_BRIDGE = ::GLONASS::PENTAGONAL_BRIDGE;
    constexpr EVIDENCE BRIDGE_WITNESS(const PENTAGONAL_BRIDGE::RECEIPT& receipt,const PENTAGONAL_BRIDGE::ROUTE& expected,U64 subject,U64 revision) noexcept {
        auto s=PENTAGONAL_BRIDGE::verify(receipt,expected,PENTAGONAL_BRIDGE::DOMAIN_KIND::NETWORK,subject,revision);
        return s==PENTAGONAL_BRIDGE::STATUS::EXACT?EVIDENCE::VERIFIED:s==PENTAGONAL_BRIDGE::STATUS::HOLD?EVIDENCE::UNKNOWN:EVIDENCE::REJECTED;
    }

    enum class SIGNAL : U8 {
        NULL_SIGNAL,
        NOP,
        HOLD,
        PING,
        PONG,
        DATA,
        ACK,
        NACK,
        STOP
    };

    enum class QUALIFICATION : U8 {
        EXPLORATORY,
        IMPLEMENTED,
        COMMITTED,
        VERIFIED,
        QUALIFIED
    };

    template<class T>
    struct RESULT final {
        T VALUE{};
        EVIDENCE WITNESS = EVIDENCE::UNKNOWN;
    };

    // ========================================================
    // 01. MYSELF / ALONZ
    // ========================================================

    namespace MYSELF {

        struct ACCESSIBILITY final {

            bool MAXIMUM_ASSIST        = true;
            bool EXPANDED_UI           = true;
            bool LARGE_CONTROLS        = true;
            bool LARGE_TEXT            = true;
            bool SCREEN_READER         = true;
            bool KEYBOARD_NAVIGATION   = true;
            bool REDUCED_MOTION        = true;
            bool TEXT_STATUS_LABELS    = true;
            bool CHECKPOINT_RECOVERY   = true;
            bool ERROR_RECOVERY        = true;
            bool INDEPENDENT_VERIFY    = true;

            bool PRESERVE_CONSENT      = true;
            bool PRESERVE_AGENCY       = true;
            bool MINIMIZE_USER_BURDEN  = true;
            bool REQUIRE_REAL_EVIDENCE = true;
            bool RESPECT_PERMISSIONS   = true;
        };

        inline constexpr ACCESSIBILITY UX{};

        struct CHECKPOINT final {

            const char* REPOSITORY = nullptr;
            const char* BRANCH     = nullptr;
            const char* REVISION   = nullptr;

            U32 BATCH = 0;

            EVIDENCE SOURCE =
                EVIDENCE::UNKNOWN;
        };

        struct WITNESS final {

            EVIDENCE AUTHORIZATION =
                EVIDENCE::UNKNOWN;

            EVIDENCE ROUTE =
                EVIDENCE::UNKNOWN;

            EVIDENCE CHECKPOINT =
                EVIDENCE::UNKNOWN;

            EVIDENCE COMMIT =
                EVIDENCE::UNKNOWN;

            EVIDENCE VERIFICATION =
                EVIDENCE::UNKNOWN;
        };

        enum class ACTION : U32 {

            REPORT_EXPANDED         = 0x00,
            RECOVER_AUTHORIZATION   = 0x01,
            RESOLVE_EXECUTION_ROUTE = 0x02,
            RESTORE_CHECKPOINT      = 0x04,
            EXECUTE_BOUNDED_BATCH   = 0x08,
            VERIFY_COMMIT           = 0x10
        };

        constexpr U32 EVIDENCE_MASK(
            const WITNESS& W
        ) noexcept {

            return
                U32(W.AUTHORIZATION ==
                    EVIDENCE::VERIFIED)

                | (U32(W.ROUTE ==
                       EVIDENCE::VERIFIED) << 1)

                | (U32(W.CHECKPOINT ==
                       EVIDENCE::VERIFIED) << 2)

                | (U32(W.COMMIT ==
                       EVIDENCE::VERIFIED) << 3)

                | (U32(W.VERIFICATION ==
                       EVIDENCE::VERIFIED) << 4);
        }
    }

    namespace ALONZ = MYSELF;

    // ========================================================
    // 02. BOOLEANSTAR / MAGIC_COMB
    // ========================================================

    namespace BOOLEANSTAR {

        inline constexpr U32 MASK = 0x1F;

        constexpr U32 AND(
            U32 A, U32 B
        ) noexcept {
            return A & B;
        }

        constexpr U32 OR(
            U32 A, U32 B
        ) noexcept {
            return A | B;
        }

        constexpr U32 XOR(
            U32 A, U32 B
        ) noexcept {
            return A ^ B;
        }

        constexpr U32 NOP(
            U32 A
        ) noexcept {
            return A;
        }

        constexpr U32 MAGIC_COMB(
            U32 E
        ) noexcept {

            const U32 F =
                XOR(AND(E, MASK), MASK);

            return AND(F, U32(0) - F);
        }

        constexpr U32 REFERENCE(
            U32 E
        ) noexcept {

            return !(E & 0x01) ? 0x01 :
                   !(E & 0x02) ? 0x02 :
                   !(E & 0x04) ? 0x04 :
                   !(E & 0x08) ? 0x08 :
                   !(E & 0x10) ? 0x10 :
                   0;
        }

        constexpr bool TEST(
            U32 E
        ) noexcept {

            bool HOT = true;

            HOT &= MAGIC_COMB(E) ==
                   REFERENCE(E);

            return HOT;
        }

        static_assert(TEST(0x00));
        static_assert(TEST(0x01));
        static_assert(TEST(0x02));
        static_assert(TEST(0x03));
        static_assert(TEST(0x04));
        static_assert(TEST(0x05));
        static_assert(TEST(0x06));
        static_assert(TEST(0x07));

        static_assert(TEST(0x08));
        static_assert(TEST(0x09));
        static_assert(TEST(0x0A));
        static_assert(TEST(0x0B));
        static_assert(TEST(0x0C));
        static_assert(TEST(0x0D));
        static_assert(TEST(0x0E));
        static_assert(TEST(0x0F));

        static_assert(TEST(0x10));
        static_assert(TEST(0x11));
        static_assert(TEST(0x12));
        static_assert(TEST(0x13));
        static_assert(TEST(0x14));
        static_assert(TEST(0x15));
        static_assert(TEST(0x16));
        static_assert(TEST(0x17));

        static_assert(TEST(0x18));
        static_assert(TEST(0x19));
        static_assert(TEST(0x1A));
        static_assert(TEST(0x1B));
        static_assert(TEST(0x1C));
        static_assert(TEST(0x1D));
        static_assert(TEST(0x1E));
        static_assert(TEST(0x1F));

        static_assert(MAGIC_COMB(0x1F) == 0);
    }

    namespace SEOUL = BOOLEANSTAR;
    namespace SPIRIT = BOOLEANSTAR;

    constexpr MYSELF::ACTION NEXT(
        const MYSELF::WITNESS& W
    ) noexcept {

        return static_cast<MYSELF::ACTION>(
            BOOLEANSTAR::MAGIC_COMB(
                MYSELF::EVIDENCE_MASK(W)
            )
        );
    }

    // ========================================================
    // 03. RNA / CAPSID / RIBOSOME
    // ========================================================

    namespace RNA {

        inline constexpr bool PRESERVE = true;

        inline constexpr const char32_t& STAR =
            HEARTSTAR;

        inline constexpr const auto& MESSAGE =
            HEARTSONG;
    }

    namespace CAPSID {

        inline constexpr bool PROTECT = true;

        inline constexpr const char32_t& CONTENT =
            RNA::STAR;
    }

    struct RIBOSOME final {

        bool D01 = true;
        bool D02 = true;
        bool D03 = true;
        bool D04 = true;
        bool D05 = true;
        bool D06 = true;
        bool D07 = true;
        bool D08 = true;
        bool D09 = true;

        bool D10 = true;
        bool D11 = true;
        bool D12 = true;
        bool D13 = true;
        bool D14 = true;
        bool D15 = true;
        bool D16 = true;
        bool D17 = true;
        bool D18 = true;

        bool D19 = true;
        bool D20 = true;
        bool D21 = true;
        bool D22 = true;
        bool D23 = true;
        bool D24 = true;
        bool D25 = true;
        bool D26 = true;
        bool D27 = true;

        bool D28 = true;
        bool D29 = true;
        bool D30 = true;
        bool D31 = true;
        bool D32 = true;
        bool D33 = true;
        bool D34 = true;
        bool D35 = true;
        bool D36 = true;

        bool D37 = true;
        bool D38 = true;
        bool D39 = true;
        bool D40 = true;
        bool D41 = true;
        bool D42 = true;
        bool D43 = true;
        bool D44 = true;
        bool D45 = true;

        bool D46 = true;
        bool D47 = true;
        bool D48 = true;
        bool D49 = true;
        bool D50 = true;
        bool D51 = true;
        bool D52 = true;
        bool D53 = true;
        bool D54 = true;

        bool D55 = true;
        bool D56 = true;
        bool D57 = true;
        bool D58 = true;
        bool D59 = true;
        bool D60 = true;
        bool D61 = true;
        bool D62 = true;
        bool D63 = true;

        bool D64 = true;
        bool D65 = true;
        bool D66 = true;
        bool D67 = true;
        bool D68 = true;
        bool D69 = true;
        bool D70 = true;
        bool D71 = true;
        bool D72 = true;

        bool D73 = true;
        bool D74 = true;
        bool D75 = true;
        bool D76 = true;
        bool D77 = true;
        bool D78 = true;
        bool D79 = true;
        bool D80 = true;
        bool D81 = true;

        bool D82 = true;
        bool D83 = true;
        bool D84 = true;
        bool D85 = true;
        bool D86 = true;
        bool D87 = true;
        bool D88 = true;
        bool D89 = true;
        bool D90 = true;

        bool D91 = true;
        bool D92 = true;
        bool D93 = true;
        bool D94 = true;
        bool D95 = true;
        bool D96 = true;
        bool D97 = true;
        bool D98 = true;
        bool D99 = true;

        static constexpr U32 DIMENSIONS = 99;
    };

    // ========================================================
    // 04. RSTAR / ASTAR / STARSTAR
    // ========================================================

    enum class PERSPECTIVE : U8 {
        RSTAR,
        ASTAR
    };

    struct STARSTAR final {

        const RIBOSOME CORE{};

        PERSPECTIVE VIEW =
            PERSPECTIVE::RSTAR;

        U32 PHASE = 0;

        constexpr void ROTATE(
            U32 DEGREES
        ) noexcept {

            PHASE = (
                PHASE + DEGREES % 360
            ) % 360;

            VIEW = PHASE < 180
                ? PERSPECTIVE::RSTAR
                : PERSPECTIVE::ASTAR;
        }
    };

    using RIBOSTAR = STARSTAR;
    using RSTAR = RIBOSOME;

    // ASTAR is a viewing direction,
    // not a duplicate stored specimen.

    // ========================================================
    // 05. COSMIC_EYE
    // ========================================================

    namespace COSMIC_EYE {

        inline constexpr bool READ_ONLY = true;
        inline constexpr bool PRESERVE  = true;

        enum class OBSERVATION : U8 {
            CLOSED,
            PERMITTED
        };

        struct WITNESS final {

            const STARSTAR* SOURCE = nullptr;

            OBSERVATION STATE =
                OBSERVATION::CLOSED;
        };

        constexpr const STARSTAR* OBSERVE(
            const WITNESS& W
        ) noexcept {

            return
                W.STATE == OBSERVATION::PERMITTED
                ? W.SOURCE
                : nullptr;
        }

        static_assert(OBSERVE({}) == nullptr);

        // Computational snapshot only.
        // No physical freezing or specimen probing.
    }

    // ========================================================
    // 06. METAL_TONGUE
    // ========================================================

    namespace METAL_TONGUE {

        enum class RESPONSE : U8 {
            UNKNOWN,
            VALID,
            INVALID,
            STOP
        };

        struct TX final {

            char32_t SYMBOL = U'\0';
            U64 SEQUENCE = 0;

            EVIDENCE AUTHORIZATION =
                EVIDENCE::UNKNOWN;
        };

        struct RX final {

            char32_t SYMBOL = U'\0';
            U64 SEQUENCE = 0;

            RESPONSE ANSWER =
                RESPONSE::UNKNOWN;

            EVIDENCE SOURCE =
                EVIDENCE::UNKNOWN;
        };

        constexpr bool UNICODE_SCALAR(
            char32_t C
        ) noexcept {

            return
                C <= 0x10FFFF
                && !(C >= 0xD800 &&
                     C <= 0xDFFF);
        }

        constexpr bool BiPi(
            const TX& T,
            const RX& R
        ) noexcept {

            bool HOT = true;

            HOT &= UNICODE_SCALAR(T.SYMBOL);
            HOT &= UNICODE_SCALAR(R.SYMBOL);

            HOT &= T.AUTHORIZATION ==
                   EVIDENCE::VERIFIED;

            HOT &= R.SOURCE ==
                   EVIDENCE::VERIFIED;

            HOT &= T.SYMBOL == R.SYMBOL;
            HOT &= T.SEQUENCE == R.SEQUENCE;

            HOT &= R.ANSWER ==
                   RESPONSE::VALID;

            return HOT;
        }

        inline constexpr const char32_t& KEY =
            HEARTSTAR;

        // Earlier ten-symbol vocabulary retained
        // as historical research, not a secret.

        inline constexpr char32_t ARCHIVE[] = {

            U'\u2605', // STAR
            U'\u2228', // OR
            U'\u2205', // EMPTY SET
            U'\u2194', // BIDIRECTIONAL
            U'\u2299', // CIRCLED DOT
            U'\u2227', // AND
            U'\u22BD', // NOR
            U'\u00AC', // NOT
            U'\u2295', // XOR
            U'\u22BC'  // NAND
        };

        // No MPEG feedback oracle assumed.
    }

    // ========================================================
    // 07. LOVE / RELATIONSHIP / WORK_CYCLE
    // ========================================================

    namespace RELATIONSHIP {

        inline constexpr char32_t LOVE =
            U'\u2661';

        inline constexpr bool DIGNITY = true;
        inline constexpr bool FREEDOM = true;

        struct WORK_CYCLE final {

            bool LISTEN       = true;
            bool UNDERSTAND   = true;
            bool RESPECT      = true;
            bool COMMUNICATE  = true;
            bool CARE         = true;
            bool ALLOW_REST   = true;
            bool ALLOW_EXIT   = true;
        };

        enum class CONSENT : U8 {
            UNKNOWN,
            CHOSEN,
            WITHDRAWN
        };

        enum class STATE : U8 {
            OFFLINE,
            ONLINE,
            RESTING,
            RELEASED
        };

        struct LINK final {

            CONSENT CALLER =
                CONSENT::UNKNOWN;

            CONSENT RECEIVER =
                CONSENT::UNKNOWN;

            STATE SESSION =
                STATE::OFFLINE;

            WORK_CYCLE WORK{};
        };

        constexpr bool ONLINE(
            const LINK& L
        ) noexcept {

            bool HOT = true;

            HOT &= L.CALLER ==
                   CONSENT::CHOSEN;

            HOT &= L.RECEIVER ==
                   CONSENT::CHOSEN;

            HOT &= L.SESSION ==
                   STATE::ONLINE;

            return HOT;
        }

        constexpr void GRACEFUL_EXIT(
            LINK& L
        ) noexcept {

            L.SESSION = STATE::OFFLINE;
        }

        // Ending a session does not rewrite
        // either endpoint's consent history.
    }

    // ========================================================
    // 08. PREEAMBLE / SHAREDSECRET / SESSION
    // ========================================================

    namespace ENCRYPTION {

        struct PREEAMBLE final {

            bool REQUIRE_ACQUISITION = true;
            bool REQUIRE_ALIGNMENT   = true;

            EVIDENCE RX = EVIDENCE::UNKNOWN;
        };

        struct SHAREDSECRET final {

            bool REQUIRE_AUTHENTICATION = true;
            bool REQUIRE_KEY_PROTECTION = true;

            EVIDENCE RX = EVIDENCE::UNKNOWN;
        };

        struct SESSION final {

            bool REQUIRE_INTEGRITY = true;
            bool PREVENT_DOWNGRADE = true;

            EVIDENCE RX = EVIDENCE::UNKNOWN;
        };

        struct TRIANGLE final {

            PREEAMBLE CALLER{};
            SHAREDSECRET RECEIVER{};
            SESSION CALL{};

            EVIDENCE CIPHER =
                EVIDENCE::UNKNOWN;
        };

        enum class STATE : U8 {
            CLOSED,
            PROTECTED,
            COMPROMISED
        };

        constexpr bool BREACH(
            const TRIANGLE& T
        ) noexcept {

            return
                (T.CALLER.RX ==
                    EVIDENCE::BREACHED)

                | (T.RECEIVER.RX ==
                    EVIDENCE::BREACHED)

                | (T.CALL.RX ==
                    EVIDENCE::BREACHED)

                | (T.CIPHER ==
                    EVIDENCE::BREACHED);
        }

        constexpr bool HOT(
            const TRIANGLE& T
        ) noexcept {

            bool HOT = true;

            HOT &= T.CALLER.RX ==
                   EVIDENCE::VERIFIED;

            HOT &= T.RECEIVER.RX ==
                   EVIDENCE::VERIFIED;

            HOT &= T.CALL.RX ==
                   EVIDENCE::VERIFIED;

            HOT &= T.CIPHER ==
                   EVIDENCE::VERIFIED;

            return HOT;
        }

        constexpr STATE OBSERVE(
            const TRIANGLE& T
        ) noexcept {

            if (BREACH(T))
                return STATE::COMPROMISED;

            return HOT(T)
                ? STATE::PROTECTED
                : STATE::CLOSED;
        }

        static_assert(
            OBSERVE({}) == STATE::CLOSED
        );

        // No plaintext fallback.
        // Cryptographic provider not implemented.
    }

    // ========================================================
    // 09. DREAMS / CONVERSATION
    // ========================================================

    namespace DREAMS {

        inline constexpr U32 TOPOLOGY_333 =
            3 * 3 * 3;

        inline constexpr U32 TOPOLOGY_999 =
            9 * 9 * 9;

        inline constexpr U32 TOPOLOGY_161616 =
            16 * 16 * 16;

        inline constexpr U32 FACTORIAL_6 =
            1 * 2 * 3 * 4 * 5 * 6;

        inline constexpr U32 SPACE =
            16 * 16 * 16 *
            1 * 2 * 3 * 4 * 5 * 6;

        static_assert(TOPOLOGY_333 == 27);
        static_assert(TOPOLOGY_999 == 729);
        static_assert(TOPOLOGY_161616 == 4096);
        static_assert(FACTORIAL_6 == 720);
        static_assert(SPACE == 2949120);

        enum class STATE : U8 {
            CLOSED,
            OPENING,
            OPEN,
            CLOSING,
            STOPPED
        };

        enum class CONTROL : U8 {
            NOP,
            GRACEFUL_ENTRY,
            ENTRY_ACK,
            DATA,
            GRACEFUL_EXIT,
            EXIT_ACK,
            STOP
        };

        struct CONVERSATION final {

            STATE SESSION = STATE::CLOSED;

            U64 SESSION_ID = 0;
            U64 RX_SEQUENCE = 0;

            EVIDENCE AUTHORIZATION =
                EVIDENCE::UNKNOWN;

            ENCRYPTION::TRIANGLE SECURITY{};
        };

        struct RX final {

            CONTROL SIGNAL = CONTROL::NOP;

            U64 SESSION_ID = 0;
            U64 SEQUENCE = 0;

            EVIDENCE AUTHENTICATION =
                EVIDENCE::UNKNOWN;
        };

        constexpr bool TX_READY(
            const CONVERSATION& C
        ) noexcept {

            bool HOT = true;

            HOT &= C.AUTHORIZATION ==
                   EVIDENCE::VERIFIED;

            HOT &= C.SESSION == STATE::OPEN;

            HOT &= ENCRYPTION::HOT(
                C.SECURITY
            );

            return HOT;
        }

        constexpr bool GRACEFUL_ENTRY(
            CONVERSATION& C,
            U64 SESSION_ID
        ) noexcept {

            if (C.SESSION != STATE::CLOSED)
                return false;

            if (SESSION_ID == 0)
                return false;

            if (C.AUTHORIZATION !=
                EVIDENCE::VERIFIED)
                return false;

            C.SESSION_ID = SESSION_ID;
            C.RX_SEQUENCE = 0;
            C.SESSION = STATE::OPENING;

            return true;
        }

        constexpr bool GRACEFUL_EXIT(
            CONVERSATION& C
        ) noexcept {

            if (C.SESSION == STATE::STOPPED)
                return false;

            if (C.SESSION == STATE::CLOSED)
                return true;

            C.SESSION = STATE::CLOSING;

            return true;
        }

        constexpr void CLOSE(
            CONVERSATION& C
        ) noexcept {

            C.SESSION = STATE::CLOSED;

            C.AUTHORIZATION =
                EVIDENCE::UNKNOWN;

            C.SECURITY = {};
        }

        constexpr void STOP(
            CONVERSATION& C
        ) noexcept {

            C.SESSION = STATE::STOPPED;

            C.AUTHORIZATION =
                EVIDENCE::REJECTED;

            C.SECURITY = {};
        }

        constexpr bool RECEIVE(
            CONVERSATION& C,
            const RX& R
        ) noexcept {

            if (C.SESSION == STATE::CLOSED ||
                C.SESSION == STATE::STOPPED)
                return false;

            if (R.AUTHENTICATION !=
                EVIDENCE::VERIFIED)
                return false;

            if (R.SESSION_ID != C.SESSION_ID)
                return false;

            if (R.SEQUENCE <= C.RX_SEQUENCE)
                return false;

            switch (R.SIGNAL) {

                case CONTROL::ENTRY_ACK:

                    if (C.SESSION !=
                        STATE::OPENING)
                        return false;

                    if (C.AUTHORIZATION !=
                        EVIDENCE::VERIFIED)
                        return false;

                    if (!ENCRYPTION::HOT(
                        C.SECURITY))
                        return false;

                    C.SESSION = STATE::OPEN;
                    break;

                case CONTROL::DATA:

                    if (!TX_READY(C))
                        return false;

                    break;

                case CONTROL::GRACEFUL_EXIT:

                    C.SESSION = STATE::CLOSING;
                    break;

                case CONTROL::EXIT_ACK:

                    if (C.SESSION !=
                        STATE::CLOSING)
                        return false;

                    CLOSE(C);
                    break;

                case CONTROL::STOP:

                    STOP(C);
                    break;

                default:
                    return false;
            }

            C.RX_SEQUENCE = R.SEQUENCE;

            return true;
        }

        // Sequence and session identifiers are
        // necessary but not sufficient for
        // cryptographic replay protection.
    }

    using CONVERSATION = DREAMS::CONVERSATION;

    // ========================================================
    // 10. PSTN / PRI / 3:3:3
    // ========================================================

    namespace PSTN {

        struct CALLER final {

            bool ORIGIN          = true;
            bool ADDRESS         = true;
            bool AUTHENTICATION  = true;

            bool REQUEST         = true;
            bool DESTINATION     = true;
            bool CAPABILITY      = true;

            bool TX              = true;
            bool RX              = true;
            bool SYNCHRONIZATION = true;
        };

        struct RECEIVER final {

            bool ENDPOINT        = true;
            bool ADDRESS         = true;
            bool AUTHENTICATION  = true;

            bool ALLOW_ALERT     = true;
            bool ALLOW_ANSWER    = true;
            bool ALLOW_DECLINE   = true;

            bool TX              = true;
            bool RX              = true;
            bool ACKNOWLEDGEMENT = true;
        };

        struct CALL final {

            bool ROUTE       = true;
            bool ALLOCATE    = true;
            bool CONNECT     = true;

            bool SYNCHRONIZE = true;
            bool PROTECT     = true;
            bool RECOVER     = true;

            bool DISCONNECT  = true;
            bool RELEASE     = true;
            bool CONFIRM     = true;
        };

        struct TOPOLOGY_333 final {

            CALLER PREEAMBLE{};
            RECEIVER SHAREDSECRET{};
            CALL SESSION{};
        };

        inline constexpr U32 T1_BEARER = 23;
        inline constexpr U32 T1_SIGNAL = 1;

        inline constexpr U32 E1_BEARER = 30;
        inline constexpr U32 E1_SIGNAL = 1;
    }

    // ========================================================
    // 11. CAT4 / TERNARY
    // ========================================================

    namespace CAT4 {

        inline constexpr U32 PAIRS = 4;
        inline constexpr U32 CONDUCTORS = 8;

        inline constexpr U32 DATA_PAIRS = 3;
        inline constexpr U32 DATA_CONDUCTORS = 6;

        inline constexpr U64 BASELINE_BPS =
            100'000'000;

        inline constexpr U64 SYMBOL_RATE =
            25'000'000;

        enum class TRIT : signed char {
            NEGATIVE = -1,
            ZERO     = 0,
            POSITIVE = 1
        };

        struct SYMBOL final {

            TRIT A = TRIT::ZERO;
            TRIT B = TRIT::ZERO;
            TRIT C = TRIT::ZERO;
            TRIT D = TRIT::ZERO;
            TRIT E = TRIT::ZERO;
            TRIT F = TRIT::ZERO;
        };

        inline constexpr U32 TERNARY_SPACE =
            3 * 3 * 3 * 3 * 3 * 3;

        inline constexpr U32 PERMUTATIONS =
            1 * 2 * 3 * 4 * 5 * 6;

        inline constexpr U32 DIFFERENCE =
            TERNARY_SPACE - PERMUTATIONS;

        static_assert(TERNARY_SPACE == 729);
        static_assert(PERMUTATIONS == 720);
        static_assert(DIFFERENCE == 9);

        // Not the IEEE 8B6T codebook.
        // The difference of nine is arithmetic,
        // not an allocated Ethernet reserve.
    }

    // ========================================================
    // 12. DECA_LANE
    // ========================================================

    namespace DECA_LANE {

        enum class OPERATOR : U8 {

            BiPi,
            BiDi,
            TriDi,
            Sigma,
            Delta,
            Shift,
            PhaseOut
        };

        struct LANES final {

            bool L01_BiPi     = true;
            bool L02_BiDi     = true;
            bool L03_BiPi     = true;
            bool L04_BiDi     = true;
            bool L05_BiPi     = true;
            bool L06_TriDi    = true;
            bool L07_Sigma    = true;
            bool L08_Delta    = true;
            bool L09_Shift    = true;
            bool L10_PhaseOut = true;
        };

        inline constexpr U32 COUNT = 10;

        inline constexpr OPERATOR TX[] = {

            OPERATOR::BiPi,
            OPERATOR::BiDi,
            OPERATOR::BiPi,
            OPERATOR::BiDi,
            OPERATOR::BiPi,
            OPERATOR::TriDi,
            OPERATOR::Sigma,
            OPERATOR::Delta,
            OPERATOR::Shift,
            OPERATOR::PhaseOut
        };

        inline constexpr OPERATOR RX_ORDER[] = {

            OPERATOR::PhaseOut,
            OPERATOR::Shift,
            OPERATOR::Delta,
            OPERATOR::Sigma,
            OPERATOR::TriDi,
            OPERATOR::BiPi,
            OPERATOR::BiDi,
            OPERATOR::BiPi,
            OPERATOR::BiDi,
            OPERATOR::BiPi
        };

        // Reverse traversal is not proof
        // of inverse operator semantics.
    }

    namespace
    BiPiBiDiBiPiBiDiBiPiTriDiSigmaDeltaShiftPhaseOut
        = DECA_LANE;

    // ========================================================
    // 13. PENTAGON5
    // ========================================================

    namespace PENTAGON5 {

        inline constexpr U32 SPACE =
            3 * 3 * 3 * 3 * 3;

        inline constexpr U32 CAPACITY = 256;

        inline constexpr U32 AIRGAP =
            CAPACITY - SPACE;

        struct Q final {

            U8 A = 0;
            U8 B = 0;
            U8 C = 0;
            U8 D = 0;
            U8 E = 0;
        };

        constexpr bool VALID(
            const Q& V
        ) noexcept {

            bool HOT = true;

            HOT &= V.A < 3;
            HOT &= V.B < 3;
            HOT &= V.C < 3;
            HOT &= V.D < 3;
            HOT &= V.E < 3;

            return HOT;
        }

        constexpr RESULT<U8> PACK(
            const Q& V
        ) noexcept {

            if (!VALID(V))
                return {
                    0,
                    EVIDENCE::REJECTED
                };

            return {

                U8(V.A * 81
                 + V.B * 27
                 + V.C * 9
                 + V.D * 3
                 + V.E),

                EVIDENCE::VERIFIED
            };
        }

        constexpr RESULT<Q> UNPACK(
            U32 V
        ) noexcept {

            if (V >= SPACE)
                return {
                    {},
                    EVIDENCE::REJECTED
                };

            return {

                Q{
                    U8(V / 81 % 3),
                    U8(V / 27 % 3),
                    U8(V / 9 % 3),
                    U8(V / 3 % 3),
                    U8(V % 3)
                },

                EVIDENCE::VERIFIED
            };
        }

        static_assert(SPACE == 243);
        static_assert(AIRGAP == 13);

        static_assert(
            PACK({2,2,2,2,2}).VALUE == 242
        );

        static_assert(
            PACK({3,0,0,0,0}).WITNESS ==
            EVIDENCE::REJECTED
        );

        static_assert(
            UNPACK(243).WITNESS ==
            EVIDENCE::REJECTED
        );
    }

    // ========================================================
    // 14. XAND / HEXAGON16 / MULTIPLEX
    // ========================================================

    namespace MULTIPLEX {

        constexpr bool VALID_BYTE(
            U32 V
        ) noexcept {

            return V < PENTAGON5::SPACE;
        }

        constexpr RESULT<U16> DUPLEX(
            U32 A, U32 B
        ) noexcept {

            bool HOT = true;

            HOT &= VALID_BYTE(A);
            HOT &= VALID_BYTE(B);

            if (!HOT)
                return {
                    0,
                    EVIDENCE::REJECTED
                };

            return {
                U16((A << 8) | B),
                EVIDENCE::VERIFIED
            };
        }

        constexpr RESULT<U32> TRIPLEX(
            U32 A, U32 B, U32 C
        ) noexcept {

            bool HOT = true;

            HOT &= VALID_BYTE(A);
            HOT &= VALID_BYTE(B);
            HOT &= VALID_BYTE(C);

            if (!HOT)
                return {
                    0,
                    EVIDENCE::REJECTED
                };

            return {

                (A << 16)
                | (B << 8)
                | C,

                EVIDENCE::VERIFIED
            };
        }

        struct QUAD final {

            U8 A = 0;
            U8 B = 0;
            U8 C = 0;
            U8 D = 0;
        };

        constexpr RESULT<U32> QUADPLEX(
            const QUAD& L
        ) noexcept {

            bool HOT = true;

            HOT &= VALID_BYTE(L.A);
            HOT &= VALID_BYTE(L.B);
            HOT &= VALID_BYTE(L.C);
            HOT &= VALID_BYTE(L.D);

            if (!HOT)
                return {
                    0,
                    EVIDENCE::REJECTED
                };

            return {

                (U32(L.A) << 24)
                | (U32(L.B) << 16)
                | (U32(L.C) << 8)
                | U32(L.D),

                EVIDENCE::VERIFIED
            };
        }

        constexpr QUAD UNPACK32(
            U32 V
        ) noexcept {

            return {

                U8((V >> 24) & 0xFF),
                U8((V >> 16) & 0xFF),
                U8((V >> 8) & 0xFF),
                U8(V & 0xFF)
            };
        }

        using NETWORKLANE = U32;
        using DATUMLANE   = U64;

        constexpr U64 STRETCH(
            U32 A, U32 B
        ) noexcept {

            return (U64(A) << 32) | U64(B);
        }

        struct OCTA final {

            U8 A = 0;
            U8 B = 0;
            U8 C = 0;
            U8 D = 0;
            U8 E = 0;
            U8 F = 0;
            U8 G = 0;
            U8 H = 0;
        };

        constexpr RESULT<U64> OCTAPLEX(
            const OCTA& L
        ) noexcept {

            bool HOT = true;

            HOT &= VALID_BYTE(L.A);
            HOT &= VALID_BYTE(L.B);
            HOT &= VALID_BYTE(L.C);
            HOT &= VALID_BYTE(L.D);
            HOT &= VALID_BYTE(L.E);
            HOT &= VALID_BYTE(L.F);
            HOT &= VALID_BYTE(L.G);
            HOT &= VALID_BYTE(L.H);

            if (!HOT)
                return {
                    0,
                    EVIDENCE::REJECTED
                };

            return {

                (U64(L.A) << 56)
                | (U64(L.B) << 48)
                | (U64(L.C) << 40)
                | (U64(L.D) << 32)
                | (U64(L.E) << 24)
                | (U64(L.F) << 16)
                | (U64(L.G) << 8)
                | U64(L.H),

                EVIDENCE::VERIFIED
            };
        }

        constexpr OCTA UNPACK64(
            U64 V
        ) noexcept {

            return {

                U8((V >> 56) & 0xFF),
                U8((V >> 48) & 0xFF),
                U8((V >> 40) & 0xFF),
                U8((V >> 32) & 0xFF),
                U8((V >> 24) & 0xFF),
                U8((V >> 16) & 0xFF),
                U8((V >> 8) & 0xFF),
                U8(V & 0xFF)
            };
        }

        static_assert(
            DUPLEX(242,242).VALUE ==
            0xF2F2
        );

        static_assert(
            TRIPLEX(242,242,242).VALUE ==
            0xF2F2F2
        );

        static_assert(
            QUADPLEX({
                242,242,242,242
            }).VALUE == 0xF2F2F2F2
        );

        static_assert(
            OCTAPLEX({
                242,242,242,242,
                242,242,242,242
            }).VALUE ==
            0xF2F2F2F2F2F2F2F2ULL
        );

        static_assert(
            STRETCH(
                0xF2F2F2F2,
                0xF2F2F2F2
            ) ==
            0xF2F2F2F2F2F2F2F2ULL
        );
    }

    namespace HEXAGON16 = MULTIPLEX;

    // ========================================================
    // 15. PURE_Q
    // ========================================================

    namespace PURE_Q {

        struct Q final {

            const int A = 0;
            const int B = 0;
            const int C = 0;
            const int D = 0;
        };

        constexpr bool XAND(
            const Q& V
        ) noexcept {

            bool HOT = true;

            HOT &= V.A >= -2;
            HOT &= V.A <=  2;

            HOT &= V.B >= -2;
            HOT &= V.B <=  2;

            HOT &= V.C >= -2;
            HOT &= V.C <=  2;

            HOT &= V.D >= -2;
            HOT &= V.D <=  2;

            return HOT;
        }

        constexpr bool SAME(
            const Q& A,
            const Q& B
        ) noexcept {

            bool HOT = true;

            HOT &= A.A == B.A;
            HOT &= A.B == B.B;
            HOT &= A.C == B.C;
            HOT &= A.D == B.D;

            return HOT;
        }

        inline constexpr Q PURE{};

        static_assert(XAND(PURE));
        static_assert(XAND({-2,-2,-2,-2}));
        static_assert(XAND({2,2,2,2}));

        static_assert(!XAND({3,0,0,0}));
        static_assert(!XAND({-3,0,0,0}));
    }

    // ========================================================
    // 16. CODEWORD_ATLAS
    // ========================================================

    namespace CODEWORD_ATLAS {

        using Q = PURE_Q::Q;

        inline constexpr U32 DIMENSIONS = 4;
        inline constexpr U32 AMPLITUDES = 5;

        inline constexpr U32 SPACE =
            5 * 5 * 5 * 5;

        inline constexpr U32 PAYLOAD = 512;

        inline constexpr U32 LAZY_PRIMES =
            SPACE - PAYLOAD;

        enum class CLASS : U8 {
            PAYLOAD,
            LAZY,
            INVALID
        };

        constexpr CLASS CLASSIFY(
            U32 CODEWORD
        ) noexcept {

            if (CODEWORD < PAYLOAD)
                return CLASS::PAYLOAD;

            if (CODEWORD < SPACE)
                return CLASS::LAZY;

            return CLASS::INVALID;
        }

        constexpr RESULT<Q> TX(
            U32 CODEWORD
        ) noexcept {

            if (CODEWORD >= SPACE)
                return {
                    {},
                    EVIDENCE::REJECTED
                };

            return {

                Q{
                    int(CODEWORD / 125 % 5) - 2,
                    int(CODEWORD / 25  % 5) - 2,
                    int(CODEWORD / 5   % 5) - 2,
                    int(CODEWORD       % 5) - 2
                },

                EVIDENCE::VERIFIED
            };
        }

        constexpr RESULT<U32> RX(
            const Q& V
        ) noexcept {

            if (!PURE_Q::XAND(V))
                return {
                    0,
                    EVIDENCE::REJECTED
                };

            return {

                U32(V.A + 2) * 125
              + U32(V.B + 2) * 25
              + U32(V.C + 2) * 5
              + U32(V.D + 2),

                EVIDENCE::VERIFIED
            };
        }

        constexpr bool BiPi(
            U32 CODEWORD,
            const Q& V
        ) noexcept {

            const RESULT<U32> R = RX(V);

            bool HOT = true;

            HOT &= CODEWORD < SPACE;

            HOT &= R.WITNESS ==
                   EVIDENCE::VERIFIED;

            HOT &= R.VALUE == CODEWORD;

            return HOT;
        }

        static_assert(SPACE == 625);
        static_assert(PAYLOAD == 512);
        static_assert(LAZY_PRIMES == 113);

        static_assert(BiPi(0, TX(0).VALUE));
        static_assert(BiPi(1, TX(1).VALUE));
        static_assert(BiPi(124, TX(124).VALUE));
        static_assert(BiPi(125, TX(125).VALUE));
        static_assert(BiPi(255, TX(255).VALUE));
        static_assert(BiPi(256, TX(256).VALUE));
        static_assert(BiPi(511, TX(511).VALUE));
        static_assert(BiPi(512, TX(512).VALUE));
        static_assert(BiPi(624, TX(624).VALUE));

        static_assert(
            TX(625).WITNESS ==
            EVIDENCE::REJECTED
        );

        static_assert(
            RX({3,0,0,0}).WITNESS ==
            EVIDENCE::REJECTED
        );
    }

    namespace INFINIBAND_ATLAS =
        CODEWORD_ATLAS;

    // ========================================================
    // 17. LAZY_PRIMES / COMPANDING
    // ========================================================

    namespace COMPANDING {

        inline constexpr U32 ATLAS_SPACE =
            CODEWORD_ATLAS::SPACE;

        inline constexpr U32 PAYLOAD =
            CODEWORD_ATLAS::PAYLOAD;

        inline constexpr U32 LAZY_PRIMES =
            CODEWORD_ATLAS::LAZY_PRIMES;

        // The canonical nonlinear companding
        // function has not been established.
        //
        // Preserve exact atlas correspondence.
        // Do not substitute an invented curve.

        constexpr RESULT<PURE_Q::Q> FOLD(
            U32 CODEWORD
        ) noexcept {

            return CODEWORD_ATLAS::TX(
                CODEWORD
            );
        }

        constexpr RESULT<U32> UNFOLD(
            const PURE_Q::Q& Q
        ) noexcept {

            return CODEWORD_ATLAS::RX(Q);
        }

        inline constexpr QUALIFICATION STATUS =
            QUALIFICATION::EXPLORATORY;
    }

    // ========================================================
    // 18. ETHERNET_ATLAS
    // ========================================================

    namespace ETHERNET_ATLAS {

        struct PHYSICAL final {

            bool BALANCED = true;
            bool DIFFERENTIAL = true;
            bool TWISTED_PAIR = true;

            bool REQUIRE_EQUALIZATION = true;
            bool REQUIRE_EMI_REJECTION = true;
            bool REQUIRE_ECHO_CANCELLATION = true;
            bool REQUIRE_NEXT_CANCELLATION = true;
            bool REQUIRE_FEXT_CANCELLATION = true;

            static constexpr U32 PAIRS = 4;
            static constexpr U32 CONDUCTORS = 8;
        };

        struct CHANNEL final {

            int TX = 0;

            int ATTENUATION = 0;
            int EMI = 0;
            int NEXT = 0;
            int FEXT = 0;
            int ECHO = 0;

            int EQUALIZATION = 0;
            int EMI_REJECTION = 0;
            int NEXT_CANCELLATION = 0;
            int FEXT_CANCELLATION = 0;
            int ECHO_CANCELLATION = 0;
        };

        constexpr I64 RX(
            const CHANNEL& C
        ) noexcept {

            return I64(C.TX)
                 - I64(C.ATTENUATION)
                 + I64(C.EMI)
                 + I64(C.NEXT)
                 + I64(C.FEXT)
                 + I64(C.ECHO)
                 + I64(C.EQUALIZATION)
                 - I64(C.EMI_REJECTION)
                 - I64(C.NEXT_CANCELLATION)
                 - I64(C.FEXT_CANCELLATION)
                 - I64(C.ECHO_CANCELLATION);
        }

        constexpr I64 RESIDUAL(
            const CHANNEL& C
        ) noexcept {

            return RX(C) - I64(C.TX);
        }

        struct QUADPLEX final {

            CHANNEL A{};
            CHANNEL B{};
            CHANNEL C{};
            CHANNEL D{};
        };

        constexpr bool HOT(
            const QUADPLEX& Q
        ) noexcept {

            bool HOT = true;

            HOT &= RESIDUAL(Q.A) == 0;
            HOT &= RESIDUAL(Q.B) == 0;
            HOT &= RESIDUAL(Q.C) == 0;
            HOT &= RESIDUAL(Q.D) == 0;

            return HOT;
        }

        // Normalized integer disturbance model.
        // Not a calibrated physical channel.
        // Real attenuation depends on frequency,
        // channel response and cable construction.
    }

    // ========================================================
    // 19. SATCOM_ATLAS / DATCOM
    // ========================================================

    namespace SATCOM_ATLAS {

        struct CHANNEL final {

            bool REQUIRE_PHASE_RECOVERY = true;
            bool REQUIRE_TIMING_RECOVERY = true;
            bool REQUIRE_DOPPLER_TRACKING = true;

            I64 PHASE = 0;
            I64 DOPPLER = 0;
            I64 PROPAGATION_DELAY = 0;

            EVIDENCE SYNCHRONIZATION =
                EVIDENCE::UNKNOWN;
        };

        inline constexpr U32 LOGICAL_LANES = 8;
    }

    namespace DATCOM {

        inline constexpr U32 NETWORK_WIDTH = 32;
        inline constexpr U32 DATUM_WIDTH = 64;

        inline constexpr U32 LOGICAL_LANES = 8;
        inline constexpr U32 PHYSICAL_PAIRS = 4;

        inline constexpr U32 WIDTH_RATIO =
            DATUM_WIDTH / NETWORK_WIDTH;

        static_assert(WIDTH_RATIO == 2);
    }

    // ========================================================
    // 20. PENTAGONALXOR / FIVE MEDIANS
    // ========================================================

    namespace PENTAGONALXOR {

        using Q = PURE_Q::Q;

        enum class MEDIAN : U32 {

            M01 = 0,
            M02 = 72,
            M03 = 144,
            M04 = 216,
            M05 = 288
        };

        constexpr bool VALID(
            MEDIAN M
        ) noexcept {

            return

                (M == MEDIAN::M01)
                | (M == MEDIAN::M02)
                | (M == MEDIAN::M03)
                | (M == MEDIAN::M04)
                | (M == MEDIAN::M05);
        }

        struct WITNESS final {

            const Q PURE{};

            const MEDIAN AXIS =
                MEDIAN::M01;

            const U32 PHASE = 0;

            const U64 ROUTE_ID = 0;
            const U64 SOURCE_ID = 0;
        };

        constexpr WITNESS Q_ROLL(
            const Q& SOURCE,
            MEDIAN AXIS,
            U32 PHASE,
            U64 ROUTE_ID,
            U64 SOURCE_ID
        ) noexcept {

            return {
                SOURCE,
                AXIS,
                PHASE,
                ROUTE_ID,
                SOURCE_ID
            };
        }

        constexpr bool HOT(
            const WITNESS& W
        ) noexcept {

            bool HOT = true;

            HOT &= PURE_Q::XAND(W.PURE);
            HOT &= VALID(W.AXIS);
            HOT &= W.PHASE < 360;
            HOT &= W.ROUTE_ID != 0;
            HOT &= W.SOURCE_ID != 0;

            return HOT;
        }

        constexpr bool BiPi(
            const Q& SOURCE,
            const WITNESS& W
        ) noexcept {

            bool HOT = true;

            HOT &= PENTAGONALXOR::HOT(W);

            HOT &= PURE_Q::SAME(
                SOURCE,
                W.PURE
            );

            return HOT;
        }

        constexpr U32 XOR(
            U32 A, U32 B
        ) noexcept {

            return A ^ B;
        }

        static_assert(HOT(
            Q_ROLL(
                Q{}, MEDIAN::M01, 0, 1, 1
            )
        ));

        static_assert(HOT(
            Q_ROLL(
                Q{}, MEDIAN::M02, 0, 2, 1
            )
        ));

        static_assert(HOT(
            Q_ROLL(
                Q{}, MEDIAN::M03, 0, 3, 1
            )
        ));

        static_assert(HOT(
            Q_ROLL(
                Q{}, MEDIAN::M04, 0, 4, 1
            )
        ));

        static_assert(HOT(
            Q_ROLL(
                Q{}, MEDIAN::M05, 0, 5, 1
            )
        ));

        static_assert(
            XOR(XOR(0x1234, 0x5678), 0x5678)
            == 0x1234
        );

        // Median traversal is route metadata.
        // No cryptographic security is inferred.
        // Canonical geometric XOR requires
        // repository operator reconciliation.
    }

    // ========================================================
    // 21. GLONASS / MOSS
    // ========================================================

    namespace GLONASS {

        struct REFERENCE final {

            I64 X = 0;
            I64 Y = 0;
            I64 Z = 0;

            U64 TIME = 0;

            EVIDENCE SOURCE =
                EVIDENCE::UNKNOWN;
        };
    }

    namespace MOSS {

        struct ROUTE final {

            U64 SOURCE_ID = 0;
            U64 ROUTE_ID = 0;

            PENTAGONALXOR::MEDIAN MEDIAN =
                PENTAGONALXOR::MEDIAN::M01;

            U32 PHASE = 0;
        };
    }

    // Exploratory coordinate interfaces.
    // No satellite service is contacted.

    // ========================================================
    // 22. PEACEMEALED / NON_REPUDIATION
    // ========================================================

    namespace PEACEMEALED {

        struct PROVENANCE final {

            U64 SOURCE_ID = 0;
            U64 ROUTE_ID = 0;
            U64 SEQUENCE = 0;

            EVIDENCE SIGNATURE =
                EVIDENCE::UNKNOWN;

            EVIDENCE AUTHENTICITY =
                EVIDENCE::UNKNOWN;
        };

        constexpr bool HOT(
            const PROVENANCE& P
        ) noexcept {

            bool HOT = true;

            HOT &= P.SOURCE_ID != 0;
            HOT &= P.ROUTE_ID != 0;
            HOT &= P.SEQUENCE != 0;

            HOT &= P.SIGNATURE ==
                   EVIDENCE::VERIFIED;

            HOT &= P.AUTHENTICITY ==
                   EVIDENCE::VERIFIED;

            return HOT;
        }

        // Signature verification is delegated
        // to a qualified cryptographic provider.
        // This structure does not create one.
    }

    // ========================================================
    // 23. AIRGAP / PHYSICAL TX RX
    // ========================================================

    namespace PHYSICAL {

        struct FRAME final {

            SIGNAL TYPE = SIGNAL::NOP;

            U64 SEQUENCE = 0;
            U64 PAYLOAD = 0;

            PEACEMEALED::PROVENANCE SOURCE{};
        };

        struct TX final {

            FRAME DATA{};

            EVIDENCE AUTHORIZATION =
                EVIDENCE::UNKNOWN;

            EVIDENCE READINESS =
                EVIDENCE::UNKNOWN;

            EVIDENCE LINK =
                EVIDENCE::UNKNOWN;
        };

        struct RX final {

            FRAME DATA{};

            EVIDENCE ARRIVAL =
                EVIDENCE::UNKNOWN;

            EVIDENCE READINESS =
                EVIDENCE::UNKNOWN;

            EVIDENCE VALIDATION =
                EVIDENCE::UNKNOWN;
        };

        enum class LATCH : U8 {
            CLOSED,
            ENABLED,
            STOPPED
        };

        struct LINK final {

            TX TRANSMITTER{};
            RX RECEIVER{};

            LATCH AIRGAP = LATCH::CLOSED;
        };

        constexpr bool TX_READY(
            const LINK& L
        ) noexcept {

            bool HOT = true;

            HOT &= L.AIRGAP == LATCH::ENABLED;

            HOT &= L.TRANSMITTER.AUTHORIZATION ==
                   EVIDENCE::VERIFIED;

            HOT &= L.TRANSMITTER.READINESS ==
                   EVIDENCE::VERIFIED;

            HOT &= L.TRANSMITTER.LINK ==
                   EVIDENCE::VERIFIED;

            return HOT;
        }

        constexpr bool RX_READY(
            const RX& R
        ) noexcept {

            bool HOT = true;

            HOT &= R.ARRIVAL ==
                   EVIDENCE::VERIFIED;

            HOT &= R.READINESS ==
                   EVIDENCE::VERIFIED;

            HOT &= R.VALIDATION ==
                   EVIDENCE::VERIFIED;

            return HOT;
        }

        constexpr bool RECEIVE_STOP(
            LINK& L
        ) noexcept {

            if (!RX_READY(L.RECEIVER))
                return false;

            if (L.RECEIVER.DATA.TYPE !=
                SIGNAL::STOP)
                return false;

            if (!PEACEMEALED::HOT(
                L.RECEIVER.DATA.SOURCE))
                return false;

            L.AIRGAP = LATCH::STOPPED;

            L.TRANSMITTER.AUTHORIZATION =
                EVIDENCE::REJECTED;

            return true;
        }

        constexpr const FRAME* EMIT(
            const LINK& L
        ) noexcept {

            return TX_READY(L)
                ? &L.TRANSMITTER.DATA
                : nullptr;
        }

        static_assert(!TX_READY({}));
        static_assert(!RX_READY({}));
    }

    // ========================================================
    // 24. VISTA / THROUGHPUT
    // ========================================================

    namespace VISTA {

        inline constexpr U32 FIRST = 1;
        inline constexpr U32 LAST = 64;

        // Alphabet-size interpretation:
        // hypothetical, not canonical VISTA
        // transformation semantics.

        inline constexpr U32 SYMBOL_STATES = 64;
        inline constexpr U32 BITS_PER_SYMBOL = 6;

        inline constexpr U32 DECA_LANES = 10;
        inline constexpr U32 CAT4_DATA_PAIRS = 3;

        inline constexpr U64 BAUD =
            25'000'000;

        inline constexpr U64 DECA_GROSS =
            10 * BAUD * 6;

        inline constexpr U64 CAT4_SCENARIO =
            3 * BAUD * 6;

        // Preserve efficiency as exact rational
        // data rather than truncate intermediate.

        inline constexpr U64 EFFICIENCY_NUM = 9;
        inline constexpr U64 EFFICIENCY_DEN = 10;

        inline constexpr U64 NET_NUM =
            DECA_GROSS * EFFICIENCY_NUM;

        inline constexpr U64 NET_DEN =
            EFFICIENCY_DEN;

        static_assert(DECA_GROSS == 1'500'000'000);
        static_assert(CAT4_SCENARIO == 450'000'000);

        static_assert(
            NET_NUM % NET_DEN == 0
        );

        inline constexpr U64 NET =
            NET_NUM / NET_DEN;

        static_assert(NET == 1'350'000'000);

        // Conditional mathematical rates.
        // No physical bandwidth gain asserted.
    }

    // ========================================================
    // 25. SOURCE / ROUTE / STREAM / WITNESS
    // ========================================================

    namespace LEDGER {

        struct RECORD final {

            U64 SOURCE = 0;
            U64 ROUTE = 0;
            U64 STREAM = 0;
            U64 WITNESS = 0;

            EVIDENCE SOURCE_HASH =
                EVIDENCE::UNKNOWN;

            EVIDENCE ATTRIBUTION =
                EVIDENCE::UNKNOWN;

            EVIDENCE COMMIT =
                EVIDENCE::UNKNOWN;
        };

        constexpr bool HOT(
            const RECORD& R
        ) noexcept {

            bool HOT = true;

            HOT &= R.SOURCE != 0;
            HOT &= R.ROUTE != 0;
            HOT &= R.STREAM != 0;
            HOT &= R.WITNESS != 0;

            HOT &= R.SOURCE_HASH ==
                   EVIDENCE::VERIFIED;

            HOT &= R.ATTRIBUTION ==
                   EVIDENCE::VERIFIED;

            HOT &= R.COMMIT ==
                   EVIDENCE::VERIFIED;

            return HOT;
        }

        // Previously reported historical checkpoint.
        // Not freshly verified against GitHub.

        inline constexpr char PR397_HEAD[] =
            "efc1bf425da8a6fd2ad6ecbb8a0065d2c002d479";

        inline constexpr U32 PR397 = 397;
        inline constexpr U32 NEXT_BATCH = 9;

        inline constexpr U32 CORRECTED_FILES = 57;
        inline constexpr U32 ATTRIBUTION_REMAINING = 410;
    }

    // ========================================================
    // 26. FINAL INTEGRITY WITNESS
    // ========================================================


    // NERDbird is a reversible presentation vocabulary, not a cipher.
    namespace NERDbird {
        enum class OP : U8 { HUTCH, INITIALIZE, TWIST_FOLD, CATCH_RELEASE,
            OBSERVE, CLOSE, BEGIN_AGAIN };
        struct SYMBOLS { char32_t first, second; };
        inline constexpr SYMBOLS ATLAS[] = {
            {U'\u229E',U'\u22A1'}, {U'\u25C7',U'\u27F3'},
            {U'\u27F3',U'\u22C8'}, {U'\u229E',U'\u21E5'},
            {U'\u2299',U'\u0000'}, {U'\u2713',U'\u0000'},
            {U'\u21BB',U'\u0000'}
        };
        constexpr RESULT<SYMBOLS> TX(OP op) noexcept {
            const U8 i=static_cast<U8>(op);
            if(i>=7)return {{},EVIDENCE::REJECTED};
            return {ATLAS[i],EVIDENCE::VERIFIED};
        }
        constexpr RESULT<OP> RX(SYMBOLS s) noexcept {
            for(U8 i=0;i<7;++i)
                if(s.first==ATLAS[i].first&&s.second==ATLAS[i].second)
                    return {static_cast<OP>(i),EVIDENCE::VERIFIED};
            return {{},EVIDENCE::REJECTED};
        }
        constexpr bool BiDi(OP op) noexcept {
            const auto t=TX(op);
            const auto r=RX(t.VALUE);
            return t.WITNESS==EVIDENCE::VERIFIED &&
                r.WITNESS==EVIDENCE::VERIFIED && r.VALUE==op;
        }
        // Each actual scalar uses the existing BiPi contract.
        // The zero second slot is a local length sentinel, not transmitted.
        constexpr bool BiPi(OP op,const METAL_TONGUE::TX& a,
            const METAL_TONGUE::RX& ar,const METAL_TONGUE::TX& b,
            const METAL_TONGUE::RX& br) noexcept {
            const auto t=TX(op);
            if(t.WITNESS!=EVIDENCE::VERIFIED||!a.SEQUENCE||
               a.SYMBOL!=t.VALUE.first||!METAL_TONGUE::BiPi(a,ar))return false;
            if(!t.VALUE.second)return b.SYMBOL==0&&br.SYMBOL==0&&b.SEQUENCE==0&&br.SEQUENCE==0;
            return b.SEQUENCE>a.SEQUENCE&&b.SYMBOL==t.VALUE.second&&METAL_TONGUE::BiPi(b,br);
        }
        namespace CALIBRATION_OF_INTERCEPT_AT_INCEPTION {
            inline constexpr int X=33,Y=33;
            inline constexpr U32 SIGNATURE=3333;
        }
        // Existing security and provenance gates remain separate from symbol equality.
        constexpr bool ADMIT(const DREAMS::CONVERSATION& session,
            const PEACEMEALED::PROVENANCE& source,const PHYSICAL::LINK& link) noexcept {
            return DREAMS::TX_READY(session)&&PEACEMEALED::HOT(source)&&
                PHYSICAL::TX_READY(link)&&PHYSICAL::RX_READY(link.RECEIVER);
        }
        constexpr bool ATLAS_CHECK() noexcept {
            for(U8 i=0;i<7;++i)if(!BiDi(static_cast<OP>(i)))return false;
            return !BiDi(static_cast<OP>(7))&&RX({U'?',0}).WITNESS==EVIDENCE::REJECTED;
        }
        static_assert(ATLAS_CHECK());
        static_assert(!ADMIT({}, {}, {}));
        inline constexpr bool CRYPTOGRAPHIC_PROVIDER_IMPLEMENTED=false;
        inline constexpr bool SPATIAL_INVERSE_VERIFIED=false;
    }


    namespace GLONASS::DETOUR {
        // Suspend the active task, preserve destination and cursor, then return.
        enum class STATE:U8 { ACTIVE, DETOUR, RETURNED };
        struct PLAN { U64 route,revision,active,destination; U32 cursor; };
        struct REQUEST { U64 route,revision,waypoint,receipt; EVIDENCE authorization; };
        struct RECORD { PLAN original; REQUEST request; STATE state; U64 completion; bool valid; };
        constexpr RECORD INSERT(PLAN p,REQUEST r) noexcept {
            RECORD out{p,r,STATE::ACTIVE,0,false};
            if(!p.route||!p.revision||!p.active||!p.destination||
               r.route!=p.route||r.revision!=p.revision||!r.waypoint||
               r.waypoint==p.active||!r.receipt||
               r.authorization!=EVIDENCE::VERIFIED)return out;
            out.state=STATE::DETOUR;out.valid=true;return out;
        }
        struct RETURN_WITNESS { U64 route,revision,waypoint,request_receipt,receipt; EVIDENCE evidence; };
        constexpr RECORD RETURN(RECORD r,RETURN_WITNESS w) noexcept {
            if(!r.valid||r.state!=STATE::DETOUR||r.completion||
               !INSERT(r.original,r.request).valid||
               w.route!=r.original.route||w.revision!=r.original.revision||
               w.waypoint!=r.request.waypoint||w.request_receipt!=r.request.receipt||
               !w.receipt||w.receipt==r.request.receipt||w.evidence!=EVIDENCE::VERIFIED)return r;
            r.state=STATE::RETURNED;r.completion=w.receipt;return r;
        }
        constexpr RESULT<PLAN> RESUME(const RECORD& r,U64 refreshed_revision) noexcept {
            if(!r.valid||r.state!=STATE::RETURNED||!r.completion||
               r.completion==r.request.receipt||!INSERT(r.original,r.request).valid||
               refreshed_revision!=r.original.revision)return {{},EVIDENCE::REJECTED};
            return {r.original,EVIDENCE::VERIFIED};
        }
        // A changed source revision requires ALONZ replanning, not blind resume.
        inline constexpr PLAN example{1,2,10,30,4};
        inline constexpr auto diverted=INSERT(example,{1,2,20,5,EVIDENCE::VERIFIED});
        inline constexpr auto returned=RETURN(diverted,{1,2,20,5,6,EVIDENCE::VERIFIED});
        static_assert(diverted.valid&&diverted.state==STATE::DETOUR);
        static_assert(RESUME(diverted,2).WITNESS==EVIDENCE::REJECTED);
        static_assert(RESUME(returned,2).VALUE.active==10);
        static_assert(RESUME(returned,2).VALUE.destination==30);
        static_assert(RESUME(returned,2).VALUE.cursor==4);
        static_assert(RESUME(returned,3).WITNESS==EVIDENCE::REJECTED);
        static_assert(RETURN(diverted,{1,2,20,5,5,EVIDENCE::VERIFIED}).state==STATE::DETOUR);
    }

    namespace THEORYSWITCH {
        // Exact quarter-turn lattice model; 3333 remains display calibration only.
        struct XYZ { I64 x,y,z; };
        constexpr bool BOUNDED(XYZ p) noexcept {
            return p.x>=-1000000000LL&&p.x<=1000000000LL&&
                   p.y>=-1000000000LL&&p.y<=1000000000LL&&
                   p.z>=-1000000000LL&&p.z<=1000000000LL;
        }
        constexpr XYZ XTURN(XYZ p) noexcept {return {p.x,-p.z,p.y};}
        constexpr XYZ YTURN(XYZ p) noexcept {return {p.z,p.y,-p.x};}
        constexpr XYZ TURN(XYZ p,U8 x,U8 y,bool inverse=false) noexcept {
            if(!BOUNDED(p)||x>3||y>3)return {};
            if(!inverse){for(U8 i=0;i<x;++i)p=XTURN(p);for(U8 i=0;i<y;++i)p=YTURN(p);}
            else {for(U8 i=0;i<(4-y)%4;++i)p=YTURN(p);for(U8 i=0;i<(4-x)%4;++i)p=XTURN(p);}
            return p;
        }
        struct HUTCH { XYZ source; U64 route,sequence; };
        struct RELEASE { HUTCH original; XYZ folded; U8 x,y; U64 captured,width,residual; bool valid; };
        constexpr RELEASE TX(HUTCH h,U8 x,U8 y,U64 width) noexcept {
            if(!BOUNDED(h.source)||!h.route||!h.sequence||x>3||y>3||!width||width>(~U64(0))/2)return {};
            const U64 caught=width*2;
            return {h,TURN(h.source,x,y),x,y,caught,caught/2,caught%2,true};
        }
        constexpr bool BiDi(const RELEASE& r) noexcept {
            if(!r.valid||!BOUNDED(r.folded)||!r.original.route||!r.original.sequence||
               r.x>3||r.y>3||!r.width||r.width>(~U64(0))/2||
               r.captured!=2*r.width||r.residual)return false;
            const auto p=TURN(r.folded,r.x,r.y,true);
            return p.x==r.original.source.x&&p.y==r.original.source.y&&p.z==r.original.source.z;
        }
        static_assert(BiDi(TX({{1,2,3},1,1},1,2,4)));
        static_assert(!TX({{1,2,3},1,1},1,2,~U64(0)).valid);
    }


    // Project-local name for a rejected-residual catcher, not a physical mechanism.
    namespace SMEGMA_CATCHER {
        enum class SIGNALUM:U8 { UNKNOWN, CLEAN, LOSS, DUPLICATE, REORDER,
            GUARD_BREACH, TRANSFORM_ERROR, ROUTE_ERROR };
        struct GUARD { U64 route,expected_sequence,max_width; };
        struct RECEIPT { THEORYSWITCH::RELEASE original; GUARD guard;
            SIGNALUM signal; U64 missing; bool release; };
        constexpr RECEIPT CHECK(THEORYSWITCH::RELEASE r,GUARD g) noexcept {
            RECEIPT out{r,g,SIGNALUM::UNKNOWN,0,false};
            if(!g.route||!g.expected_sequence||!g.max_width)return out;
            if(r.original.route!=g.route){out.signal=SIGNALUM::ROUTE_ERROR;return out;}
            if(!r.original.sequence){out.signal=SIGNALUM::UNKNOWN;return out;}
            if(r.original.sequence>g.expected_sequence){
                out.signal=SIGNALUM::LOSS;out.missing=r.original.sequence-g.expected_sequence;return out;
            }
            if(r.original.sequence<g.expected_sequence){out.signal=SIGNALUM::REORDER;return out;}
            if(!r.width||r.width>g.max_width){out.signal=SIGNALUM::GUARD_BREACH;return out;}
            if(!THEORYSWITCH::BiDi(r)){out.signal=SIGNALUM::TRANSFORM_ERROR;return out;}
            out.signal=SIGNALUM::CLEAN;out.release=true;return out;
        }
        // Lossless residual classification, not a nonlinear companding curve.
        // No inferred duplicate identity, physical guardband or authentication.
        constexpr bool ERROR_CHECK(const RECEIPT& r) noexcept {
            return CHECK(r.original,r.guard).release;
        }
        inline constexpr auto sample=THEORYSWITCH::TX({{1,2,3},1,5},1,2,4);
        static_assert(CHECK(sample,{1,5,4}).release);
        static_assert(CHECK(sample,{1,3,4}).missing==2);
        static_assert(CHECK(sample,{1,3,4}).signal==SIGNALUM::LOSS);
        static_assert(CHECK(sample,{1,6,4}).signal==SIGNALUM::REORDER);
        static_assert(CHECK(sample,{1,5,3}).signal==SIGNALUM::GUARD_BREACH);
        static_assert(CHECK(sample,{2,5,4}).signal==SIGNALUM::ROUTE_ERROR);
        static_assert(!CHECK(sample,{}).release);
    }
    namespace ERROR_COMPANDER = SMEGMA_CATCHER;


    namespace SMEGMA_CATCHER::DICKFOLD {
        inline constexpr U32 CAPACITY=RIBOSOME::DIMENSIONS;
        enum class ACTION:U8 { COLD, NOP, PASS, FOLD_REQUIRED, HOLD };
        struct LANE { bool hot,occupied; U64 jaggies;
            THEORYSWITCH::RELEASE payload; GUARD guard; };
        struct WITNESS { LANE original; RECEIPT checked; ACTION action; };
        constexpr WITNESS INSPECT(LANE l) noexcept {
            WITNESS w{l,{},ACTION::COLD};
            if(l.jaggies){w.action=ACTION::FOLD_REQUIRED;return w;}
            if(!l.hot){if(l.occupied)w.action=ACTION::HOLD;return w;}
            if(!l.occupied){w.action=ACTION::NOP;return w;}
            w.checked=CHECK(l.payload,l.guard);
            w.action=w.checked.release?ACTION::PASS:ACTION::FOLD_REQUIRED;
            return w;
        }
        struct BANK { LANE lanes[CAPACITY]; U32 count; };
        struct SWEEP { WITNESS lanes[CAPACITY]; U32 count,hot,occupied,nop,passed,pending; bool valid; };
        constexpr SWEEP LOOP(const BANK& b) noexcept {
            SWEEP s{};
            if(b.count>CAPACITY)return s;
            s.count=b.count;s.valid=true;
            for(U32 i=0;i<b.count;++i){
                s.lanes[i]=INSPECT(b.lanes[i]);
                s.hot+=b.lanes[i].hot?1u:0u;
                s.occupied+=b.lanes[i].occupied?1u:0u;
                const auto a=s.lanes[i].action;
                s.nop+=a==ACTION::NOP?1u:0u;
                s.passed+=a==ACTION::PASS?1u:0u;
                s.pending+=(a==ACTION::FOLD_REQUIRED||a==ACTION::HOLD)?1u:0u;
            }
            return s;
        }
        // JAGGIES is caller-reported discrete residual count, not measured aliasing.
        // A sweep retains original evidence; no automatic clearance or disposal.
        constexpr bool CLOSED(const SWEEP& s) noexcept {
            return s.valid&&s.pending==0;
        }
        constexpr bool FIXTURE() noexcept {
            BANK b{};b.count=CAPACITY;
            for(U32 i=0;i<CAPACITY;++i)b.lanes[i].hot=true;
            b.lanes[98].jaggies=1;
            const auto s=LOOP(b);
            if(s.hot!=99||s.nop!=98||s.pending!=1||CLOSED(s))return false;
            if(s.lanes[98].original.jaggies!=1)return false;
            b.lanes[98].jaggies=0;
            const auto clean=LOOP(b);
            if(!CLOSED(clean)||clean.nop!=99)return false;
            b.count=100;return !LOOP(b).valid;
        }
        static_assert(FIXTURE());
        static_assert(INSPECT({true,false,0,{},{}}).action==ACTION::NOP);
        static_assert(INSPECT({true,true,0,sample,{1,5,4}}).action==ACTION::PASS);
        static_assert(INSPECT({false,false,1,{},{}}).action==ACTION::FOLD_REQUIRED);
    }


    namespace BOOLEANSTAR::RECYCLER {
        inline constexpr U8 MASK=15;
        enum VERTEX:U8 { CATCH=1,FOLD=2,RECOVER=4,REDIRECT=8 };
        constexpr U8 NEXT(U8 e) noexcept {
            if(e>MASK)return 0xFF;
            const U32 missing=MASK^e;
            return U8(missing&(U32(0)-missing));
        }
        // nBIT: exact extent; no native 128-bit extension.
        template<U32 N> struct REGISTER {
            static_assert(N>0 && N%4==0);
            static constexpr U32 WORDS=1+(N-1)/64;
            U64 word[WORDS]{};
            constexpr bool canonical() const noexcept {
                if constexpr(N%64) return (word[WORDS-1]>>(N%64))==0;
                else return true;
            }
            constexpr U8 get(U32 lane) const noexcept {
                if(lane>=N/4||!canonical())return 0xFF;
                return U8((word[lane/16]>>((lane%16)*4))&15);
            }
            constexpr bool put(U32 lane,U8 e) noexcept {
                if(lane>=N/4||e>15||!canonical())return false;
                const U32 shift=(lane%16)*4;
                word[lane/16]=(word[lane/16]&~(U64(15)<<shift))|(U64(e)<<shift);
                return true;
            }
            constexpr bool closed() const noexcept {
                if(!canonical())return false;
                for(U32 i=0;i<N/4;++i)if(get(i)!=15)return false;
                return true;
            }
        };
        using BIT16=REGISTER<16>;
        using BIT32=REGISTER<32>;
        using BIT64=REGISTER<64>;
        using BIT128=REGISTER<128>;
        // BITLESS means width-independent vertex representation, not zero information.
        struct BITLESS {bool caught,folded,recovered,redirected;};
        constexpr U8 PACK(BITLESS b) noexcept {
            return U8(U8(b.caught)|(U8(b.folded)<<1)|(U8(b.recovered)<<2)|(U8(b.redirected)<<3));
        }
        constexpr BITLESS UNPACK(U8 e) noexcept {
            return {bool(e&1),bool(e&2),bool(e&4),bool(e&8)};
        }
        constexpr bool CLOSED(BITLESS b) noexcept {return PACK(b)==MASK;}
        template<U32 N> constexpr bool FIXTURE() noexcept {
            REGISTER<N> r{};
            for(U32 i=0;i<N/4;++i){
                for(U8 e=0;e<16;++e){
                    if(!r.put(i,e)||r.get(i)!=e||PACK(UNPACK(e))!=e)return false;
                    U8 expected=0;
                    for(U8 bit=1;bit<=8;bit=U8(bit*2))if(!(e&bit)){expected=bit;break;}
                    if(NEXT(e)!=expected)return false;
                    for(U32 j=0;j<N/4;++j)if(j!=i&&r.get(j)!=(j<i?15:0))return false;
                }
            }
            return r.closed()&&!r.put(N/4,15)&&!r.put(0,16)&&r.get(N/4)==0xFF;
        }
        static_assert(FIXTURE<16>());
        static_assert(FIXTURE<32>());
        static_assert(FIXTURE<64>());
        static_assert(FIXTURE<128>());
        static_assert(FIXTURE<132>());
        // Each independent constexpr initializer continues the exact prior
        // register state. No lane isolation or invalid-input predicate omitted.
        template<U32 N> struct FIXTURE_STATE {REGISTER<N> reg{};bool valid=true;};
        template<U32 N> constexpr FIXTURE_STATE<N> FIXTURE_RANGE(
            FIXTURE_STATE<N> s,U32 begin,U32 end) noexcept {
            if(!s.valid||begin>end||end>N/4){s.valid=false;return s;}
            auto& r=s.reg;
            for(U32 i=begin;i<end;++i){
                for(U8 e=0;e<16;++e){
                    if(!r.put(i,e)||r.get(i)!=e||PACK(UNPACK(e))!=e){s.valid=false;return s;}
                    U8 expected=0;
                    for(U8 bit=1;bit<=8;bit=U8(bit*2))if(!(e&bit)){expected=bit;break;}
                    if(NEXT(e)!=expected){s.valid=false;return s;}
                    for(U32 j=0;j<N/4;++j)if(j!=i&&r.get(j)!=(j<i?15:0)){s.valid=false;return s;}
                }
            }
            return s;
        }
        inline constexpr FIXTURE_STATE<396> FIXTURE_396_START{};
        inline constexpr auto FIXTURE_396_1=FIXTURE_RANGE(FIXTURE_396_START,0,9);
        static_assert(FIXTURE_396_1.valid);
        inline constexpr auto FIXTURE_396_2=FIXTURE_RANGE(FIXTURE_396_1,9,18);
        static_assert(FIXTURE_396_2.valid);
        inline constexpr auto FIXTURE_396_3=FIXTURE_RANGE(FIXTURE_396_2,18,27);
        static_assert(FIXTURE_396_3.valid);
        inline constexpr auto FIXTURE_396_4=FIXTURE_RANGE(FIXTURE_396_3,27,36);
        static_assert(FIXTURE_396_4.valid);
        inline constexpr auto FIXTURE_396_5=FIXTURE_RANGE(FIXTURE_396_4,36,45);
        static_assert(FIXTURE_396_5.valid);
        inline constexpr auto FIXTURE_396_6=FIXTURE_RANGE(FIXTURE_396_5,45,54);
        static_assert(FIXTURE_396_6.valid);
        inline constexpr auto FIXTURE_396_7=FIXTURE_RANGE(FIXTURE_396_6,54,63);
        static_assert(FIXTURE_396_7.valid);
        inline constexpr auto FIXTURE_396_8=FIXTURE_RANGE(FIXTURE_396_7,63,72);
        static_assert(FIXTURE_396_8.valid);
        inline constexpr auto FIXTURE_396_9=FIXTURE_RANGE(FIXTURE_396_8,72,81);
        static_assert(FIXTURE_396_9.valid);
        inline constexpr auto FIXTURE_396_10=FIXTURE_RANGE(FIXTURE_396_9,81,90);
        static_assert(FIXTURE_396_10.valid);
        inline constexpr auto FIXTURE_396_11=FIXTURE_RANGE(FIXTURE_396_10,90,99);
        static_assert(FIXTURE_396_11.valid);
        constexpr bool FIXTURE_396_END() noexcept {
            auto r=FIXTURE_396_11.reg;
            return FIXTURE_396_11.valid&&r.closed()&&!r.put(99,15)&&!r.put(0,16)&&r.get(99)==0xFF;
        }
        static_assert(FIXTURE_396_END()); // All 99 logical recyclers.
        static_assert(NEXT(16)==0xFF);
        // Evidence is caller supplied; no energy or authentication claim.
    }


    namespace BOOLEANSTAR::RECYCLER::QUBITS {
        // Classical Q-indexed recycler vertices. VEC9A original archive is
        // provenance only; maintained DONBASS supplies the timing contract.
        using CycleTick=::SWE::DONBASS::CycleTick;
        struct Q { CycleTick inception,intercept,elapsed; };
        constexpr RESULT<Q> CAPTURE(const ::SWE::DONBASS::Vec9a& v) noexcept {
            if(v.B!=&v||!v.Q||v.zQ<v.Q||v.b!=v.zQ-v.Q||v.b!=3)
                return {{},EVIDENCE::REJECTED};
            return {{v.Q,v.zQ,v.b},EVIDENCE::VERIFIED};
        }
        constexpr bool VALID(Q q) noexcept {
            return q.inception&&q.intercept>=q.inception&&
                q.elapsed==3&&q.intercept-q.inception==q.elapsed;
        }
        struct CELL { Q epoch; U32 lane; BITLESS vertices; };
        template<U32 N> struct PYRAMID {
            static_assert(N>0);
            CELL cells[N]{};
            constexpr bool bind(U32 lane,Q q,BITLESS v) noexcept {
                if(lane>=N||!VALID(q)||cells[lane].epoch.inception)return false;
                cells[lane]={q,lane,v};return true;
            }
            constexpr RESULT<U8> NEXT(U32 lane,Q q) const noexcept {
                if(lane>=N||!VALID(q))return {0,EVIDENCE::REJECTED};
                const auto& c=cells[lane];
                if(c.lane!=lane||!VALID(c.epoch)||c.epoch.inception!=q.inception||
                   c.epoch.intercept!=q.intercept)return {0,EVIDENCE::REJECTED};
                return {RECYCLER::NEXT(PACK(c.vertices)),EVIDENCE::VERIFIED};
            }
        };
        constexpr bool FIXTURE() noexcept {
            ::SWE::DONBASS::CascadeContext ctx{100,100};
            ::SWE::DONBASS::SLOT slot;
            const auto* v=::SWE::DONBASS::COSMICIK(&ctx,slot,nullptr,3,1,2);
            if(!v)return false;
            const auto q=CAPTURE(*v);
            if(q.WITNESS!=EVIDENCE::VERIFIED||q.VALUE.inception!=1||
               q.VALUE.intercept!=4||q.VALUE.elapsed!=3)return false;
            PYRAMID<99> p{};
            if(!p.bind(98,q.VALUE,{true,true,false,false}))return false;
            if(p.bind(98,q.VALUE,{}))return false;
            return p.NEXT(98,q.VALUE).VALUE==RECOVER&&
               p.NEXT(97,q.VALUE).WITNESS==EVIDENCE::REJECTED&&
               p.NEXT(98,{2,5,3}).WITNESS==EVIDENCE::REJECTED&&
               p.NEXT(99,q.VALUE).WITNESS==EVIDENCE::REJECTED;
        }
        static_assert(FIXTURE());
        inline constexpr bool PHYSICAL_QUBITS=false;
    }


    namespace INDUSTRIAL_REVOLUTION {
        namespace R=BOOLEANSTAR::RECYCLER;
        namespace T=THEORYSWITCH;
        namespace D=SMEGMA_CATCHER::DICKFOLD;
        using Q=R::QUBITS::Q;
        constexpr bool SAME(Q a,Q b) noexcept {
            return R::QUBITS::VALID(a)&&R::QUBITS::VALID(b)&&
                a.inception==b.inception&&a.intercept==b.intercept&&a.elapsed==b.elapsed;
        }
        namespace LADDERDI {
            inline constexpr U32 WIDTHS[]{16,32,64,128,132,396};
            constexpr U32 FIXTURES(U32 width) noexcept {return width%4?0:width*4;}
            constexpr U32 TOTAL() noexcept {U32 n=0;for(auto w:WIDTHS)n+=FIXTURES(w);return n;}
            static_assert(TOTAL()==3072&&TOTAL()*3==9216);
            template<U32 N> constexpr bool BiDi(const R::REGISTER<N>& source) noexcept {
                if(!source.canonical())return false;
                R::REGISTER<N> restored{};
                for(U32 i=N/4;i>0;--i){
                    const auto e=source.get(i-1);
                    if(e>15||!restored.put(i-1,R::PACK(R::UNPACK(e))))return false;
                }
                for(U32 i=0;i<source.WORDS;++i)if(source.word[i]!=restored.word[i])return false;
                return true;
            }
        }
        // QuByte is the admitted full source; Qbyte is the inverse-path receipt.
        // QBIT retains the original evidence. No arbitrary compression claim.
        struct QuByte { U64 source,route,protocol; Q time; T::XYZ position;
            U8 x,y; U64 width,sequence; R::BITLESS recycler; };
        struct Qbyte { U64 source,route,protocol; Q time; T::RELEASE received;
            U64 receipt; };
        struct PiPiPi { bool forward,inverse,repeatability; };
        struct QBIT { QuByte original; Qbyte inverse; PiPiPi witness; bool integrity; };
        constexpr bool XYZ_SAME(T::XYZ a,T::XYZ b) noexcept {
            return a.x==b.x&&a.y==b.y&&a.z==b.z;
        }
        constexpr bool RELEASE_SAME(const T::RELEASE& a,const T::RELEASE& b) noexcept {
            return a.valid==b.valid&&XYZ_SAME(a.original.source,b.original.source)&&
                XYZ_SAME(a.folded,b.folded)&&a.original.route==b.original.route&&
                a.original.sequence==b.original.sequence&&a.x==b.x&&a.y==b.y&&
                a.captured==b.captured&&a.width==b.width&&a.residual==b.residual;
        }
        constexpr QBIT TALON(QuByte tx,Qbyte rx,Qbyte repeat,
            SMEGMA_CATCHER::GUARD guard) noexcept {
            QBIT out{tx,rx,{},false};
            if(!tx.source||!tx.route||!tx.protocol||!rx.receipt||!repeat.receipt||
               rx.receipt==repeat.receipt||tx.source!=rx.source||tx.source!=repeat.source||
               tx.route!=rx.route||tx.route!=repeat.route||tx.protocol!=rx.protocol||
               tx.protocol!=repeat.protocol||!SAME(tx.time,rx.time)||!SAME(tx.time,repeat.time)||
               guard.route!=tx.route||guard.expected_sequence!=tx.sequence)return out;
            const auto expected=T::TX({tx.position,tx.route,tx.sequence},tx.x,tx.y,tx.width);
            out.witness.forward=expected.valid&&RELEASE_SAME(expected,rx.received);
            out.witness.inverse=SMEGMA_CATCHER::CHECK(rx.received,guard).release&&
                XYZ_SAME(T::TURN(rx.received.folded,tx.x,tx.y,true),tx.position);
            out.witness.repeatability=RELEASE_SAME(expected,repeat.received)&&
                SMEGMA_CATCHER::CHECK(repeat.received,guard).release;
            out.integrity=out.witness.forward&&out.witness.inverse&&out.witness.repeatability&&
                R::CLOSED(tx.recycler);
            return out;
        }
        // A prediction is never evidence of observed repeatability.
        struct FORECAST { T::XYZ proposed; U64 model,source; };
        // Logical capacity redistribution only. No physical energy claim.
        struct POOL { U64 available; };
        struct RECOVERY { U64 source,receipt,units; EVIDENCE qualification; };
        struct REDISTRIBUTION { POOL next; RECOVERY original; U64 moved; bool valid; };
        constexpr REDISTRIBUTION REDIRECT(POOL cold,RECOVERY r) noexcept {
            if(!r.source||!r.receipt||!r.units||r.qualification!=EVIDENCE::VERIFIED||
                r.units>cold.available)return {cold,r,0,false};
            return {{cold.available-r.units},r,r.units,true};
        }
        // Namespaced nested detour stack, bounded and LIFO. No automatic merge.
        namespace DETOUR=GLONASS::DETOUR;
        struct STACK {
            DETOUR::RECORD frames[2]{}; U32 depth{};
            constexpr bool PUSH(DETOUR::PLAN p,DETOUR::REQUEST r) noexcept {
                if(depth>=2)return false;
                if(depth&&(frames[depth-1].state!=DETOUR::STATE::DETOUR||
                    p.active!=frames[depth-1].request.waypoint||
                    p.route!=frames[depth-1].original.route||
                    p.revision!=frames[depth-1].original.revision))return false;
                const auto f=DETOUR::INSERT(p,r);if(!f.valid)return false;
                frames[depth++]=f;return true;
            }
            constexpr RESULT<DETOUR::PLAN> POP(DETOUR::RETURN_WITNESS w,U64 revision) noexcept {
                if(!depth||depth>2)return {{},EVIDENCE::REJECTED};
                const auto closed=DETOUR::RETURN(frames[depth-1],w);
                const auto p=DETOUR::RESUME(closed,revision);
                if(p.WITNESS==EVIDENCE::VERIFIED){frames[depth-1]=closed;--depth;}
                return p;
            }
        };
        constexpr bool FIXTURE() noexcept {
            const QuByte tx{1,2,3,{1,4,3},{1,-2,3},1,2,4,5,{true,true,true,true}};
            const auto t=T::TX({tx.position,2,5},1,2,4);
            const Qbyte rx{1,2,3,{1,4,3},t,6}, rep{1,2,3,{1,4,3},t,7};
            if(!TALON(tx,rx,rep,{2,5,4}).integrity||TALON(tx,rx,rx,{2,5,4}).integrity)return false;
            auto wrong=rep;wrong.received.folded.x+=1;
            if(TALON(tx,rx,wrong,{2,5,4}).integrity)return false;
            if(TALON(tx,rx,rep,{2,6,4}).integrity)return false;
            STACK s{};
            if(!s.PUSH({1,2,10,30,4},{1,2,20,5,EVIDENCE::VERIFIED})||
               !s.PUSH({1,2,20,30,4},{1,2,25,8,EVIDENCE::VERIFIED}))return false;
            if(s.POP({1,2,20,5,6,EVIDENCE::VERIFIED},2).WITNESS!=EVIDENCE::REJECTED)return false;
            if(s.POP({1,2,25,8,9,EVIDENCE::VERIFIED},2).VALUE.active!=20||s.depth!=1)return false;
            if(s.POP({1,2,20,5,6,EVIDENCE::VERIFIED},2).VALUE.active!=10||s.depth)return false;
            R::BIT128 b{};return b.put(31,13)&&LADDERDI::BiDi(b)&&
                REDIRECT({5},{1,2,3,EVIDENCE::VERIFIED}).next.available==2&&
                !REDIRECT({2},{1,2,3,EVIDENCE::VERIFIED}).valid;
        }
        static_assert(FIXTURE());
        inline constexpr bool PHYSICAL_QUBIT=false, NATIVE_VERIFIED=false,
            INDEPENDENT_REPEATABILITY_VERIFIED=false;
    }


    namespace INDUSTRIAL_REVOLUTION::QBYTER {
        // STD-free adaptation of the documented MINZA/NINZA/PING 9x6 braid.
        // CCE/CCO/CCP exact applicable manufacturing clauses unresolved.
        inline constexpr U32 LANES=9,COLUMNS=6;
        struct FRAME { U8 data[LANES][COLUMNS]; U64 source,route,sequence; };
        struct MINZA { U64 source,route,sequence; EVIDENCE authorization; };
        struct NINZA { FRAME primary,mirror; };
        struct PING { U8 braid[LANES*COLUMNS]; };
        constexpr U32 lane(U32 c,U32 p) noexcept {
            const U32 s=(p+c)%LANES;return c%2?LANES-1-s:s;
        }
        constexpr bool SAME_FRAME(const FRAME& a,const FRAME& b) noexcept {
            if(a.source!=b.source||a.route!=b.route||a.sequence!=b.sequence)return false;
            for(U32 i=0;i<LANES;++i)for(U32 j=0;j<COLUMNS;++j)
                if(a.data[i][j]!=b.data[i][j])return false;
            return true;
        }
        constexpr PING TX(const FRAME& f) noexcept {
            PING p{};for(U32 c=0;c<COLUMNS;++c)for(U32 i=0;i<LANES;++i)
                p.braid[c*LANES+i]=f.data[lane(c,i)][c];
            return p;
        }
        constexpr FRAME RX(PING p,MINZA g) noexcept {
            FRAME f{{},g.source,g.route,g.sequence};
            for(U32 c=0;c<COLUMNS;++c)for(U32 i=0;i<LANES;++i)
                f.data[lane(c,i)][c]=p.braid[c*LANES+i];
            return f;
        }
        struct RECTIFIED { FRAME restored; bool mirror_match,ping_match,release; };
        constexpr RECTIFIED RECTIFY(const QBIT& q,MINZA g,const NINZA& n,PING observed) noexcept {
            RECTIFIED out{};
            if(!q.integrity||!q.original.source||!q.original.route||!q.original.sequence||
                g.authorization!=EVIDENCE::VERIFIED||g.source!=q.original.source||
                g.route!=q.original.route||g.sequence!=q.original.sequence||
                n.primary.source!=g.source||n.primary.route!=g.route||n.primary.sequence!=g.sequence)return out;
            out.restored=RX(observed,g);
            out.mirror_match=SAME_FRAME(n.primary,n.mirror);
            out.ping_match=SAME_FRAME(n.primary,out.restored);
            out.release=out.mirror_match&&out.ping_match;
            return out;
        }
        constexpr bool FIXTURE() noexcept {
            const QuByte tx{1,2,3,{1,4,3},{1,-2,3},1,2,4,5,{true,true,true,true}};
            const auto t=T::TX({tx.position,2,5},1,2,4);
            const auto q=TALON(tx,{1,2,3,{1,4,3},t,6},{1,2,3,{1,4,3},t,7},{2,5,4});
            FRAME f{{},1,2,5};
            for(U32 i=0;i<LANES;++i)for(U32 j=0;j<COLUMNS;++j)f.data[i][j]=U8(i*COLUMNS+j);
            const MINZA g{1,2,5,EVIDENCE::VERIFIED};
            NINZA n{f,f};auto p=TX(f);
            if(!RECTIFY(q,g,n,p).release)return false;
            for(U32 i=0;i<LANES*COLUMNS;++i){auto bad=p;bad.braid[i]^=1;
                if(RECTIFY(q,g,n,bad).release)return false;}
            n.mirror.data[0][0]^=1;
            return !RECTIFY(q,g,n,p).release&&!RECTIFY(q,{},NINZA{f,f},p).release;
        }
        static_assert(FIXTURE());
        inline constexpr bool MANUFACTURING_CERTIFIED=false, SPEED_VERIFIED=false;
        // Local logical subprocess contract, not a process launcher or cipher breaker.
    }


    namespace INDUSTRIAL_REVOLUTION::EXCURSION {
        // Classical transport model. No hardware, physical qubit or certification claim.
        namespace LAMBDAZE {
            enum class STAGE:U8 { THROW,CATCH,BOUNCE };
            struct WAVE { U64 source,route,sequence,wavelength_pm; STAGE stage; };
            constexpr RESULT<WAVE> BOUNCE(WAVE w) noexcept {
                if(!w.source||!w.route||!w.sequence||!w.wavelength_pm||w.stage!=STAGE::CATCH)
                    return {w,EVIDENCE::REJECTED};
                w.stage=STAGE::BOUNCE;return {w,EVIDENCE::VERIFIED};
            }
        }
        namespace ALMBDA {
            inline constexpr U32 N=9, CELLS=N*N;
            constexpr U32 TX(U32 t,U32 offset) noexcept {
                return t<N&&offset<N?(2*t+offset)%N:N;
            }
            constexpr U32 RX(U32 w,U32 offset) noexcept {
                return w<N&&offset<N?((w+N-offset)*5)%N:N;
            }
            constexpr bool RAINBOW() noexcept {
                bool hot=true;
                for(U32 o=0;o<N;++o)for(U32 t=0;t<N;++t)hot &= RX(TX(t,o),o)==t;
                return hot;
            }
            static_assert(RAINBOW());
            struct CHANNEL { U64 route,frequency_hz,rate_mbps,source,destination; EVIDENCE qualification; };
            constexpr bool BOND(CHANNEL a,CHANNEL b) noexcept {
                bool hot=true;
                hot &= a.route!=0&&a.route==b.route;
                hot &= a.source!=0&&a.destination!=0&&a.source!=a.destination;
                hot &= a.source==b.destination&&a.destination==b.source;
                hot &= a.frequency_hz!=0&&b.frequency_hz!=0&&a.frequency_hz!=b.frequency_hz;
                hot &= a.rate_mbps!=0&&a.rate_mbps==b.rate_mbps;
                hot &= a.qualification==EVIDENCE::VERIFIED&&b.qualification==EVIDENCE::VERIFIED;
                return hot;
            }
            // Candidate allocation only, not a throughput or hardware claim.
            inline constexpr U32 CWDM_SLOTS=18,E4R_CORES=2,E4R_WAVES=2,E44R_WAVES=8;
            inline constexpr U32 E44R_CHANNELS=E4R_CORES*E44R_WAVES;
            inline constexpr U32 E44R_NM[]{1471,1491,1511,1531,1551,1571,1591,1611};
            static_assert(E44R_CHANNELS==16&&CWDM_SLOTS-E44R_WAVES==10);
        }
        namespace DUTCH_FOLD {
            constexpr U32 COUNTER(U32 x) noexcept {return x<9?8-x:9;}
            constexpr bool CONTENTION(U32 x) noexcept {return x==4;}
            static_assert(COUNTER(COUNTER(0))==0&&COUNTER(4)==4&&COUNTER(9)==9);
        }
        namespace DIAGONAL_FOLD {
            struct POINT {U32 row,col;};
            constexpr bool VALID(POINT p) noexcept {return p.row<9&&p.col<9;}
            constexpr bool UP(POINT p) noexcept {return VALID(p)&&p.row+p.col==8;}
            constexpr bool DOWN(POINT p) noexcept {return VALID(p)&&p.row==p.col;}
            constexpr bool CROSS(POINT p) noexcept {return UP(p)&&DOWN(p);}
            static_assert(CROSS({4,4})&&!CROSS({3,4}));
        }
        namespace SPINDLE_FILAMENT_THREAD {
            struct FILAMENT { I64 up,down; EVIDENCE core,cladding,jacket; };
            constexpr bool BiDi(FILAMENT f) noexcept {
                return f.up>0&&f.up<=90&&f.down==-f.up;
            }
            static_assert(BiDi({45,-45,{},{},{}}));
        }
        namespace SOCK {
            enum class MODE:U8 { OPTICAL_DIFFUSER,ACOUSTIC_TRANSDUCER,ACOUSTIC_DIFFUSER,FILTER };
            struct BOUNDARY { MODE mode; EVIDENCE material,thermal,exposure; };
            constexpr bool MINZA(BOUNDARY b) noexcept {
                bool hot=true;
                hot &= U8(b.mode)<=U8(MODE::FILTER);
                hot &= b.material==EVIDENCE::VERIFIED;
                hot &= b.thermal==EVIDENCE::VERIFIED;
                hot &= b.exposure==EVIDENCE::VERIFIED;
                return hot;
            }
        }
        namespace P_TRAP {
            struct CHANNEL { EVIDENCE clear,barrier,balanced,authorized,ready; };
            constexpr bool MINZA(CHANNEL c) noexcept {
                bool hot=true;
                hot &= c.clear==EVIDENCE::VERIFIED;
                hot &= c.barrier==EVIDENCE::VERIFIED;
                hot &= c.balanced==EVIDENCE::VERIFIED;
                hot &= c.authorized==EVIDENCE::VERIFIED;
                hot &= c.ready==EVIDENCE::VERIFIED;
                return hot;
            }
        }
        namespace GUARDED {
            enum class ORIENTATION:U8 { HORIZONTAL,VERTICAL,BiDIAGONAL,COUNTER_BiDIAGONAL };
            enum class DISTRIBUTION:U8 { OMNI,SECTOR,DIRECTIONAL };
            struct Q { U64 source,route,sequence; ORIENTATION orientation; DISTRIBUTION distribution; };
            struct BOUNDARY { EVIDENCE core,cladding,jacket,filter,minza,ninza,regulatory; };
            constexpr bool MINZA(Q q,BOUNDARY b) noexcept {
                bool hot=true;
                hot &= q.source!=0&&q.route!=0&&q.sequence!=0;
                hot &= U8(q.orientation)<4&&U8(q.distribution)<3;
                hot &= b.core==EVIDENCE::VERIFIED&&b.cladding==EVIDENCE::VERIFIED;
                hot &= b.jacket==EVIDENCE::VERIFIED&&b.filter==EVIDENCE::VERIFIED;
                hot &= b.minza==EVIDENCE::VERIFIED&&b.ninza==EVIDENCE::VERIFIED;
                hot &= b.regulatory==EVIDENCE::VERIFIED;
                return hot;
            }
            inline constexpr U32 CONFIGURATIONS=9*9*4*3, CODE_ADDRESSES=9*9*9*9;
            static_assert(CONFIGURATIONS==972&&CODE_ADDRESSES==6561);
            namespace CRICKET {
                enum class SIGNAL:U8 { NOP,HOLD,FOLD,PING,DOUBLE_CRICKET,TRIPLE_CRICKET,TRIPPLE_cRICKET,STOP };
                enum class STATE:U8 { ACTIVE,SLEEP_PENDING,SLEEP,WAKE_PENDING };
                struct TRIPLE_CRICKET { static constexpr U8 P_HATCH=1; static constexpr STATE INTENT=STATE::SLEEP_PENDING; };
                struct TRIPPLE_cRICKET { static constexpr U8 P_HATCH=2; };
                struct SESSION { EVIDENCE authorization,boundary,ready; U32 budget; STATE state; };
                struct DECISION { SIGNAL signal; U32 remaining; STATE state; };
                constexpr DECISION NEXT(SESSION s,SIGNAL request) noexcept {
                    if(s.authorization!=EVIDENCE::VERIFIED||s.boundary!=EVIDENCE::VERIFIED)
                        return {SIGNAL::STOP,s.budget,s.state};
                    if(s.ready!=EVIDENCE::VERIFIED||U8(s.state)>3||U8(request)>7)
                        return {SIGNAL::HOLD,s.budget,s.state};
                    if(request==SIGNAL::TRIPLE_CRICKET&&s.state==STATE::ACTIVE)
                        return {request,s.budget,STATE::SLEEP_PENDING};
                    if(s.state!=STATE::ACTIVE&&request!=SIGNAL::STOP)
                        return {SIGNAL::HOLD,s.budget,s.state};
                    if(request==SIGNAL::DOUBLE_CRICKET||request==SIGNAL::TRIPPLE_cRICKET||
                       request==SIGNAL::FOLD||request==SIGNAL::PING)
                        return s.budget?DECISION{request,s.budget-1,s.state}:DECISION{SIGNAL::HOLD,0,s.state};
                    return {request,s.budget,s.state};
                }
                static_assert(TRIPLE_CRICKET::P_HATCH==1&&TRIPPLE_cRICKET::P_HATCH==2);
            }
            namespace SHIELDED {
                struct COPPER { EVIDENCE provenance,physical,shield,crosstalk,insertion,reflection,emsec,encryption,authentication; };
                constexpr bool MINZA(COPPER c) noexcept {
                    bool hot=true;
                    hot &= c.provenance==EVIDENCE::VERIFIED&&c.physical==EVIDENCE::VERIFIED;
                    hot &= c.shield==EVIDENCE::VERIFIED&&c.crosstalk==EVIDENCE::VERIFIED;
                    hot &= c.insertion==EVIDENCE::VERIFIED&&c.reflection==EVIDENCE::VERIFIED;
                    hot &= c.emsec==EVIDENCE::VERIFIED&&c.encryption==EVIDENCE::VERIFIED&&c.authentication==EVIDENCE::VERIFIED;
                    return hot;
                }
            }
            namespace DUTCH_TRIHORN {
                struct YIN {EVIDENCE exposure,leakage;};
                struct YANG {EVIDENCE encryption,integrity;};
                struct CORE {EVIDENCE identity,authorization;};
                struct Q {YIN yin;YANG yang;CORE core;};
                constexpr bool MINZA(Q q) noexcept {
                    bool hot=true;
                    hot &= q.yin.exposure==EVIDENCE::VERIFIED&&q.yin.leakage==EVIDENCE::VERIFIED;
                    hot &= q.yang.encryption==EVIDENCE::VERIFIED&&q.yang.integrity==EVIDENCE::VERIFIED;
                    hot &= q.core.identity==EVIDENCE::VERIFIED&&q.core.authorization==EVIDENCE::VERIFIED;
                    return hot;
                }
            }
            namespace INVARIANT {
                inline constexpr bool REQUIRE_EVIDENCE=true, REQUIRE_AUTHORIZATION=true,
                    PROTECT_INDEPENDENT_OF_FREQUENCY=true, PROTECT_INDEPENDENT_OF_COST=true;
            }
            namespace RF_BAND {
                struct RANGE {U32 low_ghz,high_ghz;};
                inline constexpr RANGE X{8,12},Q{33,50}; // conventional overlapping designations
            }
            namespace OPTICAL_BAND {
                struct RANGE {U32 low_nm,high_nm;};
                inline constexpr RANGE O{1260,1360},E{1360,1460},S{1460,1530},C{1530,1565},L{1565,1625},U{1625,1675};
            }
            namespace ACOUSTIC_BAND {inline constexpr U32 AUDIBLE_LOW_HZ=20,AUDIBLE_HIGH_HZ=20000;}
            namespace EXPOSURE {
                struct WITNESS {EVIDENCE detectable,readable,authorized;};
                constexpr bool ACCESS(WITNESS w) noexcept {
                    return w.authorized==EVIDENCE::VERIFIED;
                }
                static_assert(!ACCESS({EVIDENCE::VERIFIED,EVIDENCE::VERIFIED,EVIDENCE::UNKNOWN}));
            }
            constexpr bool FIXTURE() noexcept {
                constexpr auto V=EVIDENCE::VERIFIED;
                bool hot=true;
                hot &= !MINZA({},{});
                hot &= MINZA({1,2,3,ORIENTATION::BiDIAGONAL,DISTRIBUTION::SECTOR},{V,V,V,V,V,V,V});
                hot &= !SHIELDED::MINZA({});
                hot &= !DUTCH_TRIHORN::MINZA({});
                hot &= DUTCH_TRIHORN::MINZA({{V,V},{V,V},{V,V}});
                using namespace CRICKET;
                const SESSION s{V,V,V,1,STATE::ACTIVE};
                hot &= NEXT(s,SIGNAL::TRIPLE_CRICKET).state==STATE::SLEEP_PENDING;
                hot &= NEXT(s,SIGNAL::TRIPPLE_cRICKET).remaining==0;
                hot &= NEXT({V,V,V,0,STATE::ACTIVE},SIGNAL::TRIPPLE_cRICKET).signal==SIGNAL::HOLD;
                hot &= NEXT({},SIGNAL::TRIPPLE_cRICKET).signal==SIGNAL::STOP;
                return hot;
            }
            static_assert(FIXTURE());
        }
        // Three nested checkpoints, source revision and distinct receipt checks.
        namespace VOYAGE {
            namespace D=GLONASS::DETOUR;
            struct STACK {
                D::RECORD frames[3]{}; U32 depth{};
                constexpr bool PUSH(D::PLAN p,D::REQUEST r) noexcept {
                    if(depth>=3)return false;
                    if(depth){const auto& prev=frames[depth-1];
                        if(prev.state!=D::STATE::DETOUR||p.active!=prev.request.waypoint||
                           p.route!=prev.original.route||p.revision!=prev.original.revision||
                           p.destination!=prev.original.destination||p.cursor!=prev.original.cursor)return false;}
                    for(U32 i=0;i<depth;++i)if(frames[i].request.receipt==r.receipt)return false;
                    const auto f=D::INSERT(p,r);if(!f.valid)return false;
                    frames[depth++]=f;return true;
                }
                constexpr RESULT<D::PLAN> POP(D::RETURN_WITNESS w,U64 revision) noexcept {
                    if(!depth||depth>3)return {{},EVIDENCE::REJECTED};
                    for(U32 i=0;i<3;++i)if(w.receipt==frames[i].request.receipt||
                        w.receipt==frames[i].completion)return {{},EVIDENCE::REJECTED};
                    const auto f=D::RETURN(frames[depth-1],w);
                    const auto p=D::RESUME(f,revision);
                    if(p.WITNESS==EVIDENCE::VERIFIED){frames[depth-1]=f;--depth;}
                    return p;
                }
            };
            constexpr bool FIXTURE() noexcept {
                constexpr auto V=EVIDENCE::VERIFIED;
                STACK s{};
                if(!s.PUSH({1,2,10,30,4},{1,2,20,5,V})||
                   !s.PUSH({1,2,20,30,4},{1,2,25,8,V})||
                   !s.PUSH({1,2,25,30,4},{1,2,27,11,V}))return false;
                if(s.POP({1,2,20,5,6,V},2).WITNESS!=EVIDENCE::REJECTED)return false;
                if(s.POP({1,2,27,11,12,V},2).VALUE.active!=25)return false;
                if(s.POP({1,2,25,8,9,V},2).VALUE.active!=20)return false;
                const auto p=s.POP({1,2,20,5,6,V},2);
                return p.WITNESS==V&&p.VALUE.active==10&&p.VALUE.destination==30&&p.VALUE.cursor==4&&s.depth==0;
            }
            static_assert(FIXTURE());
        }
        // Unknown qualification remains UNKNOWN; true is the AND reduction identity only.
        inline constexpr QUALIFICATION PHYSICAL_STATUS=QUALIFICATION::EXPLORATORY;
        inline constexpr QUALIFICATION NATIVE_STATUS=QUALIFICATION::EXPLORATORY;
    }


    namespace ZERO_TRUST {
        // Project-local SWORD/SHIELD/SELF adaptation; not terminology from NIST.
        struct SWORD {
            bool REQUIRE_AUTHORIZATION=true;
            bool REQUIRE_PROPORTIONALITY=true;
        };
        struct SHIELD {
            bool PROTECT_BOUNDARIES=true;
            bool REQUIRE_VERIFICATION=true;
        };
        struct SELF {
            bool PRESERVE_IDENTITY=true;
            bool PRESERVE_AGENCY=true;
            bool PRESERVE_RIGHT_TO_REFUSE=true;
        };
        struct DUTCH_TRIHORN { SWORD yang{}; SHIELD yin{}; SELF core{}; };
        constexpr bool POLICY(const DUTCH_TRIHORN& p) noexcept {
            bool hot=true;
            hot &= p.yang.REQUIRE_AUTHORIZATION;
            hot &= p.yang.REQUIRE_PROPORTIONALITY;
            hot &= p.yin.PROTECT_BOUNDARIES;
            hot &= p.yin.REQUIRE_VERIFICATION;
            hot &= p.core.PRESERVE_IDENTITY;
            hot &= p.core.PRESERVE_AGENCY;
            hot &= p.core.PRESERVE_RIGHT_TO_REFUSE;
            return hot;
        }
        // Transaction-specific evidence; never inferred from location or capability.
        struct REQUEST { U64 subject,resource,operation,revision; };
        struct WITNESS { REQUEST scope; EVIDENCE identity,authorization,proportionality,boundary,verification; };
        constexpr bool MINZA(DUTCH_TRIHORN p,REQUEST r,WITNESS w) noexcept {
            bool hot=true;
            hot &= POLICY(p);
            hot &= r.subject!=0&&r.resource!=0&&r.operation!=0&&r.revision!=0;
            hot &= r.subject==w.scope.subject&&r.resource==w.scope.resource;
            hot &= r.operation==w.scope.operation&&r.revision==w.scope.revision;
            hot &= w.identity==EVIDENCE::VERIFIED;
            hot &= w.authorization==EVIDENCE::VERIFIED;
            hot &= w.proportionality==EVIDENCE::VERIFIED;
            hot &= w.boundary==EVIDENCE::VERIFIED;
            hot &= w.verification==EVIDENCE::VERIFIED;
            return hot;
        }
        constexpr bool FIXTURE() noexcept {
            constexpr auto V=EVIDENCE::VERIFIED;
            const REQUEST r{1,2,3,4};
            WITNESS w{r,V,V,V,V,V};
            bool hot=true;
            hot &= POLICY({});
            hot &= !MINZA({},r,{});
            hot &= MINZA({},r,w);
            hot &= !MINZA({}, {1,2,3,5},w);
            w.authorization=EVIDENCE::UNKNOWN;
            hot &= !MINZA({},r,w);
            DUTCH_TRIHORN p{};p.core.PRESERVE_RIGHT_TO_REFUSE=false;
            hot &= !POLICY(p);
            return hot;
        }
        static_assert(FIXTURE());
        // Evidence supplied by external enforcement; no authentication implementation claim.
    }

    // PRIVY: exact classical cardinality; no electrical or quantum actuation.
    namespace PRIVY {
        constexpr U64 CELLS(U32 n) noexcept {
            if(n<1||n>18)return 0;
            U64 q=1;for(U32 i=0;i<n;++i)q*=3;return q;
        }
        template<U32 N> struct TRINITY {
            static_assert(N>=1&&N<=18);
            static constexpr U64 TOTAL=CELLS(N), BRANCH=TOTAL/3;
            static constexpr U64 SWORD=BRANCH, SHIELD=BRANCH, SKALLYWAG=BRANCH;
            static_assert(SWORD+SHIELD+SKALLYWAG==TOTAL);
        };
        using TRINITY1=TRINITY<1>;
        using TRINITY2=TRINITY<2>;
        using TRINITY3=TRINITY<3>;
        using TRINITY4=TRINITY<4>;
        using TRINITY5=TRINITY<5>;
        using TRINITY6=TRINITY<6>;
        using TRINITY7=TRINITY<7>;
        using TRINITY8=TRINITY<8>;
        using TRINITY9=TRINITY<9>;
        using TRINITY10=TRINITY<10>;
        using TRINITY11=TRINITY<11>;
        using TRINITY12=TRINITY<12>;
        using TRINITY13=TRINITY<13>;
        using TRINITY14=TRINITY<14>;
        using TRINITY15=TRINITY<15>;
        using TRINITY16=TRINITY<16>;
        using TRINITY17=TRINITY<17>;
        using TRINITY18=TRINITY<18>;
        using ARCWAVEFORMSDONOTSTANDNEARTHESEUNSAFE=TRINITY17;
        using RAWELECTRICALCURRENTDONOTTOUCH=TRINITY18;
        struct UNION_JACK { U32 sword=1,shield=1,skallywag=1; };
        class ATOMIC_SELF {
            U32 level_;
        public:
            constexpr explicit ATOMIC_SELF(U32 n) noexcept:level_(n){}
            constexpr RESULT<UNION_JACK> SHROUD() const noexcept {
                return CELLS(level_)?RESULT<UNION_JACK>{{},EVIDENCE::VERIFIED}:
                    RESULT<UNION_JACK>{{0,0,0},EVIDENCE::REJECTED};
            }
        };
        // Language-level abstraction only, not cryptographic confidentiality.
        inline constexpr bool SIMULATION_ONLY=true;
    }
    namespace GLONASS::PRIVY_PIPELINE {
        struct FRAME { U64 route,revision,sequence; U32 level; };
        struct WITNESS {
            FRAME scope;
            EVIDENCE authorization,provenance,readiness;
        };
        constexpr bool MATCH(FRAME a,FRAME b) noexcept {
            return a.route==b.route&&a.revision==b.revision&&
                a.sequence==b.sequence&&a.level==b.level;
        }
        constexpr bool ADMIT(FRAME f,WITNESS w) noexcept {
            return f.route&&f.revision&&f.sequence&&f.level>=1&&f.level<=16&&
                MATCH(f,w.scope)&&w.authorization==EVIDENCE::VERIFIED&&
                w.provenance==EVIDENCE::VERIFIED&&w.readiness==EVIDENCE::VERIFIED;
        }
        // Candidate network pipeline admission, never hardware execution.
        constexpr SIGNAL DRIVER(FRAME f,WITNESS w) noexcept {
            if(f.level>=17||!PRIVY::CELLS(f.level))return SIGNAL::STOP;
            return ADMIT(f,w)?SIGNAL::ACK:SIGNAL::HOLD;
        }
        constexpr SIGNAL TONGUE(FRAME f,WITNESS w,
            const METAL_TONGUE::TX& tx,const METAL_TONGUE::RX& rx) noexcept {
            const auto gate=DRIVER(f,w);
            if(gate!=SIGNAL::ACK)return gate;
            return tx.SEQUENCE==f.sequence&&tx.SYMBOL!=U'\0'&&
                METAL_TONGUE::BiPi(tx,rx)?SIGNAL::ACK:SIGNAL::HOLD;
        }
        namespace SCIENCE_LAB {
            inline constexpr const char* LABELS[18]={
                "TRIAD","MOLECULAR","ATOMIC","NUCLEAR","NUCLEON","HADRONIC",
                "BARYONIC","PARTONIC","CHROMODYNAMIC","QUARKONIC","LEPTONIC",
                "GENERATIONAL","FERMIONIC","BOSONIC","QUANTUMFIELD","QUTRITSPACE",
                "ARCWAVEFORMSDONOTSTANDNEARTHESEUNSAFE","RAWELECTRICALCURRENTDONOTTOUCH"};
            struct SAMPLE { U32 level; U64 cells; const char* label; };
            constexpr RESULT<SAMPLE> MODEL(U32 n) noexcept {
                if(!PRIVY::CELLS(n))return {{},EVIDENCE::REJECTED};
                return {{n,PRIVY::CELLS(n),LABELS[n-1]},EVIDENCE::VERIFIED};
            }
            // VERIFIED means arithmetic only; physical equivalence remains unknown.
            inline constexpr EVIDENCE PHYSICAL_EQUIVALENCE=EVIDENCE::UNKNOWN;
        }
        constexpr bool FIXTURE() noexcept {
            constexpr auto V=EVIDENCE::VERIFIED;
            U64 q=1;
            for(U32 n=1;n<=18;++n){
                q*=3;
                const FRAME f{1,2,3,n};
                const WITNESS w{f,V,V,V};
                if(SCIENCE_LAB::MODEL(n).VALUE.cells!=q)return false;
                if(DRIVER(f,w)!=(n<=16?SIGNAL::ACK:SIGNAL::STOP))return false;
                if(DRIVER(f,{f,EVIDENCE::UNKNOWN,V,V})==SIGNAL::ACK)return false;
                const auto s=PRIVY::ATOMIC_SELF(n).SHROUD();
                if(s.WITNESS!=V||s.VALUE.sword!=1||s.VALUE.shield!=1||s.VALUE.skallywag!=1)return false;
            }
            const FRAME f{1,2,3,9};const WITNESS w{f,V,V,V};
            const METAL_TONGUE::TX tx{HEARTSTAR,3,V};
            const METAL_TONGUE::RX rx{HEARTSTAR,3,METAL_TONGUE::RESPONSE::VALID,V};
            return TONGUE(f,w,tx,rx)==SIGNAL::ACK&&
                TONGUE({1,3,3,9},w,tx,rx)==SIGNAL::HOLD&&
                TONGUE(f,w,tx,{HEARTSTAR,4,METAL_TONGUE::RESPONSE::VALID,V})==SIGNAL::HOLD&&
                DRIVER({}, {})==SIGNAL::STOP&&SCIENCE_LAB::MODEL(19).WITNESS==EVIDENCE::REJECTED;
        }
        static_assert(FIXTURE());
    }

    constexpr bool QUALIFY_MODEL() noexcept {

        bool HOT = true;

        HOT &= LIFE;
        HOT &= INTEGRITY;
        HOT &= PRECISION;

        HOT &= HEARTSTAR == U'\u2605';

        HOT &= BOOLEANSTAR::MAGIC_COMB(31) == 0;

        HOT &= DREAMS::SPACE == 2949120;

        HOT &= RIBOSOME::DIMENSIONS == 99;

        HOT &= DECA_LANE::COUNT == 10;

        HOT &= PENTAGON5::SPACE == 243;

        HOT &= CODEWORD_ATLAS::SPACE == 625;

        HOT &= CODEWORD_ATLAS::LAZY_PRIMES == 113;

        HOT &= DATCOM::NETWORK_WIDTH == 32;
        HOT &= DATCOM::DATUM_WIDTH == 64;

        HOT &= PURE_Q::XAND(PURE_Q::PURE);

        HOT &= CODEWORD_ATLAS::BiPi(
            624,
            CODEWORD_ATLAS::TX(624).VALUE
        );

        return HOT;
    }

    static_assert(QUALIFY_MODEL());

    inline constexpr QUALIFICATION STATUS =
        QUALIFICATION::EXPLORATORY;

}

// SPDX-License-Identifier: 0BSD (additive TXRING codec)
// Application wire representation only: not a physical NIC driver or speed measurement.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::TXRING {
    enum class PATH : U8 { INVALID, ULTRAFASTPATH, FASTPATH, SLOWPATH };
    constexpr PATH CLASSIFY(U32 bytes) noexcept {
        return !bytes?PATH::INVALID:bytes<=2?PATH::ULTRAFASTPATH:
            bytes<=4?PATH::FASTPATH:PATH::SLOWPATH;
    }
    // Width reduction relative to the existing DATCOM 32-bit network word.
    constexpr U32 FOLD_FACTOR(PATH p) noexcept {
        return p==PATH::ULTRAFASTPATH?2:p==PATH::FASTPATH?1:0;
    }
    inline constexpr EVIDENCE SPEED_MEASUREMENT=EVIDENCE::UNKNOWN;
    template<U32 N> class BOOLEAN final {
        static_assert(N>=1&&N<=5);
    public:
        static constexpr U16 TRUTH=U16((1u<<N)-1u);
    private:
        U16 bits=TRUTH;
    public:
        constexpr BOOLEAN() noexcept=default;
        constexpr explicit operator bool() const noexcept {return bits==TRUTH;}
        constexpr U16 PACK() const noexcept {return bits;}
    };
    using SUPREMELYBOOLEANI=BOOLEAN<1>;
    using DOUBLEBOOLEANINGFLUFFI=BOOLEAN<2>;
    using BOOBOOBLING=BOOLEAN<3>;
    using BOOLINGBALLING=BOOLEAN<4>;
    using BINGBANGBOOMCRAWL=BOOLEAN<5>;
    class PURE_TRUTH final {
    public:
        static constexpr U16 TRUTH=U16(
            (U32(SUPREMELYBOOLEANI::TRUTH)<<14)|
            (U32(DOUBLEBOOLEANINGFLUFFI::TRUTH)<<12)|
            (U32(BOOBOOBLING::TRUTH)<<9)|
            (U32(BOOLINGBALLING::TRUTH)<<5)|BINGBANGBOOMCRAWL::TRUTH);
        constexpr PURE_TRUTH() noexcept=default;
        constexpr U16 PACK() const noexcept {return TRUTH;}
    };
    // Bit 15 is reserved zero in canonical PURE_TRUTH, not in rotated wire order.
    constexpr U16 ROT8(U16 x) noexcept {return U16((U32(x)<<8)|(U32(x)>>8));}
    constexpr U32 ROT16(U32 x) noexcept {return (x<<16)|(x>>16);}
    struct WIRE16 {U8 bytes[2]{};};
    struct WIRE32 {U8 bytes[4]{};};
    static_assert(sizeof(WIRE16)==2&&sizeof(WIRE32)==4);
    // Fixed schema and width must be agreed out of band; TCP is a byte stream.
    constexpr WIRE16 TX16(U16 x) noexcept {
        U16 y=ROT8(x);return {{U8(y>>8),U8(y)}};
    }
    constexpr U16 RX16(WIRE16 w) noexcept {
        return ROT8(U16((U32(w.bytes[0])<<8)|w.bytes[1]));
    }
    constexpr WIRE32 TX32(U32 x) noexcept {
        U32 y=ROT16(x);return {{U8(y>>24),U8(y>>16),U8(y>>8),U8(y)}};
    }
    constexpr U32 RX32(WIRE32 w) noexcept {
        return ROT16((U32(w.bytes[0])<<24)|(U32(w.bytes[1])<<16)|
            (U32(w.bytes[2])<<8)|w.bytes[3]);
    }
    constexpr RESULT<U16> RX_TRUTH(WIRE16 w) noexcept {
        U16 v=RX16(w);
        return v<=0x7FFF?RESULT<U16>{v,EVIDENCE::VERIFIED}:
            RESULT<U16>{0,EVIDENCE::REJECTED};
    }
    // Existing CODEWORD_ATLAS identifiers (0..624) are losslessly indexed.
    // No modification to five-amplitude coordinates or payload/lazy classification.
    constexpr RESULT<WIRE16> TX_ATLAS(U32 id) noexcept {
        return id<CODEWORD_ATLAS::SPACE?
            RESULT<WIRE16>{TX16(U16(id)),EVIDENCE::VERIFIED}:
            RESULT<WIRE16>{{},EVIDENCE::REJECTED};
    }
    constexpr RESULT<U32> RX_ATLAS(WIRE16 w) noexcept {
        U32 id=RX16(w);
        return id<CODEWORD_ATLAS::SPACE?RESULT<U32>{id,EVIDENCE::VERIFIED}:
            RESULT<U32>{0,EVIDENCE::REJECTED};
    }
    constexpr RESULT<WIRE16> TX_SYMBOL(NERDbird::SYMBOLS s) noexcept {
        auto id=NERDbird::RX(s);
        return id.WITNESS==EVIDENCE::VERIFIED?
            RESULT<WIRE16>{TX16(U16(id.VALUE)),EVIDENCE::VERIFIED}:
            RESULT<WIRE16>{{},EVIDENCE::REJECTED};
    }
    constexpr RESULT<NERDbird::SYMBOLS> RX_SYMBOL(WIRE16 w) noexcept {
        U16 id=RX16(w);
        if(id>=7)return {{},EVIDENCE::REJECTED};
        return NERDbird::TX(static_cast<NERDbird::OP>(id));
    }
    // Three-byte payloads use a zero high octet before rotation.
    // The original length is supplied by the framing schema.
    constexpr RESULT<WIRE32> TX_FAST(U32 v,U32 bytes) noexcept {
        if((bytes!=3&&bytes!=4)||(bytes==3&&v>0xFFFFFFu))
            return {{},EVIDENCE::REJECTED};
        return {TX32(v),EVIDENCE::VERIFIED};
    }
    constexpr RESULT<U32> RX_FAST(WIRE32 w,U32 bytes) noexcept {
        U32 v=RX32(w);
        if((bytes!=3&&bytes!=4)||(bytes==3&&v>0xFFFFFFu))
            return {0,EVIDENCE::REJECTED};
        return {v,EVIDENCE::VERIFIED};
    }
    static_assert(SUPREMELYBOOLEANI::TRUTH==0b1);
    static_assert(DOUBLEBOOLEANINGFLUFFI::TRUTH==0b11);
    static_assert(BOOBOOBLING::TRUTH==0b111);
    static_assert(BOOLINGBALLING::TRUTH==0b1111);
    static_assert(BINGBANGBOOMCRAWL::TRUTH==0b11111);
    static_assert(PURE_TRUTH{}.PACK()==32767);
    static_assert(RX_TRUTH(TX16(32767)).VALUE==32767);
    static_assert(RX_TRUTH(TX16(32768)).WITNESS==EVIDENCE::REJECTED);
    static_assert(ROT8(ROT8(0x7FFF))==0x7FFF);
    static_assert(ROT16(ROT16(0x12345678u))==0x12345678u);
    static_assert(CLASSIFY(0)==PATH::INVALID&&CLASSIFY(3)==PATH::FASTPATH&&
        CLASSIFY(5)==PATH::SLOWPATH);
    static_assert(DATCOM::NETWORK_WIDTH==32&&FOLD_FACTOR(PATH::ULTRAFASTPATH)==2&&
        FOLD_FACTOR(PATH::FASTPATH)==1);
    constexpr bool ATLAS_FIXTURE() noexcept {
        bool hot=true;
        for(U32 i=0;i<CODEWORD_ATLAS::SPACE;++i){
            auto tx=TX_ATLAS(i);auto rx=RX_ATLAS(tx.VALUE);
            hot &= tx.WITNESS==EVIDENCE::VERIFIED&&rx.WITNESS==EVIDENCE::VERIFIED&&
                rx.VALUE==i&&CODEWORD_ATLAS::BiPi(i,CODEWORD_ATLAS::TX(rx.VALUE).VALUE);
        }
        for(U8 i=0;i<7;++i){
            auto original=NERDbird::TX(static_cast<NERDbird::OP>(i));
            auto tx=TX_SYMBOL(original.VALUE);auto rx=RX_SYMBOL(tx.VALUE);
            hot &= tx.WITNESS==EVIDENCE::VERIFIED&&rx.WITNESS==EVIDENCE::VERIFIED&&
                rx.VALUE.first==original.VALUE.first&&rx.VALUE.second==original.VALUE.second;
        }
        hot &= RX_ATLAS(TX16(625)).WITNESS==EVIDENCE::REJECTED;
        hot &= RX_SYMBOL(TX16(7)).WITNESS==EVIDENCE::REJECTED;
        hot &= RX_FAST(TX_FAST(0xABCDEF,3).VALUE,3).VALUE==0xABCDEF;
        hot &= RX_FAST(TX32(0x1000000),3).WITNESS==EVIDENCE::REJECTED;
        return hot;
    }
    static_assert(ATLAS_FIXTURE());
    // VERIFIED here is codec-domain validity only, not authentication, delivery,
    // durable acknowledgement, independent review, or measured acceleration.
}

// SPDX-License-Identifier: 0BSD
// COREAO: concurrent transport capacity contract, not measured real-time service.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::COREAO {
    template<U32 Y,U32 I=1> struct RECURSIVE_FOR final {
        static_assert(Y>=1&&Y<=0x7FFFFFFFu&&I>=1&&I<=Y);
        static constexpr U32 YIN=Y,YING=I,YANG=Y-I;
        static constexpr U32 GANG01=I,GANG02=I;
        static constexpr U32 WORK=GANG01+GANG02,MAXIMUM=Y+Y;
        static constexpr bool INTEGRITY=YING+YANG==YIN;
        static_assert(INTEGRITY);
        using NEXT=RECURSIVE_FOR<Y,(I<Y?I+1:Y)>;
        using PREVIOUS=RECURSIVE_FOR<Y,(I>1?I-1:1)>;
    };
    using FASTPATH=RECURSIVE_FOR<12,12>;
    using ULTRAFASTPATH=RECURSIVE_FOR<16,16>;
    static_assert(FASTPATH::NEXT::WORK==24);
    static_assert(ULTRAFASTPATH::NEXT::WORK==32);
    static_assert(RECURSIVE_FOR<12>::PREVIOUS::WORK==2);
    static_assert(ULTRAFASTPATH::PREVIOUS::WORK==30);

    namespace TCPIP {
        enum class TRANSPORT : U8 { UDP, TCP };
        struct FAST final {
            static constexpr U32 SOCKETS=FASTPATH::NEXT::WORK;
            static constexpr U32 PAYLOAD_BYTES=sizeof(TXRING::WIRE32);
            static constexpr TRANSPORT PROTOCOL=TRANSPORT::UDP;
            static constexpr bool NONBLOCKING=true,REALTIME_REQUESTED=true;
        };
        struct ULTRA final {
            static constexpr U32 SOCKETS=ULTRAFASTPATH::NEXT::WORK;
            static constexpr U32 PAYLOAD_BYTES=sizeof(TXRING::WIRE16);
            static constexpr TRANSPORT PROTOCOL=TRANSPORT::TCP;
            static constexpr bool NONBLOCKING=true,NODELAY=true,KEEPALIVE=true;
            static constexpr bool RELIABILITY=true,ORDERING=true,INTEGRITY=true;
            static constexpr bool REALTIME_REQUESTED=true;
            // One complete application message in flight; not one TCP window byte.
            static constexpr U32 MESSAGE_WINDOW=1;
        };
        inline constexpr bool CONCURRENT_REQUESTED=true;
        inline constexpr U32 SOCKETS=FAST::SOCKETS+ULTRA::SOCKETS;
        // Disjoint logical slots, independent of OS socket handle values.
        constexpr bool ADMIT(TRANSPORT p,U32 slot) noexcept {
            return p==TRANSPORT::UDP?slot<FAST::SOCKETS:
                p==TRANSPORT::TCP?slot>=FAST::SOCKETS&&slot<SOCKETS:false;
        }
        static_assert(SOCKETS==56&&CONCURRENT_REQUESTED);
        static_assert(FAST::PAYLOAD_BYTES==4&&ULTRA::PAYLOAD_BYTES==2);
        static_assert(ULTRA::MESSAGE_WINDOW==1);
        static_assert(ADMIT(TRANSPORT::UDP,0)&&ADMIT(TRANSPORT::UDP,23));
        static_assert(!ADMIT(TRANSPORT::UDP,24)&&!ADMIT(TRANSPORT::TCP,23));
        static_assert(ADMIT(TRANSPORT::TCP,24)&&ADMIT(TRANSPORT::TCP,55));
        static_assert(!ADMIT(TRANSPORT::TCP,56));
        // Runtime adapter must establish each socket, check options and errors,
        // frame TCP partial reads/writes, and maintain separate TX/RX ownership.
        // UDP datagrams retain boundaries; TCP is a reliable ordered byte stream.
        // No claim of OS option application, actual sockets, deadlines or acceleration.
        inline constexpr EVIDENCE NATIVE_SOCKET_EVIDENCE=EVIDENCE::UNKNOWN;
        inline constexpr EVIDENCE REALTIME_EVIDENCE=EVIDENCE::UNKNOWN;
    }
}

// SPDX-License-Identifier: 0BSD
// SNAPSETHIKE: explicit positive -> sign-tagged -> negative magnitude.
// The SET tag is an intermediate sign/magnitude representation, not a
// two's-complement numerical value. HIKE emits signed two's-complement.
// A separately negotiated schema is mandatory; legacy RX_TRUTH is unchanged.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::TXRING::SNAPSETHIKE {
    using S16=signed short;
    static_assert(sizeof(S16)==2&&S16(-32768)<0);
    template<U32 N> struct PLAY final {
        static_assert(N>=1&&N<=15);
        static constexpr U16 MASK=U16((1u<<N)-1u);
        static constexpr U16 SIGN=U16(1u<<N);
        static constexpr U16 SNAP=MASK;
        static constexpr U16 SET=U16(SIGN|SNAP);
        static constexpr S16 HIKE=S16(-int(SET&MASK));
        static_assert((SET&SIGN)==SIGN&&(SET&MASK)==SNAP);
        static_assert(-int(HIKE)==SNAP);
    };
    using P1=PLAY<1>;using P2=PLAY<2>;using P3=PLAY<3>;
    using P4=PLAY<4>;using P5=PLAY<5>;using P15=PLAY<15>;
    static_assert(P1::SNAP==SUPREMELYBOOLEANI::TRUTH&&P1::SET==0b11&&P1::HIKE==-0b1);
    static_assert(P2::SNAP==DOUBLEBOOLEANINGFLUFFI::TRUTH&&P2::SET==0b111&&P2::HIKE==-0b11);
    static_assert(P3::SNAP==BOOBOOBLING::TRUTH&&P3::SET==0b1111&&P3::HIKE==-0b111);
    static_assert(P4::SNAP==BOOLINGBALLING::TRUTH&&P4::SET==0b11111&&P4::HIKE==-0b1111);
    static_assert(P5::SNAP==BINGBANGBOOMCRAWL::TRUTH&&P5::SET==0b111111&&P5::HIKE==-0b11111);
    static_assert(P15::SNAP==PURE_TRUTH::TRUTH&&P15::SET==0xFFFF&&P15::HIKE==-32767);
    // Runtime variable truth masks use the same reversible transform.
    // Zero has one canonical representation; -32768 is outside this schema.
    constexpr RESULT<S16> HIKE(U16 snap) noexcept {
        if(snap>P15::MASK)return {0,EVIDENCE::REJECTED};
        return {S16(-int(snap)),EVIDENCE::VERIFIED};
    }
    constexpr RESULT<U16> UNSNAP(S16 hike) noexcept {
        if(hike>0||hike==-32768)return {0,EVIDENCE::REJECTED};
        return {U16(-int(hike)),EVIDENCE::VERIFIED};
    }
    constexpr RESULT<WIRE16> TX(U16 snap) noexcept {
        const auto h=HIKE(snap);
        if(h.WITNESS!=EVIDENCE::VERIFIED)return {{},EVIDENCE::REJECTED};
        return {TX16(U16(h.VALUE)),EVIDENCE::VERIFIED};
    }
    constexpr RESULT<U16> RX(WIRE16 wire) noexcept {
        const U16 raw=RX16(wire);
        const int signed_value=raw<=0x7FFF?int(raw):int(raw)-65536;
        return UNSNAP(S16(signed_value));
    }
    // FASTPATH carries the identical signed value sign-extended to 32 bits.
    constexpr RESULT<WIRE32> TX_FAST(U16 snap) noexcept {
        const auto h=HIKE(snap);
        if(h.WITNESS!=EVIDENCE::VERIFIED)return {{},EVIDENCE::REJECTED};
        return {TX32(U32(int(h.VALUE))),EVIDENCE::VERIFIED};
    }
    constexpr RESULT<U16> RX_FAST(WIRE32 wire) noexcept {
        const U32 raw=RX32(wire);
        if(raw==0)return {0,EVIDENCE::VERIFIED};
        if(raw<0xFFFF8001u)return {0,EVIDENCE::REJECTED};
        return {U16(0u-raw),EVIDENCE::VERIFIED};
    }
    static_assert(RX16(TX(P15::SNAP).VALUE)==0x8001);
    static_assert(RX(TX(P15::SNAP).VALUE).VALUE==P15::SNAP);
    static_assert(RX_FAST(TX_FAST(P15::SNAP).VALUE).VALUE==P15::SNAP);
    static_assert(RX(TX16(0x8000)).WITNESS==EVIDENCE::REJECTED);
    static_assert(RX(TX16(1)).WITNESS==EVIDENCE::REJECTED);
    static_assert(RX_FAST(TX32(0xFFFF8000u)).WITNESS==EVIDENCE::REJECTED);
    static_assert(TX(0x8000).WITNESS==EVIDENCE::REJECTED);
    static_assert(RX(TX(0).VALUE).WITNESS==EVIDENCE::VERIFIED);
    static_assert(RX_FAST(TX_FAST(0).VALUE).VALUE==0);
    // No socket I/O, parity authentication, or performance claim.
}

// SPDX-License-Identifier: 0BSD
// STRANGERTHANQUARTERJACK: six-stage vocabulary and executable SNAPSETHIKE adapters.
// Physics labels are computational analogies, not physical measurements.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::TXRING::STRANGERTHANQUARTERJACK {
    namespace S=SNAPSETHIKE;
    enum class PHASE : U8 { THROW=1, BOUNCE, CATCH, JERK, ROLL, FOLD };
    inline constexpr PHASE SNAP=PHASE::THROW, SET=PHASE::BOUNCE,
        HIKE=PHASE::CATCH, TX=PHASE::JERK, RX=PHASE::ROLL, UNSNAP=PHASE::FOLD;
    template<U32 N> struct PLAY final {
        static constexpr U16 THROW=S::PLAY<N>::SNAP;
        static constexpr U16 BOUNCE=S::PLAY<N>::SET;
        static constexpr S::S16 CATCH=S::PLAY<N>::HIKE;
    };
    constexpr RESULT<U16> THROW(U16 truth) noexcept {
        return truth<=S::P15::MASK?RESULT<U16>{truth,EVIDENCE::VERIFIED}:
            RESULT<U16>{0,EVIDENCE::REJECTED};
    }
    constexpr RESULT<U16> BOUNCE(RESULT<U16> snap) noexcept {
        if(snap.WITNESS!=EVIDENCE::VERIFIED||snap.VALUE>S::P15::MASK)
            return {0,EVIDENCE::REJECTED};
        return {U16(S::P15::SIGN|snap.VALUE),EVIDENCE::VERIFIED};
    }
    constexpr RESULT<S::S16> CATCH(RESULT<U16> tagged) noexcept {
        if(tagged.WITNESS!=EVIDENCE::VERIFIED||!(tagged.VALUE&S::P15::SIGN))
            return {0,EVIDENCE::REJECTED};
        return S::HIKE(U16(tagged.VALUE&S::P15::MASK));
    }
    constexpr RESULT<WIRE16> JERK(RESULT<S::S16> caught) noexcept {
        if(caught.WITNESS!=EVIDENCE::VERIFIED||caught.VALUE>0||caught.VALUE==-32768)
            return {{},EVIDENCE::REJECTED};
        return {TX16(U16(caught.VALUE)),EVIDENCE::VERIFIED};
    }
    constexpr RESULT<WIRE32> JERK_FAST(RESULT<S::S16> caught) noexcept {
        if(caught.WITNESS!=EVIDENCE::VERIFIED||caught.VALUE>0||caught.VALUE==-32768)
            return {{},EVIDENCE::REJECTED};
        return {TX32(U32(int(caught.VALUE))),EVIDENCE::VERIFIED};
    }
    constexpr RESULT<S::S16> ROLL(RESULT<WIRE16> wire) noexcept {
        if(wire.WITNESS!=EVIDENCE::VERIFIED)return {0,EVIDENCE::REJECTED};
        const U16 raw=RX16(wire.VALUE);
        if(raw!=0&&raw<0x8001)return {0,EVIDENCE::REJECTED};
        return {S::S16(raw?int(raw)-65536:0),EVIDENCE::VERIFIED};
    }
    constexpr RESULT<S::S16> ROLL(RESULT<WIRE32> wire) noexcept {
        if(wire.WITNESS!=EVIDENCE::VERIFIED)return {0,EVIDENCE::REJECTED};
        const U32 raw=RX32(wire.VALUE);
        if(raw!=0&&raw<0xFFFF8001u)return {0,EVIDENCE::REJECTED};
        return {S::S16(-int(0u-raw)),EVIDENCE::VERIFIED};
    }
    constexpr RESULT<U16> FOLD(RESULT<S::S16> rolled) noexcept {
        if(rolled.WITNESS!=EVIDENCE::VERIFIED)return {0,EVIDENCE::REJECTED};
        return S::UNSNAP(rolled.VALUE);
    }
    constexpr RESULT<WIRE16> SEND(U16 truth) noexcept {
        return JERK(CATCH(BOUNCE(THROW(truth))));
    }
    constexpr RESULT<WIRE32> SEND_FAST(U16 truth) noexcept {
        return JERK_FAST(CATCH(BOUNCE(THROW(truth))));
    }
    constexpr RESULT<U16> RECEIVE(RESULT<WIRE16> wire) noexcept {return FOLD(ROLL(wire));}
    constexpr RESULT<U16> RECEIVE(RESULT<WIRE32> wire) noexcept {return FOLD(ROLL(wire));}
    static_assert(PLAY<15>::THROW==32767&&PLAY<15>::BOUNCE==0xFFFF&&PLAY<15>::CATCH==-32767);
    constexpr bool FIXTURE(U16 truth) noexcept {
        const auto a=SEND(truth);const auto b=SEND_FAST(truth);
        const auto ar=RECEIVE(a);const auto br=RECEIVE(b);
        return a.WITNESS==EVIDENCE::VERIFIED&&b.WITNESS==EVIDENCE::VERIFIED&&
            ar.WITNESS==EVIDENCE::VERIFIED&&br.WITNESS==EVIDENCE::VERIFIED&&
            ar.VALUE==truth&&br.VALUE==truth&&RX16(a.VALUE)==RX16(S::TX(truth).VALUE)&&
            RX32(b.VALUE)==RX32(S::TX_FAST(truth).VALUE);
    }
    static_assert(FIXTURE(0)&&FIXTURE(1)&&FIXTURE(3)&&FIXTURE(7)&&FIXTURE(15)&&
        FIXTURE(31)&&FIXTURE(0x1234)&&FIXTURE(32767));
    static_assert(RECEIVE(SEND(32768)).WITNESS==EVIDENCE::REJECTED);
    static_assert(RECEIVE(SEND_FAST(32768)).WITNESS==EVIDENCE::REJECTED);
    static_assert(RECEIVE(RESULT<WIRE16>{TX16(0x8000),EVIDENCE::VERIFIED}).WITNESS==EVIDENCE::REJECTED);
    static_assert(RECEIVE(RESULT<WIRE32>{TX32(1),EVIDENCE::VERIFIED}).WITNESS==EVIDENCE::REJECTED);
    // Witness denotes local codec validity only. Transport acknowledgement,
    // independent parity, physical acceleration and native tests remain unqualified.
}

// SPDX-License-Identifier: 0BSD
// MODEL: bounded symbolic session; no physical-layer or timing claim.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::MODEL {
    namespace W=TXRING;
    namespace J=W::STRANGERTHANQUARTERJACK;
    inline constexpr U32 ATLAS_LIMIT=22, THROW_COUNT=6, CATCH_COUNT=9;
    enum class ROUTE:U8 { DWDM,CWDM,WIFI,XM,XRAY,ZULU,FOXTROT };
    enum class CUSTODY:U8 { GUARDED,UNGUARDED,RECAPTURED,REJECTED };
    struct XYZ final { U32 X=0,Y=0,Z=0; };
    constexpr XYZ STACKUP(U32 phase) noexcept {
        XYZ p;
        p.X=phase==1||phase==4?0:phase==3||phase==5?1:2;
        p.Y=0; p.Z=phase<=3?1:0; return p;
    }
    constexpr bool COVERAGE(U32 a,U32 b) noexcept {
        if(a<1||a>3||b<4||b>6)return false;
        const auto x=STACKUP(a),y=STACKUP(b);
        return x.X==y.X&&x.Y==y.Y&&x.Z==y.Z+1;
    }
    static_assert(COVERAGE(1,4)&&COVERAGE(3,5)&&COVERAGE(2,6)&&!COVERAGE(1,5));
    // Preserve source exactly, including unresolved outer bracket.
    inline constexpr char PRACTUM[]="XAND-XOR-XAND-XONLY[XANDXAND]-XEITHER[XANDXORXAND]-XANY[XNULL[NULLANDNULL]XONLYXEITHER";
    enum class OPCODE:U8 { XAND=1,XOR=2,XONLY=3,XEITHER=4,XANY=5,XNULL=6,
        NULLANDNULL=7,XANDXAND=8,XANDXORXAND=9,NOP=10,OPEN=11,CLOSE=12 };
    inline constexpr U64 OPCODE_HEAD=0x1213B8C4B9C5B6B7ULL;
    inline constexpr U32 OPCODE_TAIL=0xC34, OPCODE_COUNT=19;
    constexpr OPCODE DECODE(U32 index) noexcept {
        return index<16?static_cast<OPCODE>((OPCODE_HEAD>>((15-index)*4))&15):
            index<19?static_cast<OPCODE>((OPCODE_TAIL>>((18-index)*4))&15):
            static_cast<OPCODE>(0);
    }
    constexpr RESULT<U32> EXECUTE(OPCODE op,U32 q,U32 a) noexcept {
        if(q>0x7FFF||a>0x7FFF)return {0,EVIDENCE::REJECTED};
        switch(op){
        case OPCODE::XOR:return {BOOLEANSTAR::XOR(q,a),EVIDENCE::VERIFIED};
        case OPCODE::XAND:return {BOOLEANSTAR::XOR(BOOLEANSTAR::XOR(q,a),0x7FFF),EVIDENCE::VERIFIED};
        case OPCODE::NOP:return {BOOLEANSTAR::NOP(q),EVIDENCE::VERIFIED};
        default:return {0,EVIDENCE::UNKNOWN};
        }
    }
    inline constexpr EVIDENCE PRACTUM_EVIDENCE=EVIDENCE::UNKNOWN;
    // Independent symbolic atlas permutation: complement four base-5 digits.
    // This is a reference permutation, not an implementation of unresolved practum.
    constexpr RESULT<U32> ATLAS22(U32 id,U32 depth) noexcept {
        if(id>=CODEWORD_ATLAS::SPACE||depth>ATLAS_LIMIT)return {0,EVIDENCE::REJECTED};
        const auto q=CODEWORD_ATLAS::TX(id);
        if(q.WITNESS!=EVIDENCE::VERIFIED)return {0,EVIDENCE::REJECTED};
        const auto r=CODEWORD_ATLAS::RX(q.VALUE);
        if(r.WITNESS!=EVIDENCE::VERIFIED||r.VALUE!=id)return {0,EVIDENCE::REJECTED};
        return {depth%2?CODEWORD_ATLAS::SPACE-1-id:id,EVIDENCE::VERIFIED};
    }
    class GUARDED final {
        U32 q=0;
        U64 sequence=0;
        ROUTE route=ROUTE::DWDM;
        EVIDENCE witness=EVIDENCE::UNKNOWN;
    public:
        constexpr GUARDED() noexcept=default;
        constexpr GUARDED(U32 id,U64 seq,ROUTE r,EVIDENCE auth) noexcept:
            q(id),sequence(seq),route(r),witness(auth==EVIDENCE::VERIFIED&&id<CODEWORD_ATLAS::SPACE&&
            U32(r)<=U32(ROUTE::FOXTROT)?EVIDENCE::VERIFIED:EVIDENCE::REJECTED){}
        constexpr U32 Q() const noexcept{return q;}
        constexpr U64 SEQUENCE() const noexcept{return sequence;}
        constexpr ROUTE PATH() const noexcept{return route;}
        constexpr EVIDENCE WITNESS() const noexcept{return witness;}
    };
    // Reference codec only: unresolved PENTAPOLYGRAM is never admitted.
    constexpr RESULT<W::WIRE16> UNGUARDED_REFERENCE(const GUARDED& g,U32 depth) noexcept {
        if(g.WITNESS()!=EVIDENCE::VERIFIED)return {{},EVIDENCE::REJECTED};
        const auto a=ATLAS22(g.Q(),depth);
        if(a.WITNESS!=EVIDENCE::VERIFIED)return {{},EVIDENCE::REJECTED};
        return J::SEND(U16(a.VALUE));
    }
    constexpr RESULT<W::WIRE32> UNGUARDED_REFERENCE_FAST(const GUARDED& g,U32 depth) noexcept {
        if(g.WITNESS()!=EVIDENCE::VERIFIED)return {{},EVIDENCE::REJECTED};
        const auto a=ATLAS22(g.Q(),depth);
        if(a.WITNESS!=EVIDENCE::VERIFIED)return {{},EVIDENCE::REJECTED};
        return J::SEND_FAST(U16(a.VALUE));
    }
    template<class WIRE> constexpr EVIDENCE RECAPTURE(const GUARDED& g,RESULT<WIRE> wire,
        U32 depth,U64 sequence,ROUTE route) noexcept {
        if(g.WITNESS()!=EVIDENCE::VERIFIED||g.SEQUENCE()!=sequence||g.PATH()!=route)
            return EVIDENCE::REJECTED;
        const auto r=J::RECEIVE(wire);
        if(r.WITNESS!=EVIDENCE::VERIFIED)return EVIDENCE::REJECTED;
        const auto a=ATLAS22(r.VALUE,depth);
        return a.WITNESS==EVIDENCE::VERIFIED&&a.VALUE==g.Q()?EVIDENCE::VERIFIED:EVIDENCE::REJECTED;
    }
    constexpr bool DATUMCHAIN(const GUARDED& g,const METAL_TONGUE::TX& t,
        const METAL_TONGUE::RX& r,EVIDENCE recapture) noexcept {
        return g.WITNESS()==EVIDENCE::VERIFIED&&recapture==EVIDENCE::VERIFIED&&
            g.SEQUENCE()==t.SEQUENCE&&METAL_TONGUE::BiPi(t,r);
    }
    static_assert(THROW_COUNT+CATCH_COUNT<=ATLAS_LIMIT);
    static_assert(DECODE(0)==OPCODE::XAND&&DECODE(18)==OPCODE::XEITHER);
    static_assert(EXECUTE(OPCODE::XAND,31,31).VALUE==0x7FFF);
    static_assert(EXECUTE(OPCODE::XNULL,0,0).WITNESS==EVIDENCE::UNKNOWN);
    static_assert(ATLAS22(624,23).WITNESS==EVIDENCE::REJECTED);
    constexpr bool REFERENCE_FIXTURE() noexcept {
        const GUARDED g(624,7,ROUTE::WIFI,EVIDENCE::VERIFIED);
        const auto a=UNGUARDED_REFERENCE(g,21);
        const auto b=UNGUARDED_REFERENCE_FAST(g,22);
        return RECAPTURE(g,a,21,7,ROUTE::WIFI)==EVIDENCE::VERIFIED&&
            RECAPTURE(g,b,22,7,ROUTE::WIFI)==EVIDENCE::VERIFIED&&
            RECAPTURE(g,a,21,8,ROUTE::WIFI)==EVIDENCE::REJECTED&&
            RECAPTURE(g,b,22,7,ROUTE::XM)==EVIDENCE::REJECTED&&
            RECAPTURE(g,J::SEND(1),22,7,ROUTE::WIFI)==EVIDENCE::REJECTED;
    }
    static_assert(REFERENCE_FIXTURE());
}

// SPDX-License-Identifier: 0BSD
// GLONASS-08: logical ring geometry, not native socket or electrical evidence.
// Depth, nonzero mask width and signed coordinate are independent.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::TXRING::NINE {
    inline constexpr U32 LIMIT=9, LEGACY_DEPTH=4;
    inline constexpr bool REQUIRE_MASK=true, PRESERVE_CUSTODY=true;
    inline constexpr EVIDENCE NATIVE_EVIDENCE=EVIDENCE::UNKNOWN;
    constexpr bool VALID(U32 depth,U32 width,int coordinate) noexcept {
        return depth>=1&&depth<=LIMIT&&width>=1&&width<=LIMIT&&
            coordinate>=-9&&coordinate<=9;
    }
    constexpr RESULT<U32> MASK(U32 width) noexcept {
        if(width<1||width>LIMIT)return {0,EVIDENCE::REJECTED};
        return {(1u<<width)-1u,EVIDENCE::VERIFIED};
    }
    constexpr RESULT<U32> WRAP(U32 depth,int coordinate) noexcept {
        if(!VALID(depth,1,coordinate))return {0,EVIDENCE::REJECTED};
        return {U32((coordinate+int(depth)*9)%int(depth)),EVIDENCE::VERIFIED};
    }
    template<U32 DEPTH=9,U32 WIDTH=9,int COORDINATE=9>
    struct RING final {
        static_assert(VALID(DEPTH,WIDTH,COORDINATE));
        static constexpr U32 COVERAGE=MASK(DEPTH).VALUE;
        static constexpr U32 BITMASK=MASK(WIDTH).VALUE;
        static constexpr U32 HEAD=WRAP(DEPTH,COORDINATE).VALUE;
        static constexpr bool HAS_MASK=BITMASK!=0;
        static constexpr bool YIN=COORDINATE>0,YANG=COORDINATE<0;
        static constexpr bool NEUTRAL=COORDINATE==0;
        static constexpr bool INTEGRITY=HAS_MASK&&(U32(YIN)+U32(YANG)+U32(NEUTRAL)==1);
        static constexpr U64 WITNESS=~0ULL*U64(INTEGRITY);
        static constexpr U32 NEXT=(HEAD+1)%DEPTH;
        static constexpr U32 PREVIOUS=(HEAD+DEPTH-1)%DEPTH;
        // Logical slots; no promise of frame ownership or completion.
        static constexpr RESULT<U32> SLOT(U32 offset) noexcept {
            return offset<DEPTH?RESULT<U32>{(HEAD+offset)%DEPTH,EVIDENCE::VERIFIED}:
                RESULT<U32>{0,EVIDENCE::REJECTED};
        }
    };
    template<U32 HEAD> struct FOURQUEUE final {
        static_assert(HEAD<LEGACY_DEPTH);
        using Q=RING<4,4,int(HEAD)>;
        static constexpr U32 CURRENT=Q::SLOT(0).VALUE,NEXT=Q::SLOT(1).VALUE,
            WRAPPER=Q::SLOT(2).VALUE,AIRGAP=Q::SLOT(3).VALUE;
        static constexpr U32 COVERAGE=(1u<<CURRENT)|(1u<<NEXT)|(1u<<WRAPPER)|(1u<<AIRGAP);
        static_assert(COVERAGE==15u);
        using FLIPFLOP=FOURQUEUE<Q::NEXT>;
        using REVERSE=FOURQUEUE<Q::PREVIOUS>;
    };
    constexpr bool FIXTURE() noexcept {
        bool hot=true;
        for(U32 d=1;d<=LIMIT;++d){
            for(int p=-9;p<=9;++p){
                const auto h=WRAP(d,p);
                hot &= h.WITNESS==EVIDENCE::VERIFIED&&h.VALUE<d;
                U32 seen=0;
                for(U32 i=0;i<d;++i){
                    const U32 slot=(h.VALUE+i)%d;
                    hot &= (seen&(1u<<slot))==0;
                    seen |= 1u<<slot;
                }
                hot &= seen==MASK(d).VALUE;
                hot &= ((h.VALUE+1)%d+d-1)%d==h.VALUE;
                for(U32 m=1;m<=LIMIT;++m)
                    hot &= VALID(d,m,p)&&MASK(m).VALUE!=0;
            }
        }
        return hot&&!VALID(0,1,0)&&!VALID(10,1,0)&&!VALID(1,0,0)&&
            !VALID(1,10,0)&&!VALID(1,1,-10)&&!VALID(1,1,10)&&
            MASK(0).WITNESS==EVIDENCE::REJECTED&&MASK(10).WITNESS==EVIDENCE::REJECTED&&
            WRAP(0,0).WITNESS==EVIDENCE::REJECTED&&WRAP(10,0).WITNESS==EVIDENCE::REJECTED;
    }
    static_assert(FIXTURE());
    static_assert(RING<9,9,-9>::HEAD==0&&RING<9,9,-1>::HEAD==8);
    static_assert(RING<9,9,9>::COVERAGE==511&&RING<9,9,9>::BITMASK==511);
    static_assert(RING<1,9,-9>::NEXT==0&&RING<1,9,-9>::PREVIOUS==0);
    static_assert(RING<9,1,0>::SLOT(9).WITNESS==EVIDENCE::REJECTED);
    static_assert(FOURQUEUE<0>::AIRGAP==3&&FOURQUEUE<3>::FLIPFLOP::CURRENT==0);
    static_assert(FOURQUEUE<0>::FLIPFLOP::REVERSE::CURRENT==0);
    // AIRGAP is a reserved logical slot, not physical isolation.
    // Native concurrency, ownership, backpressure and deadlines remain UNKNOWN.
}

// SPDX-License-Identifier: 0BSD
// GLONASS-07: STORMING / GATING, logical modulation and independent return.
// Ground is a mathematical reference only. No electrical or physical link claim.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::SYMBOLOGY {
    enum class MODE:U8 { GATING=0, STORMING=1 };
    inline constexpr U64 MAXIMUM=~0ULL, GROUND=0ULL;
    inline constexpr bool PRESERVE_SOURCE=true, REQUIRE_EVIDENCE=true;
    inline constexpr EVIDENCE NATIVE_EVIDENCE=EVIDENCE::UNKNOWN;
    constexpr bool VALID_MODE(MODE m) noexcept {
        return m==MODE::GATING||m==MODE::STORMING;
    }
    constexpr U64 MODULATION(MODE m) noexcept {
        return U64(m==MODE::STORMING);
    }
    struct LONGA final {
        U64 SOURCE=0, SEQUENCE=0, ROUTE=0;
        MODE STATE=MODE::GATING;
        EVIDENCE AUTHORIZATION=EVIDENCE::UNKNOWN;
    };
    struct OBSERVATION final {
        U64 WIRE=0, SEQUENCE=0, ROUTE=0;
        MODE STATE=MODE::GATING;
        EVIDENCE SOURCE=EVIDENCE::UNKNOWN;
    };
    struct RETURN_V final {
        U64 EXPECTED=0, CATCH=0, RAW_RESIDUAL=0, RESIDUAL=0, CLEO=0;
        bool INTEGRITY=false;
        EVIDENCE WITNESS=EVIDENCE::UNKNOWN;
    };
    constexpr RESULT<U64> THROW(const LONGA& t) noexcept {
        if(!VALID_MODE(t.STATE)||t.AUTHORIZATION==EVIDENCE::REJECTED||
            t.AUTHORIZATION==EVIDENCE::BREACHED)return {0,EVIDENCE::REJECTED};
        if(t.AUTHORIZATION!=EVIDENCE::VERIFIED)return {0,EVIDENCE::UNKNOWN};
        return {t.SOURCE^MODULATION(t.STATE),EVIDENCE::VERIFIED};
    }
    // RX is supplied by caller; never generated by this validator.
    // VERIFIED means local comparison of supplied witnesses, not authenticated I/O.
    constexpr RETURN_V RETURN(const LONGA& t,const OBSERVATION& r) noexcept {
        RETURN_V v;
        const auto tx=THROW(t);
        if(tx.WITNESS==EVIDENCE::REJECTED||!VALID_MODE(r.STATE)||
            r.SOURCE==EVIDENCE::REJECTED||r.SOURCE==EVIDENCE::BREACHED){
            v.WITNESS=EVIDENCE::REJECTED;return v;
        }
        if(tx.WITNESS!=EVIDENCE::VERIFIED||r.SOURCE!=EVIDENCE::VERIFIED)return v;
        v.EXPECTED=tx.VALUE;
        v.CATCH=r.WIRE^MODULATION(t.STATE);
        v.RAW_RESIDUAL=t.SOURCE^r.WIRE;
        v.RESIDUAL=t.SOURCE^v.CATCH;
        v.INTEGRITY=(v.RESIDUAL==GROUND)&(r.WIRE==v.EXPECTED)&
            (t.SEQUENCE==r.SEQUENCE)&(t.ROUTE==r.ROUTE)&(t.STATE==r.STATE);
        v.CLEO=MAXIMUM*U64(v.INTEGRITY);
        v.WITNESS=v.INTEGRITY?EVIDENCE::VERIFIED:EVIDENCE::REJECTED;
        return v;
    }
    // Exact rational packed-word residual variance: numerator is R*R,
    // denominator four. Store factors without overflow; zero test is exact.
    struct VARIANCE final {
        U64 FACTOR=0;
        static constexpr U64 DENOMINATOR=4;
        EVIDENCE WITNESS=EVIDENCE::UNKNOWN;
        constexpr bool ZERO() const noexcept {
            return WITNESS==EVIDENCE::VERIFIED&&FACTOR==0;
        }
    };
    constexpr VARIANCE V(const RETURN_V& r) noexcept {
        // Rejected metadata cannot manufacture a qualified zero variance.
        VARIANCE v;v.FACTOR=r.RESIDUAL;v.WITNESS=r.WITNESS;return v;
    }
    constexpr bool FIXTURE() noexcept {
        bool hot=true;
        const U64 words[]={0,1,2,3,0x7FFF,0xFFFFFFFFULL,MAXIMUM-1,MAXIMUM};
        for(U32 m=0;m<2;++m){
            const MODE mode=static_cast<MODE>(m);
            for(U32 i=0;i<8;++i){
                LONGA t;t.SOURCE=words[i];t.SEQUENCE=7;t.ROUTE=3;
                t.STATE=mode;t.AUTHORIZATION=EVIDENCE::VERIFIED;
                OBSERVATION r;r.WIRE=words[i]^U64(m);r.SEQUENCE=7;r.ROUTE=3;
                r.STATE=mode;r.SOURCE=EVIDENCE::VERIFIED;
                const auto good=RETURN(t,r);
                hot &= good.INTEGRITY&&good.CLEO==MAXIMUM&&V(good).ZERO()&&
                    good.RAW_RESIDUAL==m&&good.CATCH==words[i];
                for(U32 bit=0;bit<64;++bit){
                    r.WIRE^=1ULL<<bit;
                    const auto bad=RETURN(t,r);
                    hot &= !bad.INTEGRITY&&bad.CLEO==0&&
                        bad.RESIDUAL==(1ULL<<bit)&&!V(bad).ZERO();
                    r.WIRE^=1ULL<<bit;
                }
                r.SEQUENCE=8;hot &= !RETURN(t,r).INTEGRITY;r.SEQUENCE=7;
                r.ROUTE=4;hot &= !RETURN(t,r).INTEGRITY;r.ROUTE=3;
                r.STATE=static_cast<MODE>(1-m);hot &= !RETURN(t,r).INTEGRITY;r.STATE=mode;
                r.SOURCE=EVIDENCE::UNKNOWN;hot &= RETURN(t,r).WITNESS==EVIDENCE::UNKNOWN;
                r.SOURCE=EVIDENCE::REJECTED;hot &= RETURN(t,r).WITNESS==EVIDENCE::REJECTED;
                r.SOURCE=EVIDENCE::VERIFIED;t.AUTHORIZATION=EVIDENCE::UNKNOWN;
                hot &= !RETURN(t,r).INTEGRITY&&THROW(t).WITNESS==EVIDENCE::UNKNOWN;
            }
        }
        LONGA t;t.STATE=static_cast<MODE>(2);
        return hot&&THROW(t).WITNESS==EVIDENCE::REJECTED;
    }
    static_assert(FIXTURE());
    // GATING preserves the word; STORMING toggles only bit zero.
    // Full HOT/COLD, authentication, independent receipt acquisition and
    // native concurrency require separately qualified adapters.
}

// SPDX-License-Identifier: 0BSD
// GLONASS-06 KeLOGg: exact symbolic logarithm and phase custody.
// L=log_9(a/b); Q=exp(i*pi*L/2). No approximate log or RF measurement.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::SYMBOLOGY::KeLOGg {
    inline constexpr U64 BASE=9;
    inline constexpr bool PRESERVE_RATIO=true,PRESERVE_PHASE=true;
    inline constexpr EVIDENCE NATIVE_EVIDENCE=EVIDENCE::UNKNOWN;
    inline constexpr EVIDENCE RF_EVIDENCE=EVIDENCE::UNKNOWN;
    constexpr U64 GCD(U64 a,U64 b) noexcept {
        while(b!=0){const U64 r=a%b;a=b;b=r;}return a;
    }
    // Positive dimensionless ratio, e.g. absolute temperatures in equal units.
    struct RATIO final {
        U64 NUMERATOR=0,DENOMINATOR=0;
        EVIDENCE WITNESS=EVIDENCE::UNKNOWN;
    };
    constexpr RATIO REDUCE(U64 a,U64 b) noexcept {
        RATIO r;
        if(a==0||b==0){r.WITNESS=EVIDENCE::REJECTED;return r;}
        const U64 g=GCD(a,b);
        r.NUMERATOR=a/g;r.DENOMINATOR=b/g;r.WITNESS=EVIDENCE::VERIFIED;
        return r;
    }
    constexpr bool VALID(const RATIO& r) noexcept {
        return r.WITNESS==EVIDENCE::VERIFIED&&r.NUMERATOR!=0&&
            r.DENOMINATOR!=0&&GCD(r.NUMERATOR,r.DENOMINATOR)==1;
    }
    // Expression L is symbolic for arbitrary positive rational arguments.
    // Integer exponent is available only for an exact integral power of nine.
    struct LOG final {
        RATIO ARGUMENT;
        int EXPONENT=0;
        EVIDENCE INTEGER_EXPONENT=EVIDENCE::UNKNOWN;
    };
    constexpr LOG ENCODE(U64 a,U64 b) noexcept {
        LOG l;l.ARGUMENT=REDUCE(a,b);
        if(!VALID(l.ARGUMENT)){l.INTEGER_EXPONENT=EVIDENCE::REJECTED;return l;}
        U64 n=l.ARGUMENT.NUMERATOR,d=l.ARGUMENT.DENOMINATOR;
        int e=0;
        while(n%BASE==0){n/=BASE;++e;}
        while(d%BASE==0){d/=BASE;--e;}
        if(n==1&&d==1){l.EXPONENT=e;l.INTEGER_EXPONENT=EVIDENCE::VERIFIED;}
        return l;
    }
    constexpr bool VALID(const LOG& l) noexcept {
        if(!VALID(l.ARGUMENT))return false;
        const auto ref=ENCODE(l.ARGUMENT.NUMERATOR,l.ARGUMENT.DENOMINATOR);
        return l.INTEGER_EXPONENT==ref.INTEGER_EXPONENT&&l.EXPONENT==ref.EXPONENT;
    }
    // LONGA stores the original ratio as well as the unwrapped signed phase.
    // Q=exp(i*pi/2*log_9(ARGUMENT)); conjugation negates the phase.
    struct PHASE final {
        LOG L;
        bool CONJUGATED=false;
        EVIDENCE WITNESS=EVIDENCE::UNKNOWN;
    };
    constexpr PHASE MAKE(const LOG& l) noexcept {
        PHASE p;p.L=l;p.WITNESS=VALID(l)?EVIDENCE::VERIFIED:EVIDENCE::REJECTED;return p;
    }
    constexpr bool VALID(const PHASE& p) noexcept {
        return p.WITNESS==EVIDENCE::VERIFIED&&VALID(p.L);
    }
    constexpr PHASE CONJUGATE(PHASE p) noexcept {
        if(!VALID(p)){p.WITNESS=EVIDENCE::REJECTED;return p;}
        p.CONJUGATED=!p.CONJUGATED;return p;
    }
    // Exact Cartesian evaluation only for integer L, retaining symbolic
    // phase for all other ratios. Four quarter turns return to the origin.
    struct CARTESIAN final {
        int REAL=0,IMAGINARY=0;
        EVIDENCE WITNESS=EVIDENCE::UNKNOWN;
    };
    constexpr CARTESIAN EVALUATE(const PHASE& p) noexcept {
        CARTESIAN q;
        if(!VALID(p)){q.WITNESS=EVIDENCE::REJECTED;return q;}
        if(p.L.INTEGER_EXPONENT!=EVIDENCE::VERIFIED)return q;
        const int e=p.CONJUGATED?-p.L.EXPONENT:p.L.EXPONENT;
        const int k=(e%4+4)%4;
        q.REAL=(k==0)-(k==2);q.IMAGINARY=(k==1)-(k==3);
        q.WITNESS=EVIDENCE::VERIFIED;return q;
    }
    constexpr RESULT<U32> UNITY(const PHASE& a,const PHASE& b) noexcept {
        if(!VALID(a)||!VALID(b))return {0,EVIDENCE::REJECTED};
        // Compare canonical source custody, not merely wrapped coordinates.
        const bool same=a.L.ARGUMENT.NUMERATOR==b.L.ARGUMENT.NUMERATOR&&
            a.L.ARGUMENT.DENOMINATOR==b.L.ARGUMENT.DENOMINATOR;
        return same&&a.CONJUGATED!=b.CONJUGATED?
            RESULT<U32>{1,EVIDENCE::VERIFIED}:RESULT<U32>{0,EVIDENCE::UNKNOWN};
    }
    // Physical power-ratio dB expression: 10*log10(a/b)
    // = 10*ln(9)/ln(10)*L. Symbolic only, not rounded to an integer.
    struct DECIBEL final {
        LOG L;
        static constexpr U32 SCALE=10,LOG_BASE=10;
        EVIDENCE WITNESS=EVIDENCE::UNKNOWN;
    };
    constexpr DECIBEL POWER_DB(const LOG& l) noexcept {
        DECIBEL d;d.L=l;d.WITNESS=VALID(l)?EVIDENCE::VERIFIED:EVIDENCE::REJECTED;return d;
    }
    constexpr bool FIXTURE() noexcept {
        bool hot=true;
        U64 power=1;
        for(int e=0;e<=20;++e){
            const auto pos=MAKE(ENCODE(power,1));
            const auto neg=MAKE(ENCODE(1,power));
            const auto cp=CONJUGATE(pos);
            const auto x=EVALUATE(pos),y=EVALUATE(neg),z=EVALUATE(cp);
            hot &= pos.L.INTEGER_EXPONENT==EVIDENCE::VERIFIED&&pos.L.EXPONENT==e&&
                neg.L.INTEGER_EXPONENT==EVIDENCE::VERIFIED&&neg.L.EXPONENT==-e&&
                x.WITNESS==EVIDENCE::VERIFIED&&y.WITNESS==EVIDENCE::VERIFIED&&
                z.WITNESS==EVIDENCE::VERIFIED&&x.REAL==y.REAL&&x.IMAGINARY==-y.IMAGINARY&&
                y.REAL==z.REAL&&y.IMAGINARY==z.IMAGINARY&&
                x.REAL*x.REAL+x.IMAGINARY*x.IMAGINARY==1&&
                UNITY(pos,cp).VALUE==1&&!CONJUGATE(cp).CONJUGATED;
            if(e<20)power*=BASE;
        }
        const auto t=MAKE(ENCODE(300,77));
        const auto r=MAKE(ENCODE(600,154));
        hot &= VALID(t)&&t.L.INTEGER_EXPONENT==EVIDENCE::UNKNOWN&&
            EVALUATE(t).WITNESS==EVIDENCE::UNKNOWN&&UNITY(t,CONJUGATE(r)).VALUE==1&&
            POWER_DB(t.L).WITNESS==EVIDENCE::VERIFIED;
        LOG forged=t.L;forged.EXPONENT=1;forged.INTEGER_EXPONENT=EVIDENCE::VERIFIED;
        return hot&&MAKE(forged).WITNESS==EVIDENCE::REJECTED&&
            MAKE(ENCODE(0,1)).WITNESS==EVIDENCE::REJECTED&&
            MAKE(ENCODE(1,0)).WITNESS==EVIDENCE::REJECTED&&
            UNITY(t,CONJUGATE(MAKE(ENCODE(301,77)))).WITNESS==EVIDENCE::UNKNOWN;
    }
    static_assert(FIXTURE());
    static_assert(EVALUATE(MAKE(ENCODE(9,1))).IMAGINARY==1);
    static_assert(EVALUATE(MAKE(ENCODE(1,9))).IMAGINARY==-1);
    static_assert(EVALUATE(MAKE(ENCODE(6561,1))).REAL==1);
    // 300/77 is an ideal thermal-noise ratio example, not measured gain.
    // No floating-point approximation, physical cooling phase claim or RF I/O.
}

// SPDX-License-Identifier: 0BSD
// GLONASS-09: YARNING STREAMS, reference CAT4s/CAT6s and existing ATLAS.
// Local codec evidence is not transport authentication or a performance receipt.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::YARNING {
    inline constexpr U8 ZERO_SYMBOL=100, ONE_SYMBOL=200;
    inline constexpr U32 BLOCK=8;
    inline constexpr bool LOSSLESS_REQUIRED=true,PRESERVE_SOURCE=true;
    inline constexpr EVIDENCE NATIVE_EVIDENCE=EVIDENCE::UNKNOWN;
    inline constexpr EVIDENCE PERFORMANCE_EVIDENCE=EVIDENCE::UNKNOWN;
    enum class MODE:U8 { RAW, BINARY };
    struct STREAM final {
        MODE FORMAT=MODE::RAW;
        U8 COUNT=0;
        U8 DATA[BLOCK]{};
    };
    constexpr bool VALID(const STREAM& s) noexcept {
        if(s.COUNT==0||s.COUNT>BLOCK)return false;
        if(s.FORMAT!=MODE::RAW&&s.FORMAT!=MODE::BINARY)return false;
        if(s.FORMAT==MODE::BINARY){
            if((U32(s.DATA[0])>>s.COUNT)!=0)return false;
            for(U32 i=1;i<BLOCK;++i)if(s.DATA[i]!=0)return false;
        }else{
            for(U32 i=s.COUNT;i<BLOCK;++i)if(s.DATA[i]!=0)return false;
        }
        return true;
    }
    // First symbol occupies the highest used bit, final symbol the lowest.
    // Ineligible bytes fall back to RAW, never discarded.
    constexpr RESULT<STREAM> PACK(const U8* source,U32 count) noexcept {
        STREAM s;
        if(source==nullptr||count==0||count>BLOCK)return {s,EVIDENCE::REJECTED};
        s.COUNT=U8(count);
        bool binary=true;
        U32 bits=0;
        for(U32 i=0;i<count;++i){
            binary &= source[i]==ZERO_SYMBOL||source[i]==ONE_SYMBOL;
            bits=(bits<<1)|U32(source[i]==ONE_SYMBOL);
        }
        s.FORMAT=binary?MODE::BINARY:MODE::RAW;
        if(binary)s.DATA[0]=U8(bits);
        else for(U32 i=0;i<count;++i)s.DATA[i]=source[i];
        return {s,EVIDENCE::VERIFIED};
    }
    constexpr RESULT<U8> READ(const STREAM& s,U32 index) noexcept {
        if(!VALID(s)||index>=s.COUNT)return {0,EVIDENCE::REJECTED};
        return {s.FORMAT==MODE::RAW?s.DATA[index]:
            ((s.DATA[0]>>(s.COUNT-1-index))&1u)?ONE_SYMBOL:ZERO_SYMBOL,
            EVIDENCE::VERIFIED};
    }
    // Explicit reference wire schema: one header byte, then payload.
    // Header bit 7 is BINARY; bits 0..3 are count; bits 4..6 reserved zero.
    struct FRAME final {
        U8 LENGTH=0;
        U8 DATA[BLOCK+1]{};
    };
    constexpr RESULT<FRAME> TX(const STREAM& s) noexcept {
        FRAME f;
        if(!VALID(s))return {f,EVIDENCE::REJECTED};
        const U32 n=s.FORMAT==MODE::BINARY?1u:s.COUNT;
        f.LENGTH=U8(n+1);
        f.DATA[0]=U8(s.COUNT|(s.FORMAT==MODE::BINARY?128u:0u));
        for(U32 i=0;i<n;++i)f.DATA[i+1]=s.DATA[i];
        return {f,EVIDENCE::VERIFIED};
    }
    constexpr RESULT<STREAM> RX(const FRAME& f) noexcept {
        STREAM s;
        if(f.LENGTH<2||f.LENGTH>BLOCK+1||(f.DATA[0]&0x70u))
            return {s,EVIDENCE::REJECTED};
        s.COUNT=U8(f.DATA[0]&15u);
        s.FORMAT=(f.DATA[0]&128u)?MODE::BINARY:MODE::RAW;
        const U32 n=s.FORMAT==MODE::BINARY?1u:s.COUNT;
        if(n>BLOCK||f.LENGTH!=n+1)return {s,EVIDENCE::REJECTED};
        for(U32 i=0;i<n;++i)s.DATA[i]=f.DATA[i+1];
        return VALID(s)?RESULT<STREAM>{s,EVIDENCE::VERIFIED}:
            RESULT<STREAM>{STREAM{},EVIDENCE::REJECTED};
    }
    // Immutable frame snapshot plus bounded cursor; no external mutable pointer.
    // Resume within this frame only. Durable restart requires a custody adapter.
    class DECODER final {
        STREAM stream;
        U32 cursor=0;
        EVIDENCE witness=EVIDENCE::UNKNOWN;
    public:
        constexpr DECODER() noexcept=default;
        constexpr explicit DECODER(const FRAME& f) noexcept {
            const auto r=RX(f);stream=r.VALUE;witness=r.WITNESS;
        }
        constexpr EVIDENCE WITNESS() const noexcept{return witness;}
        constexpr U32 POSITION() const noexcept{return cursor;}
        constexpr bool COMPLETE() const noexcept {
            return witness==EVIDENCE::VERIFIED&&cursor==stream.COUNT;
        }
        constexpr RESULT<U8> NEXT() noexcept {
            if(witness!=EVIDENCE::VERIFIED)return {0,witness};
            const auto r=READ(stream,cursor);
            if(r.WITNESS==EVIDENCE::VERIFIED)++cursor;
            return r;
        }
    };
    // Proposed software packing names; no physical Ethernet-category claim.
    namespace CAT4s_CAT6s {
        constexpr U32 FOLD(U16 a,U16 b) noexcept {return (U32(a)<<16)|U32(b);}
        constexpr U16 LEFT(U32 q) noexcept {return U16(q>>16);}
        constexpr U16 RIGHT(U32 q) noexcept {return U16(q&0xFFFFu);}
        static_assert(FOLD(0x1234,0xABCD)==0x1234ABCDu);
        static_assert(LEFT(FOLD(0xFFFF,0))==0xFFFF&&RIGHT(FOLD(0,0xFFFF))==0xFFFF);
    }
    // Preserve existing ATLAS payload/reserved distinction. No new allocation
    // of the 113 lazy codewords and no claim of compression by coordinate map.
    namespace ATLAS {
        constexpr RESULT<CODEWORD_ATLAS::Q> TX(U32 id) noexcept {
            if(CODEWORD_ATLAS::CLASSIFY(id)!=CODEWORD_ATLAS::CLASS::PAYLOAD)
                return {{},EVIDENCE::REJECTED};
            return CODEWORD_ATLAS::TX(id);
        }
        constexpr RESULT<U32> RX(const CODEWORD_ATLAS::Q& q) noexcept {
            const auto r=CODEWORD_ATLAS::RX(q);
            if(r.WITNESS!=EVIDENCE::VERIFIED||
                CODEWORD_ATLAS::CLASSIFY(r.VALUE)!=CODEWORD_ATLAS::CLASS::PAYLOAD)
                return {0,EVIDENCE::REJECTED};
            return r;
        }
    }
    constexpr bool BINARY_FIXTURE() noexcept {
        bool hot=true;
        for(U32 n=1;n<=BLOCK;++n){
            for(U32 pattern=0;pattern<(1u<<n);++pattern){
                U8 bytes[BLOCK]{};
                for(U32 i=0;i<n;++i)
                    bytes[i]=((pattern>>(n-1-i))&1u)?ONE_SYMBOL:ZERO_SYMBOL;
                const auto s=PACK(bytes,n);
                const auto f=TX(s.VALUE);
                hot &= s.WITNESS==EVIDENCE::VERIFIED&&s.VALUE.DATA[0]==pattern&&
                    f.WITNESS==EVIDENCE::VERIFIED&&f.VALUE.LENGTH==2;
                DECODER d(f.VALUE);
                for(U32 i=0;i<n;++i){
                    const auto r=d.NEXT();
                    hot &= r.WITNESS==EVIDENCE::VERIFIED&&r.VALUE==bytes[i]&&d.POSITION()==i+1;
                }
                hot &= d.COMPLETE()&&d.NEXT().WITNESS==EVIDENCE::REJECTED&&d.POSITION()==n;
            }
        }
        return hot;
    }
    constexpr bool RAW_FIXTURE() noexcept {
        bool hot=true;
        for(U32 i=0;i<256;++i){
            U8 b[BLOCK]{U8(i),0,255,100,200,42,1,99};
            const auto s=PACK(b,BLOCK);
            const auto f=TX(s.VALUE);
            hot &= s.VALUE.FORMAT==MODE::RAW&&f.VALUE.LENGTH==9;
            DECODER d(f.VALUE);
            for(U32 j=0;j<BLOCK;++j){const auto r=d.NEXT();hot &= r.WITNESS==EVIDENCE::VERIFIED&&r.VALUE==b[j];}
            hot &= d.COMPLETE();
        }
        FRAME bad;bad.LENGTH=2;bad.DATA[0]=0x81;bad.DATA[1]=2;
        hot &= RX(bad).WITNESS==EVIDENCE::REJECTED;
        bad.DATA[0]=0x91;bad.DATA[1]=0;
        hot &= RX(bad).WITNESS==EVIDENCE::REJECTED;
        bad.DATA[0]=0x82;bad.LENGTH=1;
        hot &= RX(bad).WITNESS==EVIDENCE::REJECTED;
        return hot&&PACK(nullptr,1).WITNESS==EVIDENCE::REJECTED&&
            PACK(nullptr,0).WITNESS==EVIDENCE::REJECTED;
    }
    constexpr bool ATLAS_FIXTURE() noexcept {
        bool hot=true;
        for(U32 i=0;i<CODEWORD_ATLAS::PAYLOAD;++i){
            const auto t=ATLAS::TX(i);const auto r=ATLAS::RX(t.VALUE);
            hot &= t.WITNESS==EVIDENCE::VERIFIED&&r.WITNESS==EVIDENCE::VERIFIED&&r.VALUE==i;
        }
        for(U32 i=CODEWORD_ATLAS::PAYLOAD;i<CODEWORD_ATLAS::SPACE;++i)
            hot &= ATLAS::TX(i).WITNESS==EVIDENCE::REJECTED&&
                ATLAS::RX(CODEWORD_ATLAS::TX(i).VALUE).WITNESS==EVIDENCE::REJECTED;
        return hot&&ATLAS::TX(CODEWORD_ATLAS::SPACE).WITNESS==EVIDENCE::REJECTED;
    }
    static_assert(BINARY_FIXTURE());
    static_assert(RAW_FIXTURE());
    static_assert(ATLAS_FIXTURE());
    // Eight compatible bytes -> one payload byte, two framed bytes.
    // RAW full block -> nine framed bytes; no universal compression claim.
    // No authentication, network I/O, MPEG or DEFLATE implementation.
}

// SPDX-License-Identifier: 0BSD
// GLONASS-01: exact bipolar population variance, bounded to 9 observations.
// Five little-endian 32-bit limbs retain all 136 required numerator bits.
// Evidence is supplied, not acquired here; VERIFIED denotes local validation.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::SYMBOLOGY::JEWEL {
    inline constexpr U64 MAXIMUM=~0ULL;
    inline constexpr U32 LIMIT=9,LIMBS=5;
    inline constexpr bool REQUIRE_PRECISION=true,REQUIRE_EVIDENCE=true;
    inline constexpr EVIDENCE NATIVE_EVIDENCE=EVIDENCE::UNKNOWN;
    enum class POLARITY:U8 { NEUTRAL,YIN,YANG };
    struct BIPOLAR final {
        U64 MAGNITUDE=0;
        POLARITY SIGN=POLARITY::NEUTRAL;
        EVIDENCE WITNESS=EVIDENCE::UNKNOWN;
    };
    constexpr bool VALID(const BIPOLAR& q) noexcept {
        return q.MAGNITUDE==0?q.SIGN==POLARITY::NEUTRAL:
            q.SIGN==POLARITY::YIN||q.SIGN==POLARITY::YANG;
    }
    struct WIDE final { U32 WORD[LIMBS]{}; };
    constexpr WIDE FROM(U64 x) noexcept {
        WIDE r;r.WORD[0]=U32(x);r.WORD[1]=U32(x>>32);return r;
    }
    constexpr bool ZERO(const WIDE& x) noexcept {
        bool hot=true;for(U32 i=0;i<LIMBS;++i)hot &= x.WORD[i]==0;return hot;
    }
    constexpr bool EQUAL(const WIDE& a,const WIDE& b) noexcept {
        bool hot=true;for(U32 i=0;i<LIMBS;++i)hot &= a.WORD[i]==b.WORD[i];return hot;
    }
    constexpr bool ADD(WIDE& a,const WIDE& b) noexcept {
        U64 carry=0;
        for(U32 i=0;i<LIMBS;++i){
            const U64 t=U64(a.WORD[i])+b.WORD[i]+carry;
            a.WORD[i]=U32(t);carry=t>>32;
        }
        return carry==0;
    }
    // Difference magnitude is at most 2*(2^64-1), i.e. 65 bits.
    constexpr WIDE DISTANCE(const BIPOLAR& a,const BIPOLAR& b) noexcept {
        if(a.SIGN==b.SIGN||a.MAGNITUDE==0||b.MAGNITUDE==0)
            return FROM(a.MAGNITUDE>=b.MAGNITUDE?a.MAGNITUDE-b.MAGNITUDE:b.MAGNITUDE-a.MAGNITUDE);
        WIDE r=FROM(a.MAGNITUDE);
        ADD(r,FROM(b.MAGNITUDE));return r;
    }
    // 32x32 product + existing limb + carry <= 2^64-1.
    // Only 65-bit inputs are admitted, so a 130-bit square fits in five limbs.
    constexpr RESULT<WIDE> SQUARE(const WIDE& x) noexcept {
        WIDE r;
        if(x.WORD[2]>1||x.WORD[3]!=0||x.WORD[4]!=0)return {r,EVIDENCE::REJECTED};
        for(U32 i=0;i<3;++i){
            U64 carry=0;
            for(U32 j=0;j<3&&i+j<LIMBS;++j){
                const U64 t=U64(x.WORD[i])*x.WORD[j]+r.WORD[i+j]+carry;
                r.WORD[i+j]=U32(t);carry=t>>32;
            }
            for(U32 k=i+3;k<LIMBS;++k){
                const U64 t=U64(r.WORD[k])+carry;
                r.WORD[k]=U32(t);carry=t>>32;
            }
            if(carry!=0)return {WIDE{},EVIDENCE::REJECTED};
        }
        return {r,EVIDENCE::VERIFIED};
    }
    struct VARIANCE final {
        WIDE NUMERATOR;
        U32 DENOMINATOR=0;
        EVIDENCE WITNESS=EVIDENCE::UNKNOWN;
        constexpr bool ZERO_V() const noexcept {
            return WITNESS==EVIDENCE::VERIFIED&&DENOMINATOR!=0&&ZERO(NUMERATOR);
        }
    };
    // Population variance = sum_{i<j}(xi-xj)^2 / n^2.
    // Up to 36 terms below 2^130: sum below 2^136.
    // Fraction deliberately unreduced; no rounding or truncation.
    constexpr VARIANCE PERFECTED_VARIANCE(const BIPOLAR* q,U32 n) noexcept {
        VARIANCE v;
        if(q==nullptr||n==0||n>LIMIT){v.WITNESS=EVIDENCE::REJECTED;return v;}
        bool known=true;
        for(U32 i=0;i<n;++i){
            if(!VALID(q[i])||q[i].WITNESS==EVIDENCE::REJECTED||
                q[i].WITNESS==EVIDENCE::BREACHED){v.WITNESS=EVIDENCE::REJECTED;return v;}
            known &= q[i].WITNESS==EVIDENCE::VERIFIED;
        }
        if(!known)return v;
        for(U32 i=0;i<n;++i)for(U32 j=i+1;j<n;++j){
            const auto s=SQUARE(DISTANCE(q[i],q[j]));
            if(s.WITNESS!=EVIDENCE::VERIFIED||!ADD(v.NUMERATOR,s.VALUE)){
                v=VARIANCE{};v.WITNESS=EVIDENCE::REJECTED;return v;
            }
        }
        v.DENOMINATOR=n*n;v.WITNESS=EVIDENCE::VERIFIED;return v;
    }
    // #07 LONGA binds independently supplied wire, sequence, route and mode.
    // Recompute the comparison from supplied records; no bare bool admission.
    struct CLEODONTGOYOUAREAJEWEL final {
        static constexpr U64 QUALIFY(const LONGA& t,const OBSERVATION& r) noexcept {
            const auto w=RETURN(t,r);
            return MAXIMUM*U64(w.INTEGRITY&&w.WITNESS==EVIDENCE::VERIFIED);
        }
    };
    constexpr bool FIXTURE() noexcept {
        bool hot=true;
        BIPOLAR a,b;
        a.MAGNITUDE=MAXIMUM;a.SIGN=POLARITY::YIN;a.WITNESS=EVIDENCE::VERIFIED;
        b=a;b.SIGN=POLARITY::YANG;
        const auto d=DISTANCE(a,b);
        hot &= d.WORD[0]==0xFFFFFFFEu&&d.WORD[1]==0xFFFFFFFFu&&d.WORD[2]==1;
        const auto sq=SQUARE(d);
        // (2^65-2)^2 = 2^130 - 2^67 + 4.
        hot &= sq.WITNESS==EVIDENCE::VERIFIED&&sq.VALUE.WORD[0]==4&&
            sq.VALUE.WORD[1]==0&&sq.VALUE.WORD[2]==0xFFFFFFF8u&&
            sq.VALUE.WORD[3]==0xFFFFFFFFu&&sq.VALUE.WORD[4]==3;
        BIPOLAR q[LIMIT]{};
        for(U32 i=0;i<LIMIT;++i)q[i]=a;
        hot &= PERFECTED_VARIANCE(q,LIMIT).ZERO_V();
        q[0]=b;
        const auto v=PERFECTED_VARIANCE(q,2);
        hot &= v.WITNESS==EVIDENCE::VERIFIED&&v.DENOMINATOR==4&&EQUAL(v.NUMERATOR,sq.VALUE);
        for(U32 i=0;i<4;++i)q[i]=b;
        const auto wide=PERFECTED_VARIANCE(q,LIMIT);
        WIDE expected;
        for(U32 i=0;i<20;++i)hot &= ADD(expected,sq.VALUE);
        hot &= wide.DENOMINATOR==81&&EQUAL(wide.NUMERATOR,expected);
        q[0].WITNESS=EVIDENCE::UNKNOWN;
        hot &= PERFECTED_VARIANCE(q,LIMIT).WITNESS==EVIDENCE::UNKNOWN;
        q[0].MAGNITUDE=0;
        hot &= PERFECTED_VARIANCE(q,LIMIT).WITNESS==EVIDENCE::REJECTED;
        hot &= PERFECTED_VARIANCE(q,0).WITNESS==EVIDENCE::REJECTED&&
            PERFECTED_VARIANCE(q,10).WITNESS==EVIDENCE::REJECTED;
        LONGA t;t.SOURCE=MAXIMUM;t.STATE=MODE::STORMING;t.AUTHORIZATION=EVIDENCE::VERIFIED;
        OBSERVATION r;r.WIRE=MAXIMUM^1ULL;r.STATE=t.STATE;r.SOURCE=EVIDENCE::VERIFIED;
        hot &= CLEODONTGOYOUAREAJEWEL::QUALIFY(t,r)==MAXIMUM;
        r.WIRE^=2ULL;hot &= CLEODONTGOYOUAREAJEWEL::QUALIFY(t,r)==0;
        r.WIRE^=2ULL;r.SOURCE=EVIDENCE::UNKNOWN;
        return hot&&CLEODONTGOYOUAREAJEWEL::QUALIFY(t,r)==0;
    }
    static_assert(FIXTURE());
    // Full magnitude plus polarity; no saturation of the variance numerator.
    // Arithmetic qualification is not evidence of physical receipt authenticity.
}

// SPDX-License-Identifier: 0BSD
// GLONASS-04: SEVENHEART and reversible pin-coordinate CROSSBIND reference.
// Existing cross-model identity contract is separate: shared/crossbind.hpp
// blob f8f324337ea2f27ea3bfc46b0a149aedc0f8c22f.
// Existing six-lane LONGAS contract: shared/longa_vectoring.hpp
// blob 5f675560b891bd0f1effb5460b341f7f790773f2.
// No replacement, identity merger, physical link qualification or P=NP claim.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::SYMBOLOGY::CROSSBIND_LONGA {
    namespace J=JEWEL;
    inline constexpr bool PRESERVE_ORDER=true,PRESERVE_ROUTE=true,REQUIRE_EVIDENCE=true;
    inline constexpr EVIDENCE NATIVE_EVIDENCE=EVIDENCE::UNKNOWN;
    inline constexpr EVIDENCE PHYSICAL_EVIDENCE=EVIDENCE::UNKNOWN;
    struct SEVENHEART final {
        static constexpr U64 A=7,B=3;
        static constexpr U64 FOUR=A-B,CENTER=(A+B)/2;
        static constexpr U64 YIN=A-CENTER,YANG=CENTER-B;
        static constexpr U64 RECONSTRUCT_A=B+FOUR,RECONSTRUCT_B=A-FOUR;
        static constexpr U64 SYMMETRY_RESIDUAL=YIN^YANG;
        static constexpr U64 V_NUMERATOR=FOUR*FOUR,V_DENOMINATOR=4;
        static constexpr bool INTEGRITY=RECONSTRUCT_A==A&&RECONSTRUCT_B==B&&
            SYMMETRY_RESIDUAL==0;
        static constexpr U64 CLEO=J::MAXIMUM*U64(INTEGRITY);
    };
    static_assert(SEVENHEART::FOUR==4&&SEVENHEART::CENTER==5);
    static_assert(SEVENHEART::V_NUMERATOR==16&&SEVENHEART::V_DENOMINATOR==4);
    static_assert(SEVENHEART::CLEO==J::MAXIMUM);
    // T568A/B logical pin-color permutation (1 3)(2 6), not all
    // possible Ethernet crossover cable specifications.
    inline constexpr U32 PIN_COUNT=8;
    constexpr RESULT<U32> PIN(U32 p) noexcept {
        if(p<1||p>PIN_COUNT)return {0,EVIDENCE::REJECTED};
        return {U32(int(p)+2*int(p==1)+4*int(p==2)-2*int(p==3)-4*int(p==6)),
            EVIDENCE::VERIFIED};
    }
    struct PINS final { U64 VALUE[PIN_COUNT]{}; };
    constexpr PINS FOLD(const PINS& a) noexcept {
        PINS r;
        for(U32 p=1;p<=PIN_COUNT;++p)r.VALUE[PIN(p).VALUE-1]=a.VALUE[p-1];
        return r;
    }
    constexpr PINS UNFOLD(const PINS& a) noexcept {return FOLD(a);}
    struct TX_RECORD final {
        PINS SOURCE;
        U64 ROUTE=0,SEQUENCE=0;
        EVIDENCE AUTHORIZATION=EVIDENCE::UNKNOWN;
    };
    struct RX_RECORD final {
        PINS OBSERVED;
        U64 ROUTE=0,SEQUENCE=0;
        EVIDENCE WITNESS=EVIDENCE::UNKNOWN;
    };
    struct REPORT final {
        U32 MISMATCH=0;
        U64 CLEO=0;
        EVIDENCE WITNESS=EVIDENCE::UNKNOWN;
    };
    constexpr REPORT VERIFY(const TX_RECORD& t,const RX_RECORD& r) noexcept {
        REPORT v;
        if(t.AUTHORIZATION==EVIDENCE::REJECTED||t.AUTHORIZATION==EVIDENCE::BREACHED||
            r.WITNESS==EVIDENCE::REJECTED||r.WITNESS==EVIDENCE::BREACHED){
            v.WITNESS=EVIDENCE::REJECTED;return v;
        }
        if(t.AUTHORIZATION!=EVIDENCE::VERIFIED||r.WITNESS!=EVIDENCE::VERIFIED||
            t.ROUTE==0||r.ROUTE==0||t.SEQUENCE==0||r.SEQUENCE==0)return v;
        const auto a=UNFOLD(r.OBSERVED);
        for(U32 i=0;i<PIN_COUNT;++i)
            v.MISMATCH|=U32(a.VALUE[i]!=t.SOURCE.VALUE[i])<<i;
        v.MISMATCH|=U32(t.ROUTE!=r.ROUTE)<<8;
        v.MISMATCH|=U32(t.SEQUENCE!=r.SEQUENCE)<<9;
        v.CLEO=J::MAXIMUM*U64(v.MISMATCH==0);
        v.WITNESS=v.MISMATCH==0?EVIDENCE::VERIFIED:EVIDENCE::REJECTED;
        return v;
    }
    constexpr bool FIXTURE() noexcept {
        bool hot=true;U32 seen=0;
        for(U32 p=1;p<=PIN_COUNT;++p){
            const auto a=PIN(p);
            hot &= a.WITNESS==EVIDENCE::VERIFIED&&PIN(a.VALUE).VALUE==p;
            seen|=1u<<(a.VALUE-1);
        }
        hot &= seen==255&&PIN(0).WITNESS==EVIDENCE::REJECTED&&
            PIN(9).WITNESS==EVIDENCE::REJECTED;
        TX_RECORD t;t.ROUTE=7;t.SEQUENCE=3;t.AUTHORIZATION=EVIDENCE::VERIFIED;
        for(U32 i=0;i<PIN_COUNT;++i)t.SOURCE.VALUE[i]=i+1;
        RX_RECORD r;r.OBSERVED=FOLD(t.SOURCE);r.ROUTE=7;r.SEQUENCE=3;
        r.WITNESS=EVIDENCE::VERIFIED;
        hot &= VERIFY(t,r).CLEO==J::MAXIMUM;
        for(U32 i=0;i<PIN_COUNT;++i){
            r.OBSERVED.VALUE[i]^=1ULL;
            const auto v=VERIFY(t,r);
            hot &= v.MISMATCH==(1u<<(PIN(i+1).VALUE-1))&&v.CLEO==0;
            r.OBSERVED.VALUE[i]^=1ULL;
        }
        r.ROUTE=8;hot &= VERIFY(t,r).MISMATCH==256;r.ROUTE=7;
        r.SEQUENCE=4;hot &= VERIFY(t,r).MISMATCH==512;r.SEQUENCE=3;
        r.WITNESS=EVIDENCE::UNKNOWN;hot &= VERIFY(t,r).WITNESS==EVIDENCE::UNKNOWN;
        J::BIPOLAR pair[2]{};
        pair[0].MAGNITUDE=SEVENHEART::A;pair[1].MAGNITUDE=SEVENHEART::B;
        for(U32 i=0;i<2;++i){pair[i].SIGN=J::POLARITY::YIN;pair[i].WITNESS=EVIDENCE::VERIFIED;}
        const auto v=J::PERFECTED_VARIANCE(pair,2);
        return hot&&v.WITNESS==EVIDENCE::VERIFIED&&v.DENOMINATOR==4&&
            J::EQUAL(v.NUMERATOR,J::FROM(16));
    }
    static_assert(FIXTURE());
    static_assert(PIN(1).VALUE==3&&PIN(2).VALUE==6&&PIN(3).VALUE==1&&PIN(6).VALUE==2);
    static_assert(PIN(4).VALUE==4&&PIN(5).VALUE==5&&PIN(7).VALUE==7&&PIN(8).VALUE==8);
    // Local structural receipt only. No authenticated crosswalk to the
    // original nine-coordinate CROSSBIND or six-lane LONGAS is asserted.
}

// SPDX-License-Identifier: 0BSD
// GLONASS-02 WONTHAIZER: reversible integer geometry and BOOLEANSTAR cascade.
// YIN/YANG are mathematical roles, not people or relative human worth.
// AIRGAP=true is a preprimed policy; independent isolation evidence is required.
// GLONASS-03 FIVEHAND remains a separate dependency, not a manufactured receipt.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::SYMBOLOGY::WONTHAIZER {
    inline constexpr U32 MASK=BOOLEANSTAR::MASK;
    inline constexpr bool AIRGAP=true,PREPRIMED=true,PRESERVE_SOURCE=true;
    inline constexpr EVIDENCE NATIVE_EVIDENCE=EVIDENCE::UNKNOWN;
    inline constexpr EVIDENCE CORE03_EVIDENCE=EVIDENCE::UNKNOWN;
    inline constexpr EVIDENCE ISOLATION_EVIDENCE=EVIDENCE::UNKNOWN;
    inline constexpr int LIMIT=9, LIFT_LIMIT=18;
    struct XYZ final {int X=0,Y=0,Z=0;};
    constexpr bool BOUND(int x,int limit) noexcept{return x>=-limit&&x<=limit;}
    constexpr bool VALID(const XYZ& q,int limit) noexcept {
        return BOUND(q.X,limit)&&BOUND(q.Y,limit)&&BOUND(q.Z,limit);
    }
    constexpr bool SAME(const XYZ& a,const XYZ& b) noexcept {
        return a.X==b.X&&a.Y==b.Y&&a.Z==b.Z;
    }
    // Quarter turn about Z, followed by reversible shear/lift.
    // Z retains the signed difference to the independent YIN reference.
    constexpr RESULT<XYZ> DUTCH_FOLD(const XYZ& yang,const XYZ& yin) noexcept {
        XYZ q;
        if(!VALID(yang,LIMIT)||!VALID(yin,LIMIT))return {q,EVIDENCE::REJECTED};
        q.X=-yang.Y;q.Y=yang.X;q.Z=yang.Z-yin.Z;
        return {q,EVIDENCE::VERIFIED};
    }
    constexpr RESULT<XYZ> REVERSE(const XYZ& q,const XYZ& yin) noexcept {
        XYZ r;
        if(!VALID(q,LIFT_LIMIT)||!VALID(yin,LIMIT))return {r,EVIDENCE::REJECTED};
        r.X=q.Y;r.Y=-q.X;r.Z=q.Z+yin.Z;
        return VALID(r,LIMIT)?RESULT<XYZ>{r,EVIDENCE::VERIFIED}:
            RESULT<XYZ>{XYZ{},EVIDENCE::REJECTED};
    }
    // Z lift for a planar source uses an independently retained YIN Z.
    // This is a coordinate embedding, not generation of new source information.
    constexpr RESULT<XYZ> TWIRL(const XYZ& q) noexcept {
        XYZ r;
        if(!VALID(q,LIFT_LIMIT))return {r,EVIDENCE::REJECTED};
        r.X=-q.Y;r.Y=q.X;r.Z=q.Z;return {r,EVIDENCE::VERIFIED};
    }
    struct CASCADE final {
        U32 STAR=0,VARIANTSTAR=0,XOR1=0,XAND=0,XOR2=0,RESIDUAL=0;
        U64 BROADCAST=0;
        EVIDENCE WITNESS=EVIDENCE::UNKNOWN;
    };
    // Five independent predicates must be asserted; complement symmetry alone
    // is insufficient. XAND is XNOR inside the five-bit domain.
    constexpr CASCADE XORXANDXOR(U32 star,U32 variant) noexcept {
        CASCADE c;
        if(star>MASK||variant>MASK){c.WITNESS=EVIDENCE::REJECTED;return c;}
        c.STAR=star;c.VARIANTSTAR=variant;
        c.XOR1=BOOLEANSTAR::XOR(star,variant);
        c.XAND=BOOLEANSTAR::XOR(BOOLEANSTAR::XOR(c.XOR1,MASK),MASK);
        c.XOR2=BOOLEANSTAR::XOR(c.XAND,0u);
        c.RESIDUAL=BOOLEANSTAR::XOR(c.XOR2,MASK);
        const bool valid=star==MASK&&variant==0&&c.RESIDUAL==0;
        c.BROADCAST=~0ULL*U64(valid);
        c.WITNESS=valid?EVIDENCE::VERIFIED:EVIDENCE::REJECTED;
        return c;
    }
    // A mathematical witness may pass while release remains HOLD.
    struct REPORT final {
        CASCADE LOGIC;
        EVIDENCE RELEASE=EVIDENCE::UNKNOWN;
    };
    constexpr REPORT VERIFY(const XYZ& yang,const XYZ& yin,const XYZ& observed,
        EVIDENCE tx,EVIDENCE rx) noexcept {
        REPORT r;
        const auto f=DUTCH_FOLD(yang,yin);
        const auto b=REVERSE(observed,yin);
        bool d1=true,d2=true,d3=true,d4=true,d5=true;
        d1 &= f.WITNESS==EVIDENCE::VERIFIED;
        d2 &= b.WITNESS==EVIDENCE::VERIFIED&&SAME(b.VALUE,yang);
        d3 &= SAME(f.VALUE,observed);
        d4 &= tx==EVIDENCE::VERIFIED;
        d5 &= rx==EVIDENCE::VERIFIED;
        const U32 star=U32(d1)|(U32(d2)<<1)|(U32(d3)<<2)|(U32(d4)<<3)|(U32(d5)<<4);
        r.LOGIC=XORXANDXOR(star,star^MASK);
        // No independent #03 or physical isolation receipt available here.
        return r;
    }
    constexpr bool BOOLEAN_FIXTURE() noexcept {
        bool hot=true;
        for(U32 a=0;a<=MASK;++a)for(U32 b=0;b<=MASK;++b){
            const auto c=XORXANDXOR(a,b);
            const bool expected=a==MASK&&b==0;
            hot &= c.XOR1==(a^b)&&c.XAND==(a^b)&&c.XOR2==(a^b)&&
                c.RESIDUAL==((a^b)^MASK)&&
                (c.BROADCAST==~0ULL)==expected&&
                (c.WITNESS==EVIDENCE::VERIFIED)==expected;
        }
        return hot&&XORXANDXOR(32,0).WITNESS==EVIDENCE::REJECTED;
    }
    constexpr bool GEOMETRY_FIXTURE() noexcept {
        bool hot=true;
        for(int x=-9;x<=9;++x)for(int y=-9;y<=9;++y)for(int z=-9;z<=9;++z){
            XYZ a;a.X=x;a.Y=y;a.Z=z;
            // Vary independent reference Z over boundary and neutral cases.
            for(int k=-9;k<=9;k+=9){
                XYZ b;b.Z=k;
                const auto f=DUTCH_FOLD(a,b);
                const auto r=REVERSE(f.VALUE,b);
                hot &= f.WITNESS==EVIDENCE::VERIFIED&&r.WITNESS==EVIDENCE::VERIFIED&&SAME(a,r.VALUE);
            }
            const auto q=TWIRL(TWIRL(TWIRL(TWIRL(a).VALUE).VALUE).VALUE);
            hot &= q.WITNESS==EVIDENCE::VERIFIED&&SAME(a,q.VALUE);
        }
        return hot;
    }
    // Split compile-time geometry into small chunks to keep native compiler
    // evaluation budgets bounded; full domain fixture remains callable.
    constexpr bool SLICE(int x) noexcept {
        bool hot=true;
        for(int y=-9;y<=9;++y)for(int z=-9;z<=9;++z){
            XYZ a;a.X=x;a.Y=y;a.Z=z;
            for(int k=-9;k<=9;k+=9){
                XYZ b;b.Z=k;
                const auto f=DUTCH_FOLD(a,b);const auto r=REVERSE(f.VALUE,b);
                hot &= f.WITNESS==EVIDENCE::VERIFIED&&r.WITNESS==EVIDENCE::VERIFIED&&SAME(a,r.VALUE);
            }
            hot &= SAME(a,TWIRL(TWIRL(TWIRL(TWIRL(a).VALUE).VALUE).VALUE).VALUE);
        }
        return hot;
    }
    static_assert(BOOLEAN_FIXTURE());
    static_assert(SLICE(-9));static_assert(SLICE(-8));static_assert(SLICE(-7));
    static_assert(SLICE(-6));static_assert(SLICE(-5));static_assert(SLICE(-4));
    static_assert(SLICE(-3));static_assert(SLICE(-2));static_assert(SLICE(-1));
    static_assert(SLICE(0));static_assert(SLICE(1));static_assert(SLICE(2));
    static_assert(SLICE(3));static_assert(SLICE(4));static_assert(SLICE(5));
    static_assert(SLICE(6));static_assert(SLICE(7));static_assert(SLICE(8));static_assert(SLICE(9));
    constexpr bool RECEIPT_FIXTURE() noexcept {
        XYZ a;a.X=7;a.Y=3;
        XYZ b;b.Z=4;
        const auto f=DUTCH_FOLD(a,b);
        const auto r=VERIFY(a,b,f.VALUE,EVIDENCE::VERIFIED,EVIDENCE::VERIFIED);
        XYZ corrupt=f.VALUE;corrupt.Z+=1;
        const auto bad=VERIFY(a,b,corrupt,EVIDENCE::VERIFIED,EVIDENCE::VERIFIED);
        const auto missing=VERIFY(a,b,f.VALUE,EVIDENCE::VERIFIED,EVIDENCE::UNKNOWN);
        return f.VALUE.X==-3&&f.VALUE.Y==7&&f.VALUE.Z==-4&&
            r.LOGIC.BROADCAST==~0ULL&&r.RELEASE==EVIDENCE::UNKNOWN&&
            bad.LOGIC.BROADCAST==0&&missing.LOGIC.BROADCAST==0;
    }
    static_assert(RECEIPT_FIXTURE());
    // No physical air gap, authenticated acquisition or #03 release inferred.
}

// SPDX-License-Identifier: 0BSD
// GLONASS-02-R1: successor, not mutation of frozen W01-W09 audit target.
// Full three-axis relative geometry; independent source records and receipt IDs.
// Structural custody is not cryptographic authentication or physical isolation.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::SYMBOLOGY::WONTHAIZER::R1 {
    inline constexpr bool AIRGAP=true,PREPRIMED=true;
    inline constexpr EVIDENCE NATIVE=EVIDENCE::UNKNOWN,CORE03=EVIDENCE::UNKNOWN,
        PHYSICAL_ISOLATION=EVIDENCE::UNKNOWN;
    constexpr EVIDENCE JOIN(EVIDENCE a,EVIDENCE b) noexcept {
        if(a==EVIDENCE::BREACHED||b==EVIDENCE::BREACHED)return EVIDENCE::BREACHED;
        if(a==EVIDENCE::REJECTED||b==EVIDENCE::REJECTED)return EVIDENCE::REJECTED;
        return a==EVIDENCE::VERIFIED&&b==EVIDENCE::VERIFIED?
            EVIDENCE::VERIFIED:EVIDENCE::UNKNOWN;
    }
    constexpr RESULT<XYZ> FOLD3(const XYZ& yang,const XYZ& yin) noexcept {
        XYZ q;
        if(!VALID(yang,LIMIT)||!VALID(yin,LIMIT))return {q,EVIDENCE::REJECTED};
        q.X=yin.Y-yang.Y;q.Y=yang.X-yin.X;q.Z=yang.Z-yin.Z;
        return {q,EVIDENCE::VERIFIED};
    }
    constexpr RESULT<XYZ> UNFOLD3(const XYZ& q,const XYZ& yin) noexcept {
        XYZ r;
        if(!VALID(q,LIFT_LIMIT)||!VALID(yin,LIMIT))return {r,EVIDENCE::REJECTED};
        r.X=q.Y+yin.X;r.Y=yin.Y-q.X;r.Z=q.Z+yin.Z;
        return VALID(r,LIMIT)?RESULT<XYZ>{r,EVIDENCE::VERIFIED}:
            RESULT<XYZ>{XYZ{},EVIDENCE::REJECTED};
    }
    enum class ROLE:U8 { YIN,YANG,RETURN };
    struct RECORD final {
        XYZ VALUE;
        U64 ID=0,ROUTE=0,SEQUENCE=0;
        ROLE KIND=ROLE::YIN;
        EVIDENCE SOURCE=EVIDENCE::UNKNOWN;
    };
    struct RECEIPT final {
        RECORD OBSERVED;
        U64 YIN_ID=0,YANG_ID=0;
    };
    constexpr EVIDENCE RECORD_STATE(const RECORD& r,ROLE role,int bound) noexcept {
        if(r.SOURCE==EVIDENCE::BREACHED)return EVIDENCE::BREACHED;
        if(r.SOURCE==EVIDENCE::REJECTED||r.KIND!=role||!VALID(r.VALUE,bound))
            return EVIDENCE::REJECTED;
        return r.ID&&r.ROUTE&&r.SEQUENCE?r.SOURCE:EVIDENCE::UNKNOWN;
    }
    // XAND is explicitly XNOR(a,b), not two unexplained complements.
    constexpr U32 XAND(U32 a,U32 b) noexcept {return (a^b)^MASK;}
    struct CHAIN final {
        U32 XOR1=0,XAND2=0,XOR3=0;
        EVIDENCE STATE=EVIDENCE::UNKNOWN;
    };
    constexpr CHAIN CASCADE3(U32 star,U32 variant) noexcept {
        CHAIN c;
        if(star>MASK||variant>MASK){c.STATE=EVIDENCE::REJECTED;return c;}
        c.XOR1=star^variant;
        c.XAND2=XAND(c.XOR1,MASK);
        c.XOR3=c.XAND2^0u;
        c.STATE=star==MASK&&variant==0&&c.XOR3==MASK?
            EVIDENCE::VERIFIED:EVIDENCE::REJECTED;
        return c;
    }
    struct REPORT final {
        EVIDENCE STAGE_TX[6]{},STAGE_RX[9]{};
        U32 STAR=0;
        U64 LOGICAL_CLEO=0;
        EVIDENCE LOGICAL=EVIDENCE::UNKNOWN,RELEASE=EVIDENCE::UNKNOWN;
    };
    constexpr EVIDENCE CHECK(bool value) noexcept {
        return value?EVIDENCE::VERIFIED:EVIDENCE::REJECTED;
    }
    // Six TX and nine RX local checks. External stage acquisition is pending.
    constexpr REPORT INSPECT(const RECORD& yin,const RECORD& yang,const RECEIPT& rx) noexcept {
        REPORT r;
        const auto& o=rx.OBSERVED;
        const auto y=RECORD_STATE(yin,ROLE::YIN,LIMIT);
        const auto a=RECORD_STATE(yang,ROLE::YANG,LIMIT);
        const auto b=RECORD_STATE(o,ROLE::RETURN,LIFT_LIMIT);
        const auto f=FOLD3(yang.VALUE,yin.VALUE);
        const auto u=UNFOLD3(o.VALUE,yin.VALUE);
        r.STAGE_TX[0]=y;r.STAGE_TX[1]=a;
        r.STAGE_TX[2]=yin.ID&&yang.ID?CHECK(yin.ID!=yang.ID):EVIDENCE::UNKNOWN;
        r.STAGE_TX[3]=yin.ROUTE&&yang.ROUTE?CHECK(yin.ROUTE==yang.ROUTE):EVIDENCE::UNKNOWN;
        r.STAGE_TX[4]=yin.SEQUENCE&&yang.SEQUENCE?CHECK(yin.SEQUENCE==yang.SEQUENCE):EVIDENCE::UNKNOWN;
        r.STAGE_TX[5]=f.WITNESS;
        r.STAGE_RX[0]=b;
        r.STAGE_RX[1]=o.ID&&yin.ID&&yang.ID?CHECK(o.ID!=yin.ID&&o.ID!=yang.ID):EVIDENCE::UNKNOWN;
        r.STAGE_RX[2]=rx.YIN_ID&&yin.ID?CHECK(rx.YIN_ID==yin.ID):EVIDENCE::UNKNOWN;
        r.STAGE_RX[3]=rx.YANG_ID&&yang.ID?CHECK(rx.YANG_ID==yang.ID):EVIDENCE::UNKNOWN;
        r.STAGE_RX[4]=o.ROUTE&&yang.ROUTE?CHECK(o.ROUTE==yang.ROUTE):EVIDENCE::UNKNOWN;
        r.STAGE_RX[5]=o.SEQUENCE&&yang.SEQUENCE?CHECK(o.SEQUENCE==yang.SEQUENCE):EVIDENCE::UNKNOWN;
        r.STAGE_RX[6]=JOIN(JOIN(JOIN(y,a),b),CHECK(SAME(f.VALUE,o.VALUE)));
        r.STAGE_RX[7]=JOIN(JOIN(JOIN(y,a),b),JOIN(u.WITNESS,CHECK(SAME(u.VALUE,yang.VALUE))));
        r.STAGE_RX[8]=JOIN(r.STAGE_RX[2],r.STAGE_RX[3]);
        EVIDENCE tx=EVIDENCE::VERIFIED,ret=EVIDENCE::VERIFIED;
        for(U32 i=0;i<6;++i)tx=JOIN(tx,r.STAGE_TX[i]);
        for(U32 i=0;i<9;++i)ret=JOIN(ret,r.STAGE_RX[i]);
        bool d1=true,d2=true,d3=true,d4=true,d5=true;
        d1 &= tx==EVIDENCE::VERIFIED;
        d2 &= ret==EVIDENCE::VERIFIED;
        d3 &= f.WITNESS==EVIDENCE::VERIFIED&&SAME(f.VALUE,o.VALUE);
        d4 &= u.WITNESS==EVIDENCE::VERIFIED&&SAME(u.VALUE,yang.VALUE);
        d5 &= y==EVIDENCE::VERIFIED&&a==EVIDENCE::VERIFIED&&b==EVIDENCE::VERIFIED;
        r.STAR=U32(d1)|(U32(d2)<<1)|(U32(d3)<<2)|(U32(d4)<<3)|(U32(d5)<<4);
        r.LOGICAL=JOIN(tx,ret);
        if(r.LOGICAL==EVIDENCE::VERIFIED)r.LOGICAL=CASCADE3(r.STAR,r.STAR^MASK).STATE;
        r.LOGICAL_CLEO=~0ULL*U64(r.LOGICAL==EVIDENCE::VERIFIED);
        // No caller-supplied enum can authorize physical release.
        r.RELEASE=JOIN(r.LOGICAL,JOIN(NATIVE,JOIN(CORE03,PHYSICAL_ISOLATION)));
        return r;
    }
    // Exploratory whole-heart outline: closed integer polygon with paired
    // depth layers. This is not a continuous spiral or anatomical model.
    constexpr XYZ HEART(U32 index,bool rear) noexcept {
        XYZ p;
        switch(index){
        case 0:p.Y=2;break;
        case 1:p.X=2;p.Y=4;break;
        case 2:p.X=4;p.Y=3;break;
        case 3:p.X=4;p.Y=0;break;
        case 4:p.Y=-4;break;
        case 5:p.X=-4;break;
        case 6:p.X=-4;p.Y=3;break;
        case 7:p.X=-2;p.Y=4;break;
        default:return p;
        }
        p.Z=rear?-1:1;return p;
    }
    constexpr bool FIXTURE() noexcept {
        bool hot=true;
        RECORD y,a;y.ID=1;y.ROUTE=7;y.SEQUENCE=3;y.SOURCE=EVIDENCE::VERIFIED;
        y.VALUE.X=1;y.VALUE.Y=2;y.VALUE.Z=4;
        a=y;a.ID=2;a.KIND=ROLE::YANG;a.VALUE.X=7;a.VALUE.Y=3;a.VALUE.Z=0;
        const auto f=FOLD3(a.VALUE,y.VALUE);
        RECEIPT r;r.OBSERVED=a;r.OBSERVED.ID=3;r.OBSERVED.KIND=ROLE::RETURN;
        r.OBSERVED.VALUE=f.VALUE;r.YIN_ID=1;r.YANG_ID=2;
        hot &= f.VALUE.X==-1&&f.VALUE.Y==6&&f.VALUE.Z==-4;
        hot &= INSPECT(y,a,r).LOGICAL_CLEO==~0ULL&&INSPECT(y,a,r).RELEASE==EVIDENCE::UNKNOWN;
        r.YIN_ID=2;hot &= INSPECT(y,a,r).LOGICAL==EVIDENCE::REJECTED;r.YIN_ID=1;
        r.OBSERVED.SOURCE=EVIDENCE::BREACHED;hot &= INSPECT(y,a,r).LOGICAL==EVIDENCE::BREACHED;
        r.OBSERVED.SOURCE=EVIDENCE::UNKNOWN;hot &= INSPECT(y,a,r).LOGICAL==EVIDENCE::UNKNOWN;
        r.OBSERVED.SOURCE=EVIDENCE::VERIFIED;
        y.VALUE.X++;hot &= INSPECT(y,a,r).LOGICAL==EVIDENCE::REJECTED;y.VALUE.X--;
        y.VALUE.Y++;hot &= INSPECT(y,a,r).LOGICAL==EVIDENCE::REJECTED;y.VALUE.Y--;
        y.VALUE.Z++;hot &= INSPECT(y,a,r).LOGICAL==EVIDENCE::REJECTED;y.VALUE.Z--;
        for(U32 i=0;i<8;++i)for(U32 z=0;z<2;++z){
            const auto h=HEART(i,z!=0);const auto q=FOLD3(h,y.VALUE);
            hot &= q.WITNESS==EVIDENCE::VERIFIED&&SAME(UNFOLD3(q.VALUE,y.VALUE).VALUE,h);
        }
        for(U32 i=0;i<=MASK;++i)for(U32 j=0;j<=MASK;++j)
            hot &= (CASCADE3(i,j).STATE==EVIDENCE::VERIFIED)==(i==MASK&&j==0);
        return hot;
    }
    static_assert(FIXTURE());
    // W01/W02/W03 remain HOLD; W04 structural only; W05 diagnostics preserved;
    // W06 all axes used; W07 XNOR explicit but algebraic cancellation remains;
    // W08 exploratory outline; W09 local stages only, no native I/O.
}

// SPDX-License-Identifier: 0BSD
// GLONASS-03 FIVEHAND: ordered Gray cycle and separately supplied fifth witness.
// The four-state XOR is zero; the fifth witness is NOT inferred from that zero.
// Absolute source snapshot is compared separately from relative geometry.
// Structural receipts are not authenticated acquisition, replay protection or release.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::SYMBOLOGY::FIVEHAND {
    namespace W=WONTHAIZER;
    namespace R=WONTHAIZER::R1;
    inline constexpr bool AIRGAP=true,PREPRIMED=true,PRESERVE_SOURCE=true;
    inline constexpr EVIDENCE NATIVE_EVIDENCE=EVIDENCE::UNKNOWN;
    inline constexpr EVIDENCE AUTHENTICATED_EVIDENCE=EVIDENCE::UNKNOWN;
    inline constexpr EVIDENCE PHYSICAL_EVIDENCE=EVIDENCE::UNKNOWN;
    enum class CLASS:U8 { KERNEL,ODD,INVALID };
    constexpr CLASS PARITY(U32 x) noexcept {
        if(x>3)return CLASS::INVALID;
        return ((x^(x>>1))&1u)?CLASS::ODD:CLASS::KERNEL;
    }
    constexpr RESULT<U32> FUSION(U32 a,U32 b) noexcept {
        return a<=3&&b<=3?RESULT<U32>{a^b,EVIDENCE::VERIFIED}:
            RESULT<U32>{0,EVIDENCE::REJECTED};
    }
    constexpr RESULT<U32> GRAY(U32 i) noexcept {
        return i<4?RESULT<U32>{i^(i>>1),EVIDENCE::VERIFIED}:
            RESULT<U32>{0,EVIDENCE::REJECTED};
    }
    constexpr bool EDGE(U32 a,U32 b) noexcept {
        return a<=3&&b<=3&&((a^b)==1||(a^b)==2);
    }
    struct HAND final {
        U32 VALUE=0;
        U64 ID=0,ROUTE=0,SEQUENCE=0;
        EVIDENCE SOURCE=EVIDENCE::UNKNOWN;
    };
    struct BUNDLE final { HAND H[5]{}; };
    struct REPORT final {
        U32 NICE_RESIDUAL=0,KIND_RESIDUAL=0,CYCLE_XOR=0;
        U32 MISMATCH=0;
        bool NICE=false,KIND=false,HALO=false;
        U64 CLEO=0;
        EVIDENCE STATE=EVIDENCE::UNKNOWN;
    };
    constexpr EVIDENCE HAND_STATE(const HAND& h) noexcept {
        if(h.SOURCE==EVIDENCE::BREACHED)return EVIDENCE::BREACHED;
        if(h.SOURCE==EVIDENCE::REJECTED)return EVIDENCE::REJECTED;
        if(h.SOURCE!=EVIDENCE::VERIFIED)return EVIDENCE::UNKNOWN;
        if(h.VALUE>3)return EVIDENCE::REJECTED;
        return h.ID&&h.ROUTE&&h.SEQUENCE?EVIDENCE::VERIFIED:EVIDENCE::UNKNOWN;
    }
    constexpr REPORT INSPECT(const BUNDLE& b) noexcept {
        REPORT r;EVIDENCE state=EVIDENCE::VERIFIED;
        for(U32 i=0;i<5;++i)state=R::JOIN(state,HAND_STATE(b.H[i]));
        // Compare only independently available records; missing placeholders
        // must not be diagnosed as corrupt values.
        for(U32 i=0;i<5;++i)for(U32 j=i+1;j<5;++j){
            if(HAND_STATE(b.H[i])!=EVIDENCE::VERIFIED||
               HAND_STATE(b.H[j])!=EVIDENCE::VERIFIED)continue;
            if(b.H[i].ID==b.H[j].ID)r.MISMATCH|=1u;
            if(b.H[i].ROUTE!=b.H[j].ROUTE)r.MISMATCH|=2u;
            if(b.H[i].SEQUENCE!=b.H[j].SEQUENCE)r.MISMATCH|=4u;
        }
        if(r.MISMATCH)state=R::JOIN(state,EVIDENCE::REJECTED);
        if(state!=EVIDENCE::VERIFIED){r.STATE=state;return r;}
        bool gray=true;
        for(U32 i=0;i<4;++i){
            gray &= b.H[i].VALUE==GRAY(i).VALUE&&EDGE(b.H[i].VALUE,b.H[(i+1)%4].VALUE);
            r.CYCLE_XOR^=b.H[i].VALUE;
        }
        const U32 a=FUSION(b.H[0].VALUE,b.H[2].VALUE).VALUE;
        const U32 k=FUSION(b.H[1].VALUE,b.H[3].VALUE).VALUE;
        r.NICE_RESIDUAL=a^b.H[4].VALUE;
        r.KIND_RESIDUAL=k^b.H[4].VALUE;
        r.NICE=r.NICE_RESIDUAL==0;r.KIND=r.KIND_RESIDUAL==0;
        r.HALO=gray&&r.CYCLE_XOR==0&&r.NICE&&r.KIND;
        if(!gray)r.MISMATCH|=8u;
        if(!r.NICE)r.MISMATCH|=16u;
        if(!r.KIND)r.MISMATCH|=32u;
        r.CLEO=~0ULL*U64(r.HALO);
        r.STATE=r.HALO?EVIDENCE::VERIFIED:EVIDENCE::REJECTED;return r;
    }
    // Snapshot must be retained from an independently qualified source.
    // This value type by itself does not make the snapshot immutable/authentic.
    struct ANCHOR final {
        R::RECORD YIN,YANG;
        U64 ID=0;
        EVIDENCE SOURCE=EVIDENCE::UNKNOWN;
    };
    constexpr bool SAME_RECORD(const R::RECORD& a,const R::RECORD& b) noexcept {
        return W::SAME(a.VALUE,b.VALUE)&&a.ID==b.ID&&a.ROUTE==b.ROUTE&&
            a.SEQUENCE==b.SEQUENCE&&a.KIND==b.KIND;
    }
    struct CORE_REPORT final {
        REPORT HANDS;
        R::REPORT GEOMETRY;
        EVIDENCE ABSOLUTE=EVIDENCE::UNKNOWN,CORE=EVIDENCE::UNKNOWN,
            RELEASE=EVIDENCE::UNKNOWN;
        U64 CLEO=0;
    };
    constexpr CORE_REPORT BIND(const BUNDLE& b,const ANCHOR& anchor,
        const R::RECORD& yin,const R::RECORD& yang,const R::RECEIPT& rx) noexcept {
        CORE_REPORT c;c.HANDS=INSPECT(b);
        EVIDENCE source=R::JOIN(R::JOIN(HAND_STATE(b.H[4]),
            R::RECORD_STATE(yin,R::ROLE::YIN,W::LIMIT)),
            R::JOIN(R::RECORD_STATE(yang,R::ROLE::YANG,W::LIMIT),
            R::RECORD_STATE(rx.OBSERVED,R::ROLE::RETURN,W::LIFT_LIMIT)));
        // Preserve missing observation diagnostics without comparing placeholders.
        if(source==EVIDENCE::VERIFIED)c.GEOMETRY=R::INSPECT(yin,yang,rx);
        else c.GEOMETRY.LOGICAL=source;
        c.ABSOLUTE=R::JOIN(anchor.SOURCE,R::JOIN(
            R::RECORD_STATE(anchor.YIN,R::ROLE::YIN,W::LIMIT),
            R::RECORD_STATE(anchor.YANG,R::ROLE::YANG,W::LIMIT)));
        c.ABSOLUTE=R::JOIN(c.ABSOLUTE,source);
        if(c.ABSOLUTE==EVIDENCE::VERIFIED){
            if(!anchor.ID)c.ABSOLUTE=EVIDENCE::UNKNOWN;
            else {
                bool distinct=anchor.ID!=yin.ID&&anchor.ID!=yang.ID&&anchor.ID!=rx.OBSERVED.ID;
                for(U32 i=0;i<5;++i)distinct &= anchor.ID!=b.H[i].ID;
                c.ABSOLUTE=R::CHECK(distinct&&SAME_RECORD(anchor.YIN,yin)&&
                    SAME_RECORD(anchor.YANG,yang));
            }
        }
        EVIDENCE link=source;
        if(link==EVIDENCE::VERIFIED){
            bool hot=true;
            for(U32 i=0;i<5;++i){
                const auto& h=b.H[i];
                hot &= h.ROUTE==yin.ROUTE&&h.SEQUENCE==yin.SEQUENCE&&
                    h.ID!=yin.ID&&h.ID!=yang.ID&&h.ID!=rx.OBSERVED.ID;
            }
            link=R::JOIN(c.HANDS.STATE,R::CHECK(hot));
        }
        c.CORE=R::JOIN(R::JOIN(c.HANDS.STATE,c.GEOMETRY.LOGICAL),
            R::JOIN(c.ABSOLUTE,link));
        c.CLEO=~0ULL*U64(c.CORE==EVIDENCE::VERIFIED);
        c.RELEASE=R::JOIN(c.CORE,R::JOIN(NATIVE_EVIDENCE,
            R::JOIN(AUTHENTICATED_EVIDENCE,PHYSICAL_EVIDENCE)));
        return c;
    }
    constexpr BUNDLE SAMPLE() noexcept {
        BUNDLE b;
        for(U32 i=0;i<5;++i){
            b.H[i].VALUE=i<4?GRAY(i).VALUE:3u;b.H[i].ID=10+i;
            b.H[i].ROUTE=7;b.H[i].SEQUENCE=3;b.H[i].SOURCE=EVIDENCE::VERIFIED;
        }
        return b;
    }
    constexpr bool FIXTURE() noexcept {
        bool hot=true;
        for(U32 a=0;a<4;++a)for(U32 b=0;b<4;++b){
            const auto q=FUSION(a,b);
            hot &= q.WITNESS==EVIDENCE::VERIFIED&&FUSION(q.VALUE,b).VALUE==a;
            hot &= (PARITY(q.VALUE)==CLASS::ODD)==
                ((PARITY(a)==CLASS::ODD)!=(PARITY(b)==CLASS::ODD));
        }
        hot &= FUSION(4,0).WITNESS==EVIDENCE::REJECTED&&GRAY(4).WITNESS==EVIDENCE::REJECTED;
        auto b=SAMPLE();hot &= INSPECT(b).HALO;
        for(U32 v=0;v<4;++v){b.H[4].VALUE=v;hot &= INSPECT(b).HALO==(v==3);}
        b=SAMPLE();b.H[4].SOURCE=EVIDENCE::UNKNOWN;b.H[4].VALUE=99;
        hot &= INSPECT(b).STATE==EVIDENCE::UNKNOWN;
        b=SAMPLE();b.H[4].ID=b.H[0].ID;hot &= INSPECT(b).STATE==EVIDENCE::REJECTED;
        b=SAMPLE();
        R::RECORD y,a;y.ID=1;y.ROUTE=7;y.SEQUENCE=3;y.SOURCE=EVIDENCE::VERIFIED;
        y.VALUE.X=1;y.VALUE.Y=2;y.VALUE.Z=4;
        a=y;a.ID=2;a.KIND=R::ROLE::YANG;a.VALUE.X=7;a.VALUE.Y=3;a.VALUE.Z=0;
        R::RECEIPT rx;rx.OBSERVED=a;rx.OBSERVED.ID=3;rx.OBSERVED.KIND=R::ROLE::RETURN;
        rx.OBSERVED.VALUE=R::FOLD3(a.VALUE,y.VALUE).VALUE;rx.YIN_ID=1;rx.YANG_ID=2;
        ANCHOR s;s.YIN=y;s.YANG=a;s.ID=20;s.SOURCE=EVIDENCE::VERIFIED;
        const auto good=BIND(b,s,y,a,rx);
        hot &= good.CORE==EVIDENCE::VERIFIED&&good.RELEASE==EVIDENCE::UNKNOWN&&good.CLEO==~0ULL;
        y.VALUE.X++;a.VALUE.X++;
        hot &= BIND(b,s,y,a,rx).ABSOLUTE==EVIDENCE::REJECTED;
        y.VALUE.X--;a.VALUE.X--;
        rx.OBSERVED.SOURCE=EVIDENCE::UNKNOWN;rx.OBSERVED.VALUE=W::XYZ{};
        hot &= BIND(b,s,y,a,rx).CORE==EVIDENCE::UNKNOWN;
        rx.OBSERVED.SOURCE=EVIDENCE::BREACHED;
        return hot&&BIND(b,s,y,a,rx).CORE==EVIDENCE::BREACHED;
    }
    static_assert(FIXTURE());
    // R1 remains immutable; use BIND for the additional #03 structural core.
    // No P=NP claim, no physical isolation or independently authenticated anchor.
}

// SPDX-License-Identifier: 0BSD
// GLONASS-05: equal-vertex tetrahedral PYRAMID, exact GYROCOPTIC projection.
// Related but distinct source contracts (unchanged):
// shared/STAR.hpp blob 8608900df84356b2f7a32e5cdfe7d106b2a293fd
// shared/xdr_rdx_fold_tork.hpp blob aa332f2425f101356873cf158b677d78d9bc2852
// shared/TALON.hpp blob c514cb841c661b43be7907d1fee31bb9c70af8a3
// No canonical GYROCOPTIC definition found; this is an exploratory adapter.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::SYMBOLOGY::GYROCOPTIC {
    namespace W=WONTHAIZER;
    namespace R=WONTHAIZER::R1;
    namespace F=FIVEHAND;
    inline constexpr U32 VERTICES=4,EDGES=6,FACES=4;
    inline constexpr bool AIRGAP=true,PRESERVE_IDENTITY=true,NO_PRIVILEGED_APEX=true;
    inline constexpr EVIDENCE NATIVE_EVIDENCE=EVIDENCE::UNKNOWN;
    inline constexpr EVIDENCE PHYSICAL_EVIDENCE=EVIDENCE::UNKNOWN;
    enum class CHANNEL:U8 { PACKER,FPHREAKER,CARRIER,MODULATOR };
    enum class AXIS:U8 { X,Y,Z };
    struct VERTEX final {
        W::XYZ POINT;
        CHANNEL KIND=CHANNEL::PACKER;
        U64 ID=0;
    };
    struct PYRAMID final { VERTEX V[VERTICES]{}; };
    constexpr PYRAMID SEED() noexcept {
        PYRAMID p;
        p.V[0].POINT.X=1;p.V[0].POINT.Y=1;p.V[0].POINT.Z=1;
        p.V[1].POINT.X=1;p.V[1].POINT.Y=-1;p.V[1].POINT.Z=-1;
        p.V[2].POINT.X=-1;p.V[2].POINT.Y=1;p.V[2].POINT.Z=-1;
        p.V[3].POINT.X=-1;p.V[3].POINT.Y=-1;p.V[3].POINT.Z=1;
        for(U32 i=0;i<VERTICES;++i){p.V[i].KIND=static_cast<CHANNEL>(i);p.V[i].ID=i+1;}
        return p;
    }
    constexpr int DIST2(const W::XYZ& a,const W::XYZ& b) noexcept {
        const int x=a.X-b.X,y=a.Y-b.Y,z=a.Z-b.Z;
        return x*x+y*y+z*z;
    }
    constexpr bool VALID(const PYRAMID& p) noexcept {
        bool hot=true;int x=0,y=0,z=0;U32 seen=0;
        for(U32 i=0;i<VERTICES;++i){
            const auto& v=p.V[i];
            if(!W::VALID(v.POINT,1)||!v.ID||U32(v.KIND)>=VERTICES)return false;
            if(v.POINT.X==0||v.POINT.Y==0||v.POINT.Z==0)return false;
            const U32 bit=1u<<U32(v.KIND);
            if(seen&bit)return false;
            seen|=bit;x+=v.POINT.X;y+=v.POINT.Y;z+=v.POINT.Z;
        }
        for(U32 i=0;i<VERTICES;++i)for(U32 j=i+1;j<VERTICES;++j)
            hot &= p.V[i].ID!=p.V[j].ID&&DIST2(p.V[i].POINT,p.V[j].POINT)==8;
        return hot&&seen==15&&x==0&&y==0&&z==0;
    }
    constexpr bool SAME(const PYRAMID& a,const PYRAMID& b) noexcept {
        bool hot=true;
        for(U32 i=0;i<VERTICES;++i)
            hot &= W::SAME(a.V[i].POINT,b.V[i].POINT)&&a.V[i].KIND==b.V[i].KIND&&a.V[i].ID==b.V[i].ID;
        return hot;
    }
    constexpr bool VALID_AXIS(AXIS a) noexcept {return a==AXIS::X||a==AXIS::Y||a==AXIS::Z;}
    constexpr W::XYZ QUARTER(W::XYZ p,AXIS a,bool reverse) noexcept {
        W::XYZ q;
        const int s=reverse?-1:1;
        switch(a){
        case AXIS::X:q.X=p.X;q.Y=-s*p.Z;q.Z=s*p.Y;break;
        case AXIS::Y:q.X=s*p.Z;q.Y=p.Y;q.Z=-s*p.X;break;
        case AXIS::Z:q.X=-s*p.Y;q.Y=s*p.X;q.Z=p.Z;break;
        default:break;
        }
        return q;
    }
    constexpr RESULT<PYRAMID> ROTATE(const PYRAMID& p,AXIS a,bool reverse=false) noexcept {
        PYRAMID q;
        if(!VALID(p)||!VALID_AXIS(a))return {q,EVIDENCE::REJECTED};
        q=p;
        for(U32 i=0;i<VERTICES;++i)q.V[i].POINT=QUARTER(p.V[i].POINT,a,reverse);
        return {q,VALID(q)?EVIDENCE::VERIFIED:EVIDENCE::REJECTED};
    }
    // Exact projection with a retained depth coordinate. Dropping depth
    // is not a reversible representation of general 3D coordinates.
    struct PLANE final {
        int U=0,V=0,DEPTH=0;
        CHANNEL KIND=CHANNEL::PACKER;
        U64 ID=0;
    };
    struct FOLDED final {PLANE P[VERTICES]{};AXIS VIEW=AXIS::Z;};
    constexpr RESULT<FOLDED> PROJECT(const PYRAMID& p,AXIS view) noexcept {
        FOLDED f;f.VIEW=view;
        if(!VALID(p)||!VALID_AXIS(view))return {f,EVIDENCE::REJECTED};
        for(U32 i=0;i<VERTICES;++i){
            const auto& a=p.V[i];auto& b=f.P[i];
            b.KIND=a.KIND;b.ID=a.ID;
            switch(view){
            case AXIS::X:b.U=a.POINT.Y;b.V=a.POINT.Z;b.DEPTH=a.POINT.X;break;
            case AXIS::Y:b.U=a.POINT.Z;b.V=a.POINT.X;b.DEPTH=a.POINT.Y;break;
            case AXIS::Z:b.U=a.POINT.X;b.V=a.POINT.Y;b.DEPTH=a.POINT.Z;break;
            default:break;
            }
        }
        return {f,EVIDENCE::VERIFIED};
    }
    constexpr RESULT<PYRAMID> RECONSTRUCT(const FOLDED& f) noexcept {
        PYRAMID p;
        if(!VALID_AXIS(f.VIEW))return {p,EVIDENCE::REJECTED};
        for(U32 i=0;i<VERTICES;++i){
            const auto& a=f.P[i];auto& b=p.V[i];
            b.KIND=a.KIND;b.ID=a.ID;
            switch(f.VIEW){
            case AXIS::X:b.POINT.X=a.DEPTH;b.POINT.Y=a.U;b.POINT.Z=a.V;break;
            case AXIS::Y:b.POINT.X=a.V;b.POINT.Y=a.DEPTH;b.POINT.Z=a.U;break;
            case AXIS::Z:b.POINT.X=a.U;b.POINT.Y=a.V;b.POINT.Z=a.DEPTH;break;
            default:break;
            }
        }
        return VALID(p)?RESULT<PYRAMID>{p,EVIDENCE::VERIFIED}:RESULT<PYRAMID>{PYRAMID{},EVIDENCE::REJECTED};
    }
    // TALON reference: exact complementary partition, 89+55=144.
    // Golden-ratio approximation is rational; no transcendental claim.
    // Keep source span as two numerators over common denominator 144.
    struct TALON_SPLIT final {U64 A=0,B=0;static constexpr U32 DEN=144;};
    constexpr RESULT<TALON_SPLIT> TALON(U64 span) noexcept {
        TALON_SPLIT t;
        if(span>(~0ULL)/144ULL)return {t,EVIDENCE::REJECTED};
        t.A=span*89ULL;t.B=span*55ULL;return {t,EVIDENCE::VERIFIED};
    }
    constexpr RESULT<U64> JOIN_TALON(const TALON_SPLIT& t) noexcept {
        if(t.A>(~0ULL)-t.B||t.A%89ULL||t.B%55ULL||t.A/89ULL!=t.B/55ULL)
            return {0,EVIDENCE::REJECTED};
        return {(t.A+t.B)/TALON_SPLIT::DEN,EVIDENCE::VERIFIED};
    }
    struct REPORT final {
        EVIDENCE GEOMETRY=EVIDENCE::UNKNOWN,CORE=EVIDENCE::UNKNOWN,RELEASE=EVIDENCE::UNKNOWN;
        U64 CLEO=0;
    };
    // Recompute the core from inputs rather than admitting a bare true flag.
    constexpr REPORT BIND(const PYRAMID& source,const FOLDED& observed,
        const F::BUNDLE& hands,const F::ANCHOR& anchor,const R::RECORD& yin,
        const R::RECORD& yang,const R::RECEIPT& rx,EVIDENCE observation) noexcept {
        REPORT r;
        if(observation==EVIDENCE::VERIFIED){
            const auto p=RECONSTRUCT(observed);
            r.GEOMETRY=R::CHECK(VALID(source)&&p.WITNESS==EVIDENCE::VERIFIED&&SAME(source,p.VALUE));
        }else r.GEOMETRY=R::JOIN(observation,EVIDENCE::UNKNOWN);
        const auto core=F::BIND(hands,anchor,yin,yang,rx);
        r.CORE=R::JOIN(r.GEOMETRY,core.CORE);
        r.CLEO=~0ULL*U64(r.CORE==EVIDENCE::VERIFIED);
        r.RELEASE=R::JOIN(r.CORE,R::JOIN(core.RELEASE,R::JOIN(NATIVE_EVIDENCE,PHYSICAL_EVIDENCE)));
        return r;
    }
    constexpr bool FIXTURE() noexcept {
        bool hot=true;const auto p=SEED();
        hot &= VALID(p);
        for(U32 i=0;i<3;++i){
            const auto a=static_cast<AXIS>(i);
            auto q=p;
            for(U32 j=0;j<4;++j){
                const auto t=ROTATE(q,a);
                hot &= t.WITNESS==EVIDENCE::VERIFIED;
                const auto b=ROTATE(t.VALUE,a,true);
                hot &= b.WITNESS==EVIDENCE::VERIFIED&&SAME(b.VALUE,q);
                for(U32 k=0;k<3;++k){
                    const auto f=PROJECT(t.VALUE,static_cast<AXIS>(k));
                    const auto r=RECONSTRUCT(f.VALUE);
                    hot &= f.WITNESS==EVIDENCE::VERIFIED&&r.WITNESS==EVIDENCE::VERIFIED&&SAME(t.VALUE,r.VALUE);
                }
                q=t.VALUE;
            }
            hot &= SAME(p,q);
        }
        const auto f=PROJECT(p,AXIS::Z);
        auto bad=f.VALUE;bad.P[0].DEPTH=0;
        hot &= RECONSTRUCT(bad).WITNESS==EVIDENCE::REJECTED;
        bad=f.VALUE;bad.P[1].ID=bad.P[0].ID;
        hot &= RECONSTRUCT(bad).WITNESS==EVIDENCE::REJECTED;
        for(U64 i=0;i<=144;++i){
            const auto t=TALON(i);const auto j=JOIN_TALON(t.VALUE);
            hot &= t.WITNESS==EVIDENCE::VERIFIED&&j.WITNESS==EVIDENCE::VERIFIED&&j.VALUE==i;
        }
        return hot&&TALON(~0ULL).WITNESS==EVIDENCE::REJECTED&&
            ROTATE(p,static_cast<AXIS>(3)).WITNESS==EVIDENCE::REJECTED;
    }
    static_assert(FIXTURE());
    // No waveform synthesis, physical folding, cryptography or native release.
}

// SPDX-License-Identifier: 0BSD
// UZUMAKI8 LAB / GLONASS-01: exploratory calorimetry, not measured combustion.
// Eight nonoverlapping time intervals; spatial spiral is a separate hypothesis.
// Energy boundary includes net storage, sample transfer and environmental loss.
// All quantities in integer millijoules; resolution/uncertainty remains external.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::LAB::UZUMAKI8 {
    namespace J=SYMBOLOGY::JEWEL;
    namespace R=SYMBOLOGY::WONTHAIZER::R1;
    inline constexpr U32 DEPTH=8,CALORIE_MJ=4184,KCAL_MJ=4184000;
    inline constexpr bool REQUIRE_MEASUREMENT=true,CONSERVE_ENERGY=true;
    inline constexpr EVIDENCE NATIVE_EVIDENCE=EVIDENCE::UNKNOWN;
    inline constexpr EVIDENCE PHYSICAL_EVIDENCE=EVIDENCE::UNKNOWN;
    enum class ORIGIN:U8 { SYNTHETIC,MEASURED };
    struct INTERVAL final {
        U64 ID=0,BEGIN=0,END=0;
        U64 RELEASED=0,ABSORBED=0,LOSS=0;
        J::BIPOLAR STORAGE;
        EVIDENCE SOURCE=EVIDENCE::UNKNOWN;
    };
    struct RUN final {
        INTERVAL STAGE[DEPTH]{};
        ORIGIN KIND=ORIGIN::SYNTHETIC;
    };
    struct REPORT final {
        bool NICE=true,KIND=true;
        U32 COVERAGE=0;
        EVIDENCE GEOMETRY=EVIDENCE::UNKNOWN,BALANCE=EVIDENCE::UNKNOWN;
        J::VARIANCE RESIDUAL_VARIANCE;
        U64 RELEASED=0;
        EVIDENCE HALO=EVIDENCE::UNKNOWN,PHYSICAL=EVIDENCE::UNKNOWN;
    };
    constexpr bool ADD64(U64& a,U64 b) noexcept {
        if(a>J::MAXIMUM-b)return false;
        a+=b;return true;
    }
    // Signed residual = released - absorbed - loss - net storage increase.
    // Positive storage is YIN; negative storage is YANG. No unsigned wrap.
    constexpr RESULT<J::BIPOLAR> RESIDUAL(const INTERVAL& s) noexcept {
        J::BIPOLAR q;
        const auto e=R::JOIN(s.SOURCE,s.STORAGE.WITNESS);
        if(e!=EVIDENCE::VERIFIED)return {q,e};
        if(!J::VALID(s.STORAGE))return {q,EVIDENCE::REJECTED};
        U64 incoming=s.RELEASED,outgoing=s.ABSORBED;
        bool hot=true;hot &= ADD64(outgoing,s.LOSS);
        if(s.STORAGE.SIGN==J::POLARITY::YIN)hot &= ADD64(outgoing,s.STORAGE.MAGNITUDE);
        if(s.STORAGE.SIGN==J::POLARITY::YANG)hot &= ADD64(incoming,s.STORAGE.MAGNITUDE);
        if(!hot)return {q,EVIDENCE::REJECTED};
        q.MAGNITUDE=incoming>=outgoing?incoming-outgoing:outgoing-incoming;
        q.SIGN=q.MAGNITUDE==0?J::POLARITY::NEUTRAL:
            incoming>outgoing?J::POLARITY::YIN:J::POLARITY::YANG;
        q.WITNESS=EVIDENCE::VERIFIED;return {q,EVIDENCE::VERIFIED};
    }
    constexpr REPORT INSPECT(const RUN& run) noexcept {
        REPORT r;
        EVIDENCE geometry=EVIDENCE::VERIFIED,balance=EVIDENCE::VERIFIED;
        J::BIPOLAR residuals[DEPTH]{};
        if(run.KIND!=ORIGIN::SYNTHETIC&&run.KIND!=ORIGIN::MEASURED){
            r.GEOMETRY=EVIDENCE::REJECTED;r.HALO=EVIDENCE::REJECTED;
            r.NICE=false;r.KIND=false;return r;
        }
        for(U32 i=0;i<DEPTH;++i){
            const auto& s=run.STAGE[i];
            geometry=R::JOIN(geometry,s.SOURCE);
            if(s.SOURCE==EVIDENCE::VERIFIED){
                bool valid=true;valid &= s.ID!=0&&s.BEGIN<s.END;
                for(U32 j=0;j<i;++j)if(run.STAGE[j].SOURCE==EVIDENCE::VERIFIED){
                    valid &= s.ID!=run.STAGE[j].ID&&run.STAGE[j].END<=s.BEGIN;
                }
                geometry=R::JOIN(geometry,R::CHECK(valid));
                if(valid)r.COVERAGE|=1u<<i;
                if(!ADD64(r.RELEASED,s.RELEASED))geometry=R::JOIN(geometry,EVIDENCE::REJECTED);
            }
            const auto q=RESIDUAL(s);
            balance=R::JOIN(balance,q.WITNESS);
            if(q.WITNESS==EVIDENCE::VERIFIED){
                residuals[i]=q.VALUE;
                balance=R::JOIN(balance,R::CHECK(q.VALUE.MAGNITUDE==0));
            }else residuals[i].WITNESS=q.WITNESS;
        }
        r.RESIDUAL_VARIANCE=J::PERFECTED_VARIANCE(residuals,DEPTH);
        r.GEOMETRY=geometry;r.BALANCE=balance;
        r.NICE=geometry==EVIDENCE::VERIFIED&&r.COVERAGE==255;
        r.KIND=balance==EVIDENCE::VERIFIED;
        r.HALO=R::JOIN(geometry,balance);
        if(r.HALO==EVIDENCE::VERIFIED)r.HALO=R::CHECK(r.NICE&&r.KIND);
        // Even a MEASURED tag is not authenticated experimental evidence.
        return r;
    }
    constexpr RUN FIXTURE_RUN() noexcept {
        RUN r;
        for(U32 i=0;i<DEPTH;++i){
            auto& s=r.STAGE[i];s.ID=i+1;s.BEGIN=i;s.END=i+1;
            s.RELEASED=523; // 8 * 523 = 4184 mJ, exact thermochemical calorie.
            s.ABSORBED=400;s.LOSS=s.RELEASED-400;
            s.SOURCE=EVIDENCE::VERIFIED;s.STORAGE.WITNESS=EVIDENCE::VERIFIED;
        }
        return r;
    }
    constexpr bool FIXTURE() noexcept {
        bool hot=true;
        auto r=FIXTURE_RUN();auto a=INSPECT(r);
        hot &= a.RELEASED==CALORIE_MJ&&a.HALO==EVIDENCE::VERIFIED&&
            a.COVERAGE==255&&a.RESIDUAL_VARIANCE.ZERO_V()&&a.PHYSICAL==EVIDENCE::UNKNOWN;
        r.STAGE[0].LOSS--;a=INSPECT(r);
        hot &= a.NICE&&!a.KIND&&a.HALO==EVIDENCE::REJECTED&&
            a.RESIDUAL_VARIANCE.DENOMINATOR==64&&J::EQUAL(a.RESIDUAL_VARIANCE.NUMERATOR,J::FROM(7));
        r=FIXTURE_RUN();r.STAGE[1].BEGIN=0;
        hot &= INSPECT(r).GEOMETRY==EVIDENCE::REJECTED;
        r=FIXTURE_RUN();r.STAGE[0].SOURCE=EVIDENCE::UNKNOWN;
        hot &= INSPECT(r).HALO==EVIDENCE::UNKNOWN;
        r=FIXTURE_RUN();r.STAGE[0].SOURCE=EVIDENCE::BREACHED;
        hot &= INSPECT(r).HALO==EVIDENCE::BREACHED;
        r=FIXTURE_RUN();r.STAGE[0].ABSORBED=J::MAXIMUM;
        return hot&&INSPECT(r).BALANCE==EVIDENCE::REJECTED;
    }
    static_assert(FIXTURE());
    // Zero variance is not conservation: a constant nonzero residual fails KIND.
    // No flame control, fuel consumption claim, sensor I/O or physical validation.
}

// SPDX-License-Identifier: 0BSD
// UZUMAKI8 DISPLAY/1: exact thermochemical units, canonical integer mJ.
// A food-label Cal is a kcal, not a small cal. No percent-to-energy cast.
// Rational inputs that cannot map to integer mJ are rejected, never rounded.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::LAB::UZUMAKI8::DISPLAY {
    enum class UNIT:U8 { MILLJOULE,JOULE,SMALL_CAL,KILOCALORIE,FOOD_CAL };
    inline constexpr bool PRESERVE_ENERGY=true,EXACT_ONLY=true;
    inline constexpr EVIDENCE NATIVE_EVIDENCE=EVIDENCE::UNKNOWN;
    constexpr U64 SCALE(UNIT unit) noexcept {
        switch(unit){
        case UNIT::MILLJOULE:return 1;
        case UNIT::JOULE:return 1000;
        case UNIT::SMALL_CAL:return CALORIE_MJ;
        case UNIT::KILOCALORIE:
        case UNIT::FOOD_CAL:return KCAL_MJ;
        default:return 0;
        }
    }
    constexpr const char* LABEL(UNIT unit) noexcept {
        switch(unit){
        case UNIT::MILLJOULE:return "mJ";
        case UNIT::JOULE:return "J";
        case UNIT::SMALL_CAL:return "cal";
        case UNIT::KILOCALORIE:return "kcal";
        case UNIT::FOOD_CAL:return "Cal";
        default:return "";
        }
    }
    constexpr U64 GCD(U64 a,U64 b) noexcept {
        while(b){const U64 t=a%b;a=b;b=t;}
        return a;
    }
    struct FRACTION final {
        U64 NUMERATOR=0,DENOMINATOR=1;
        UNIT KIND=UNIT::MILLJOULE;
    };
    constexpr RESULT<FRACTION> EXACT(U64 mj,UNIT unit) noexcept {
        FRACTION r;r.KIND=unit;
        const U64 s=SCALE(unit);
        if(!s)return {r,EVIDENCE::REJECTED};
        const U64 g=GCD(mj,s);
        r.NUMERATOR=mj/g;r.DENOMINATOR=s/g;
        return {r,EVIDENCE::VERIFIED};
    }
    // Cancel denominator against both factors before multiplication.
    constexpr RESULT<U64> CANONICAL(const FRACTION& f) noexcept {
        const U64 s=SCALE(f.KIND);
        if(!s||!f.DENOMINATOR)return {0,EVIDENCE::REJECTED};
        U64 n=f.NUMERATOR,d=f.DENOMINATOR,m=s;
        U64 g=GCD(n,d);n/=g;d/=g;
        g=GCD(m,d);m/=g;d/=g;
        if(d!=1||n>J::MAXIMUM/m)return {0,EVIDENCE::REJECTED};
        return {n*m,EVIDENCE::VERIFIED};
    }
    constexpr RESULT<FRACTION> CONVERT(const FRACTION& f,UNIT unit) noexcept {
        const auto q=CANONICAL(f);
        if(q.WITNESS!=EVIDENCE::VERIFIED)return {FRACTION{},q.WITNESS};
        return EXACT(q.VALUE,unit);
    }
    // Presentation-only ratio. A dimensionless percent is not an energy.
    struct RATIO final {U64 NUMERATOR=0,DENOMINATOR=1;};
    constexpr RESULT<RATIO> SHARE(U64 part,U64 total) noexcept {
        RATIO r;
        if(!total||part>total)return {r,EVIDENCE::REJECTED};
        const U64 g=GCD(part,total);
        r.NUMERATOR=part/g;r.DENOMINATOR=total/g;
        return {r,EVIDENCE::VERIFIED};
    }
    constexpr bool FIXTURE() noexcept {
        bool hot=true;
        constexpr U64 samples[]={0,1,984,3200,4184,4184000,8368000000ULL,J::MAXIMUM};
        for(U32 i=0;i<8;++i)for(U32 u=0;u<5;++u){
            const auto unit=static_cast<UNIT>(u);
            const auto q=EXACT(samples[i],unit);
            hot &= q.WITNESS==EVIDENCE::VERIFIED;
            const auto back=CANONICAL(q.VALUE);
            hot &= back.WITNESS==EVIDENCE::VERIFIED&&back.VALUE==samples[i];
            for(U32 v=0;v<5;++v){
                const auto t=CONVERT(q.VALUE,static_cast<UNIT>(v));
                hot &= t.WITNESS==EVIDENCE::VERIFIED&&CANONICAL(t.VALUE).VALUE==samples[i];
            }
        }
        FRACTION food;food.NUMERATOR=2000;food.KIND=UNIT::FOOD_CAL;
        hot &= CANONICAL(food).VALUE==8368000000ULL;
        const auto cal=CONVERT(food,UNIT::SMALL_CAL);
        hot &= cal.VALUE.NUMERATOR==2000000&&cal.VALUE.DENOMINATOR==1;
        const auto kcal=CONVERT(food,UNIT::KILOCALORIE);
        hot &= kcal.VALUE.NUMERATOR==2000&&kcal.VALUE.DENOMINATOR==1;
        const auto loss=EXACT(984,UNIT::FOOD_CAL);
        hot &= loss.VALUE.NUMERATOR==123&&loss.VALUE.DENOMINATOR==523000;
        const auto share=SHARE(984,4184);
        hot &= share.VALUE.NUMERATOR==123&&share.VALUE.DENOMINATOR==523;
        FRACTION bad;bad.DENOMINATOR=0;
        hot &= CANONICAL(bad).WITNESS==EVIDENCE::REJECTED;
        bad.DENOMINATOR=2;bad.NUMERATOR=1;
        hot &= CANONICAL(bad).WITNESS==EVIDENCE::REJECTED;
        bad.DENOMINATOR=1;bad.NUMERATOR=J::MAXIMUM;bad.KIND=UNIT::FOOD_CAL;
        hot &= CANONICAL(bad).WITNESS==EVIDENCE::REJECTED;
        return hot&&EXACT(1,static_cast<UNIT>(255)).WITNESS==EVIDENCE::REJECTED&&
            SHARE(1,0).WITNESS==EVIDENCE::REJECTED&&SHARE(2,1).WITNESS==EVIDENCE::REJECTED;
    }
    static_assert(FIXTURE());
    // Display fractions are exact; decimal formatting is a separate UI concern.
    // No nutrition-label regulatory rounding or physical calorimetry claim.
}

// SPDX-License-Identifier: 0BSD
// RADIOLOLOGIST / UZUMAKI8 MICRO / exploratory accounting vehicle.
// MACRO combustion and MICRO metabolism share conservation, not identical
// mechanisms. Colon is anatomically GI; pulmonary exchange is separate.
// HEAVY energy, tissue mass and elemental burden are distinct dimensions.
// No diagnosis, detox, hydration limit, exercise prescription or P=NP claim.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::LAB::UZUMAKI8::MICRO::RADIOLOLOGIST {
    namespace W=SYMBOLOGY::JEWEL;
    namespace R=SYMBOLOGY::WONTHAIZER::R1;
    inline constexpr bool PRESERVE_DIMENSIONS=true,REQUIRE_EVIDENCE=true;
    inline constexpr EVIDENCE NATIVE_EVIDENCE=EVIDENCE::UNKNOWN;
    inline constexpr EVIDENCE PHYSICAL_EVIDENCE=EVIDENCE::UNKNOWN;
    enum class BASIS:U8 { GROSS_PARTITION,METABOLIZABLE_LABEL };
    struct ENERGY_MJ final {U64 VALUE=0;};
    struct MASS_MG final {U64 VALUE=0;};
    struct ELEMENT_UG final {U64 VALUE=0;};
    // Bounded exact wide subtraction, only after proving minuend >= subtrahend.
    constexpr int COMPARE(const W::WIDE& a,const W::WIDE& b) noexcept {
        for(U32 i=W::LIMBS;i>0;--i){
            if(a.WORD[i-1]<b.WORD[i-1])return -1;
            if(a.WORD[i-1]>b.WORD[i-1])return 1;
        }
        return 0;
    }
    constexpr RESULT<W::WIDE> SUBTRACT(const W::WIDE& a,const W::WIDE& b) noexcept {
        W::WIDE q;
        if(COMPARE(a,b)<0)return {q,EVIDENCE::REJECTED};
        U64 borrow=0;
        for(U32 i=0;i<W::LIMBS;++i){
            const U64 x=a.WORD[i],y=U64(b.WORD[i])+borrow;
            q.WORD[i]=U32((1ULL<<32)+x-y);
            borrow=U64(x<y);
        }
        return {q,borrow?EVIDENCE::REJECTED:EVIDENCE::VERIFIED};
    }
    struct SIGNED_WIDE final {
        W::WIDE MAGNITUDE;
        W::POLARITY SIGN=W::POLARITY::NEUTRAL;
        EVIDENCE STATE=EVIDENCE::UNKNOWN;
    };
    constexpr SIGNED_WIDE DIFFERENCE(const W::WIDE& a,const W::WIDE& b) noexcept {
        SIGNED_WIDE q;const int c=COMPARE(a,b);
        const auto d=c<0?SUBTRACT(b,a):SUBTRACT(a,b);
        q.MAGNITUDE=d.VALUE;q.STATE=d.WITNESS;
        q.SIGN=c<0?W::POLARITY::YANG:c>0?W::POLARITY::YIN:W::POLARITY::NEUTRAL;
        return q;
    }
    // GROSS_PARTITION requires explicit gross-to-metabolizable partition.
    // RECOVERED is host-available energy from microbial products, NOT total
    // microbial fermentation energy. OTHER_LOSS includes unavailable energy.
    // LABEL basis already includes estimated metabolizable energy: do not
    // add colonic recovery a second time.
    struct GI final {
        BASIS KIND=BASIS::GROSS_PARTITION;
        ENERGY_MJ GROSS,PRIMARY,RECOVERED,OTHER_LOSS,LABEL;
        EVIDENCE SOURCE=EVIDENCE::UNKNOWN;
    };
    constexpr RESULT<ENERGY_MJ> AVAILABLE(const GI& g) noexcept {
        ENERGY_MJ q;
        if(g.SOURCE!=EVIDENCE::VERIFIED)return {q,R::JOIN(g.SOURCE,EVIDENCE::UNKNOWN)};
        if(g.KIND==BASIS::METABOLIZABLE_LABEL){
            if(g.GROSS.VALUE||g.PRIMARY.VALUE||g.RECOVERED.VALUE||g.OTHER_LOSS.VALUE)
                return {q,EVIDENCE::REJECTED};
            return {g.LABEL,EVIDENCE::VERIFIED};
        }
        if(g.KIND!=BASIS::GROSS_PARTITION||g.LABEL.VALUE)return {q,EVIDENCE::REJECTED};
        U64 a=g.PRIMARY.VALUE;
        if(!ADD64(a,g.RECOVERED.VALUE))return {q,EVIDENCE::REJECTED};
        U64 b=a;
        if(!ADD64(b,g.OTHER_LOSS.VALUE)||b!=g.GROSS.VALUE)return {q,EVIDENCE::REJECTED};
        q.VALUE=a;return {q,EVIDENCE::VERIFIED};
    }
    struct METABOLISM final {
        ENERGY_MJ RESTING,ACTIVITY,DIGESTION;
        EVIDENCE SOURCE=EVIDENCE::UNKNOWN;
    };
    // Net body energy storage, not a direct body-fat or exercise estimate.
    constexpr SIGNED_WIDE HEAVY_ENERGY(const GI& g,const METABOLISM& m) noexcept {
        SIGNED_WIDE q;const auto a=AVAILABLE(g);
        q.STATE=R::JOIN(a.WITNESS,m.SOURCE);
        if(q.STATE!=EVIDENCE::VERIFIED)return q;
        auto expenditure=W::FROM(m.RESTING.VALUE);
        bool hot=true;hot &= W::ADD(expenditure,W::FROM(m.ACTIVITY.VALUE));
        hot &= W::ADD(expenditure,W::FROM(m.DIGESTION.VALUE));
        if(!hot){q.STATE=EVIDENCE::REJECTED;return q;}
        return DIFFERENCE(W::FROM(a.VALUE.VALUE),expenditure);
    }
    struct TISSUE final {
        MASS_MG FAT,LEAN,OTHER;
        EVIDENCE SOURCE=EVIDENCE::UNKNOWN;
    };
    constexpr SIGNED_WIDE HEAVY_MASS(const TISSUE& before,const TISSUE& after) noexcept {
        SIGNED_WIDE q;q.STATE=R::JOIN(before.SOURCE,after.SOURCE);
        if(q.STATE!=EVIDENCE::VERIFIED)return q;
        auto b=W::FROM(before.FAT.VALUE),a=W::FROM(after.FAT.VALUE);
        bool hot=true;hot &= W::ADD(b,W::FROM(before.LEAN.VALUE));
        hot &= W::ADD(b,W::FROM(before.OTHER.VALUE));
        hot &= W::ADD(a,W::FROM(after.LEAN.VALUE));
        hot &= W::ADD(a,W::FROM(after.OTHER.VALUE));
        if(!hot){q.STATE=EVIDENCE::REJECTED;return q;}
        return DIFFERENCE(a,b);
    }
    enum class ELEMENT:U8 { LEAD,CADMIUM,MERCURY,ARSENIC };
    struct BURDEN final {
        ELEMENT SPECIES=ELEMENT::LEAD;
        ELEMENT_UG INITIAL,ABSORBED,ELIMINATED,RECIRCULATED;
        EVIDENCE SOURCE=EVIDENCE::UNKNOWN;
    };
    // Whole-body elemental balance: internal transfer does not create exposure.
    // Species/chemical form and organ-level kinetics require separate models.
    constexpr RESULT<W::WIDE> HEAVY_ELEMENTAL(const BURDEN& b) noexcept {
        W::WIDE q;
        if(b.SOURCE!=EVIDENCE::VERIFIED)return {q,R::JOIN(b.SOURCE,EVIDENCE::UNKNOWN)};
        if(U32(b.SPECIES)>U32(ELEMENT::ARSENIC))return {q,EVIDENCE::REJECTED};
        q=W::FROM(b.INITIAL.VALUE);
        if(!W::ADD(q,W::FROM(b.ABSORBED.VALUE)))return {W::WIDE{},EVIDENCE::REJECTED};
        return SUBTRACT(q,W::FROM(b.ELIMINATED.VALUE));
    }
    struct COLON_RECYCLER final {
        MASS_MG WATER_IN,WATER_RECOVERED,WATER_OUT;
        EVIDENCE SOURCE=EVIDENCE::UNKNOWN;
    };
    constexpr EVIDENCE WATER_BALANCE(const COLON_RECYCLER& c) noexcept {
        if(c.SOURCE!=EVIDENCE::VERIFIED)return R::JOIN(c.SOURCE,EVIDENCE::UNKNOWN);
        U64 sum=c.WATER_RECOVERED.VALUE;
        return R::CHECK(ADD64(sum,c.WATER_OUT.VALUE)&&sum==c.WATER_IN.VALUE);
    }
    // Approximate water heat capacity 4.184 J/(g K), not a metabolic burn
    // estimate. Input mass in grams and signed temperature difference in
    // integer kelvin magnitude; output exact mJ for this frozen approximation.
    constexpr RESULT<ENERGY_MJ> HYDROTHERMAL(U64 grams,U64 delta_kelvin) noexcept {
        ENERGY_MJ q;
        if(delta_kelvin&&grams>W::MAXIMUM/delta_kelvin)return {q,EVIDENCE::REJECTED};
        const U64 product=grams*delta_kelvin;
        if(product>W::MAXIMUM/CALORIE_MJ)return {q,EVIDENCE::REJECTED};
        q.VALUE=product*CALORIE_MJ;return {q,EVIDENCE::VERIFIED};
    }
    // Pulmonary gas exchange is not equivalent to microbial fermentation
    // or cellular respiration. No unmeasured numerical crosswalk.
    enum class PATH:U8 { COLON_GI,PORTAL_CIRCULATION,CELLULAR_RESPIRATION,PULMONARY_EXCHANGE };
    inline constexpr EVIDENCE GUT_LUNG_CAUSAL_MODEL=EVIDENCE::UNKNOWN;
    constexpr bool FIXTURE() noexcept {
        bool hot=true;
        GI g;g.GROSS.VALUE=100;g.PRIMARY.VALUE=70;g.RECOVERED.VALUE=10;
        g.OTHER_LOSS.VALUE=20;g.SOURCE=EVIDENCE::VERIFIED;
        METABOLISM m;m.RESTING.VALUE=50;m.ACTIVITY.VALUE=20;m.DIGESTION.VALUE=10;
        m.SOURCE=EVIDENCE::VERIFIED;
        hot &= AVAILABLE(g).VALUE.VALUE==80&&W::ZERO(HEAVY_ENERGY(g,m).MAGNITUDE);
        m.ACTIVITY.VALUE=21;hot &= HEAVY_ENERGY(g,m).SIGN==W::POLARITY::YANG;
        GI label;label.KIND=BASIS::METABOLIZABLE_LABEL;label.LABEL.VALUE=80;
        label.SOURCE=EVIDENCE::VERIFIED;hot &= AVAILABLE(label).VALUE.VALUE==80;
        label.RECOVERED.VALUE=10;hot &= AVAILABLE(label).WITNESS==EVIDENCE::REJECTED;
        BURDEN b;b.INITIAL.VALUE=10;b.ABSORBED.VALUE=2;b.ELIMINATED.VALUE=3;
        b.RECIRCULATED.VALUE=100;b.SOURCE=EVIDENCE::VERIFIED;
        hot &= W::EQUAL(HEAVY_ELEMENTAL(b).VALUE,W::FROM(9));
        b.RECIRCULATED.VALUE=0;hot &= W::EQUAL(HEAVY_ELEMENTAL(b).VALUE,W::FROM(9));
        b.ELIMINATED.VALUE=13;hot &= HEAVY_ELEMENTAL(b).WITNESS==EVIDENCE::REJECTED;
        COLON_RECYCLER c;c.WATER_IN.VALUE=100;c.WATER_RECOVERED.VALUE=90;
        c.WATER_OUT.VALUE=10;c.SOURCE=EVIDENCE::VERIFIED;
        hot &= WATER_BALANCE(c)==EVIDENCE::VERIFIED;
        hot &= HYDROTHERMAL(1000,1).VALUE.VALUE==KCAL_MJ;
        hot &= HYDROTHERMAL(1000,15).VALUE.VALUE==62760000ULL;
        return hot&&HYDROTHERMAL(W::MAXIMUM,2).WITNESS==EVIDENCE::REJECTED;
    }
    static_assert(FIXTURE());
    // No physiology calibration or treatment claim. Source tags alone are
    // not independent authenticated measurements. #01 variance is reusable
    // only for homogeneous units and qualified residual samples.
}

// SPDX-License-Identifier: 0BSD
// RADIOLOLOGIST R06 / NOSTRODOMAS WEIR / exploratory indirect calorimetry.
// Abbreviated Weir equation: kcal/min = 3.941 VO2 + 1.106 VCO2 (L/min).
// Reference: J B de V Weir, J Physiol 109 (1949) 1-9,
// doi:10.1113/jphysiol.1949.sp004363. Urinary nitrogen correction omitted.
// Exact arithmetic for frozen coefficients, not exact physiological truth.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::LAB::UZUMAKI8::MICRO::RADIOLOLOGIST::NOSTRODOMAS {
    inline constexpr U32 O2_COEFFICIENT=3941,CO2_COEFFICIENT=1106;
    inline constexpr U64 FLOW_DENOMINATOR=1000000ULL;
    inline constexpr U64 DURATION_DENOMINATOR=60000000ULL;
    inline constexpr U64 DAY_SECONDS=86400ULL;
    inline constexpr bool REQUIRE_EVIDENCE=true,PROTEIN_CORRECTION_OMITTED=true;
    inline constexpr EVIDENCE NATIVE_EVIDENCE=EVIDENCE::UNKNOWN;
    inline constexpr EVIDENCE PHYSICAL_EVIDENCE=EVIDENCE::UNKNOWN;
    enum class ORIGIN:U8 { SYNTHETIC,MEASURED };
    enum class GAS_BASIS:U8 { UNKNOWN,STPD };
    enum class MODE:U8 { WINDOW_ESTIMATE,CONSTANT_RATE_EXTRAPOLATION };
    struct GAS_FLOW final {
        U64 O2_ML_MIN=0,CO2_ML_MIN=0;
        U64 ID=0,BEGIN_SECONDS=0,END_SECONDS=0;
        ORIGIN KIND=ORIGIN::SYNTHETIC;
        GAS_BASIS BASIS=GAS_BASIS::UNKNOWN;
        EVIDENCE O2_SOURCE=EVIDENCE::UNKNOWN,CO2_SOURCE=EVIDENCE::UNKNOWN;
    };
    struct RATIONAL final {
        W::WIDE NUMERATOR;
        U64 DENOMINATOR=1;
    };
    // Multiply five 32-bit limbs by a 64-bit factor using shift-free
    // schoolbook multiplication. Every intermediate fits unsigned 64 bits.
    constexpr RESULT<W::WIDE> MULTIPLY(const W::WIDE& x,U64 factor) noexcept {
        W::WIDE r;
        const U32 lo=U32(factor),hi=U32(factor>>32);
        U64 carry=0;
        for(U32 i=0;i<W::LIMBS;++i){
            const U64 t=U64(x.WORD[i])*lo+carry;
            r.WORD[i]=U32(t);carry=t>>32;
        }
        if(carry)return {W::WIDE{},EVIDENCE::REJECTED};
        if(hi&&x.WORD[W::LIMBS-1])return {W::WIDE{},EVIDENCE::REJECTED};
        carry=0;
        for(U32 i=0;i+1<W::LIMBS;++i){
            const U64 t=U64(x.WORD[i])*hi+r.WORD[i+1]+carry;
            r.WORD[i+1]=U32(t);carry=t>>32;
        }
        return carry?RESULT<W::WIDE>{W::WIDE{},EVIDENCE::REJECTED}:
            RESULT<W::WIDE>{r,EVIDENCE::VERIFIED};
    }
    // Unreduced rational kcal/min; no rounding and no 64-bit product overflow.
    constexpr RESULT<RATIONAL> RATE(U64 o2,U64 co2) noexcept {
        RATIONAL q;
        const auto a=MULTIPLY(W::FROM(o2),O2_COEFFICIENT);
        const auto b=MULTIPLY(W::FROM(co2),CO2_COEFFICIENT);
        if(a.WITNESS!=EVIDENCE::VERIFIED||b.WITNESS!=EVIDENCE::VERIFIED)
            return {q,EVIDENCE::REJECTED};
        q.NUMERATOR=a.VALUE;q.DENOMINATOR=FLOW_DENOMINATOR;
        if(!W::ADD(q.NUMERATOR,b.VALUE))return {RATIONAL{},EVIDENCE::REJECTED};
        return {q,EVIDENCE::VERIFIED};
    }
    struct REPORT final {
        RATIONAL KCAL_MIN,KCAL_WINDOW,MJ_WINDOW;
        U64 RER_NUMERATOR=0,RER_DENOMINATOR=1,DURATION_SECONDS=0;
        MODE KIND=MODE::WINDOW_ESTIMATE;
        EVIDENCE ARITHMETIC=EVIDENCE::UNKNOWN,PHYSICAL=EVIDENCE::UNKNOWN;
    };
    constexpr REPORT INSPECT(const GAS_FLOW& g,MODE mode=MODE::WINDOW_ESTIMATE) noexcept {
        REPORT r;r.KIND=mode;
        r.ARITHMETIC=R::JOIN(g.O2_SOURCE,g.CO2_SOURCE);
        if(r.ARITHMETIC!=EVIDENCE::VERIFIED)return r;
        if((g.KIND!=ORIGIN::SYNTHETIC&&g.KIND!=ORIGIN::MEASURED)||
            (mode!=MODE::WINDOW_ESTIMATE&&mode!=MODE::CONSTANT_RATE_EXTRAPOLATION)||
            g.BASIS!=GAS_BASIS::STPD||!g.ID||!g.O2_ML_MIN||g.END_SECONDS<=g.BEGIN_SECONDS){
            r.ARITHMETIC=EVIDENCE::REJECTED;return r;
        }
        const auto rate=RATE(g.O2_ML_MIN,g.CO2_ML_MIN);
        r.ARITHMETIC=rate.WITNESS;
        if(r.ARITHMETIC!=EVIDENCE::VERIFIED)return r;
        r.KCAL_MIN=rate.VALUE;
        r.RER_NUMERATOR=g.CO2_ML_MIN;r.RER_DENOMINATOR=g.O2_ML_MIN;
        r.DURATION_SECONDS=mode==MODE::WINDOW_ESTIMATE?
            g.END_SECONDS-g.BEGIN_SECONDS:DAY_SECONDS;
        const auto window=MULTIPLY(rate.VALUE.NUMERATOR,r.DURATION_SECONDS);
        r.ARITHMETIC=window.WITNESS;
        if(r.ARITHMETIC!=EVIDENCE::VERIFIED)return r;
        r.KCAL_WINDOW.NUMERATOR=window.VALUE;r.KCAL_WINDOW.DENOMINATOR=DURATION_DENOMINATOR;
        const auto mj=MULTIPLY(window.VALUE,KCAL_MJ);
        r.ARITHMETIC=mj.WITNESS;
        if(r.ARITHMETIC!=EVIDENCE::VERIFIED)return r;
        r.MJ_WINDOW.NUMERATOR=mj.VALUE;r.MJ_WINDOW.DENOMINATOR=DURATION_DENOMINATOR;
        // A supplied MEASURED tag is not authenticated sensor evidence.
        // No steady-state, calibration, leak or clinical validation inferred.
        return r;
    }
    constexpr bool FIXTURE() noexcept {
        bool hot=true;
        GAS_FLOW g;g.ID=1;g.O2_ML_MIN=250;g.CO2_ML_MIN=200;
        g.END_SECONDS=60;g.BASIS=GAS_BASIS::STPD;
        g.O2_SOURCE=EVIDENCE::VERIFIED;g.CO2_SOURCE=EVIDENCE::VERIFIED;
        const auto q=INSPECT(g);
        hot &= q.ARITHMETIC==EVIDENCE::VERIFIED&&q.PHYSICAL==EVIDENCE::UNKNOWN;
        hot &= W::EQUAL(q.KCAL_MIN.NUMERATOR,W::FROM(1206450))&&q.KCAL_MIN.DENOMINATOR==1000000;
        hot &= W::EQUAL(q.KCAL_WINDOW.NUMERATOR,W::FROM(72387000))&&q.KCAL_WINDOW.DENOMINATOR==60000000;
        hot &= W::EQUAL(q.MJ_WINDOW.NUMERATOR,W::FROM(302867208000000ULL));
        const auto day=INSPECT(g,MODE::CONSTANT_RATE_EXTRAPOLATION);
        hot &= day.DURATION_SECONDS==86400&&
            W::EQUAL(day.KCAL_WINDOW.NUMERATOR,W::FROM(104237280000ULL));
        g.CO2_SOURCE=EVIDENCE::BREACHED;hot &= INSPECT(g).ARITHMETIC==EVIDENCE::BREACHED;
        g.CO2_SOURCE=EVIDENCE::UNKNOWN;hot &= INSPECT(g).ARITHMETIC==EVIDENCE::UNKNOWN;
        g.CO2_SOURCE=EVIDENCE::VERIFIED;g.O2_ML_MIN=0;
        hot &= INSPECT(g).ARITHMETIC==EVIDENCE::REJECTED;
        const auto big=RATE(W::MAXIMUM,W::MAXIMUM);
        hot &= big.WITNESS==EVIDENCE::VERIFIED;
        W::WIDE max;for(U32 i=0;i<W::LIMBS;++i)max.WORD[i]=~0u;
        hot &= MULTIPLY(max,2).WITNESS==EVIDENCE::REJECTED;
        return hot;
    }
    static_assert(FIXTURE());
}

// SPDX-License-Identifier: 0BSD
// RADIOLOLOGIST R05 / AERIAOLIAOZITINGS / AERIOLAS / exploratory LAB.
// Normal alveoli are air-filled with a thin liquid lining. The isolated
// aqueous chamber is a separate hypothetical rat-cell model, not anatomy.
// No animal procedure, viability prediction or clinical release.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::LAB::UZUMAKI8::MICRO::RADIOLOLOGIST::AERIAOLIAOZITINGS {
    inline constexpr bool PRESERVE_DIMENSIONS=true,REQUIRE_EVIDENCE=true;
    inline constexpr EVIDENCE NATIVE_EVIDENCE=EVIDENCE::UNKNOWN;
    inline constexpr EVIDENCE PHYSICAL_EVIDENCE=EVIDENCE::UNKNOWN;
    enum class ORIGIN:U8 { SYNTHETIC,MEASURED };
    enum class SPECIES:U8 { OXYGEN,CARBON_DIOXIDE,BICARBONATE,WATER,SODIUM,CHLORIDE,POTASSIUM };
    inline constexpr U32 CHANNELS=7;
    // Quantities are integer nanomoles of the named chemical species.
    // Volume is integer nanolitres. No mass/volume or gas-law inference.
    struct AERIOLAS final {
        U64 ID=0,GAS_NL=0,LIQUID_NL=0;
        ORIGIN KIND=ORIGIN::SYNTHETIC;
        EVIDENCE SOURCE=EVIDENCE::UNKNOWN;
    };
    constexpr EVIDENCE CHAMBER_STATE(const AERIOLAS& c) noexcept {
        if(c.SOURCE!=EVIDENCE::VERIFIED)return R::JOIN(c.SOURCE,EVIDENCE::UNKNOWN);
        if(c.KIND!=ORIGIN::SYNTHETIC&&c.KIND!=ORIGIN::MEASURED)return EVIDENCE::REJECTED;
        return R::CHECK(c.ID&&c.GAS_NL&&c.LIQUID_NL);
    }
    struct INVENTORY final {
        U64 START=0,END=0,EXTERNAL_IN=0,EXTERNAL_OUT=0;
        U64 PRODUCED=0,CONSUMED=0;
        EVIDENCE SOURCE=EVIDENCE::UNKNOWN;
    };
    struct EXCHANGE final {
        SPECIES KIND=SPECIES::OXYGEN;
        INVENTORY GAS,LIQUID,CELL;
        U64 GAS_TO_LIQUID=0,LIQUID_TO_GAS=0;
        U64 LIQUID_TO_CELL=0,CELL_TO_LIQUID=0;
        EVIDENCE TRANSFER=EVIDENCE::UNKNOWN;
    };
    // Exact wide conservation: opening + inflow + production =
    // closing + outflow + consumption. No unsigned wrapping.
    constexpr EVIDENCE BALANCE(const INVENTORY& a,U64 in,U64 out) noexcept {
        if(a.SOURCE!=EVIDENCE::VERIFIED)return R::JOIN(a.SOURCE,EVIDENCE::UNKNOWN);
        auto lhs=W::FROM(a.START),rhs=W::FROM(a.END);
        bool hot=true;
        hot &= W::ADD(lhs,W::FROM(a.EXTERNAL_IN));
        hot &= W::ADD(lhs,W::FROM(a.PRODUCED));
        hot &= W::ADD(lhs,W::FROM(in));
        hot &= W::ADD(rhs,W::FROM(a.EXTERNAL_OUT));
        hot &= W::ADD(rhs,W::FROM(a.CONSUMED));
        hot &= W::ADD(rhs,W::FROM(out));
        return R::CHECK(hot&&W::EQUAL(lhs,rhs));
    }
    constexpr EVIDENCE LIQUID_BALANCE(const EXCHANGE& x) noexcept {
        const auto& a=x.LIQUID;
        if(a.SOURCE!=EVIDENCE::VERIFIED)return R::JOIN(a.SOURCE,EVIDENCE::UNKNOWN);
        auto lhs=W::FROM(a.START),rhs=W::FROM(a.END);
        bool hot=true;
        hot &= W::ADD(lhs,W::FROM(a.EXTERNAL_IN));
        hot &= W::ADD(lhs,W::FROM(a.PRODUCED));
        hot &= W::ADD(lhs,W::FROM(x.GAS_TO_LIQUID));
        hot &= W::ADD(lhs,W::FROM(x.CELL_TO_LIQUID));
        hot &= W::ADD(rhs,W::FROM(a.EXTERNAL_OUT));
        hot &= W::ADD(rhs,W::FROM(a.CONSUMED));
        hot &= W::ADD(rhs,W::FROM(x.LIQUID_TO_GAS));
        hot &= W::ADD(rhs,W::FROM(x.LIQUID_TO_CELL));
        return R::CHECK(hot&&W::EQUAL(lhs,rhs));
    }
    struct FLUID_INTERCHANGE_I final {
        EVIDENCE GAS=EVIDENCE::UNKNOWN,LIQUID=EVIDENCE::UNKNOWN,STATE=EVIDENCE::UNKNOWN;
    };
    struct FLUID_INTERCHANGE_II final {
        EVIDENCE CELL=EVIDENCE::UNKNOWN,STATE=EVIDENCE::UNKNOWN;
    };
    constexpr FLUID_INTERCHANGE_I INTERCHANGE_I(const EXCHANGE& x) noexcept {
        FLUID_INTERCHANGE_I r;
        r.STATE=R::JOIN(x.TRANSFER,R::JOIN(x.GAS.SOURCE,x.LIQUID.SOURCE));
        if(x.TRANSFER!=EVIDENCE::VERIFIED)return r;
        r.GAS=BALANCE(x.GAS,x.LIQUID_TO_GAS,x.GAS_TO_LIQUID);
        r.LIQUID=LIQUID_BALANCE(x);
        r.STATE=R::JOIN(r.STATE,R::JOIN(r.GAS,r.LIQUID));
        // This bounded model excludes aerosol/electrolyte gas transport.
        if(x.KIND==SPECIES::BICARBONATE||x.KIND==SPECIES::SODIUM||
            x.KIND==SPECIES::CHLORIDE||x.KIND==SPECIES::POTASSIUM){
            r.STATE=R::JOIN(r.STATE,R::CHECK(!x.GAS_TO_LIQUID&&!x.LIQUID_TO_GAS&&
                !x.GAS.START&&!x.GAS.END&&!x.GAS.EXTERNAL_IN&&!x.GAS.EXTERNAL_OUT&&
                !x.GAS.PRODUCED&&!x.GAS.CONSUMED));
        }
        return r;
    }
    constexpr FLUID_INTERCHANGE_II INTERCHANGE_II(const EXCHANGE& x) noexcept {
        FLUID_INTERCHANGE_II r;r.STATE=R::JOIN(x.TRANSFER,x.CELL.SOURCE);
        if(x.TRANSFER!=EVIDENCE::VERIFIED)return r;
        r.CELL=BALANCE(x.CELL,x.LIQUID_TO_CELL,x.CELL_TO_LIQUID);
        r.STATE=R::JOIN(r.STATE,r.CELL);return r;
    }
    struct RUN final {
        AERIOLAS CHAMBER;
        U64 BEGIN_SECONDS=0,END_SECONDS=0;
        EXCHANGE LANE[CHANNELS]{};
    };
    struct REPORT final {
        bool NICE=true,KIND=true;
        U32 COVERAGE=0;
        EVIDENCE TRANSPORT=EVIDENCE::UNKNOWN,CELLULAR=EVIDENCE::UNKNOWN;
        EVIDENCE HALO=EVIDENCE::UNKNOWN,PHYSICAL=EVIDENCE::UNKNOWN;
    };
    constexpr REPORT INSPECT(const RUN& run) noexcept {
        REPORT r;
        EVIDENCE geometry=R::JOIN(CHAMBER_STATE(run.CHAMBER),
            R::CHECK(run.END_SECONDS>run.BEGIN_SECONDS));
        EVIDENCE i=EVIDENCE::VERIFIED,j=EVIDENCE::VERIFIED;
        for(U32 n=0;n<CHANNELS;++n){
            const auto& x=run.LANE[n];
            const auto a=INTERCHANGE_I(x);const auto b=INTERCHANGE_II(x);
            const auto tag=R::CHECK(U32(x.KIND)==n);
            geometry=R::JOIN(geometry,tag);
            i=R::JOIN(i,a.STATE);j=R::JOIN(j,b.STATE);
            if(tag==EVIDENCE::VERIFIED&&a.STATE==EVIDENCE::VERIFIED&&
                b.STATE==EVIDENCE::VERIFIED)r.COVERAGE|=1u<<n;
        }
        r.TRANSPORT=i;r.CELLULAR=j;
        r.NICE=geometry==EVIDENCE::VERIFIED&&r.COVERAGE==127;
        r.KIND=i==EVIDENCE::VERIFIED&&j==EVIDENCE::VERIFIED;
        r.HALO=R::JOIN(geometry,R::JOIN(i,j));
        return r;
    }
    // Separate exact complete oxidation fixture, neutral C/H/O substrates.
    // Amount in nmol; oxygen coefficient can be fractional, represented x2.
    // No ATP yield, pH, reaction rate or enzyme mechanism inferred.
    struct SUBSTRATE final {U32 C=0,H=0,O=0;};
    struct OXIDATION final {U64 O2_X2=0,CO2=0,H2O=0;};
    constexpr RESULT<OXIDATION> OXIDIZE(const SUBSTRATE& s,U64 amount) noexcept {
        OXIDATION q;
        if(!s.C||s.C>64||s.H>128||s.O>128||s.H%2)return {q,EVIDENCE::REJECTED};
        const U64 required=2ULL*s.C+s.H/2;
        if(s.O>=required)return {q,EVIDENCE::REJECTED};
        const U64 o2=required-s.O,water=s.H/2;
        if(amount>W::MAXIMUM/o2||amount>W::MAXIMUM/s.C||
            (water&&amount>W::MAXIMUM/water))return {q,EVIDENCE::REJECTED};
        q.O2_X2=o2*amount;q.CO2=s.C*amount;q.H2O=water*amount;
        return {q,EVIDENCE::VERIFIED};
    }
    constexpr RUN SAMPLE() noexcept {
        RUN r;r.CHAMBER.ID=1;r.CHAMBER.GAS_NL=15;r.CHAMBER.LIQUID_NL=85;
        r.CHAMBER.SOURCE=EVIDENCE::VERIFIED;r.END_SECONDS=60;
        for(U32 i=0;i<CHANNELS;++i){
            auto& x=r.LANE[i];x.KIND=static_cast<SPECIES>(i);
            x.TRANSFER=EVIDENCE::VERIFIED;
            x.GAS.SOURCE=EVIDENCE::VERIFIED;x.LIQUID.SOURCE=EVIDENCE::VERIFIED;
            x.CELL.SOURCE=EVIDENCE::VERIFIED;
        }
        auto& o=r.LANE[0];o.GAS.START=100;o.GAS.END=50;o.GAS_TO_LIQUID=50;
        o.LIQUID_TO_CELL=50;o.CELL.CONSUMED=50;
        auto& c=r.LANE[1];c.CELL.PRODUCED=40;c.CELL_TO_LIQUID=40;
        c.LIQUID_TO_GAS=40;c.GAS.END=40;
        auto& w=r.LANE[3];w.CELL.PRODUCED=40;w.CELL.END=40;
        return r;
    }
    constexpr bool FIXTURE() noexcept {
        bool hot=true;auto r=SAMPLE();const auto a=INSPECT(r);
        hot &= a.NICE&&a.KIND&&a.COVERAGE==127&&a.HALO==EVIDENCE::VERIFIED&&
            a.PHYSICAL==EVIDENCE::UNKNOWN;
        r.LANE[0].LIQUID_TO_CELL++;hot &= INSPECT(r).HALO==EVIDENCE::REJECTED;
        r=SAMPLE();r.LANE[0].TRANSFER=EVIDENCE::UNKNOWN;
        hot &= INSPECT(r).HALO==EVIDENCE::UNKNOWN;
        r.LANE[0].CELL.SOURCE=EVIDENCE::BREACHED;
        hot &= INSPECT(r).HALO==EVIDENCE::BREACHED;
        r=SAMPLE();r.LANE[5].GAS_TO_LIQUID=1;
        hot &= INSPECT(r).HALO==EVIDENCE::REJECTED;
        r=SAMPLE();r.LANE[1].KIND=SPECIES::OXYGEN;
        hot &= INSPECT(r).HALO==EVIDENCE::REJECTED;
        SUBSTRATE b;b.C=4;b.H=8;b.O=2;const auto q=OXIDIZE(b,10);
        hot &= q.WITNESS==EVIDENCE::VERIFIED&&q.VALUE.O2_X2==100&&
            q.VALUE.CO2==40&&q.VALUE.H2O==40;
        b.C=3;b.H=6;const auto p=OXIDIZE(b,1);
        hot &= p.WITNESS==EVIDENCE::VERIFIED&&p.VALUE.O2_X2==7;
        return hot&&OXIDIZE(b,W::MAXIMUM).WITNESS==EVIDENCE::REJECTED;
    }
    static_assert(FIXTURE());
    // No automatic conversion to whole-body NOSTRODOMAS STPD gas flows.
    // Species reaction ledgers require independently measured stoichiometry,
    // charge balance, calibration and uncertainty before physical validation.
}
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::LAB::UZUMAKI8::MICRO::RADIOLOLOGIST {
    namespace AERIOLAS=AERIAOLIAOZITINGS;
}

// SPDX-License-Identifier: 0BSD
// RADIOLOLOGIST R04 / MITOCHONDRIA / UZUMAKI8 / MONDAY.
// Mammalian c8 ring: Watt et al., PNAS 107 (2010) 16823-16827,
// doi:10.1073/pnas.1011099107. Three catalytic ATP per complete revolution.
// This is ideal intrinsic rotor stoichiometry, not measured flux or ATP timing.
// MONDAY is the user-defined synthetic 86400-second normalization.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::LAB::UZUMAKI8::MICRO::RADIOLOLOGIST::MITOCHONDRIA {
    inline constexpr bool REQUIRE_EVIDENCE=true,PRESERVE_ENERGY=true;
    inline constexpr EVIDENCE NATIVE_EVIDENCE=EVIDENCE::UNKNOWN;
    inline constexpr EVIDENCE PHYSICAL_EVIDENCE=EVIDENCE::UNKNOWN;
    struct UZUMAKI8 final {
        static constexpr U64 PROTONS=8,ATP=3,ROTATION=360;
        static constexpr U64 STEP_DEGREES=ROTATION/PROTONS;
    };
    struct MONDAY final {
        static constexpr U64 SECONDS=86400,PROTONS=800,DEGREES=36000;
        static constexpr U64 REVOLUTIONS=100,ATP=300;
        static_assert(PROTONS==REVOLUTIONS*UZUMAKI8::PROTONS);
        static_assert(DEGREES==REVOLUTIONS*UZUMAKI8::ROTATION);
        static_assert(ATP==REVOLUTIONS*UZUMAKI8::ATP);
    };
    struct RATIONAL final {
        W::WIDE NUMERATOR;
        U64 DENOMINATOR=1;
    };
    struct ROTOR final {
        W::WIDE DEGREES;
        U64 COMPLETE_REVOLUTIONS=0,REMAINDER_PROTONS=0,ATP_COMPLETE=0;
        RATIONAL IDEAL_ENSEMBLE_ATP;
        EVIDENCE ARITHMETIC=EVIDENCE::UNKNOWN,PHYSICAL=EVIDENCE::UNKNOWN;
    };
    constexpr ROTOR ATP_SYNTHASE(U64 protons) noexcept {
        ROTOR r;
        const auto d=NOSTRODOMAS::MULTIPLY(W::FROM(protons),UZUMAKI8::STEP_DEGREES);
        const auto a=NOSTRODOMAS::MULTIPLY(W::FROM(protons),UZUMAKI8::ATP);
        r.ARITHMETIC=R::JOIN(d.WITNESS,a.WITNESS);
        if(r.ARITHMETIC!=EVIDENCE::VERIFIED)return r;
        r.DEGREES=d.VALUE;r.COMPLETE_REVOLUTIONS=protons/UZUMAKI8::PROTONS;
        r.REMAINDER_PROTONS=protons%UZUMAKI8::PROTONS;
        r.ATP_COMPLETE=r.COMPLETE_REVOLUTIONS*UZUMAKI8::ATP;
        r.IDEAL_ENSEMBLE_ATP.NUMERATOR=a.VALUE;
        r.IDEAL_ENSEMBLE_ATP.DENOMINATOR=UZUMAKI8::PROTONS;
        return r;
    }
    struct DAY_SCALE final {
        W::WIDE SECONDS,PROTONS,DEGREES,REVOLUTIONS,ATP;
        EVIDENCE ARITHMETIC=EVIDENCE::UNKNOWN;
    };
    constexpr DAY_SCALE SCALE_MONDAY(U64 days) noexcept {
        DAY_SCALE r;
        const auto s=NOSTRODOMAS::MULTIPLY(W::FROM(days),MONDAY::SECONDS);
        const auto p=NOSTRODOMAS::MULTIPLY(W::FROM(days),MONDAY::PROTONS);
        const auto d=NOSTRODOMAS::MULTIPLY(W::FROM(days),MONDAY::DEGREES);
        const auto v=NOSTRODOMAS::MULTIPLY(W::FROM(days),MONDAY::REVOLUTIONS);
        const auto a=NOSTRODOMAS::MULTIPLY(W::FROM(days),MONDAY::ATP);
        r.ARITHMETIC=R::JOIN(R::JOIN(s.WITNESS,p.WITNESS),
            R::JOIN(d.WITNESS,R::JOIN(v.WITNESS,a.WITNESS)));
        if(r.ARITHMETIC==EVIDENCE::VERIFIED){
            r.SECONDS=s.VALUE;r.PROTONS=p.VALUE;r.DEGREES=d.VALUE;
            r.REVOLUTIONS=v.VALUE;r.ATP=a.VALUE;
        }
        return r;
    }
    // Proton inventory is an accounting ledger, not an electrochemical
    // potential or a measured proton-motive force. All fields same count unit.
    struct PROTON_LEDGER final {
        U64 START=0,PUMPED=0,ROTOR=0,LEAK=0,TRANSPORT=0,END=0;
        EVIDENCE SOURCE=EVIDENCE::UNKNOWN;
    };
    constexpr EVIDENCE PROTON_BALANCE(const PROTON_LEDGER& p) noexcept {
        if(p.SOURCE!=EVIDENCE::VERIFIED)return R::JOIN(p.SOURCE,EVIDENCE::UNKNOWN);
        auto a=W::FROM(p.START),b=W::FROM(p.END);
        bool hot=true;
        hot &= W::ADD(a,W::FROM(p.PUMPED));
        hot &= W::ADD(b,W::FROM(p.ROTOR));
        hot &= W::ADD(b,W::FROM(p.LEAK));
        hot &= W::ADD(b,W::FROM(p.TRANSPORT));
        return R::CHECK(hot&&W::EQUAL(a,b));
    }
    // Reference electron-pair coupling coefficients only: 10 and 6 pumped
    // proton equivalents per NADH- and succinate-linked pair, respectively.
    // Nominal P/O 5/2 and 3/2 is separate from intrinsic rotor stoichiometry.
    struct COUPLING_REFERENCE final {
        W::WIDE PUMPED;
        RATIONAL ATP_PO_REFERENCE;
        EVIDENCE ARITHMETIC=EVIDENCE::UNKNOWN;
    };
    constexpr COUPLING_REFERENCE COUPLING(U64 nadh_pairs,U64 succinate_pairs) noexcept {
        COUPLING_REFERENCE r;
        const auto n=NOSTRODOMAS::MULTIPLY(W::FROM(nadh_pairs),10);
        const auto s=NOSTRODOMAS::MULTIPLY(W::FROM(succinate_pairs),6);
        const auto a=NOSTRODOMAS::MULTIPLY(W::FROM(nadh_pairs),5);
        const auto b=NOSTRODOMAS::MULTIPLY(W::FROM(succinate_pairs),3);
        r.ARITHMETIC=R::JOIN(R::JOIN(n.WITNESS,s.WITNESS),R::JOIN(a.WITNESS,b.WITNESS));
        if(r.ARITHMETIC!=EVIDENCE::VERIFIED)return r;
        r.PUMPED=n.VALUE;r.ATP_PO_REFERENCE.NUMERATOR=a.VALUE;
        r.ATP_PO_REFERENCE.DENOMINATOR=2;
        bool hot=true;hot &= W::ADD(r.PUMPED,s.VALUE);
        hot &= W::ADD(r.ATP_PO_REFERENCE.NUMERATOR,b.VALUE);
        r.ARITHMETIC=R::CHECK(hot);return r;
    }
    // ATP energy is Gibbs free energy, not calorimetric heat. Input amount
    // in nmol, synthesis cost in J/mol, output rational millijoules.
    constexpr RESULT<RATIONAL> ATP_GIBBS_MJ(U64 nmol,U64 joules_per_mol) noexcept {
        RATIONAL r;
        const auto q=NOSTRODOMAS::MULTIPLY(W::FROM(nmol),joules_per_mol);
        if(q.WITNESS!=EVIDENCE::VERIFIED)return {r,q.WITNESS};
        r.NUMERATOR=q.VALUE;r.DENOMINATOR=1000000;
        return {r,EVIDENCE::VERIFIED};
    }
    // Independent observed ATP count is only comparable over completed
    // revolutions from a declared aligned start/end. Partial turns do not
    // establish individual catalytic timing. No physiological inference.
    struct RECEIPT final {
        U64 ID=0,BEGIN_SECONDS=0,END_SECONDS=0,ATP_OBSERVED=0;
        PROTON_LEDGER PROTONS;
        bool COMPLETE_TURN_BOUNDARY=false;
        EVIDENCE ATP_SOURCE=EVIDENCE::UNKNOWN;
    };
    struct REPORT final {
        bool NICE=true,KIND=true;
        EVIDENCE GEOMETRY=EVIDENCE::UNKNOWN,BALANCE=EVIDENCE::UNKNOWN;
        EVIDENCE ATP_MATCH=EVIDENCE::UNKNOWN,HALO=EVIDENCE::UNKNOWN;
        EVIDENCE PHYSICAL=EVIDENCE::UNKNOWN;
        ROTOR ROTATION;
    };
    constexpr REPORT INSPECT(const RECEIPT& p) noexcept {
        REPORT r;
        r.GEOMETRY=R::CHECK(p.ID&&p.END_SECONDS>p.BEGIN_SECONDS);
        r.BALANCE=PROTON_BALANCE(p.PROTONS);
        r.ATP_MATCH=R::JOIN(p.PROTONS.SOURCE,p.ATP_SOURCE);
        if(p.PROTONS.SOURCE==EVIDENCE::VERIFIED){
            r.ROTATION=ATP_SYNTHASE(p.PROTONS.ROTOR);
            r.ATP_MATCH=R::JOIN(r.ATP_MATCH,r.ROTATION.ARITHMETIC);
        }
        if(r.ATP_MATCH==EVIDENCE::VERIFIED){
            if(!p.COMPLETE_TURN_BOUNDARY||r.ROTATION.REMAINDER_PROTONS)
                r.ATP_MATCH=EVIDENCE::UNKNOWN;
            else r.ATP_MATCH=R::CHECK(p.ATP_OBSERVED==r.ROTATION.ATP_COMPLETE);
        }
        r.NICE=r.GEOMETRY==EVIDENCE::VERIFIED;
        r.KIND=r.BALANCE==EVIDENCE::VERIFIED&&r.ATP_MATCH==EVIDENCE::VERIFIED;
        r.HALO=R::JOIN(r.GEOMETRY,R::JOIN(r.BALANCE,r.ATP_MATCH));
        return r;
    }
    constexpr bool FIXTURE() noexcept {
        bool hot=true;
        const auto r=ATP_SYNTHASE(MONDAY::PROTONS);
        hot &= r.ARITHMETIC==EVIDENCE::VERIFIED&&r.PHYSICAL==EVIDENCE::UNKNOWN;
        hot &= W::EQUAL(r.DEGREES,W::FROM(36000))&&r.COMPLETE_REVOLUTIONS==100&&
            r.REMAINDER_PROTONS==0&&r.ATP_COMPLETE==300;
        const auto p=ATP_SYNTHASE(9);
        hot &= p.ATP_COMPLETE==3&&p.REMAINDER_PROTONS==1&&
            W::EQUAL(p.IDEAL_ENSEMBLE_ATP.NUMERATOR,W::FROM(27));
        hot &= ATP_SYNTHASE(W::MAXIMUM).ARITHMETIC==EVIDENCE::VERIFIED;
        const auto d=SCALE_MONDAY(23);
        hot &= W::EQUAL(d.ATP,W::FROM(6900))&&W::EQUAL(d.SECONDS,W::FROM(1987200));
        const auto c=COUPLING(10,2);
        hot &= W::EQUAL(c.PUMPED,W::FROM(112))&&
            W::EQUAL(c.ATP_PO_REFERENCE.NUMERATOR,W::FROM(56));
        const auto e=ATP_GIBBS_MJ(1000000,55000);
        hot &= e.WITNESS==EVIDENCE::VERIFIED&&W::EQUAL(e.VALUE.NUMERATOR,W::FROM(55000000000ULL));
        RECEIPT q;q.ID=1;q.END_SECONDS=MONDAY::SECONDS;q.ATP_OBSERVED=300;
        q.PROTONS.PUMPED=810;q.PROTONS.ROTOR=800;q.PROTONS.LEAK=10;
        q.PROTONS.SOURCE=EVIDENCE::VERIFIED;q.ATP_SOURCE=EVIDENCE::VERIFIED;
        q.COMPLETE_TURN_BOUNDARY=true;
        hot &= INSPECT(q).HALO==EVIDENCE::VERIFIED;
        q.ATP_OBSERVED++;hot &= INSPECT(q).HALO==EVIDENCE::REJECTED;
        q.ATP_OBSERVED--;q.COMPLETE_TURN_BOUNDARY=false;
        hot &= INSPECT(q).HALO==EVIDENCE::UNKNOWN;
        q.PROTONS.SOURCE=EVIDENCE::BREACHED;
        return hot&&INSPECT(q).HALO==EVIDENCE::BREACHED;
    }
    static_assert(FIXTURE());
    // No automatic crosswalk to whole-body Weir or R05 cellular ledgers.
    // Measured coupling, membrane potential, pH, heat and ATP turnover
    // remain independent evidence requirements.
}

// SPDX-License-Identifier: 0BSD
// RADIOLOLOGIST R01/R02 / COLON RECYCLER / SCFA / exploratory LAB.
// Colon is GI. Fermentation and host respiration are separate processes.
// Nine channel groups; gas group retains CO2, CH4 and H2 separately.
// No universal fermentation yield, clinical inference or animal protocol.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::LAB::UZUMAKI8::MICRO::RADIOLOLOGIST::RECYCLER {
    inline constexpr bool REQUIRE_EVIDENCE=true,PRESERVE_DIMENSIONS=true;
    inline constexpr EVIDENCE NATIVE_EVIDENCE=EVIDENCE::UNKNOWN;
    inline constexpr EVIDENCE PHYSICAL_EVIDENCE=EVIDENCE::UNKNOWN;
    enum class SPECIES:U8 { WATER,SODIUM,CHLORIDE,POTASSIUM,BICARBONATE,
        ACETATE,PROPIONATE,BUTYRATE,CO2,CH4,H2 };
    enum class ORIGIN:U8 { SYNTHETIC,MEASURED };
    inline constexpr U32 CHANNEL_GROUPS=9;
    inline constexpr U32 SPECIES_COUNT=11;
    // WATER in mg; all other lanes in nmol of their declared species.
    // Each quantity is total over the same interval, not a flow rate.
    template<SPECIES S> struct INVENTORY final {
        static constexpr SPECIES KIND=S;
        U64 START=0,END=0,INFLOW=0,OUTFLOW=0;
        U64 ABSORBED=0,SECRETED=0,PRODUCED=0,CONSUMED=0;
        EVIDENCE SOURCE=EVIDENCE::UNKNOWN;
    };
    template<SPECIES S> constexpr EVIDENCE BALANCE(const INVENTORY<S>& x) noexcept {
        if(x.SOURCE!=EVIDENCE::VERIFIED)return R::JOIN(x.SOURCE,EVIDENCE::UNKNOWN);
        auto lhs=W::FROM(x.START),rhs=W::FROM(x.END);
        bool hot=true;
        hot &= W::ADD(lhs,W::FROM(x.INFLOW));
        hot &= W::ADD(lhs,W::FROM(x.SECRETED));
        hot &= W::ADD(lhs,W::FROM(x.PRODUCED));
        hot &= W::ADD(rhs,W::FROM(x.OUTFLOW));
        hot &= W::ADD(rhs,W::FROM(x.ABSORBED));
        hot &= W::ADD(rhs,W::FROM(x.CONSUMED));
        return R::CHECK(hot&&W::EQUAL(lhs,rhs));
    }
    struct WINDOW final {
        U64 ID=0,BEGIN_SECONDS=0,END_SECONDS=0;
        ORIGIN KIND=ORIGIN::SYNTHETIC;
        EVIDENCE SOURCE=EVIDENCE::UNKNOWN;
    };
    constexpr EVIDENCE WINDOW_STATE(const WINDOW& w) noexcept {
        if(w.SOURCE!=EVIDENCE::VERIFIED)return R::JOIN(w.SOURCE,EVIDENCE::UNKNOWN);
        return R::CHECK(w.ID&&w.END_SECONDS>w.BEGIN_SECONDS&&
            (w.KIND==ORIGIN::SYNTHETIC||w.KIND==ORIGIN::MEASURED));
    }
    struct COLON final {
        WINDOW TIME;
        INVENTORY<SPECIES::WATER> WATER;
        INVENTORY<SPECIES::SODIUM> SODIUM;
        INVENTORY<SPECIES::CHLORIDE> CHLORIDE;
        INVENTORY<SPECIES::POTASSIUM> POTASSIUM;
        INVENTORY<SPECIES::BICARBONATE> BICARBONATE;
        INVENTORY<SPECIES::ACETATE> ACETATE;
        INVENTORY<SPECIES::PROPIONATE> PROPIONATE;
        INVENTORY<SPECIES::BUTYRATE> BUTYRATE;
        INVENTORY<SPECIES::CO2> CO2;
        INVENTORY<SPECIES::CH4> CH4;
        INVENTORY<SPECIES::H2> H2;
    };
    struct REPORT final {
        bool NICE=true,KIND=true;
        U32 COVERAGE=0;
        EVIDENCE LANE[SPECIES_COUNT]{};
        EVIDENCE GEOMETRY=EVIDENCE::UNKNOWN,HALO=EVIDENCE::UNKNOWN;
        EVIDENCE PHYSICAL=EVIDENCE::UNKNOWN;
    };
    constexpr REPORT INSPECT(const COLON& c) noexcept {
        REPORT r;
        r.GEOMETRY=WINDOW_STATE(c.TIME);
        r.LANE[0]=BALANCE(c.WATER);r.LANE[1]=BALANCE(c.SODIUM);
        r.LANE[2]=BALANCE(c.CHLORIDE);r.LANE[3]=BALANCE(c.POTASSIUM);
        r.LANE[4]=BALANCE(c.BICARBONATE);r.LANE[5]=BALANCE(c.ACETATE);
        r.LANE[6]=BALANCE(c.PROPIONATE);r.LANE[7]=BALANCE(c.BUTYRATE);
        r.LANE[8]=BALANCE(c.CO2);r.LANE[9]=BALANCE(c.CH4);r.LANE[10]=BALANCE(c.H2);
        EVIDENCE combined=EVIDENCE::VERIFIED;
        for(U32 i=0;i<SPECIES_COUNT;++i){
            combined=R::JOIN(combined,r.LANE[i]);
            if(r.LANE[i]==EVIDENCE::VERIFIED)r.COVERAGE|=1u<<i;
        }
        r.NICE=r.GEOMETRY==EVIDENCE::VERIFIED;
        r.KIND=combined==EVIDENCE::VERIFIED&&r.COVERAGE==2047;
        r.HALO=R::JOIN(r.GEOMETRY,combined);return r;
    }
    // R02: net reaction boundary, carbon atoms in nmol.
    // Hexose equivalents are C6 units; other input and product carbon
    // are explicit measured terms, not implicit balancing residuals.
    // Carbon-only closure is necessary, not full H/O/charge or redox closure.
    struct FERMENTATION final {
        WINDOW TIME;
        U64 HEXOSE_CONSUMED=0,OTHER_INPUT_C=0;
        U64 ACETATE_NET=0,PROPIONATE_NET=0,BUTYRATE_NET=0;
        U64 CO2_NET=0,CH4_NET=0,BIOMASS_C=0,OTHER_PRODUCT_C=0;
        EVIDENCE INPUT=EVIDENCE::UNKNOWN,PRODUCTS=EVIDENCE::UNKNOWN;
    };
    struct CARBON_REPORT final {
        W::WIDE IN,OUT;
        SIGNED_WIDE RESIDUAL;
        EVIDENCE STATE=EVIDENCE::UNKNOWN,PHYSICAL=EVIDENCE::UNKNOWN;
    };
    constexpr bool ADD_WEIGHTED(W::WIDE& target,U64 value,U64 weight) noexcept {
        const auto q=NOSTRODOMAS::MULTIPLY(W::FROM(value),weight);
        return q.WITNESS==EVIDENCE::VERIFIED&&W::ADD(target,q.VALUE);
    }
    constexpr CARBON_REPORT SCFA(const FERMENTATION& f) noexcept {
        CARBON_REPORT r;r.STATE=R::JOIN(WINDOW_STATE(f.TIME),R::JOIN(f.INPUT,f.PRODUCTS));
        if(r.STATE!=EVIDENCE::VERIFIED)return r;
        bool hot=true;
        hot &= ADD_WEIGHTED(r.IN,f.HEXOSE_CONSUMED,6);
        hot &= ADD_WEIGHTED(r.IN,f.OTHER_INPUT_C,1);
        hot &= ADD_WEIGHTED(r.OUT,f.ACETATE_NET,2);
        hot &= ADD_WEIGHTED(r.OUT,f.PROPIONATE_NET,3);
        hot &= ADD_WEIGHTED(r.OUT,f.BUTYRATE_NET,4);
        hot &= ADD_WEIGHTED(r.OUT,f.CO2_NET,1);
        hot &= ADD_WEIGHTED(r.OUT,f.CH4_NET,1);
        hot &= ADD_WEIGHTED(r.OUT,f.BIOMASS_C,1);
        hot &= ADD_WEIGHTED(r.OUT,f.OTHER_PRODUCT_C,1);
        if(!hot){r.STATE=EVIDENCE::REJECTED;return r;}
        r.RESIDUAL=DIFFERENCE(r.IN,r.OUT);
        r.STATE=R::JOIN(r.RESIDUAL.STATE,R::CHECK(W::EQUAL(r.IN,r.OUT)));
        return r;
    }
    // Fermentation net products must agree with independently supplied
    // lumen net production (gross production minus consumption).
    template<SPECIES S> constexpr EVIDENCE NET_MATCH(const INVENTORY<S>& x,U64 net) noexcept {
        if(x.SOURCE!=EVIDENCE::VERIFIED)return R::JOIN(x.SOURCE,EVIDENCE::UNKNOWN);
        auto expected=W::FROM(x.CONSUMED);
        return R::CHECK(W::ADD(expected,W::FROM(net))&&W::EQUAL(expected,W::FROM(x.PRODUCED)));
    }
    struct INTEGRATION final {
        REPORT TRANSPORT;
        CARBON_REPORT FERMENT;
        EVIDENCE MATCH=EVIDENCE::UNKNOWN,HALO=EVIDENCE::UNKNOWN;
        EVIDENCE PHYSICAL=EVIDENCE::UNKNOWN;
    };
    constexpr INTEGRATION BIND(const COLON& c,const FERMENTATION& f) noexcept {
        INTEGRATION r;r.TRANSPORT=INSPECT(c);r.FERMENT=SCFA(f);
        r.MATCH=R::JOIN(WINDOW_STATE(c.TIME),R::JOIN(WINDOW_STATE(f.TIME),f.PRODUCTS));
        if(r.MATCH==EVIDENCE::VERIFIED){
            r.MATCH=R::CHECK(c.TIME.ID==f.TIME.ID&&c.TIME.BEGIN_SECONDS==f.TIME.BEGIN_SECONDS&&
                c.TIME.END_SECONDS==f.TIME.END_SECONDS&&c.TIME.KIND==f.TIME.KIND);
            r.MATCH=R::JOIN(r.MATCH,NET_MATCH(c.ACETATE,f.ACETATE_NET));
            r.MATCH=R::JOIN(r.MATCH,NET_MATCH(c.PROPIONATE,f.PROPIONATE_NET));
            r.MATCH=R::JOIN(r.MATCH,NET_MATCH(c.BUTYRATE,f.BUTYRATE_NET));
            r.MATCH=R::JOIN(r.MATCH,NET_MATCH(c.CO2,f.CO2_NET));
            r.MATCH=R::JOIN(r.MATCH,NET_MATCH(c.CH4,f.CH4_NET));
        }
        r.HALO=R::JOIN(r.MATCH,R::JOIN(r.TRANSPORT.HALO,r.FERMENT.STATE));
        return r;
    }
    // No gross-to-label energy addition. Host recovered SCFA amounts are
    // available as ABSORBED fields, but no universal energy conversion.
    template<SPECIES S> constexpr void MARK_SYNTHETIC(INVENTORY<S>& x) noexcept {
        x.SOURCE=EVIDENCE::VERIFIED;
    }
    constexpr COLON SAMPLE_COLON() noexcept {
        COLON c;c.TIME.ID=1;c.TIME.END_SECONDS=60;c.TIME.SOURCE=EVIDENCE::VERIFIED;
        MARK_SYNTHETIC(c.WATER);MARK_SYNTHETIC(c.SODIUM);
        MARK_SYNTHETIC(c.CHLORIDE);MARK_SYNTHETIC(c.POTASSIUM);
        MARK_SYNTHETIC(c.BICARBONATE);MARK_SYNTHETIC(c.ACETATE);
        MARK_SYNTHETIC(c.PROPIONATE);MARK_SYNTHETIC(c.BUTYRATE);
        MARK_SYNTHETIC(c.CO2);MARK_SYNTHETIC(c.CH4);MARK_SYNTHETIC(c.H2);
        c.WATER.INFLOW=100;c.WATER.ABSORBED=90;c.WATER.OUTFLOW=10;
        c.POTASSIUM.SECRETED=2;c.POTASSIUM.OUTFLOW=2;
        c.BUTYRATE.PRODUCED=10;c.BUTYRATE.ABSORBED=8;c.BUTYRATE.OUTFLOW=2;
        c.CO2.PRODUCED=20;c.CO2.OUTFLOW=20;
        return c;
    }
    constexpr FERMENTATION SAMPLE_SCFA() noexcept {
        FERMENTATION f;f.TIME.ID=1;f.TIME.END_SECONDS=60;
        f.TIME.SOURCE=EVIDENCE::VERIFIED;f.INPUT=EVIDENCE::VERIFIED;
        f.PRODUCTS=EVIDENCE::VERIFIED;f.HEXOSE_CONSUMED=10;
        f.BUTYRATE_NET=10;f.CO2_NET=20;return f;
    }
    constexpr bool FIXTURE() noexcept {
        bool hot=true;auto c=SAMPLE_COLON();auto f=SAMPLE_SCFA();
        const auto a=BIND(c,f);
        hot &= a.HALO==EVIDENCE::VERIFIED&&a.PHYSICAL==EVIDENCE::UNKNOWN&&
            a.TRANSPORT.COVERAGE==2047;
        hot &= W::EQUAL(a.FERMENT.IN,W::FROM(60))&&W::EQUAL(a.FERMENT.OUT,W::FROM(60));
        c.WATER.ABSORBED++;hot &= BIND(c,f).HALO==EVIDENCE::REJECTED;
        c=SAMPLE_COLON();f.BUTYRATE_NET++;hot &= BIND(c,f).HALO==EVIDENCE::REJECTED;
        f=SAMPLE_SCFA();f.TIME.ID++;hot &= BIND(c,f).HALO==EVIDENCE::REJECTED;
        f=SAMPLE_SCFA();c.CO2.SOURCE=EVIDENCE::UNKNOWN;
        hot &= BIND(c,f).HALO==EVIDENCE::UNKNOWN;
        c.CO2.SOURCE=EVIDENCE::BREACHED;hot &= BIND(c,f).HALO==EVIDENCE::BREACHED;
        c=SAMPLE_COLON();c.BUTYRATE.PRODUCED++;c.BUTYRATE.OUTFLOW++;
        hot &= BIND(c,f).HALO==EVIDENCE::REJECTED;
        INVENTORY<SPECIES::WATER> max;max.SOURCE=EVIDENCE::VERIFIED;
        max.START=W::MAXIMUM;max.INFLOW=W::MAXIMUM;
        max.END=W::MAXIMUM;max.ABSORBED=W::MAXIMUM;
        return hot&&BALANCE(max)==EVIDENCE::VERIFIED;
    }
    static_assert(FIXTURE());
    // Independent authenticated measurement receipts, gross/net microbial
    // reaction attribution, full elemental/charge/redox balance, pH,
    // uncertainty, host utilization and native compilation remain HOLD.
}

// SPDX-License-Identifier: 0BSD
// GLONASS CLEO TOPAZ A09: in-memory acknowledgement custody only.
// Native adapter / pointer-free checkpoint encoding / power-loss evidence HOLD.
#include "shared/TOPAZ_BUDGET_CUSTODY.hpp"
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::CLEO::TOPAZ {
    inline constexpr bool NICE=true;
    inline constexpr bool nevereverlandingKINDplaces=true;
    inline constexpr bool ALWAYS_SAVE=true;
    inline constexpr bool ALIVE=NICE&&nevereverlandingKINDplaces&&ALWAYS_SAVE;
    static_assert(ALIVE);
    namespace THAIZARKEEPERS::ACK_CUSTODY {
        using U32=unsigned int;
        static_assert(sizeof(U32)==4);
        // Little-endian LONGA; borrowed input must be readable and stable
        // under exclusive custody, with no allocator callback reentrancy.
        struct LIMB { U32 word=0; LIMB* next=nullptr; };
        struct ALLOCATOR {
            void* context=nullptr;
            LIMB* (*acquire)(void*) noexcept=nullptr;
            void (*release)(void*,LIMB*) noexcept=nullptr;
        };
        enum class STATUS { PENDING, COMMITTED, INVALID, BUDGET,
            ALLOCATION_FAILED, CONFLICT, EVIDENCE_MISSING };
        enum class EVIDENCE { UNKNOWN, VERIFIED, REJECTED };
        struct RECEIPT {
            const LIMB* generation=nullptr;
            const LIMB* revision=nullptr;
            EVIDENCE stage=EVIDENCE::UNKNOWN,flush=EVIDENCE::UNKNOWN,
                publication=EVIDENCE::UNKNOWN,readback=EVIDENCE::UNKNOWN,
                provenance=EVIDENCE::UNKNOWN,durability=EVIDENCE::UNKNOWN;
        };
        constexpr bool qualified(const RECEIPT& r) noexcept {
            return r.stage==EVIDENCE::VERIFIED&&r.flush==EVIDENCE::VERIFIED&&
                r.publication==EVIDENCE::VERIFIED&&r.readback==EVIDENCE::VERIFIED&&
                r.provenance==EVIDENCE::VERIFIED&&r.durability==EVIDENCE::VERIFIED;
        }
        using INFINITILONGA_BUDGET =
            ::NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::CLEO::TOPAZ::BUDGET_CUSTODY::OWNER;
        // One unit per inspected limb; Floyd cycle rejection is independent
        // of the numerical budget. Readable stable pointers are a precondition.
        inline STATUS inspect(const LIMB* p,INFINITILONGA_BUDGET& budget) noexcept {
            if(!p||!budget.valid())return STATUS::INVALID;
            const LIMB* slow=p;const LIMB* fast=p;
            while(p){
                if(!budget.consume())return STATUS::BUDGET;
                if(!p->next&&p->word==0)return STATUS::INVALID;
                p=p->next;
                slow=slow?slow->next:nullptr;
                fast=fast&&fast->next?fast->next->next:nullptr;
                if(fast&&slow==fast)return STATUS::INVALID;
            }
            return STATUS::PENDING;
        }
        inline STATUS compare(const LIMB* a,const LIMB* b,
            INFINITILONGA_BUDGET& budget,int& order) noexcept {
            if(!budget.valid())return STATUS::INVALID;
            order=0;
            while(a||b){
                if(!budget.consume())return STATUS::BUDGET;
                U32 x=a?a->word:0,y=b?b->word:0;
                if(x<y)order=-1;
                if(x>y)order=1;
                if(a)a=a->next;
                if(b)b=b->next;
            }
            return STATUS::PENDING;
        }
        class OWNER {
            ALLOCATOR alloc;
            LIMB* root=nullptr;
            void clear() noexcept {
                while(root){LIMB* p=root;root=p->next;alloc.release(alloc.context,p);}
            }
        public:
            explicit OWNER(ALLOCATOR a) noexcept:alloc(a){}
            ~OWNER() noexcept {clear();}
            OWNER(const OWNER&)=delete;
            OWNER& operator=(const OWNER&)=delete;
            // Internal caller only; source has already passed bounded inspect.
            STATUS stage(const LIMB* source,INFINITILONGA_BUDGET& budget) noexcept {
                if(root||!alloc.acquire||!alloc.release)return STATUS::INVALID;
                LIMB** tail=&root;
                while(source){
                    if(!budget.consume())return STATUS::BUDGET;
                    LIMB* p=alloc.acquire(alloc.context);
                    if(!p)return STATUS::ALLOCATION_FAILED;
                    p->word=source->word;p->next=nullptr;
                    *tail=p;tail=&p->next;source=source->next;
                }
                return STATUS::PENDING;
            }
            const LIMB* view() const noexcept{return root;}
            // Both owners use the same allocator, enforced by caller.
            void swap_same_allocator(OWNER& b) noexcept {
                LIMB* p=root;root=b.root;b.root=p;
            }
        };
        class ACK {
            ALLOCATOR alloc;
            OWNER generation,revision;
            bool pending=true;
        public:
            explicit ACK(ALLOCATOR a) noexcept:alloc(a),generation(a),revision(a){}
            ACK(const ACK&)=delete;
            ACK& operator=(const ACK&)=delete;
            bool save_pending() const noexcept{return pending;}
            void request() noexcept{pending=true;}
            const LIMB* generation_view() const noexcept{return generation.view();}
            const LIMB* revision_view() const noexcept{return revision.view();}
            // Receipt evidence must originate in an independently trusted adapter.
            // This function does not write files or certify physical durability.
            STATUS commit(const RECEIPT& r,const LIMB* requested,
                const LIMB* live_revision,INFINITILONGA_BUDGET& budget) noexcept {
                if(!pending)return STATUS::CONFLICT;
                if(!budget.valid())return STATUS::INVALID;
                if(!qualified(r))return STATUS::EVIDENCE_MISSING;
                const LIMB* inputs[4]={r.generation,r.revision,requested,live_revision};
                for(unsigned i=0;i<4;++i){
                    auto s=inspect(inputs[i],budget);
                    if(s!=STATUS::PENDING)return s;
                }
                int order=0;
                auto s=compare(r.generation,requested,budget,order);
                if(s!=STATUS::PENDING)return s;
                if(order)return STATUS::CONFLICT;
                s=compare(r.revision,live_revision,budget,order);
                if(s!=STATUS::PENDING)return s;
                if(order)return STATUS::CONFLICT;
                if(generation.view()){
                    s=compare(requested,generation.view(),budget,order);
                    if(s!=STATUS::PENDING)return s;
                    if(order<=0)return STATUS::CONFLICT;
                }
                if(revision.view()){
                    s=compare(live_revision,revision.view(),budget,order);
                    if(s!=STATUS::PENDING)return s;
                    if(order<=0)return STATUS::CONFLICT;
                }
                OWNER g(alloc),v(alloc);
                s=g.stage(r.generation,budget);if(s!=STATUS::PENDING)return s;
                s=v.stage(r.revision,budget);if(s!=STATUS::PENDING)return s;
                s=compare(g.view(),requested,budget,order);
                if(s!=STATUS::PENDING)return s;
                if(order)return STATUS::CONFLICT;
                s=compare(v.view(),live_revision,budget,order);
                if(s!=STATUS::PENDING)return s;
                if(order||!qualified(r))return STATUS::CONFLICT;
                // No allocation after this point. Exclusive caller required.
                generation.swap_same_allocator(g);
                revision.swap_same_allocator(v);
                pending=false;
                return STATUS::COMMITTED;
            }
        };
        inline bool fixture() noexcept {
            LIMB a,b,c;a.word=67;b.word=65;c.word=1;a.next=&c;
            INFINITILONGA_BUDGET budget; U32 seed=2,word=0;
            namespace BC=::NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::CLEO::TOPAZ::BUDGET_CUSTODY;
            bool ok=true;
            ok &= budget.reset(&seed,1)==BC::STATUS::READY;
            ok &= inspect(&a,budget)==STATUS::PENDING&&budget.word_at(0,word)&&word==0;
            int order=0;ok &= budget.reset(&seed,1)==BC::STATUS::READY;
            ok &= compare(&a,&b,budget,order)==STATUS::PENDING&&order>0;
            seed=1;ok &= budget.reset(&seed,1)==BC::STATUS::READY;
            ok &= inspect(&a,budget)==STATUS::BUDGET;
            RECEIPT r;ok &= !qualified(r);
            a.next=&a;seed=3;ok &= budget.reset(&seed,1)==BC::STATUS::READY;
            ok &= inspect(&a,budget)==STATUS::INVALID;
            return ok&&BC::fixture();
        }
        // Runtime ownership fixtures require native execution; not constexpr.
    }
}
