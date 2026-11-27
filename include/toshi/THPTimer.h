#ifndef TOSHI_THPTIMER_H
#define TOSHI_THPTIMER_H

#include "toshi/Defines.h"

// Nintendo's SDK: OSGetTick.
extern "C" TUINT32 fn_8001C050();

// Toshi's high-precision timer (OpenJPOG's THPTimer), 0x10 bytes. Its code
// (game/Unk7F28ED54.cpp) isn't decompiled yet: the functions keep the
// original's names.
class THPTimer {
public:
    THPTimer();
    ~THPTimer();

    void Update() __asm__("fn_7F28F02C");
    // Returns the time of the last frame (or a fixed time, lbl_80196004).
    TFLOAT GetDelta() const __asm__("fn_7F28F0D8");
    TUINT32 GetRaw32() { return fn_8001C050(); }

    TUINT8 m_aUnk[0x10];
};

#endif
