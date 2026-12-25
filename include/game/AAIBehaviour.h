#ifndef GAME_AAIBEHAVIOUR_H
#define GAME_AAIBEHAVIOUR_H

#include "game/ANTEntityComponent.h"
#include "toshi/T2ObjectPool.h"
#include "toshi/T2DList.h"
#include "game/AAIEnemyNode.h"
#include "toshi/T2SortedList.h"
#include "toshi/TVector4.h"
#include "toshi/TBitField.h"

class ANTWorldEntity;
class ANTCharEntity;
class APlayerEntity;

// A node of the enemy list at 0x24 of an AAIBehaviour, as in OpenToshi's
// AAIBehaviour::Enemy. Its entity is at 0x8, and the pool item is 0x18 bytes.
class AAIBehaviourEnemy : public T2DList<AAIBehaviourEnemy>::Node {
public:
    AAIBehaviourEnemy() : m_pEnemy(TNULL), m_fLostTime(0.0f), m_fThreatRating(0.0f) {}

    // The enemy list is sorted by threat, the highest first.
    struct SortResults {
        TINT operator()(const AAIEnemyNode &a_rcVal1, const AAIEnemyNode &a_rcVal2) const
        {
            const AAIBehaviourEnemy &rcEnemy1 = (const AAIBehaviourEnemy &)a_rcVal1;
            const AAIBehaviourEnemy &rcEnemy2 = (const AAIBehaviourEnemy &)a_rcVal2;
            if (rcEnemy1.m_fThreatRating > rcEnemy2.m_fThreatRating)
                return -1;
            if (rcEnemy1.m_fThreatRating < rcEnemy2.m_fThreatRating)
                return 1;
            return 0;
        }
    };

    ANTWorldEntity *m_pEnemy; // 0x8
    TFLOAT m_fLostTime;       // 0xC
    TFLOAT m_fThreatRating;   // 0x10
    TFLOAT m_fDistanceSq;     // 0x14
};

// The object the behaviour keeps at 0xC4: fn_7F1B9338 reads its entity at
// +0x8; AJackFentonBehaviour reads a float there.
class TUnk7F1B9338 {
public:
    TUINT8 m_aUnk00[0x8];     // 0x0
    ANTWorldEntity *m_pTarget; // 0x8: the entity this target link points to
    TFLOAT m_fUnk8;           // 0xC: read by the other behaviour units' sources
    TUINT8 m_aUnk10[0xC8];    // 0x10..0xD7
    TUnk7F1B9338 *m_pUnkD8;   // 0xD8
};

// The base of the AI behaviours (0xE0 bytes), an entity component. Its unit,
// game/Unk7F1B73E4.cpp, is not decompiled yet; its constructor is
// fn_7F1B7454. Its vtable is lbl_800977B0: the first slots below are the
// ones whose function differs from ANTEntityComponent's (tools/vtdecl.py
// wrote them), then its new slots, 11-46. The types are guesses (void, no
// arguments) unless a comment gives the code that shows them: fix a slot's
// type here when your code calls it.
class AAIBehaviour : public ANTEntityComponent {
    TDECLARE_CLASS();

public:
    AAIBehaviour();
    virtual ~AAIBehaviour(); // slot 3

    virtual void ResetComponent(); // slot 8
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 9

    virtual void OnScheduleStarted(TINT a_iUnk); // slot 11
    // The arguments are shown by ATimmyBehaviour's slot-12 override: its
    // call to the APlayerBehaviour version passes both, and fn_7F1B7740
    // tests the second one.
    virtual void OnScheduleFinished(TINT a_iUnk, void *a_pUnk); // slot 12
    virtual TBOOL CheckLure(); // slot 13
    virtual void SelectSchedule(); // slot 14
    virtual void SetPathNode(ANTWorldEntity *a_pEntity); // slot 15: stores a_pEntity in m_pNextEscortTarget (stw r4, 0xc8(r3))
    virtual TVector4 GetPathNodePosition(); // slot 16: APatrick reads a vector
    virtual ANTWorldEntity *GetPathNode(); // slot 17: APatrick reads an entity
    virtual void AdvancePathNode(); // slot 18
    // Its own code writes a TVector4 through r3 and reads r4 and f1; the
    // ghost-rat schedule calls it with (return vector, delta) in f1.
    virtual TVector4 GetWanderPosition(TFLOAT a_fDeltaTime); // slot 19

    // Returns a point near a player in the hidden result (r3). Writes the
    // player index and the distance through the two pointers when they
    // are set (APlayerSchedule passes 0 or a float preset to 1.0f).
    virtual TVector4 GetFollowPosition(APlayerEntity **a_ppPlayer, TFLOAT *a_pfDistance); // slot 20
    // fn_7F1B9338 returns the pointer at 0xC4->0x8; APlanktonSchedule's
    // fn_7F10A914 passes it to the behaviour's slot 49.
    virtual void *GetSelectedEnemy(); // slot 21
    // fn_7F1B9280 returns the list node it found in r3, and its override
    // fn_7F0AEBDC returns the same node (ADannyBehaviour).
    virtual T2GenericDList::Node *FindBestEnemy(); // slot 22
    // Slot 23: a point beside the target, a random turn off its facing;
    // false without a target.
    virtual TBOOL GetPositionBesideEnemy(TVector4 *a_pOut); // slot 23
    // Slot 24: a spot near the target at its size times 1.05 from it, on the
    // owner's side (or at a random angle within 60 degrees of that); TTRUE
    // when HasLineOfSight accepts the spot.
    virtual TBOOL GetPositionNearEnemy(TVector4 *a_pOut); // slot 24
    // ATimmyBehaviour's slot-25 override gives this slot's arguments and
    // return value; fn_7F1B7F64 itself stores through r4 and r5 and returns 1.
    virtual TBOOL GetAttackRange(TFLOAT *a_pf1, TFLOAT *a_pf2); // slot 25
    // fn_7F1B7F84 returns the owner's position in the vector argument.
    virtual TBOOL GetEnemyPosition(TVector4 *a_pOut); // slot 26
    // Slot 27: the overrides read r4 as an entity (TObject at 0x18) and
    // return a value; the base returns 0.
    virtual TINT IsTargetValid(ANTCharEntity *a_pEntity); // slot 27
    // AGhostPirateSchedule calls this with an id and tests the result.
    virtual TBOOL IsInAttackRange(TINT a_iUnk, TFLOAT a_fDistSq); // slot 28
    virtual TFLOAT GetSightRange(); // slot 29
    // Slot 30: AAINavigator's tick asks it about a blocked move (it passes
    // the motor's move result); TRUE ends the move as failed. Returns
    // TFALSE here, and no class overrides it.
    virtual TBOOL OnMoveBlocked(TINT a_iMoveResult); // slot 30
    // fn_7F1B854C reads the vector in r4 and the float in f1 and returns a
    // 0/1 result (AAIPathFinder's obstruction check calls this slot).
    virtual TBOOL StepAside(const TVector4 &a_rDirection, TFLOAT a_fRadius); // slot 31
    virtual TBOOL Unk7F1B889C(); // slot 32
    // ADoodleBobBehaviour's slot 33 calls this with two arguments and tests
    // its result as a TBOOL (fn_7F0AEF94); this implementation ignores them.
    virtual TBOOL HandleTaskStart(TINT a_iArg1, TINT a_iArg2); // slot 33
    // Its own code, fn_7F1B9C28, is `li r3,0; blr`; AJimmyBehaviour's
    // override returns 0 too, so this slot has a TBOOL return value.
    // AAISchedule passes the schedule, the task and TTRUE when the task
    // failed (TFALSE when it finished).
    virtual TBOOL HandleTaskEnd(TINT a_iSchedule, TINT a_iTask, TBOOL a_bFailed); // slot 34
    // Slot 35: a_pSender is an object (APlayerBehaviour tests it for
    // ANTCharEntity), a_iId an event id (the overrides test it with
    // IsAttack or IsEnemyAttack), and AEnemyBehaviour reads a vector from
    // the third argument.
    virtual void HandleMessage(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk); // slot 35
    virtual void UpdateEnvironment(); // slot 36
    // Slot 37: slot 36 asks it about each entity it finds near the owner
    // (r4) and stops looking when it returns non-zero.
    virtual TINT Unk7F1B9C30(ANTWorldEntity *a_pEntity); // slot 37
    // Slot 38: refreshes the enemy list (m_oEnemies) with the time since the
    // last refresh (Tick passes its m_fMemoryTime timer in f1).
    virtual void UpdateMemory(TFLOAT a_fDeltaTime); // slot 38
    virtual TBOOL NeedsNewEnemy(); // slot 39
    // fn_7F0C3618 stores its second argument at 0xC4; fn_7F0C0F74
    // returns that node pointer (AGiantClamBehaviour passes it on).
    virtual void SetSelectedEnemy(AAIEnemyNode *a_pTarget); // slot 40
    virtual AAIEnemyNode *ChooseEnemy(); // slot 41
    // fn_7F0C0CBC tests the entity in r4 and returns a value in r3.
    virtual TINT IsEnemy(ANTCharEntity *a_pEntity); // slot 42
    // Slot 43: a threat weight for an enemy (r4: APlayerBehaviour's override
    // tests its class); slot 38 scales each enemy's threat rating by it.
    virtual TFLOAT GetThreatWeight(ANTWorldEntity *a_pEnemy); // slot 43
    virtual TFLOAT GetCombatFollowDistance(); // slot 44
    virtual TFLOAT GetFollowDistance(); // slot 45
    virtual void *GetLOSCollisionFunctor(); // slot 46: returns 0

    // Tests bit a_iBit of m_oFlags1C the way TBitField<32>::IsSet does: the
    // enemy behaviours read the word through an index register (lwzx with a
    // register known to hold 0), which a plain mask test doesn't give.
    TBOOL IsBehaviourFlagSet(TINT a_iBit) const TSTRIPPED;
    // Whether m_pSelectedEnemy is set and its 0xC float is 0 (the callers build the
    // result in a register after their own test of slot 21). Defined in
    // game/AAIBehaviourTarget.h, which only its users include: units
    // without it (AAIBehaviour, AEnemyBehaviour) have no 0.0f for it.
    TBOOL IsUnkC4AtZero() const TSTRIPPED;

    void MarkAttacked(TFLOAT a_fTime);
    void StartAlert();
    TBOOL IsInEnemyList(ANTWorldEntity *a_pEntity);
    void AddEnemy(ANTWorldEntity *a_pEntity);
    void GetApproachPosition(const TVector4 &a_rvTarget, TVector4 &a_rOut, TFLOAT a_fUnk1, TFLOAT a_fUnk2);

    TFLOAT m_fThinkDelay; // 0x18: set by ATimmyBehaviour's slot-12 override
    TBitField<32> m_oFlags1C;         // 0x1C
    // AFleabotBossBehaviour's slot 14 tests bit 0 of this word.
    TBitField<32> m_oFlags20;         // 0x20
    AAIEnemyList m_oEnemies;    // 0x24: list of the nearby characters
    TUINT8 m_aUnk2C[0x4];             // 0x2C..0x2F
    T2ObjectPool<AAIBehaviourEnemy, 5> m_oEnemyPool; // 0x30..0xBF: the enemy list's nodes (16-aligned objects)
    TFLOAT m_fMemoryTime;                  // 0xC0
    AAIEnemyNode *m_pSelectedEnemy;       // 0xC4
    // The next target in ASandyBehaviourEscort's escort chain.
    ANTWorldEntity *m_pNextEscortTarget;        // 0xC8
    TFLOAT m_fNearDistance; // 0xCC: set to 4 by AJackFentonBehaviour's constructor
    TFLOAT m_fFarDistance;         // 0xD0
    TINT m_iFollowSlot;           // 0xD4
    TFLOAT m_fAttackedTimer; // 0xD8
    TFLOAT m_fAlertTime;         // 0xDC
};

inline TBOOL AAIBehaviour::IsBehaviourFlagSet(TINT a_iBit) const
{
    return m_oFlags1C.IsSet(a_iBit);
}

#endif
