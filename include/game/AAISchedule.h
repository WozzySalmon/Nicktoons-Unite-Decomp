#ifndef GAME_AAISCHEDULE_H
#define GAME_AAISCHEDULE_H

#include "game/ANTEntityComponent.h"
#include "game/TUnk7F1C27E4.h"

// The two schedule base classes, both in game/Unk7F1C01DC.cpp (not
// decompiled yet). AAISchedulePure (0x18 bytes, no runtime class) adds no
// data to ANTEntityComponent; its vtable is never stored (AAISchedule's
// constructor overwrites it), so the slots it introduces can't be told
// apart from AAISchedule's and are all declared in AAISchedule.
class AAISchedulePure : public ANTEntityComponent {
    TDECLARE_CLASS();

public:
    virtual ~AAISchedulePure();
};

// A schedule (0x40 bytes): APlayerSchedule and AEnemySchedule derive from
// it. Its constructor is fn_7F1C0270. Its vtable is lbl_80098010: the first
// slots below are the ones whose function differs from
// ANTEntityComponent's (tools/vtdecl.py wrote them), then the new slots,
// 11-17.
class AAISchedule : public AAISchedulePure {
    TDECLARE_CLASS();

public:
    AAISchedule() __asm__("fn_7F1C0270");
    virtual ~AAISchedule(); // slot 3

    virtual void Unk8() __asm__("fn_7F1C18EC"); // slot 8
    virtual void Unk9(TFLOAT a_fDeltaTime) __asm__("fn_7F1C0968"); // slot 9

    virtual void *Unk7F1C1D6C(TINT a_iUnk) __asm__("fn_7F1C1D6C"); // slot 11: AEnemySchedule returns a schedule-table record
    // Slot 12: passes a_iUnk on to slot 11 and returns the flag at 0x1C.
    virtual TBOOL Unk7F1C1548(TINT a_iUnk) __asm__("fn_7F1C1548"); // slot 12
    // fn_7F1C168C itself reads r4 (it searches the interrupt list for that
    // id), so the shared declaration takes the argument.
    virtual TBOOL Unk7F1C168C(TINT a_iUnk) __asm__("fn_7F1C168C"); // slot 13
    virtual void Unk7F1C0B78(TINT a_iUnk) __asm__("fn_7F1C0B78"); // slot 14
    virtual void Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk) __asm__("fn_7F1C0C58"); // slot 15: AGiantClamSchedule passes (id, 0)
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk) __asm__("fn_7F1C0EC0"); // slot 16: AJimmySchedule passes 0x12
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime) __asm__("fn_7F1C0358"); // slot 17

    // Registers the schedules allowed to interrupt a_eSchedule; the game's
    // derived schedules use it for the custom interrupts in their
    // constructor. The code is fn_7F1C17FC.
    void Unk7F1C17FC(TINT a_eSchedule, const TINT *a_pSchedules, TINT a_iNumSchedules) __asm__("fn_7F1C17FC");
    void Unk7F1C1A70(TFLOAT a_fDeltaTime) __asm__("fn_7F1C1A70");
    TINT Unk7F1C1D20() __asm__("fn_7F1C1D20");

    TUnk7F1C2810 *m_pUnk18; // 0x18: the schedule manager (fn_7F1C2810)
    TINT m_iUnk1C;          // 0x1C
    class AAIBehaviour *m_pUnk20; // 0x20: the behaviour that runs this schedule
    void *m_pUnk24;         // 0x24: the navigator used by ASanyEscortSchedule
    TUINT8 m_aUnk28[0x18];  // 0x28..0x3F
};

#endif
