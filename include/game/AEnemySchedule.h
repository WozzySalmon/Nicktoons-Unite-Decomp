#ifndef GAME_AENEMYSCHEDULE_H
#define GAME_AENEMYSCHEDULE_H

#include "game/AAISchedule.h"
#include "game/ANTWorldEntity.h"
#include "game/TUnk7F1C27E4.h"

class AEnemy;
class AEnemyBehaviour;

// Placeholder for AEnemySchedule, for the derived schedules. Only what the
// schedules' code shows is declared. AAISchedule comes from AAISchedule.h;
// the slots below are the ones whose function differs from its vtable
// lbl_80098010 (tools/vtdecl.py against _vt.14AEnemySchedule), with the
// signatures the derived schedules' code proves. The constructor's code is
// in src/game/Unk7F0C5534.cpp.
class AEnemySchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    virtual ~AEnemySchedule() {} // slot 3
    AEnemySchedule();

    // Inherited virtual slots 15 and 16 (main's declarations carry the
    // original fn_ names for other units' calls).

    // Called by AJellyFishHarvesterSchedule's slot 17.
    void Unk7F1C1A70() __asm__("fn_7F1C1A70");
    // Returns the AI behaviour at 0x20 (fn_7F0C59F8).
    AEnemyBehaviour *Unk7F0C59F8();
    AEnemy *GetEnemy() const;
    TBOOL Unk7F0C7190();
    TBOOL Unk7F0C72B4(TFLOAT a_fDeltaTime);

    virtual void Unk8(); // slot 8
    // fn_7F0E2468 uses this slot's id and returns the schedule-table record.
    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual TBOOL Unk7F1C1548(TINT a_iUnk); // slot 12
    // fn_7F0E23DC calls slot 15 with (id, 0).
    virtual void Unk7F1C0B78(TINT a_iUnk); // slot 14
    // Slots 15 and 16 are inherited from AAISchedule; this unit overrides
    // their bodies without repeating main's __asm__ labels.
    virtual void Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk);
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk);
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17
    // fn_7F0E23DC calls slot 18 and tests its result.
    virtual TBOOL Unk7F0C7660(); // slot 18
    virtual TFLOAT Unk7F0C7600(); // slot 19: the original returns a float in f1
    virtual TFLOAT Unk7F0C760C(); // slot 20
    virtual TFLOAT Unk7F0C7618(); // slot 21
    virtual TFLOAT Unk7F0C7624(); // slot 22
    // APhaseSoldierSchedule's override returns 0.7f from this slot.
    virtual TFLOAT Unk7F0C7630(); // slot 23
    virtual TFLOAT Unk7F0C763C(); // slot 24
    virtual TFLOAT Unk7F0C7648(); // slot 25
    virtual TFLOAT Unk7F0C7654(); // slot 26

    // Registers a task id with the tree at 0x28 and the given table.
    void Unk7F1C17FC(TINT a_iUnk, const void *a_pUnk, TINT a_iCount) __asm__("fn_7F1C17FC");
    // Registers the enemy's task ids 0x0D-0x17 with the given table.
    void Unk7F0C591C(const void *a_pUnk);

    TFLOAT m_fUnk40;   // 0x40: task override / random delay
    TFLOAT m_fUnk44;   // 0x44: the current attack's remaining time
    TFLOAT m_fUnk48;   // 0x48
    TUINT8 m_aUnk4C[0x8]; // 0x4C..0x53
    TINT m_iUnk54;     // 0x54: the task chosen by Unk7F0C7190
};

inline TFLOAT AEnemySchedule::Unk7F0C7600() { return 0.5f; }
inline TFLOAT AEnemySchedule::Unk7F0C760C() { return 2.5f; }
inline TFLOAT AEnemySchedule::Unk7F0C7618() { return 0.4f; }
inline TFLOAT AEnemySchedule::Unk7F0C7624() { return 0.3f; }
inline TFLOAT AEnemySchedule::Unk7F0C7630() { return 0.4f; }
inline TFLOAT AEnemySchedule::Unk7F0C763C() { return 0.3f; }
inline TFLOAT AEnemySchedule::Unk7F0C7648() { return 0.3f; }
inline TFLOAT AEnemySchedule::Unk7F0C7654() { return 0.97f; }
inline TBOOL AEnemySchedule::Unk7F0C7660()
{
    TBOOL bResult = 0;
    if (!(m_pUnk18->Unk7F0E8424() <= 0.0f)) {
        if (m_pUnk18->m_fUnkC > m_pUnk18->Unk7F0E8424())
            bResult = 1;
    }
    return bResult;
}

// AGiantClamSchedule's table of schedule definitions.
extern TUnk7F1C27E4Table<4> g_oUnk80128BBC;

#endif
