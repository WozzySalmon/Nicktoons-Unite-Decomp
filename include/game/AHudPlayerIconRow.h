#ifndef GAME_AHUDPLAYERICONROW_H
#define GAME_AHUDPLAYERICONROW_H

#include "game/T2GUIElement.h"
#include "game/AHudPlayerIcon.h"
#include "toshi/T2Vector.h"

// A row of the four players' HUD icons (0x84 bytes, vtable _vt.17AHudPlayerIconRow,
// code in game/AHudPlayerIconRow.cpp), each icon the child of the one before.
class AHudPlayerIconRow : public T2GUIElement {
public:
    typedef T2Vector<AHudPlayerIcon *, 4> IconVector;

    // Which player an icon shows, and its scale.
    struct Entry {
        Entry() : m_iPlayer(5), m_fScale(1.0f) {}

        TINT m_iPlayer;  // 0x0
        TFLOAT m_fScale; // 0x4
    };

    AHudPlayerIconRow(TFLOAT a_fSpacing);
    virtual ~AHudPlayerIconRow();

    // Makes the icons and sizes the element round them.
    void Init();

    IconVector m_oIcons;   // 0x4C
    TFLOAT m_fSpacing;     // 0x60: added to each icon's width
    Entry m_aEntries[4];   // 0x64
};

#endif
