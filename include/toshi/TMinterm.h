#ifndef TOSHI_TMINTERM_H
#define TOSHI_TMINTERM_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"
#include "toshi/TArray.h"

// One product term of the boolean function of a dialog's SKU condition, as in
// OpenBarnyard (Toshi/TMinterm.h). Not decompiled yet: the operator names
// array keeps its address.
class TMinterm {
public:
    // OpenBarnyard's constructor initialises both words (the game's new[]
    // zeroing loop in TGUIDialogBlock::Load confirms it).
    TMinterm() : m_uiUnk0(0), m_uiUnk4(0) {}

    static const TCHAR *const ms_aEnglishOpNames[] __asm__("lbl_800B8648");

    TUINT m_uiUnk0; // 0x0
    TUINT m_uiUnk4; // 0x4
};

#endif
