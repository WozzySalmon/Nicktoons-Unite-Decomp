#ifndef TOSHI_TMATRIX44_H
#define TOSHI_TMATRIX44_H

#include "toshi/Defines.h"

class TQuaternion;

// Toshi's 4x4 matrix (0x40 bytes), with only what the skeleton code uses.
// The code is in game/Unk7F292AE8.cpp, not decompiled yet: the functions
// keep their address names.
class TMatrix44 {
public:
    TMatrix44() {}

    void Identity() __asm__("fn_7F292AE8");
    // this = a_rcLeft * a_rcRight (the order is a guess).
    void Multiply(const TMatrix44 &a_rcLeft, const TMatrix44 &a_rcRight) __asm__("fn_7F292D00");
    // Sets the rotation part from a quaternion.
    void SetFromQuaternion(const TQuaternion &a_rcQuat) __asm__("fn_7F293AD0");

    TFLOAT m_f11, m_f12, m_f13, m_f14; // 0x0
    TFLOAT m_f21, m_f22, m_f23, m_f24; // 0x10
    TFLOAT m_f31, m_f32, m_f33, m_f34; // 0x20
    TFLOAT m_f41, m_f42, m_f43, m_f44; // 0x30
};

#endif
