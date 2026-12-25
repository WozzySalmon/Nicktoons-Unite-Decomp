#ifndef GAME_ASANDYBEHAVIOURESCORT_H
#define GAME_ASANDYBEHAVIOURESCORT_H

#include "game/AAIBehaviour.h"
#include "toshi/TVector4.h"

class ANTWorldEntity;

// Sandy's escort behaviour (0x100 bytes, aligned to 16). Its unit,
// game/ASandyBehaviourEscort.cpp, overrides behaviour slots 9, 12, 14, 33
// and 35; the other functions compute the escort's next position and are
// called by ASanyEscortSchedule's overrides.
class ASandyBehaviourEscort : public AAIBehaviour {
    TDECLARE_CLASS();

public:
    ASandyBehaviourEscort();
    virtual ~ASandyBehaviourEscort();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 9
    virtual void OnScheduleFinished(TINT a_iSchedule, TBOOL a_bFailed); // slot 12
    virtual void SelectSchedule(); // slot 14
    virtual TBOOL HandleTaskStart(TINT a_iArg1, TINT a_iArg2); // slot 33
    virtual void HandleMessage(TObject *a_pSender, TINT a_iMessage, const TVector4 &a_rcPosition); // slot 35

    TBOOL GetEscortGoal(TVector4 &a_rOut);
    TBOOL GetPointOnPath(TVector4 &a_rOut);
    void ResetPathProgress();
    TBOOL IsPlayerTooFar();
    TBOOL Unk7F0B558C();
    void *GetEscortFlag();
    void ClearEscortFlag();
    void SetEscortFlag();

    // Stand-ins for the removed inline members whose strings and constants
    // stay in the original's .rodata between "bad_alloc" and the vtable.
    const TCHAR *UnkStripped3() TSTRIPPED;
    const TCHAR *UnkStripped4() TSTRIPPED;
    const TCHAR *UnkStripped5() TSTRIPPED;
    TINT UnkStripped6() TSTRIPPED;

    ANTWorldEntity *m_pPreviousTarget; // 0xE0: the previous target
    TFLOAT m_fPathDistance;          // 0xE4: the distance along the escort path
    TFLOAT m_fCountdown;          // 0xE8: the countdown
    TINT m_iEscorting;            // 0xEC
    TINT m_iIgnoresAttacks;            // 0xF0
    TINT m_iUnkF4;            // 0xF4
    TUINT8 m_aUnkF8[8];       // 0xF8..0xFF: keeps the 16-byte alignment
};

#endif
