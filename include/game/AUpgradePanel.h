#ifndef GAME_AUPGRADEPANEL_H
#define GAME_AUPGRADEPANEL_H

#pragma interface

#include "game/T2GUIElement.h"
#include "toshi/TInputInterface.h"

class AWeaponUpgradeState;

// The info box shown over the weapon upgrade screen (0x70 bytes; code in
// game/AUpgradePanel.cpp). The three new virtual functions keep their slots'
// addresses' names. Its virtual functions are all inline, yet the original
// has one global copy of the compiler-written destructor and Unk12, after
// the constructor, which the derived classes' vtables in other units use:
// #pragma interface here and #pragma implementation in that unit give that.
class AUpgradePanel : public T2GUIElement {
public:
    AUpgradePanel(void *a_pUnk);

    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent) = 0;
    virtual void Layout() {}
    virtual TINT GetAnswer() = 0;

    AWeaponUpgradeState *m_pState; // 0x4C
};

#endif
