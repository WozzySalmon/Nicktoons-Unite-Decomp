#ifndef GAME_TLOADINGCALLBACK_H
#define GAME_TLOADINGCALLBACK_H

#include "toshi/Defines.h"

// A small class that holds one callback and keeps its one instance in
// TLoadingCallback::ms_pInstance. game/ADiscErrorScreen.cpp creates it (8 bytes) with
// ADiscErrorScreen::CheckCallback; AApplication calls it. Not identified yet. The code is in
// src/game/TLoadingCallback.cpp.
class TLoadingCallback {
public:
    typedef void (*t_Callback)();

    TLoadingCallback(t_Callback a_fnCallback);
    ~TLoadingCallback();

    // Calls the callback, if there is one.
    void RunCallback();

    static TLoadingCallback *ms_pInstance __asm__("_16TLoadingCallback.ms_pInstance");

    TINT m_iUnk00;            // 0x0: not used here
    t_Callback m_fnCallback;  // 0x4
};

#endif
