#ifndef GAME_ACAMERAHELPER_H
#define GAME_ACAMERAHELPER_H

#include "toshi/TObject.h"
#include "toshi/TVector4.h"

// An abstract camera helper (0xC bytes): six pure virtual functions and
// three small ones. No Toshi decomp has it, so the functions keep their
// addresses' names. The code is in src/game/ACameraHelper.cpp.
class ACameraHelper : public TObject {
    TDECLARE_CLASS();

public:
    // fn_7F01FE3C calls this slot with a TFLOAT.
    virtual void Unk80012EBC_1(TFLOAT a_fDeltaTime) = 0;
    virtual void Unk80012EBC_2() = 0;
    virtual void Unk80012EBC_3() = 0;
    virtual void Unk80012EBC_4() = 0;
    virtual void Unk80012EBC_5() = 0;
    virtual void Unk80012EBC_6() = 0;
    // Gives the position of the object that lbl_80195670 holds, with w = 1.
    virtual void GetCameraPosition(TVector4 &a_rPosition) __asm__("fn_7F01FB74");
    virtual void Unk7F01FB68();
    virtual void Unk7F01FC8C();

    static TFLOAT UnkStripped() TSTRIPPED; // stand-in for the original's -0.9f

    TINT m_iUnk4; // 0x4
    TINT m_iUnk8; // 0x8
};

// Inline, emitted after the static initialiser (after the implicit
// destructor).
inline void ACameraHelper::Unk7F01FC8C()
{
}

#endif
