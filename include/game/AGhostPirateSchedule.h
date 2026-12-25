#ifndef GAME_AGHOSTPIRATESCHEDULE_H
#define GAME_AGHOSTPIRATESCHEDULE_H

#include "game/AGhostSchedule.h"
#include "game/ANTWorldEntity.h"
#include "game/AMotorComponent.h"
#include "game/AEntityComponentList.h"
#include "game/AGhostPirateBehaviour.h"
#include "game/AEnemy.h"
#include "game/AGhostPirateData.h"
#include "game/AAINavigator.h"
#include "game/AAIDefaultSchedules.h"

// The behaviour in AAISchedule's slot at 0x20 is a ghost pirate's
// behaviour; the slots below are the ones this schedule calls, declared in
// AGhostPirateBehaviour.h / AEnemyBehaviour.h / AAIBehaviour.h.

// A ghost's attack schedule (0x90 bytes). It maps the ghost's attacks to
// the target's reactions; its TClass is initialised with the pooled name
// "GHOSTPIRATESCHEDULE_RageAttack". The code is in
// src/game/AGhostPirateSchedule.cpp.
class AGhostPirateSchedule : public AGhostSchedule {
    TDECLARE_CLASS();

public:
    AGhostPirateSchedule();

    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual void OnTaskFailed(TINT a_iTask); // slot 14
    virtual void OnTaskFinished(TINT a_iTask, TBOOL a_bEndSchedule); // slot 15
    virtual TINT StartTask(TINT a_iTask); // slot 16
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime); // slot 17
    virtual TFLOAT GetAttackWaitTime(); // slot 19
    virtual TFLOAT GetTask28Time(); // slot 25
    virtual TFLOAT GetTask29Time(); // slot 26

    // Stand-in for an empty string whose user was removed by the linker.
    const TCHAR *UnkStripped() TSTRIPPED;
    // Stand-in for a member removed by the linker: its -1.0f is left in
    // .rodata after UpdateTask's 0.0f.
    static TSTRIPPED TFLOAT StrippedNegOne();

    TUINT8 m_aUnk80[0x90 - 0x80]; // 0x80..0x8F
};

// Inline, emitted after this file's static initialiser.
inline TFLOAT AGhostPirateSchedule::GetTask28Time() { return 0.63f; }
inline TFLOAT AGhostPirateSchedule::GetTask29Time() { return 0.47f; }
inline const TCHAR *AGhostPirateSchedule::UnkStripped() { return ""; }

#endif
