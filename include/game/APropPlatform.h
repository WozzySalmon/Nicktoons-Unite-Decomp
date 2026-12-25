#ifndef GAME_APROGPLATFORM_H
#define GAME_APROGPLATFORM_H

#include "game/AWorldPropAnimated.h"
#include "toshi/T2DynamicVector.h"
#include "game/APlatformStop.h"
#include "game/APlatformPosition.h"
#include "game/APlatformStopData.h"

// The 0xC-byte scalar group at APropPlatform's 0x1D4. Its out-of-line
// constructor (it returns this) clears the three words in the order 8, 0, 4.
struct TUnk7F15039CGroup {
    TINT m_iUnk1D4; // 0x0
    TINT m_iUnk1D8; // 0x4
    TINT m_iUnk1DC; // 0x8

    TUnk7F15039CGroup();
};

// A moving platform (0x260 bytes). The field layout is main's: every word
// from 0x170 to 0x22F has its own member, and the path vector starts at
// 0x230. The four words after it are this unit's sound state.
class APropPlatform : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropPlatform();
    APropPlatform(const TPString8 &a_rName, TINT a_iUnk);
    virtual ~APropPlatform(); // slot 1

    void UpdateDelay(APlatformStop a_oEntry, TFLOAT a_fDeltaTime);
    void UpdateRotation(APlatformStop a_oEntry, TFLOAT a_fDeltaTime);
    void ReverseRotations();
    void ResetArrival();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition) __asm__("SetPosition__18AWorldPropAnimatedRC8TVector4"); // slot 14
    virtual TVector4 GetReactionForce(const TVector4 &a_rcVec, AMotorComponent *a_pMotor); // slot 31
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34
    virtual void PostCreate(); // slot 35
    virtual void OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43
    virtual TINT PushesCharacters() { return m_iMoving == 1; } // slot 54
    virtual void SetHalfSize(const TVector4 &a_rcColour); // slot 66

    virtual void ClearTrigger(); // slot 84
    virtual void Bounce() {} // slot 85
    // The from/to positions are passed by value (the callers copy them).
    virtual void MoveTowards(TVector4 a_vFrom, TVector4 a_vTo, TFLOAT a_fDeltaTime); // slot 86
    // Moves a_rPos and a_rOffset by a_vStep towards a_vTo, one axis at a
    // time; returns TTRUE once every axis has arrived.
    virtual TBOOL StepTowards(TVector4 a_vFrom, TVector4 a_vTo, TVector4 a_vStep,
                              TVector4 &a_rPos, TVector4 &a_rOffset); // slot 87
    // Both positions are passed by value (the callers copy them).
    virtual void GetStep(APlatformPosition a_oFrom, APlatformPosition a_oTo,
                             TVector4 *a_pOut, TFLOAT a_fStep) __asm__("GetStep__13APropPlatform"); // slot 88
    // fn_7F0D43AC reads the other entity in r4.
    virtual void OnSteppedOn(ANTWorldEntity *a_pEntity) {} // slot 89

    TINT GetMoveType(const char *a_pName);
    void StopMoveSound();
    void StartMoveSound();
    TBOOL IsCameraClose();
    void UpdateSoundVolume(TFLOAT a_fDistance);

    // The position the platform moves to (returned by value: AJellyFishSchedule
    // copies it onto the stack before comparing it). Not in the original's
    // APropPlatform unit: TSTRIPPED keeps this file's out-of-line copy out of
    // the link.
    TVector4 GetMoveTarget() const TSTRIPPED;

    TINT m_iUnk170;           // 0x170
    TINT m_iLoop;           // 0x174
    TINT m_iSnap;           // 0x178
    TUINT8 m_aUnk17C[4];      // 0x17C
    TVector4 m_vUnk180;       // 0x180
    TFLOAT m_fSpeed;         // 0x190
    TINT m_iEntry;           // 0x194
    TINT m_iMoving;           // 0x198
    TUINT8 m_aUnk19C[4];      // 0x19C
    TVector4 m_vFirstPoint;       // 0x1A0
    TVector4 m_vMoveFrom;       // 0x1B0
    TVector4 m_vMoveTo;       // 0x1C0
    TINT m_iMoveMode;           // 0x1D0
    TUnk7F15039CGroup m_oUnk1D4; // 0x1D4
    TVector4 m_vStep;       // 0x1E0
    TINT m_iUnk1F0;           // 0x1F0
    TINT m_iNumSteps;           // 0x1F4
    TINT m_iTurningBack;           // 0x1F8
    TINT m_iWaiting;           // 0x1FC
    TFLOAT m_fWaypointDelay;         // 0x200
    TFLOAT m_fWaitTime;         // 0x204
    TINT m_iTriggerOnce;           // 0x208
    TINT m_iUnk20C;           // 0x20C
    TFLOAT m_fRotated;         // 0x210
    TFLOAT m_fRotationDuration;         // 0x214
    TFLOAT m_fRotationAngle;         // 0x218
    TFLOAT m_fRotationTime;         // 0x21C
    TINT m_iRotationStarted;           // 0x220
    TINT m_iRotationDone;           // 0x224
    TINT m_iWaitDone;           // 0x228
    TINT m_iBlocked;           // 0x22C
    // The path's points. Its Size() is instanced in game/AJellyFish.cpp,
    // Clear() and PushBack() here.
    T2DynamicVector<APlatformStop> m_oEntries; // 0x230
    TINT m_iSound;            // 0x248
    TINT m_iSoundCue;           // 0x24C
    TFLOAT m_fMaxSoundDistance;         // 0x250
    TFLOAT m_fMinSoundDistance;         // 0x254
    TUINT8 m_aUnk258[0x8];    // 0x258
};

inline TVector4 APropPlatform::GetMoveTarget() const
{
    return m_vMoveTo;
}

// Compatibility: keep direct member names for code that accesses the 0x1D4
// group as flat APropPlatform members.
#define m_iUnk1D4 m_oUnk1D4.m_iUnk1D4
#define m_iUnk1D8 m_oUnk1D4.m_iUnk1D8
#define m_iUnk1DC m_oUnk1D4.m_iUnk1DC

#endif
