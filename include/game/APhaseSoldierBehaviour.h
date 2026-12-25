#ifndef GAME_APHASESOLDIERBEHAVIOUR_H
#define GAME_APHASESOLDIERBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "game/ANTWorldEntity.h"
#include "game/APhaseSoldier.h"
#include "game/APhaseSoldierData.h"
#include "toshi/TVector4.h"

// The phase soldier's AI behaviour (0x140 bytes), in
// src/game/APhaseSoldierBehaviour.cpp. It keeps up to three targets at 0x124,
// a counter at 0x120 and a retry timer at 0x130/0x134. The overrides are
// slots 9, 12, 14, 29, 33, 56, 60 and 61 of AEnemyBehaviour.
class APhaseSoldierBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    APhaseSoldierBehaviour();
    virtual ~APhaseSoldierBehaviour();

    virtual void Tick(TFLOAT a_fDeltaTime);                          // slot 9
    virtual void OnScheduleFinished(TINT a_iSchedule, TBOOL a_bFailed);             // slot 12
    virtual void SelectSchedule();                                      // slot 14
    virtual TFLOAT GetSightRange();                                    // slot 29
    virtual TBOOL HandleTaskStart(TINT a_iArg1, TINT a_iArg2);           // slot 33
    virtual TBOOL IsWithinAttackRange(TFLOAT a_fScale, ANTWorldEntity *a_pEntity); // slot 56
    virtual TBOOL GetPreferredRange(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3,
                              TINT a_iWeapon);                          // slot 60
    virtual TINT GetNumPointsAroundTarget();                                      // slot 61

    APhaseSoldier *GetSoldier();
    TBOOL IsEnemyClose();
    void ClearClones();
    void AddClone(APhaseSoldier *a_pTarget);
    void RemoveClone(APhaseSoldier *a_pTarget);

    // The original call passes the output vector in r3 and the behaviour in
    // r4, so this member's `this` is the vector at the ABI level.
    static TVector4 *GetTeleportPosition(TVector4 *a_pOut, APhaseSoldierBehaviour *a_pBehaviour);

    // Stand-in for a function the original linker removed: its -1.0f is the
    // last float in this unit's .rodata.
    TFLOAT UnkStripped() TSTRIPPED;

    TINT m_iNumSoldiers;                   // 0x120
    APhaseSoldier *m_apSoldiers[3];      // 0x124..0x12F
    TINT m_iAttackCount;                   // 0x130
    TFLOAT m_fAttackCountTime;                 // 0x134
    TUINT8 m_aUnk138[0x8];            // 0x138..0x13F
};

inline TFLOAT APhaseSoldierBehaviour::GetSightRange()
{
    return g_pPhaseSoldierData->m_pTuning->m_fUnk4;
}

#endif
