#ifndef GAME_AGUISOUNDFACTORY_H
#define GAME_AGUISOUNDFACTORY_H

#include "toshi/PPropertyName.h"
#include "toshi/TGUISoundFactory.h"

// The game's implementation of TGUISoundFactory: a sorted array of names and
// sound IDs, searched by binary search. The code is in
// src/game/AGUISoundFactory.cpp.
class AGUISoundFactory : public TGUISoundFactory {
    TDECLARE_CLASS();

public:
    AGUISoundFactory();
    virtual ~AGUISoundFactory();

    virtual TINT16 GetSoundID(const PPropertyName &a_rcName) __asm__("fn_7F0356A0");
    virtual TINT16 Unknown_0x18(const PPropertyName &a_rcName) __asm__("fn_7F035914");
    virtual PPropertyName Unknown_0x1C();

    struct TUnk7F035610 {
        PPropertyName m_oName0; // 0x0
        TUINT8 m_aUnk8[2];      // 0x8
        TINT16 m_iUnkA;         // 0xA
    }; // 0xC

    struct TUnk4;

    struct TUnk7F0356A0 {
        TINT m_iIndex;    // 0x0
        TUnk4 *m_poArray; // 0x4

        TUnk7F0356A0() { m_iIndex = 0; m_poArray = TNULL; }
        TUnk7F0356A0(TINT a_iIndex, TUnk4 *a_poArray) { m_iIndex = a_iIndex; m_poArray = a_poArray; }
        TBOOL Unk7F035914() const { return m_iIndex == -1; }
        const TUnk7F035610 &Unk7F035B88() const { return m_poArray->m_pUnk10[m_iIndex]; }
    };

    struct TUnk4 {
        TUnk4() {}
        TUnk4(TINT a_iUnk4, TINT a_iUnk8)
        {
            m_iUnk8 = 0;
            m_iUnk4 = a_iUnk4;
            m_pUnkC = a_iUnk8;
            if (m_pUnkC > 0)
                m_pUnk10 = new TUnk7F035610[m_pUnkC];
            else
                m_pUnk10 = TNULL;
        }

        TINT m_iUnk4;           // 0x0: 10
        TINT m_iUnk8;           // 0x4: entries in the array
        TINT m_pUnkC;           // 0x8
        TUnk7F035610 *m_pUnk10; // 0xC: array of 0xC-byte entries
    }; // 0x10

    TUnk7F0356A0 Unk7F0356A0(PPropertyName &a_rName)
    {
        TUnk4 *pUnk = &m_oUnk4;
        TINT iLow = 0;
        TINT iHigh = pUnk->m_iUnk8 - 1;
        TINT iIndex;

        if (iLow <= iHigh) {
            for (;;) {
                TINT iMiddle = (iLow + iHigh) / 2;
                TUnk7F035610 *pEntry = &pUnk->m_pUnk10[iMiddle];
                TINT iCompare = -pEntry->m_oName0.Compare(a_rName);

                if (iCompare < 0) {
                    iHigh = iMiddle - 1;
                } else if (iCompare > 0) {
                    iLow = iMiddle + 1;
                } else {
                    iIndex = iMiddle - 1;
                    while (iIndex >= iLow && pUnk->m_pUnk10[iIndex].m_oName0.Compare(a_rName) == 0)
                        iIndex--;
                    break;
                }

                if (iLow > iHigh)
                    break;
            }
            iIndex++;
        } else {
            iIndex = -1;
        }

        TUnk7F0356A0 it;
        it.m_iIndex = iIndex;
        it.m_poArray = &m_oUnk4;
        return it;
    }

    TUnk4 m_oUnk4; // 0x4
};

#endif
