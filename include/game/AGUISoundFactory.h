#ifndef GAME_AGUISOUNDFACTORY_H
#define GAME_AGUISOUNDFACTORY_H

#include "toshi/PPropertyName.h"
#include "toshi/TGUISoundFactory.h"
#include "toshi/TSortedArray.h"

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

    // A sound: its name and ID. The lookups search with a key built from
    // the name (a temporary, destroyed before the result is read).
    struct TUnk7F035610 {
        TUnk7F035610() {}
        TUnk7F035610(const PPropertyName &a_rcName) { m_oName0 = a_rcName; }

        PPropertyName m_oName0; // 0x0
        TUINT8 m_aUnk8[2];      // 0x8
        TINT16 m_iUnkA;         // 0xA
    }; // 0xC

    // Ordered by name (TSortedArray negates it).
    struct SortResults {
        TINT operator()(const TUnk7F035610 &a_rcA, const TUnk7F035610 &a_rcB) const
        {
            return a_rcA.m_oName0.Compare(a_rcB.m_oName0);
        }
    };

    typedef TSortedArray<TUnk7F035610, SortResults> SoundArray;

    SoundArray m_oUnk4; // 0x4
};

#endif
