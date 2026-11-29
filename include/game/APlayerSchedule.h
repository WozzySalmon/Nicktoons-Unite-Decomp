#ifndef GAME_APLAYERSCHEDULE_H
#define GAME_APLAYERSCHEDULE_H

#include "game/AAISchedule.h"

// The players' schedule (0x60 bytes). Its unit, src/game/Unk7F0B2868.cpp, is
// not decompiled yet; its constructor is fn_7F0B2A40. Its vtable is
// _vt.15APlayerSchedule: the slots below are the ones whose function differs
// from AAISchedule's (tools/vtdecl.py); it adds none.
class APlayerSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    APlayerSchedule() __asm__("fn_7F0B2A40");
    virtual ~APlayerSchedule() {}

    virtual void *Unk7F1C1D6C(TINT a_iUnk) __asm__("fn_7F0B46E4"); // slot 11
    virtual void Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk) __asm__("fn_7F0B2AFC"); // slot 14
    virtual void Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk) __asm__("fn_7F0B2B6C"); // slot 15
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk) __asm__("fn_7F0B2D30"); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime) __asm__("fn_7F0B3708"); // slot 17

    TUINT8 m_aUnk40[0x60 - 0x40]; // 0x40..0x5F
};

#endif
