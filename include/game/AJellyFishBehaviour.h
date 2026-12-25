#ifndef GAME_AJELLYFISHBEHAVIOUR_H
#define GAME_AJELLYFISHBEHAVIOUR_H

#include "game/AAIBehaviour.h"

// The behaviour of the jellyfish (0xE0 bytes, aligned to 16, all of it in
// AAIBehaviour). Its vtable (_vt.19AJellyFishBehaviour) overrides slots 9,
// 12, 14, 27, 35 and 40 in addition to GetClass and the destructor; the
// names and slots come from tools/vtdiff.py against lbl_800977B0.
class AJellyFishBehaviour : public AAIBehaviour {
    TDECLARE_CLASS();

public:
    AJellyFishBehaviour();
    virtual ~AJellyFishBehaviour();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 9
    virtual void OnScheduleFinished(TINT a_iSchedule, void *a_pFailed); // slot 12
    virtual void SelectSchedule(); // slot 14
    virtual TINT IsTargetValid(ANTCharEntity *a_pEntity); // slot 27
    virtual void HandleMessage(TObject *a_pSender, TINT a_iMessage, const TVector4 &a_rcPosition); // slot 35
    // AAIBehaviour's slot 40 takes the target pointer (AEnemyBehaviour::SetSelectedEnemy stores
    // its second argument); the original's body is empty.
    virtual void SetSelectedEnemy(AAIEnemyNode *); // slot 40

    // Stand-ins for inline functions whose string and float the original
    // linker left in this unit's .rodata.
    const TCHAR *UnkStripped() TSTRIPPED;
    TFLOAT UnkStrippedFloat() TSTRIPPED;
};

#endif
