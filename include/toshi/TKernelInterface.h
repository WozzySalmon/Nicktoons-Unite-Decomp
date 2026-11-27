#ifndef TOSHI_TKERNELINTERFACE_H
#define TOSHI_TKERNELINTERFACE_H

#include "toshi/Defines.h"

// Toshi's high-precision timer (OpenJPOG's THPTimer). Only what TApplication
// uses is declared.
class THPTimer {
public:
    // Returns the time of the last frame (or a fixed time, lbl_80196004).
    TFLOAT GetDelta() const __asm__("fn_7F28F0D8");

    TUINT8 m_aUnk[0x18];
};

// Toshi's kernel (OpenJPOG's TKernelInterface): its Update (fn_7F299BD4)
// updates the timer at 0x28, counts the frame rate and updates the scheduler
// at 0x10, as OpenJPOG's does. Only what TApplication uses is declared; the
// game keeps the one kernel in the global pointer lbl_8019606C.
class TKernelInterface {
public:
    void Update() __asm__("fn_7F299BD4");
    THPTimer *GetSystemTimer() { return &m_oSysTimer; }

    TUINT8 m_aUnk00[0x28];
    THPTimer m_oSysTimer; // 0x28
};

extern TKernelInterface *g_pKernel __asm__("lbl_8019606C");

#endif
