#ifndef GAME_APLAYERSCHEDULE_H
#define GAME_APLAYERSCHEDULE_H

#include "game/AAISchedule.h"
#include "game/AAINode.h"

class ANTWorldEntity;

// The players' schedule (0x60 bytes). Its unit is src/game/APlayerSchedule.cpp; its
// constructor is APlayerSchedule::APlayerSchedule. Its vtable is _vt.15APlayerSchedule: the slots
// below are the ones whose function differs from AAISchedule's
// (tools/vtdecl.py); it adds none.
class APlayerSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    APlayerSchedule();
    virtual ~APlayerSchedule() {}

    virtual void *GetScheduleData(TINT a_iSchedule); // slot 11
    virtual void OnTaskFailed(TINT a_iTask); // slot 14
    virtual void OnTaskFinished(TINT a_iTask, TBOOL a_bEndSchedule); // slot 15
    virtual TBOOL StartTask(TINT a_iTask); // slot 16
    virtual void UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime); // slot 17

    TBOOL IsEnemyInRange();
    TBOOL FindFreeDistance(const TVector4 &a_rDirection, TFLOAT *a_pfRadius, TFLOAT a_fLimit);
    TBOOL GetSideStep(const TVector4 &a_rFrom, ANTWorldEntity *a_pTarget, TVector4 *a_pOut);
    TBOOL FindBlockingPlayer(TVector4 *a_pOut, ANTWorldEntity **a_ppTarget);
    TBOOL StartMoveToNode(AAINode *a_pSteerNode);

    AAINode *m_pSteerNode; // 0x40: steering node used by the see-saw task
    TUINT8 m_aUnk44[0xC];  // 0x44..0x4F
    TFLOAT m_fStartX;       // 0x50: saved owner position
    TUINT8 m_aUnk54[0x4];  // 0x54..0x57
    TFLOAT m_fStartZ;       // 0x58: saved owner position
    TUINT8 m_aUnk5C[0x4];  // 0x5C..0x5F
};

#endif
