#ifndef GAME_AGHOSTSCHEDULE_H
#define GAME_AGHOSTSCHEDULE_H

#include "game/AEnemySchedule.h"

// Placeholder for the ghost schedules (0x80 bytes). Its unit,
// game/Unk7F0DADD4.cpp, is still original code. The slots below are the
// ones whose function differs from AEnemySchedule's vtable; slot 27 is
// the one it adds (tools/vtdiff.py).
class AGhostSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    AGhostSchedule() __asm__("fn_7F0DAE3C");

    virtual void *Unk7F1C1D6C(TINT a_iUnk) __asm__("fn_7F0DC224"); // slot 11
    virtual void Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk) __asm__("fn_7F0DBD9C"); // slot 14
    virtual void Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk) __asm__("fn_7F0DBE84"); // slot 15
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk) __asm__("fn_7F0DB188"); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime) __asm__("fn_7F0DB83C"); // slot 17
    virtual TFLOAT Unk7F0C7600() __asm__("fn_7F0DC1C8"); // slot 19
    virtual TINT Unk27() __asm__("fn_7F0DC1C0"); // slot 27

    TUINT8 m_aUnk58[0x80 - 0x58]; // 0x58..0x7F
};

#endif
