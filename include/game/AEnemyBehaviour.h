#ifndef GAME_AENEMYBEHAVIOUR_H
#define GAME_AENEMYBEHAVIOUR_H
class ANTCharEntity;
class AEnemy;

#include "game/AAIBehaviour.h"
#include "toshi/T2Array.h"
#include "game/ANTCharEntity.h"
#include "game/ACollisionObject.h"
#include "game/ACollisionFunctor.h"

// The line-of-sight collision callback (vtable _vt.25AEnemyLOSCollisionFunctor, 4 bytes; like
// OpenToshi's AEnemyLOSCollisionFunctor). Slot 7 ignores the hits on world
// entities that aren't characters unless their flags have 0x10.
class AEnemyLOSCollisionFunctor : public ACollisionFunctor {
public:
    virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject);
    virtual ~AEnemyLOSCollisionFunctor() {}
};

inline TBOOL AEnemyLOSCollisionFunctor::HitIgnorableObject(ACollisionObject *a_pObject)
{
    if (a_pObject->m_pOwner->IsA(&ANTWorldEntity::ms_oClass)) {
        if (a_pObject->m_pOwner->IsA(&ANTCharEntity::ms_oClass))
            return TTRUE;
        if (!(a_pObject->m_iFlags & 0x10))
            return TTRUE;
    }
    return TFALSE;
}

// One entry of AEnemyBehaviour's task history (0xE4): a task id and how it
// ended (2 at the start; slot 12 sets 1 or 2, slot 11 clears it to 0).
struct AEnemyBehaviourTask {
    AEnemyBehaviourTask() : m_iId(-1), m_iState(2) {}

    void Reset()
    {
        m_iId = -1;
        m_iState = 2;
    }

    TINT m_iId;    // 0x0
    TINT m_iState; // 0x4
};

// The parent of the enemy behaviours (0x120 bytes), an AAIBehaviour. The
// code is in src/game/AEnemyBehaviour.cpp. The vtable (_vt.15AEnemyBehaviour)
// overrides the slots below and adds 20 new slots, 47-66. The owner
// (m_pUnk0C) is the enemy's ANTCharEntity base; the AEnemy starts 0x10
// bytes before it.
class AEnemyBehaviour : public AAIBehaviour {
    TDECLARE_CLASS();
    // The line-of-sight callback InitialiseClass makes (a common symbol in
    // .sbss, no initialiser).
    static AEnemyLOSCollisionFunctor *ms_pLOSCallback;

public:
    AEnemyBehaviour();
    virtual ~AEnemyBehaviour() {}

    ANTCharEntity *GetOwner() const TSTRIPPED;
    AEnemy *GetEnemy() const TSTRIPPED;

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 9
    // Slot 11 records a task id in the history (m_aTasks).
    virtual void OnScheduleStarted(TINT a_iSchedule); // slot 11
    virtual void OnScheduleFinished(TINT a_iSchedule, TBOOL a_bFailed); // slot 12
    virtual TBOOL CheckLure(); // slot 13
    virtual TBOOL GetAttackRange(TFLOAT *a_pf1, TFLOAT *a_pf2); // slot 25
    virtual TINT IsTargetValid(ANTCharEntity *a_pEntity); // slot 27
    virtual TBOOL HandleTaskStart(TINT a_iArg1, TINT a_iArg2); // slot 33
    // The node of the character list at 0x24 whose entity is the player
    // a_iId belongs to (GetAttackPlayer gives the player's index).
    AAIEnemyNode *FindPlayerNode(TINT a_iId);
    // The entity of that node, or TNULL.
    ANTCharEntity *FindPlayerEntity(TINT a_iId);
    virtual void HandleMessage(TObject *a_pSender, TINT a_iMessage, const TVector4 &a_rcPosition); // slot 35
    virtual TBOOL NeedsNewEnemy(); // slot 39
    TBOOL NeedsNewTarget() TSTRIPPED;
    virtual void SetSelectedEnemy(AAIEnemyNode *a_pTarget); // slot 40
    virtual AAIEnemyNode *ChooseEnemy(); // slot 41
    virtual TINT IsEnemy(ANTCharEntity *a_pEntity); // slot 42
    virtual ACollisionFunctor *GetLOSCollisionFunctor(); // slot 46: the collision callback
    virtual void ResetTaskHistory(); // slot 47
    // Slot 48 counts the history entries of task a_iId (newest first) up to
    // one in state 1, and writes -1 through a_piOut when there is none.
    virtual TINT CountFinishedTasks(TINT a_iId, TINT *a_piOut); // slot 48: AGhostBehaviour::ChooseWeapon tests the result
    // Slot 49 turns the owner towards the target (a_iUnk: through the motor
    // at once, else through the navigator).
    virtual TBOOL FaceTarget(class ANTWorldEntity *a_pTarget, TINT a_iUnk); // slot 49
    // Slot 50 calls slot 49 with the result of slot 21 and its argument.
    virtual TBOOL FaceSelectedEnemy(TINT a_iUnk); // slot 50
    // Slot 51 picks a point around the target (slot 21's by default) and
    // writes it through a_pOut.
    virtual TBOOL FindPointAroundTarget(TVector4 *a_pOut, TFLOAT a_fPreferredDistance, TINT a_iIndex, ANTWorldEntity *a_pTarget,
                              TBOOL a_bUnk1, TBOOL a_bUnk2, TBOOL a_bUnk3); // slot 51
    virtual TVector4 GetPersonalSpace(); // slot 52
    // ASyndicateGruntSchedule's slot 17 reads the float this returns in f1.
    virtual TFLOAT GetSelectedEnemyDistanceSq(); // slot 53
    // Slot 54: the squared distance to the entity (-1 without one).
    virtual TFLOAT GetDistanceSqTo(ANTWorldEntity *a_pEntity); // slot 54
    virtual TFLOAT GetWantedDistanceSq(); // slot 55
    virtual TBOOL IsWithinAttackRange(TFLOAT a_fScale, ANTWorldEntity *a_pEntity); // slot 56
    virtual void OnLureStarted(); // slot 57
    virtual void ResetReselectTime(); // slot 58
    virtual TBOOL TurnsToAttacker(); // slot 59
    // AEnemyBehaviour::GetPreferredRange writes two floats through r4 and r6 and returns 0; the
    // ghost pirate's override reads all four arguments.
    virtual TBOOL GetPreferredRange(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iWeapon); // slot 60
    virtual TINT GetNumPointsAroundTarget(); // slot 61: the original returns an int
    virtual TFLOAT GetPersonalSpaceFactor(); // slot 62
    // Slots 63-66 take slot 35's arguments (AEnemyBehaviour::HandleMessage passes them on):
    // the sender, the event id and the vector's address.
    virtual TINT OnHitByAttack(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition); // slot 63
    virtual TINT Unk7F0C3608(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition); // slot 64
    virtual TINT OnAttackedByPlayer(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition); // slot 65
    // Slot 66 reads its third argument as a vector (the hit's origin):
    // with a TINT parameter cast to a pointer, two float loads swap registers.
    virtual TBOOL OnHitFromPosition(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition); // slot 66

    TBOOL FindRetreatPoint(TVector4 *a_pOut, ANTWorldEntity *a_pTarget, TFLOAT a_fDist);
    TFLOAT GetBestEnemyDistanceSq();
    TBOOL IsPointUsable(ANTWorldEntity *a_pTarget, TVector4 *a_pPoint, const TVector4 *a_pHalfSize);
    TBOOL IsAtPreferredRange(ANTWorldEntity *a_pTarget, TFLOAT *a_pfOut, TFLOAT a_fPreferredDistance);
    TVector4 GetGroundPosition(ANTWorldEntity *a_pTarget);
    void Unk7F0C2D54(TVector4 *a_pOut, const TVector4 *a_pPoint, TINT a_iUnk1, TINT a_iUnk2);
    void OnLureEnded();

    TFLOAT m_fReselectTime;                  // 0xE0: a timer (slot 9 counts it down)
    T2Array<AEnemyBehaviourTask, 5> m_aTasks; // 0xE4: the last tasks, oldest first
    TINT m_iNumTasks;                 // 0x10C
    TFLOAT m_fPreferredDistance;                 // 0x110: set by AEnemyBehaviour::IsAtPreferredRange
    TUINT8 m_aUnk114[0x120 - 0x114];  // 0x114..0x11F
};

inline ANTCharEntity *AEnemyBehaviour::GetOwner() const { return (ANTCharEntity *)m_pOwner; }
inline AEnemy *AEnemyBehaviour::GetEnemy() const { return (AEnemy *)((TUINT8 *)m_pOwner - 0x10); }

#endif
