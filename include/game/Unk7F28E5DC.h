#ifndef GAME_UNK7F28E5DC_H
#define GAME_UNK7F28E5DC_H

#include "toshi/Defines.h"

// A small class that holds one callback and keeps its one instance in
// lbl_80195FFC. game/Unk7F246108.cpp creates it (8 bytes) with fn_7F246108;
// AApplication calls it. Not identified yet. The code is in
// src/game/Unk7F28E5DC.cpp.
class TLoadingCallback {
public:
    typedef void (*t_Callback)();

    TLoadingCallback(t_Callback a_fnCallback);
    ~TLoadingCallback();

    // Calls the callback, if there is one.
    void RunCallback();

    static TLoadingCallback *ms_pInstance __asm__("lbl_80195FFC");

    TINT m_iUnk00;            // 0x0: not used here
    t_Callback m_fnCallback;  // 0x4
};

#endif
