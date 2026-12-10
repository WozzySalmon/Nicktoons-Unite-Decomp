#ifndef GAME_TUNK7F20BF94_H
#define GAME_TUNK7F20BF94_H

#include "game/TUnkGUIElement.h"
#include "game/TUnk7F20C4B8.h"
#include "toshi/T2Vector.h"

// A row of the four players' HUD icons (0x84 bytes, vtable lbl_800A3B30,
// code in game/TUnk7F20BF94.cpp), each icon the child of the one before.
class TUnk7F20BF94 : public TUnkGUIElement {
public:
    typedef T2Vector<TUnk7F20C4B8 *, 4> IconVector;

    // Which player an icon shows, and its scale.
    struct Entry {
        Entry() : m_iPlayer(5), m_fScale(1.0f) {}

        TINT m_iPlayer;  // 0x0
        TFLOAT m_fScale; // 0x4
    };

    TUnk7F20BF94(TFLOAT a_fSpacing);
    virtual ~TUnk7F20BF94();

    // Makes the icons and sizes the element round them.
    void Init();

    IconVector m_oIcons;   // 0x4C
    TFLOAT m_fSpacing;     // 0x60: added to each icon's width
    Entry m_aEntries[4];   // 0x64
};

#endif
