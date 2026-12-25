#ifndef GAME_AJELLYFISH_HARVESTER_BEHAVIOUR_H
#define GAME_AJELLYFISH_HARVESTER_BEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "game/ABossData.h"

// The jellyfish harvester's behaviour (0x140 bytes, alignment 16). Its
// parent is AEnemyBehaviour; tools/vtdiff.py against that class's vtable
// (_vt.15AEnemyBehaviour) gives the overrides of slots 12, 14, 29 and 35,
// the destructor and GetClass, plus the new slots 67 and 68. The three
// functions that read the sdata object are inline in the original: they
// come after the static initialiser in this unit. The code is in
// src/game/AJellyFishHarvesterBehaviour.cpp.
class AJellyFishHarvesterBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    AJellyFishHarvesterBehaviour();
    virtual ~AJellyFishHarvesterBehaviour();

    virtual void OnScheduleFinished(TINT a_iSchedule, TBOOL a_bFailed); // slot 12
    virtual void SelectSchedule(); // slot 14
    virtual TFLOAT Unk7F0E7E58(); // slot 67, inline
    virtual TFLOAT Unk7F0E7E68(); // slot 68, inline
    virtual TFLOAT GetSightRange(); // slot 29, inline
    virtual void HandleMessage(TObject *a_pSender, TINT a_iMessage, const TVector4 &a_rcPosition); // slot 35

    void UpdateGoal();
    TVector4 GetGoal();
    TBOOL NeedsToTurn();
    void SetHarvestState(TINT a_iState);

    // Stand-in for the stripped inline member whose -1.0f is in .rodata.
    TFLOAT UnkStripped() TSTRIPPED;

    TINT m_iHarvestState; // 0x120: the behaviour's state
    TUINT8 m_aUnk124[0xC]; // 0x124..0x12F
    TVector4 m_vec130; // 0x130
};

inline TFLOAT AJellyFishHarvesterBehaviour::Unk7F0E7E58()
{
    return ABossData::ms_pSingleton->m_pAttackRanges->m_fHarvesterRange;
}

inline TFLOAT AJellyFishHarvesterBehaviour::Unk7F0E7E68()
{
    return ABossData::ms_pSingleton->m_pAttackRanges->m_fHarvesterRange;
}

inline TFLOAT AJellyFishHarvesterBehaviour::GetSightRange()
{
    return ABossData::ms_pSingleton->m_pSightRanges->m_fHarvester;
}

#endif
