#ifndef GAME_TUNK7F218EAC_H
#define GAME_TUNK7F218EAC_H

#include "game/TUnkGUIElement.h"
#include "toshi/T2Vector.h"

class APlayerEntity;

// The 0x130-byte element TUnk7F218EAC makes for each player (its code,
// from the constructor fn_7F219740, is in game/Unk7F219740.cpp; not
// decompiled yet). Only its constructor is declared.
class TUnk7F219740 : public TUnkGUIElement {
public:
    TUnk7F219740(APlayerEntity *a_pPlayer, TFLOAT a_fUnk, TINT a_iUnk) __asm__("fn_7F219740");

    TUINT8 m_aUnk4C[0x130 - 0x4C]; // 0x4C
};

// A column of one TUnk7F219740 per player (0x94 bytes, vtable
// lbl_800A4E08, only the destructor overridden), the players with the
// highest value first. The code is in game/Unk7F218EAC.cpp.
class TUnk7F218EAC : public TUnkGUIElement {
public:
    typedef T2Vector<TUnk7F219740 *, 4> ItemList;

    // A player, a value read from the huddata for its index and another
    // for its character.
    class Entry {
    public:
        Entry() : m_pPlayer(TNULL), m_fUnk4(1.0f), m_iUnk8(-1) {}

        Entry operator=(const Entry &a_rOther)
        {
            m_pPlayer = a_rOther.m_pPlayer;
            m_fUnk4 = a_rOther.m_fUnk4;
            m_iUnk8 = a_rOther.m_iUnk8;
            return *this;
        }

        APlayerEntity *m_pPlayer; // 0x0
        TFLOAT m_fUnk4;           // 0x4
        TINT m_iUnk8;             // 0x8
    };

    TUnk7F218EAC(TFLOAT a_fSpacing) __asm__("fn_7F218EAC");
    virtual ~TUnk7F218EAC();

    // Makes the elements and stacks them.
    void Unk7F219108() __asm__("fn_7F219108");
    // The value for the character a_iCharacter (0 when there is none).
    TINT Unk7F219518(TINT a_iCharacter) __asm__("fn_7F219518");
    TFLOAT Unk7F219568(TINT a_iIndex) __asm__("fn_7F219568");
    APlayerEntity *Unk7F2195C4(TINT a_iIndex) __asm__("fn_7F2195C4");
    // The first element's size.
    void Unk7F21960C(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight) __asm__("fn_7F21960C");

    ItemList m_oItems;      // 0x4C
    TFLOAT m_fSpacing;      // 0x60
    Entry m_aEntries[4];    // 0x64
};

#endif
