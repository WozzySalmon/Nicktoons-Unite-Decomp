#ifndef TOSHI_TGUIWIDGET_H
#define TOSHI_TGUIWIDGET_H

#include "toshi/TGUIDeserialisable.h"

// The base of GUI widgets, as in OpenBarnyard (TGUI/TGUIWidget.h). The slots
// below are the ones the game's input context calls; they are listed here so
// that overrides don't create new slots and shift the vtable.
struct TGUIWidgetAction;

class TGUIWidget : public TGUIDeserialisable {
public:
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) = 0; // slot 11 (AEnemy.h's argument list)
    virtual void *GetWidgetInfo() = 0;                 // slot 12

    TUINT8 m_aUnk04[0x54];   // 0x04..0x57
    TGUIWidgetAction *m_pActionListHead; // 0x58

    static TClass ms_oClass;
};

struct TGUIWidgetAction {
    TGUIWidgetAction *m_pNext;  // 0x0
    TUINT8 m_aUnk04[0x10];      // 0x4
    TINT m_iDoodad;             // 0x14
    const TWCHAR *m_pLabel;     // 0x18
    TINT m_iCommand;            // 0x1C
    TBOOL m_bEnabled;           // 0x20
    TUINT8 m_aUnk24[0x34];      // to the next node
};

struct TGUIWidgetInfo {
    TUINT8 m_aUnk00[0x40]; // 0x0
    TUINT m_uiActions;     // 0x40
};

#endif
