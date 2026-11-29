#ifndef GAME_AENEMYSCHEDULE_H
#define GAME_AENEMYSCHEDULE_H

#include "game/AAISchedule.h"
#include "game/ANTWorldEntity.h"
#include "game/TUnk7F1C27E4.h"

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
    AEnemySchedule() __asm__("fn_7F0C559C");

    // Called by AJellyFishHarvesterSchedule's slot 17.
    void Unk7F1C1A70() __asm__("fn_7F1C1A70");
    // Returns the AI behaviour at 0x20 (fn_7F0C59F8).
    void *Unk7F0C59F8() __asm__("fn_7F0C59F8");

    virtual void Unk8() __asm__("fn_7F0C596C"); // slot 8
    // fn_7F0E2468 uses this slot's id and returns the schedule-table record.
    virtual void *Unk7F1C1D6C(TINT a_iUnk) __asm__("fn_7F0C74C8"); // slot 11
    virtual TBOOL Unk7F1C1548(TINT a_iUnk) __asm__("fn_7F0C7420"); // slot 12
    // fn_7F0E23DC calls slot 15 with (id, 0).
    virtual void Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk) __asm__("fn_7F0C6F68"); // slot 14
    virtual void Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk) __asm__("fn_7F0C70A8"); // slot 15
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk) __asm__("fn_7F0C5A00"); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk) __asm__("fn_7F0C660C"); // slot 17
    // The slot-17 body itself, called directly with the delta time in f1.
    void Unk7F0C660C(TINT a_iUnk, TFLOAT a_fDeltaTime) __asm__("fn_7F0C660C");
    // The slot-14 implementation itself, called directly by derived schedules.
    void Unk7F0C6F68(TINT a_iUnk) __asm__("fn_7F0C6F68");

    // fn_7F0E23DC calls slot 18 and tests its result.
    virtual TBOOL Unk7F0C7660() __asm__("fn_7F0C7660"); // slot 18
    virtual TFLOAT Unk7F0C7600() __asm__("fn_7F0C7600"); // slot 19: the original returns a float in f1
    virtual void Unk7F0C760C() __asm__("fn_7F0C760C"); // slot 20
    virtual void Unk7F0C7618() __asm__("fn_7F0C7618"); // slot 21
    virtual TFLOAT Unk7F0C7624() __asm__("fn_7F0C7624"); // slot 22
    // APhaseSoldierSchedule's override returns 0.7f from this slot.
    virtual TFLOAT Unk7F0C7630() __asm__("fn_7F0C7630"); // slot 23
    virtual void Unk7F0C763C() __asm__("fn_7F0C763C"); // slot 24
    virtual void Unk7F0C7648() __asm__("fn_7F0C7648"); // slot 25
    virtual void Unk7F0C7654() __asm__("fn_7F0C7654"); // slot 26

    // Registers a task id with the tree at 0x28 and the given table.
    void Unk7F1C17FC(TINT a_iUnk, const void *a_pUnk, TINT a_iCount) __asm__("fn_7F1C17FC");
    // Registers the enemy's task ids 0x0D-0x17 with the given table.
    void Unk7F0C591C(const void *a_pUnk) __asm__("fn_7F0C591C");

    TUINT8 m_aUnk40[4]; // 0x40
    TFLOAT m_fUnk44;    // 0x44: the current attack's remaining time
    TUINT8 m_aUnk48[0x58 - 0x48]; // 0x48..0x57
};

// AGiantClamSchedule's table of schedule definitions.
extern TUnk7F1C27E4Table<4> g_oUnk80128BBC;

#endif
