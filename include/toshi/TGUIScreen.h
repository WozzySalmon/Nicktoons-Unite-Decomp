#ifndef TOSHI_TGUISCREEN_H
#define TOSHI_TGUISCREEN_H

#include "toshi/Defines.h"
#include "toshi/TClass.h"

class TGUIWidget;

// TGUIScreen's focused widget is at 0x100, as in OpenBarnyard's
// Toshi/TGUI/TGUIScreen.h (m_pFocusedWidget).
class TGUIScreen {
public:
    static TClass ms_oClass;
    TUINT8 m_aUnk00[0x100]; // 0x0
    TGUIWidget *m_pFocusedWidget; // 0x100
};

#endif
