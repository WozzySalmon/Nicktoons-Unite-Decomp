#ifndef TOSHI_TGUIMANAGER_H
#define TOSHI_TGUIMANAGER_H

#include "toshi/TGUIWidget.h"
#include "toshi/TNodeList.h"
#include "toshi/TSumOfMinterms.h"

class TGUIStyle;

// The parts of TGUIManager (a singleton, as in OpenBarnyard's
// TGUI/TGUIManager.h) used by the style and dialog blocks. None of these
// functions is decompiled yet, so they keep their addresses. The two lists are at the same
// offsets as in OpenBarnyard (0x2C and 0x5C).
class TGUIManager {
public:
    struct TopLevelInfo : public TNodeList<TopLevelInfo>::TNode {
        TGUIWidget *m_pWidget;          // 0xC
        TSumOfMinterms m_oUnk10;        // 0x10
    };

    static TGUIManager *GetSingleton() { return ms_pSingleton; }
    static TGUIManager *ms_pSingleton __asm__("lbl_80195F70");

    void AddStyleInstance(TGUIStyle *a_pStyle) __asm__("fn_7F2643A0");
    TNodeList<TGUIStyle> *GetStyleInstanceList() __asm__("fn_7F26495C");

    TNodeList<TopLevelInfo> &GetTopLevelInstanceList() __asm__("fn_7F264964");
    TArray<TPString8> &GetSkuArray() __asm__("fn_7F264974");
    void AddTopLevelInstance(TGUIWidget *a_pWidget, TSumOfMinterms &a_rSkuFunction)
        __asm__("fn_7F2643D0");
};

#endif
