#ifndef TOSHI_TGUIMANAGER_H
#define TOSHI_TGUIMANAGER_H

#include "toshi/TNodeList.h"

class TGUIStyle;

// The GUI manager's singleton (OpenBarnyard's TGUI/TGUIManager.h). Its
// singleton pointer and the two functions used by TGUIStyleBlock are the
// original's code.
class TGUIManager {
public:
    static TGUIManager *GetSingleton() { return ms_pSingleton; }

    void AddStyleInstance(TGUIStyle *a_pStyle) __asm__("fn_7F2643A0");
    TNodeList<TGUIStyle> *GetStyleInstanceList() __asm__("fn_7F26495C");

    static TGUIManager *ms_pSingleton __asm__("lbl_80195F70");
};

#endif
