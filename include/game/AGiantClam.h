#ifndef GAME_AGIANTCLAM_H
#define GAME_AGIANTCLAM_H

#include "game/AEnemy.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8.h"

extern T2GlobalAllocator g_oGlobalAllocator;

class AAnimatableObject;
class AAnimationBreakpoint;
class APlayerEntity;
class APlayerInputComponent;
class AStaticMotor;
class ANTWorldEntity;

// The giant clam enemy (0x440 bytes), parent AEnemy. It keeps a list of the
// players near it, a position to aim at and a target. Its main vtable is
// lbl_800667E8, its TObject vtable lbl_80066D88, its ATriggerUtil vtable
// lbl_800667C8 and its vector's vtable _vt.t15T2DynamicVector1ZP13ANTCharEntity. The code is in
// src/game/AGiantClam.cpp (was game/AGiantClam.cpp).
class AGiantClam : public AEnemy {
    TDECLARE_CLASS();

public:
    AGiantClam();
    virtual ~AGiantClam(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32 (main)
    virtual void HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual TINT CanBeFrozen(); // slot 56
    virtual void OnLODChanging(void *a_pUnk, TINT a_iUnk); // slot 65
    virtual void GetTurnSettings(TINT a_iUnk, TVector4 &a_rOut); // slot 126
    virtual void PlayStateAnimation(TINT a_iUnk = 0); // slot 133
    virtual void *CreateBehaviour(); // slot 134: returns the new behaviour
    virtual void *CreateMotor(); // slot 135: makes the AStaticMotor
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT GetEnemyType(); // slot 145
    virtual void Reset(TINT a_iUnk); // slot 147

    // Non-virtual helpers.
    void GrabCharacter(ANTCharEntity *a_pTarget);
    // Stripped in the original; only its -1.0f constant is left.
    TFLOAT UnkStripped() TSTRIPPED;

    T2DynamicVector<ANTCharEntity *> m_vecPlayers; // 0x400: nearby players
    TUINT8 m_aUnk418[0x8];             // 0x418..0x41F
    TVector4 m_vVictimPosition;                // 0x420
    ANTCharEntity *m_pVictim;          // 0x430: the target being handled
    TUINT8 m_aUnk434[0xC];             // 0x434..0x43F
};

#endif
