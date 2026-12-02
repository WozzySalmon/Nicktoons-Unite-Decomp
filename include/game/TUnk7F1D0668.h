#ifndef GAME_TUNK7F1D0668_H
#define GAME_TUNK7F1D0668_H

#include "game/TUnkGUIElement.h"

// The fixed-size stack of GUI elements (0x54 bytes) the upgrade lists and
// the upgrade info element keep: the index of the last element, then room
// for 20 pointers. Push, GetCount and At are in game/Unk7F1CAEC0.cpp, Clear
// in game/Unk7F1D0750.cpp.
class TUnk7F1D0668 {
public:
    TUnk7F1D0668() : m_iLast(-1) {}
    void Push(TUnkGUIElement *const *a_ppElement) __asm__("fn_7F1D0668");
    TINT GetCount() __asm__("fn_7F1D0690");
    TUnkGUIElement **At(TINT a_iIndex) __asm__("fn_7F1D069C");
    void Clear() __asm__("fn_7F1D39FC");

    TINT m_iLast;
    TUnkGUIElement *m_apElements[20];
};

#endif
