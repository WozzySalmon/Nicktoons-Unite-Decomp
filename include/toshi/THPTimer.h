#ifndef TOSHI_THPTIMER_H
#define TOSHI_THPTIMER_H

#include "toshi/Defines.h"

// Nintendo's SDK: OSGetTick.
extern "C" TUINT32 fn_8001C050();

// Toshi's high-precision timer (OpenJPOG's THPTimer), 0x10 bytes, on the
// OS's time base (the bus clock / 4). The code is in src/toshi/THPTimer.cpp.
class THPTimer {
public:
    THPTimer();
    ~THPTimer();

    void Reset();
    void Update();
    // Returns the time of the last frame, or ms_fFixedDelta when
    // ms_bUseFixedDelta is set. The names are made up.
    TFLOAT GetDelta() const;
    TUINT32 GetRaw32() { return fn_8001C050(); }

    static TBOOL ms_bUseFixedDelta __asm__("_8THPTimer.ms_bUseFixedDelta");
    static TFLOAT ms_fFixedDelta __asm__("_8THPTimer.ms_fFixedDelta");

    TFLOAT m_fCurrent;       // 0x0: seconds since the time base started
    TUINT32 m_uiOldTime;     // 0x4
    TUINT32 m_uiCurrentTime; // 0x8
    TFLOAT m_fDelta;         // 0xC
};

#endif
