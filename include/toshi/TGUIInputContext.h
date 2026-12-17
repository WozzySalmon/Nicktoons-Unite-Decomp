#ifndef TOSHI_TGUIINPUTCONTEXT_H
#define TOSHI_TGUIINPUTCONTEXT_H

#include "toshi/TArray.h"
#include "toshi/TNodeList.h"
#include "toshi/TObject.h"

class TGUIWidget;
class TGUIWidgetAction;
class TGUIScreen;

// A screen's input context, which the game implements (AGUIInputContext):
// it shows the commands of the focused widget and gets the actions the
// widgets fire. As in OpenBarnyard (TGUI/TGUIInputContext.h), whose
// comments follow this game's PS2 version. The code is in the unit at
// 0x7F26245C, now decompiled as toshi/TGUIInputContext.cpp.
class TGUIInputContext : public TObject {
    TDECLARE_CLASS();

public:
    // A command shown by the input context. The list node is at 0, the
    // doodad at 0xC (as in OpenBarnyard's ContextCommandInfo).
    struct ContextCommandInfo : public TNodeList<ContextCommandInfo>::TNode {
        ContextCommandInfo(TINT a_iCommand) : m_iCommand(a_iCommand) {}
        virtual ~ContextCommandInfo() {}

        TINT m_iCommand; // 0xC
    };

    struct InputMapping {
        InputMapping() {}
        ~InputMapping() {}

        TINT m_iDoodad;  // 0x0
        TINT m_iCommand; // 0x4
    };

    TGUIInputContext();
    virtual ~TGUIInputContext();

    virtual void UpdateStatusDisplay();
    virtual void FireWidgetAction(TGUIWidget *a_pWidget, TGUIWidgetAction *a_pAction);
    virtual void Unknown_0x1C();
    virtual void SetContextCommand(ContextCommandInfo &a_rCommand, TINT a_iCommandID, const TWCHAR *a_wszLabel) = 0;

    void SetScreen(TGUIScreen *a_pScreen);
    void AddContextCommand(TINT a_iCommand) TSTRIPPED;
    void *Unk7F26252C();

    TGUIScreen *m_pScreen;                       // 0x4
    TNodeList<ContextCommandInfo> m_oCommands;    // 0x8
    TArray<InputMapping> m_aInputMappings;       // 0x18
};

#endif
