#ifndef GAME_ABIKINIBOTTOMREBELENTITY_H
#define GAME_ABIKINIBOTTOMREBELENTITY_H

#include "game/AFriendEntity.h"
#include "toshi/TString8.h"
#include "toshi/T2Array.h"
#include "toshi/TPString8.h"

class AAIBehaviour;
class APlayerEntity;
class TPString8;
class TVector4;
class AEntityParams;

// A Bikini Bottom rebel (0x410 bytes, 16-byte aligned). Its unit registers
// the class and holds the overrides listed below; the other virtual slots
// come from the parent (tools/vtdiff.py against _vt.13ANTCharEntity).
class ABikiniBottomRebelEntity : public AFriendEntity {
    TDECLARE_CLASS();

public:
    ABikiniBottomRebelEntity();
    virtual ~ABikiniBottomRebelEntity();

    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual void PostCreate(); // slot 35: pooled names of the animations
    virtual TBOOL CanInteract() { return 1; } // slot 48

    virtual void PlayStateAnimation(TINT a_iState); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134: adds a behaviour
    virtual void CreateSchedule(); // slot 136: adds a schedule
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141

    virtual TBOOL PlayIfNotPlaying(const TPString8 &a_rName); // slot 146

    bool IsAnimationEnding(const TPString8 &a_rName, TFLOAT a_fDeltaTime);
    void TriggerTargets();
    void ShowBumpMessage();

    TINT m_iFound;                  // 0x2F0
    TPString8 m_strTargetPath;           // 0x2F4: name of the target path entity
    ANTWorldEntity *m_pPathStart;       // 0x2F8: the entity found by its name
    ANTWorldEntity *m_apTargets[16];   // 0x2FC: the entities found by name
    T2Array<TString8, 16> m_aAnimationNames; // 0x33C: 16 animation names
    TFLOAT m_fAnimationTime;                // 0x3FC: time left in the current animation
    TINT m_iUnk400;                  // 0x400
    TINT m_iBumpLineJustFound;                  // 0x404: BumpLineJustFound
    TINT m_iBumpLineMoveOn;                  // 0x408: BumpLineMoveOn
    TUINT8 m_aUnk40C[4];             // 0x40C: alignment padding
};

#endif
