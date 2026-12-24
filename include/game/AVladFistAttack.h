#ifndef GAME_AVLADFISTATTACK_H
#define GAME_AVLADFISTATTACK_H

#include "toshi/Defines.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"
#include "game/ALinearPair.h"

class ANTCharEntity;
class AModelInstance;

// Vlad's fast fist attack (0x58 bytes, AVlad+0x4B0; also used by
// Calamitous): two fist models ("fx_vladfattack" and its additive copy)
// scaled by two animated values, a pulsing glow ("fx_vladfattackglow" and
// its additive copy), and a missile fired at the target every few seconds
// while the attack runs. The code is game/AVladFistAttack.cpp. GCC 2.95 puts
// the vtable pointer after the members, at 0x54.
class AVladFistAttack {
public:
    AVladFistAttack(ANTCharEntity *a_pOwner);
    virtual ~AVladFistAttack();

    // Starts the attack between the owner's hands.
    void Start();
    // Stops it and clears the delay.
    void Cancel();
    // Stops it (the delay starts).
    void Stop();
    void Update(TFLOAT a_fDeltaTime);
    void UpdateBillboards();
    // Moves all four models.
    void SetModelsPosition(const TVector4 &a_rcPosition);
    // Shows or hides all four models.
    void ShowModels(TINT a_iVisible);

    TRef<AModelInstance> m_aFists[2]; // 0x00
    TRef<AModelInstance> m_oGlow;     // 0x08
    TRef<AModelInstance> m_oGlowAdd;  // 0x0C
    ALinearPair m_aScales[2];        // 0x10: the fists' scales
    ANTCharEntity *m_pOwner;          // 0x38
    TINT m_iRunning;                    // 0x3C: 1 while running
    TINT m_iRightHand;                // 0x40: bones
    TINT m_iLeftHand;                 // 0x44
    TFLOAT m_fStopDelay;                  // 0x48: the delay after stopping (-1: none)
    TFLOAT m_fGlowTime;               // 0x4C
    TFLOAT m_fMissileTime;            // 0x50: until the next missile
}; // 0x58

#endif
