#ifndef GAME_APLANKTON_H
#define GAME_APLANKTON_H

#include "game/AEnemyBoss.h"
#include "game/AShadowManager.h"
#include "game/ADizzyStars.h"
#include "game/APlanktonShockwave.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRef.h"

class AAIBehaviour;
class TPString8;
class AAnimatableObject;
class AAnimationEvent;
class AModelInstance;
class AAnimationBreakpoint;
class ANTWorldEntity;
class TVector4;
class ASSeq;

// The plankton boss (0x770 bytes, align 16). Its TClass parent is AEnemyBoss.
// The code is in src/game/APlankton.cpp (was game/APlankton.cpp).
class APlankton : public AEnemyBoss {
    TDECLARE_CLASS();

public:
    APlankton();

    // A "floorway" point by value (APlanktonBehaviour copies each one before
    // subtracting).
    TVector4 GetFloorway(TINT a_iIndex) const TSTRIPPED;
    virtual ~APlankton(); // slot 1: inline

    // In this class's unit; ignores its receiver and reads a float from
    // ABossData::ms_pSingleton's object (APlanktonSchedule calls it on the boss).
    TFLOAT GetMinionTime() const;

    virtual TBOOL SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor); // slot 6
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void PreRenderUpdate(); // slot 22
    virtual void SetState(TINT a_iState, TFLOAT a_fTime); // slot 25
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void PostCreate(); // slot 35
    virtual void OnDeath(); // slot 46
    virtual void StartKnockback1(); // slot 99: inline
    virtual TFLOAT GetChargeTime(); // slot 115
    virtual TINT CanBeKnockedBack(); // slot 119: inline
    virtual void PlayStateAnimation(TINT a_iState = 0); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT GetEnemyType(); // slot 145: inline
    virtual void Reset(TINT a_iOpaque); // slot 147
    virtual TINT IsKnockedDown(); // slot 158: inline
    virtual TFLOAT GetBossHealthFraction(); // slot 179
    virtual TINT KnockBack(TObject &a_rObject, TVector4 *a_pPosition); // slot 180

    void StopBeams();
    TINT ChooseDestination();
    TINT UpdateMoveState();
    void Unk7F1080C8();
    TINT MoveToDestination(TFLOAT a_fDeltaTime);
    TINT HasArrived();
    void OnSlamLanded();
    void StartEyeBeams();
    void FirePulseGrenades();
    void UpdateGrenadeThrow(TFLOAT a_fDeltaTime);
    void ResetGrenadeThrow();
    void StartMinions();
    void UpdateMinionSpawning(TFLOAT a_fDeltaTime);
    void FireBeam();
    TINT GetNumMinions();

    TINT m_iLeftHandBone;                 // 0x410: "ch_l_locator"
    TINT m_iRightHandBone;                 // 0x414: "ch_r_locator"
    TINT m_iLeftEyeBone;                 // 0x418: "ch_l_eye"
    TINT m_iRightEyeBone;                 // 0x41C: "ch_r_eye"
    TINT m_aiMouthBones[2];             // 0x420, 0x424: "mouthl", "mouthr"
    TINT m_iMoveState;                 // 0x428: the movement state
    TINT m_iMaxMinions; // 0x42C: 6: how many can be out
    TINT m_iMinionsToSpawn; // 0x430: minions still to be spawned
    TINT m_iMinionsStarted; // 0x434: 1 after StartMinions, until the next move
    TINT m_iSpawningMinions; // 0x438: 1 while they are being spawned
    TINT m_iNextSpawnPoint;                 // 0x43C: next minion spawn point
    TINT m_iDashToTarget;                 // 0x440: dash-to-target
    TINT m_iDashToCentre;                 // 0x444: dash-to-centre
    TINT m_iBombStuck;                 // 0x448: bomb stuck to the boss
    TFLOAT m_fMoveDelay;               // 0x44C
    TINT m_iMoveCount;                 // 0x450: state timer
    TUINT8 m_aUnk454[0xC];          // 0x454..0x45F
    TVector4 m_vDestination;             // 0x460: the current destination
    // 16-aligned (so are the game's static matrices): GCC then forms the
    // address of an element's float as (this + index) + offset, as the
    // original's PostCreate does. A plain aligned TVector4 array doesn't.
    struct Floorway {
        TVector4 m_vPosition;
    } __attribute__((aligned(16)));
    Floorway m_aFloorways[6];         // 0x470..0x4CF: the "floorway01".."floorway06" points
    TVector4 m_v4D0;             // 0x4D0: "centreway"
    ANTWorldEntity *m_pAlarmLight;      // 0x4E0: "alarmlight01"
    TINT m_iAlarmOn;                 // 0x4E4
    class AProjectilePlanktonPulseGrenade *m_apGrenades[4]; // 0x4E8: active pulse grenades
    TFLOAT m_fGrenadeDelay;               // 0x4F8
    TFLOAT m_fGrenadeTime;               // 0x4FC: time until the next grenade
    TINT m_iNextGrenade;                 // 0x500: next grenade slot
    TUINT8 m_aUnk504[0xC];          // 0x504..0x50F
    ABeamEffect m_aBeams[2];  // 0x510, 0x5D0: the beams
    TVector4 m_vBeamDirection;             // 0x690: zero at first; turned with RotateY
    TFLOAT m_fBeamTurnDelay;               // 0x6A0
    TUINT8 m_aUnk6A4[0xC];          // 0x6A4..0x6AF
    APlanktonShockwave m_aShockwaves[2];      // 0x6B0, 0x700: the shockwave rings
    class APropBomb *m_pStuckBomb;     // 0x750
    AParticleSystemGeneric *m_apBubbles[2]; // 0x754: active bubble effects
    TFLOAT m_fBeamCharge;               // 0x75C: beam charge
    TFLOAT m_fMinionTime;               // 0x760: minion spawn timer
    TINT m_iMinionCount;                 // 0x764: minion spawn count
    TUINT8 m_aUnk768[0x8];          // 0x768..0x76F
};

inline TINT APlankton::GetEnemyType() { return 0x19; }
inline TINT APlankton::CanBeKnockedBack() { return 0; }
// TTRUE in states 0x1F and 0x1E.
inline TINT APlankton::IsKnockedDown()
{
    TINT iResult = 0;
    if (GetState() == 0x1F || GetState() == 0x1E)
        iResult = 1;
    return iResult;
}

inline void APlankton::StartKnockback1() { AEnemy::StartKnockback1(); }

inline TVector4 APlankton::GetFloorway(TINT a_iIndex) const { return m_aFloorways[a_iIndex].m_vPosition; }

#endif
