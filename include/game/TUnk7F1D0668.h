#ifndef GAME_TUNK7F1D0668_H
#define GAME_TUNK7F1D0668_H

#include "game/TUnkGUIElement.h"

// The fixed-size stack of GUI elements (0x54 bytes) the upgrade lists and
// the upgrade info element keep: the index of the last element, then room
// for 20 pointers. Push, GetCount and At are in game/Unk7F1CAEC0.cpp, Clear
// in game/Unk7F1D08E0.cpp.
class TUnk7F1D0668 {
public:
    TUnk7F1D0668() : m_iLast(-1) {}
    void Push(TUnkGUIElement *const *a_ppElement);
    TINT GetCount();
    TUnkGUIElement **At(TINT a_iIndex);
    void Clear();

    TINT m_iLast;
    TUnkGUIElement *m_apElements[20];
};

#endif
