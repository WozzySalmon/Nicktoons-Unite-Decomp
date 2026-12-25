#ifndef GAME_AGHOSTPIRATESCHEDULE_H
#define GAME_AGHOSTPIRATESCHEDULE_H

#include "game/AGhostSchedule.h"
#include "game/ANTWorldEntity.h"
#include "game/AMotorComponent.h"
#include "game/AMotorComponentView.h"
#include "game/AGhostPirateBehaviour.h"
#include "game/AEnemy.h"
#include "game/AGhostPirateData.h"
#include "game/AAINavigator.h"
#include "game/AAIDefaultSchedules.h"

// The behaviour in AAISchedule's slot at 0x20 is a ghost pirate's
// behaviour; the slots below are the ones this schedule calls, declared in
// AGhostPirateBehaviour.h / AEnemyBehaviour.h / AAIBehaviour.h.

// The motor of the entity in the slot at 0x0C. AMotorComponent (0x18 bytes)
// declares the virtual functions; the data is read in AGhostSchedule's and
// AGhostPirateSchedule's units (0x30 and 0x64).
class AZombieMotorView : public AMotorComponent {
public:
    TUINT8 m_aUnk18[0x18]; // 0x18..0x2F
    TVector4 m_vVelocity;     // 0x30
    TUINT8 m_aUnk40[0x24]; // 0x40..0x63
    TFLOAT m_fSpeed;       // 0x64
    TUINT8 m_aUnk68[0x118]; // 0x68..0x17F
    TINT m_iDashing;        // 0x180: AGhost sets it while charging
};

// The entity in AAISchedule's slot at 0x0C. The ANTWorldEntity part and
// the fields read by the ghost schedules are declared here; its unit is
// not decompiled.
class AGhostPirateOwnerView : public ANTWorldEntity {
public:
    TUINT8 m_aUnkD0[0x8C]; // 0xD0..0x15B
    TFLOAT m_fMoveSpeed;     // 0x15C
    TUINT8 m_aUnk160[0x14]; // 0x160..0x173
    TINT m_iWeapon;       // 0x174
    TUINT8 m_aUnk178[0x2F0]; // 0x178..0x467
    TINT m_iCanRage;       // 0x468
};

// A ghost's attack schedule (0x90 bytes). It maps the ghost's attacks to
// the target's reactions; its TClass is initialised with the pooled name
// "GHOSTPIRATESCHEDULE_RageAttack". The code is in
// src/game/AGhostPirateSchedule.cpp.
class AGhostPirateSchedule : public AGhostSchedule {
    TDECLARE_CLASS();

public:
    AGhostPirateSchedule();
    
    virtual void *GetScheduleData(TINT a_iUnk); // slot 11
    virtual void OnTaskFailed(TINT a_iUnk); // slot 14
    virtual void OnTaskFinished(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    virtual TINT StartTask(TINT a_iUnk); // slot 16
    virtual void UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17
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
