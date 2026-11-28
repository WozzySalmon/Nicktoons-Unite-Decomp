#ifndef TOSHI_TGUIINPUTCONTEXT_H
#define TOSHI_TGUIINPUTCONTEXT_H

#include "toshi/TObject.h"

class TGUIWidget;
class TGUIWidgetAction;

// A screen's input context, which the game implements (AGUIInputContext):
// it shows the commands of the focused widget and gets the actions the
// widgets fire. As in OpenBarnyard (TGUI/TGUIInputContext.h), whose
// comments follow this game's PS2 version. 0x28 bytes; the code is in the
// unit at 0x7F26245C, not decompiled yet, so the functions keep their
// addresses' names and the data is a placeholder.
class TGUIInputContext : public TObject {
    TDECLARE_CLASS();

public:
    struct ContextCommandInfo;

    TGUIInputContext() __asm__("fn_7F262DD8");
    virtual ~TGUIInputContext();

    virtual void UpdateStatusDisplay() __asm__("fn_7F262F44");
    virtual void FireWidgetAction(TGUIWidget *a_pWidget, TGUIWidgetAction *a_pAction) __asm__("fn_7F263168");
    virtual void Unknown_0x1C() __asm__("fn_7F26316C");
    virtual void SetContextCommand(ContextCommandInfo &a_rCommand, TINT a_iCommandID, const TWCHAR *a_wszLabel) = 0;

    TUINT8 m_aUnk04[0x24];
};

#endif
