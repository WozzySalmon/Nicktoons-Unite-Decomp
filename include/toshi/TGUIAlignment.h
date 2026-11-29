#ifndef TOSHI_TGUIALIGNMENT_H
#define TOSHI_TGUIALIGNMENT_H

#include "toshi/Defines.h"

// The alignment values used by the GUI's text and texture placement, as in
// OpenBarnyard's TGUIAlignment.h.
enum TGUIAlignment {
    TGUIAlignment_Center = 0,
    TGUIAlignment_Left = 1,
    TGUIAlignment_Right = 2,
    TGUIAlignment_Top = TGUIAlignment_Left,
    TGUIAlignment_Bottom = TGUIAlignment_Right,
    TGUIAlignment_NUMOF = 3
};

#endif
