#ifndef GAME_AGHOSTSCHEDULE_H
#define GAME_AGHOSTSCHEDULE_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"
#include "game/AEnemySchedule.h"
#include "game/AEnemy.h"
#include "game/AAIBehaviour.h"

// Placeholder for the ghost schedules (0x80 bytes). Its unit,
// game/Unk7F0DADD4.cpp, is still original code. The slots below are the
// ones whose function differs from AEnemySchedule's vtable; slot 27 is
// the one it adds (tools/vtdiff.py).
class AEnemy;
class AGhost;
class AAIBehaviour;

class AGhostSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    AGhostSchedule();

    // Non-virtual helpers used by the overrides.
    // The enemy that owns this schedule (0x10 before the component's owner,
    // its ANTCharEntity part) and the behaviour at 0x20.
    AGhost *GetGhost();
    AAIBehaviour *GetBehaviour();

    virtual void *GetScheduleData(TINT a_iUnk); // slot 11
    virtual void OnTaskFailed(TINT a_iUnk); // slot 14
    virtual void OnTaskFinished(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    virtual TBOOL StartTask(TINT a_iUnk); // slot 16
    virtual void UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17
    virtual TFLOAT GetAttackWaitTime(); // slot 19
    virtual TINT Unk7F0DC1C0(); // slot 27

    // A function the original linker removed: its -1.0f stays in .rodata
    // after GetAttackWaitTime's 0.5f, just before the vtable.
    static TSTRIPPED TFLOAT StrippedNegOne();

    TINT m_iUnk58; // 0x58
    TFLOAT m_fUnk5C; // 0x5C
    TFLOAT m_fArriveDistanceSq; // 0x60
    TFLOAT m_fUnk64; // 0x64
    TUINT8 m_aUnk68[0x8]; // 0x68..0x6F
    TVector4 m_vEnemyPosition; // 0x70
};

extern AAIScheduleTable<10> g_oGhostSchedules;

#endif
