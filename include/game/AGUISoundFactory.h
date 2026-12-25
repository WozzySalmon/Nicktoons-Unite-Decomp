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

    virtual TINT16 GetSoundID(const PPropertyName &a_rcName);
    virtual TINT16 Unknown_0x18(const PPropertyName &a_rcName) __asm__("fn_7F035914");
    virtual PPropertyName Unknown_0x1C();

    // A sound: its name and ID. The lookups search with a key built from
    // the name (a local of FindSound in AGUISoundFactory.cpp).
    struct AGUISoundEntry {
        AGUISoundEntry() {}
        AGUISoundEntry(const PPropertyName &a_rcName) { m_oName0 = a_rcName; }

        PPropertyName m_oName0; // 0x0
        TUINT8 m_aUnk8[2];      // 0x8
        TINT16 m_iSoundID;         // 0xA
    }; // 0xC

    // Ordered by name (TSortedArray negates it).
    struct SortResults {
        TINT operator()(const AGUISoundEntry &a_rcA, const AGUISoundEntry &a_rcB) const
        {
            return a_rcA.m_oName0.Compare(a_rcB.m_oName0);
        }
    };

    typedef TSortedArray<AGUISoundEntry, SortResults> SoundArray;

    SoundArray m_oSounds; // 0x4
};

#endif
