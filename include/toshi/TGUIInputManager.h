#ifndef TOSHI_TGUIINPUTMANAGER_H
#define TOSHI_TGUIINPUTMANAGER_H

// The input-manager interface of a screen, as in OpenBarnyard's
// TGUI/TGUIInputManager.h. It has no data: TGUIScreen puts it at +0x98, so
// its vtable is the second one in the object. The pure virtual table of the
// interface is lbl_800AB348 in this game.
#include "toshi/TInputInterface.h"

class TGUIInputManager {
public:
    // Declared: TGUIScreen's constructor stores this vtable before its own.
    TGUIInputManager() {}

    virtual TBOOL DoButtonPress(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions) = 0;
    virtual TBOOL DoButtonRepeat(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions) = 0;
    virtual TBOOL DoButtonRelease(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions) = 0;
    virtual TBOOL DoAxisMove(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions) = 0;
    virtual TBOOL DoPointerMove(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions) = 0;
    virtual void DoRolloverUpdate() = 0;
};

#endif
