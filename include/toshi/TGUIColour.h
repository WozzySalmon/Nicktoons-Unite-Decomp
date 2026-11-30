#ifndef TOSHI_TGUICOLOUR_H
#define TOSHI_TGUICOLOUR_H

#include "toshi/Defines.h"

// The GUI's packed 32-bit colour (four bytes), as in OpenBarnyard's
// TGUIColour.h. DrawFormattedText passes a reference to it to DrawLabel,
// so only the layout is needed here.
class TGUIColour {
public:
    // OpenBarnyard's default colour: opaque white.
    TGUIColour()
        : m_uiAlpha(255), m_uiRed(255), m_uiGreen(255), m_uiBlue(255)
    {
    }

    TUINT8 m_uiAlpha; // 0x0
    TUINT8 m_uiRed;   // 0x1
    TUINT8 m_uiGreen; // 0x2
    TUINT8 m_uiBlue;  // 0x3
};

#endif
