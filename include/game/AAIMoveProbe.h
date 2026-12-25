#ifndef GAME_AAIMOVEPROBE_H
#define GAME_AAIMOVEPROBE_H

#include "game/ANavigatingComponent.h"
#include "game/ACollisionFunctor.h"
#include "toshi/TClass.h"
#include "toshi/TPString8.h"
#include "toshi/TVector4.h"
#include "game/ACollisionObject.h"

class AMotorComponent;
class ACollisionHitPool;

// What blocked the last probe (OpenToshi's APathfindingComponent::
// Obstruction, kept here in the probe). 0x30 bytes.
struct AAIObstruction {
    // Clears it: no object, a zero normal, both distances -1 and no group.
    void Reset();
    // Records an obstruction (CheckJumpMove: its distance call comes before
    // every store and the normal is read through a register; the other
    // probes write the fields themselves, each in its own order).
    void Set(ACollisionObject *a_pObject, const TVector4 &a_rvNormal, TFLOAT a_fUnk20, TFLOAT a_fUnk24)
    {
        m_vNormal = a_rvNormal;
        m_fDistance = a_fUnk20;
        m_fHeight = a_fUnk24;
        m_pObject = a_pObject;
    }

    // 0x0: the collision object of the obstruction; its owner (0x34) is the
    // entity, its owner kind (0x3C) 2 for a moving one.
    ACollisionObject *m_pObject;
    TUINT8 m_aUnk04[0xC];  // 0x4..0xF
    // 0x10: the obstruction's normal, zero when there is none (AAISteer).
    TVector4 m_vNormal;
    TFLOAT m_fDistance;       // 0x20: -1 when reset
    TFLOAT m_fHeight;       // 0x24: -1 when reset
    TPString8 m_strGroup;  // 0x28: the collision group hit
    TUINT8 m_aUnk2C[0x4];  // 0x2C..0x2F
};

// The collision-callback base of AAIMoveProbe. Its vtable (0x80097BC0) is
// this unit's own copy of ACollisionFunctor's slots, entry 0 included (the
// offset is 0, so it is a class of its own and not AAIMoveProbe's second
// vtable). A class whose virtual functions are all inline has its vtable
// written in every unit that uses it, so slot 5 is redeclared inline
// with the base's function.
class AMoveProbeFunctor : public ACollisionFunctor {
public:
    inline virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit) __asm__("HitNonSolidObject__24AGroundSearchFunctorBaseP16ACollisionObject");
};

// AAIMoveProbe (OpenToshi's class of the same name, 0x50 bytes): tests
// whether an AI character can make a move (walking, jumping or flying);
// what blocks the move is kept in m_oObstruction. It is also a collision
// callback (the base at 0x18) whose slots are the base's own. The code is
// in src/game/AAIMoveProbe.cpp.
class AAIMoveProbe : public ANavigatingComponent, public AMoveProbeFunctor {
    TDECLARE_CLASS();

public:
    // OpenToshi's PROBERESULT: 0-4 block the move, 5 is clear.
    enum PROBERESULT {
        PROBERESULT_PushableObject = 1,
        PROBERESULT_Object = 2,
        PROBERESULT_Wall = 3,
        PROBERESULT_NoGround = 4,
        PROBERESULT_Clear = 5,
    };

    AAIMoveProbe();
    virtual ~AAIMoveProbe();
    virtual void ResetComponent(); // slot 8: OpenToshi's ResetComponent


    TINT CheckGroundMove(const TVector4 &a_rvStart, TVector4 &a_rvGoal, TUINT a_uiFlags);
    // ABob's karate lunge passes the target, a distance, 2 and 1.0f.
    TBOOL IsStandablePosition(const TVector4 &a_rvPosition, TFLOAT a_fProbeDist, TINT a_iUnk, TFLOAT a_fUnk);
    // CheckJumpMove and CheckFlyMove don't match yet (src/game/AAIMoveProbe.cpp).
    TINT CheckJumpMove(const TVector4 &a_rvStart, TVector4 &a_rvGoal, TUINT a_uiFlags);
    TINT CheckFlyMove(const TVector4 &a_rvStart, TVector4 &a_rvGoal, TUINT a_uiFlags);

    // One step of a walk (OpenToshi's TestGroundStep): 1 fine, -1 no ground,
    // -2 the step can't be climbed, -3 blocked (the obstruction is set).
    TINT TestGroundStep(const TVector4 &a_rvStart, const TVector4 &a_rvDirection, TVector4 &a_rvPosition,
                        TFLOAT a_fUnk, TFLOAT a_fStepHeight, TUINT &a_ruiFlags, ACollisionHitPool *a_pCache);
    // The obstruction's PROBERESULT: 0 terrain, PushableObject or Object.
    TINT ProbeResult(ACollisionObject *a_pObject);
    // Sweeps the box down from a_rvPosition; a_rfProbeDst is the distance
    // to the ground. TFALSE when nothing is hit.
    TBOOL ProbeGround(TFLOAT &a_rfProbeDst, const TVector4 &a_rvPosition, const TVector4 &a_rvHalfExtents,
                      ACollisionHitPool *a_pCache, TBOOL a_bUnk);

private:
    // Doesn't match yet (src/game/AAIMoveProbe.cpp).
    TINT SteppedGroundTest(const TVector4 &a_rvStart, TVector4 &a_rvGoal, TFLOAT a_fUnk, TFLOAT a_fStepHeight,
                           TFLOAT a_fUnk2, TUINT a_uiFlags);
    void ResetObstruction();

public:
    AMotorComponent *m_pMotor;    // 0x1C
    AAIObstruction m_oObstruction; // 0x20
};

#endif
