#ifndef TOSHI_TRANDOM_H
#define TOSHI_TRANDOM_H

#include "toshi/Defines.h"

#define RANDSIZL 4
#define RANDSIZ (1 << RANDSIZL)

// Toshi's random number generator: Bob Jenkins' ISAAC, as in OpenBarnyard
// (0x94 bytes). The code is in src/toshi/TRandom.cpp. Only the functions the
// game has out of line are declared.
class TRandom {
public:
    TRandom();

    TINT GetInt(TUINT32 a_iUpper);

    void SetSeed(TUINT a_uiSeed)
    {
        m_uiSeed = a_uiSeed;
        RandInit();
    }

    TUINT32 RandRaw()
    {
        if (--m_uiRndCnt == (TUINT32)-1) {
            Isaac();
            m_uiRndCnt = RANDSIZ - 1;
            return m_pRandrsl[m_uiRndCnt];
        }
        return m_pRandrsl[m_uiRndCnt];
    }

    // OpenBarnyard's TRandom::GetFloat: a random float in [0, 1).
    TFLOAT GetFloat()
    {
        return (TFLOAT)(TINT)(RandRaw() >> 1) * 4.6566129E-10f;
    }

    // A random float in [-1, 1) (the game's particle code inlines it).
    TFLOAT GetFloatSigned()
    {
        return (TFLOAT)(TINT)(RandRaw() >> 1) * 9.3132257E-10f - 1.0f;
    }

    // OpenBarnyard's TRandom::GetFloatMinMax. Through GetFloat(): under
    // -ffast-math (game/Unk7F1E2298.cpp) a written-out product folds
    // (a_fUpper - a_fLower) into the scale constant; the original doesn't.
    // With a range of 1 (-0.5f, 0.5f) the product folds away: a_fLower is
    // then loaded before the random code and added by an fmadds
    // (game/APopperShieldEffect.cpp's star directions).
    TFLOAT GetFloatMinMax(TFLOAT a_fLower, TFLOAT a_fUpper)
    {
        return (a_fUpper - a_fLower) * GetFloat() + a_fLower;
    }

    // GetFloatMinMax with the bounds by reference (the name is a guess): the
    // particle emitters' code only matches with this one, and most other
    // code only with the one above.
    TFLOAT GetFloatBetween(const TFLOAT &a_rfLower, const TFLOAT &a_rfUpper)
    {
        TFLOAT fLower = a_rfLower;
        TFLOAT fUpper = a_rfUpper;
        return fLower + (fUpper - fLower) * GetFloat();
    }

    // (a_fUpper - a_fLower) times a random float in [0, 1): GetFloatMinMax
    // without adding a_fLower (AEnemy's pickup-drop roll, AEnemy::DropPickups).
    TFLOAT GetFloatRange(TFLOAT a_fLower, TFLOAT a_fUpper)
    {
        return (a_fUpper - a_fLower) * GetFloat();
    }

    // a_fMax times a random float in [0, 1): the argument is read before the
    // random number (AProjectileDoodleBob's AddRandomVelocity).
    TFLOAT GetFloatMax(TFLOAT a_fMax)
    {
        return a_fMax * GetFloat();
    }

    void Isaac();
    void RandInit();

    TUINT32 m_uiSeed;             // 0x0
    TUINT32 m_uiRndCnt;           // 0x4
    TUINT32 m_pRandrsl[RANDSIZ];  // 0x8
    TUINT32 m_pRandmem[RANDSIZ];  // 0x48
    TUINT32 m_uiRandA;            // 0x88
    TUINT32 m_uiRandB;            // 0x8C
    TUINT32 m_uiRandC;            // 0x90
};

#endif
