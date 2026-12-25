#ifndef GAME_AGUIELEMENTSTACK_H
#define GAME_AGUIELEMENTSTACK_H

#include "game/T2GUIElement.h"

// The fixed-size stack of GUI elements (0x54 bytes) the upgrade lists and
// the upgrade info element keep: the index of the last element, then room
// for 20 pointers. Push, GetCount and At are in game/AInGameMenuScreen.cpp, Clear
// in game/AWeaponUpgradeList.cpp.
class AGUIElementStack {
public:
    AGUIElementStack() : m_iLast(-1) {}
    void Push(T2GUIElement *const *a_ppElement);
    // Push by reference (the name is made up): through it the slot's
    // address is the offset plus the base (`add r4, rIndex, rBase`), as in
    // the upgrade lists' loops (AUpgradeMainPanel::Layout, AUpgradeSavingPanel::Layout).
    void PushRef(T2GUIElement *const &a_rpElement) { Push(&a_rpElement); }
    TINT GetCount();
    T2GUIElement **At(TINT a_iIndex);
    void Clear();

    TINT m_iLast;
    T2GUIElement *m_apElements[20];
};

#endif
