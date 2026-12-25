#ifndef GAME_ANTWORLDENTITY_H
#define GAME_ANTWORLDENTITY_H

#include "toshi/T2SList.h"
#include "game/ANTEntityComponent.h"
#include "game/AEntityComponentList.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"
#include "toshi/TBitField.h"
#include "toshi/TQuaternion.h"
#include "toshi/T2Map.h"

class AAIBehaviour;
class AToshiAnimationInterface;
class AIceCube;
class AAIMoveProbe;
class AAISteer;
class AAINavigator;
class AMotorComponent;
class APlayerBehaviour;
class ASSeq;
class ATargetMarker;
class AEntityParams;

// ANTWorldEntity's first base: 0x14 bytes of data, then its vtable pointer
// at 0x14 (GCC puts it after the data of the class that introduces virtual
// functions). Its name is unknown: named after its destructor. Its vtable
// (_vt.10ASSeqActor, 10 slots) and its functions are at the start of
// game/ASSeqController.cpp. Only ANTWorldEntity derives from it: its
// constructor and destructor are inlined there, so
// src/game/ANTWorldEntity.cpp defines both inline for its own use. (Defined
// in this header, the constructor's "" literal would be written into the
// .rodata of every unit that includes it.)
class ASSeqActor {
public:
    ASSeqActor();
    virtual ~ASSeqActor(); // slot 1
    // ANTEntityManager::FindByName calls this slot and passes the returned
    // pointer to TString8::CompareNoCase; ASSeqActor::GetActorName leaves that pointer in r3.
    virtual TString8 *GetActorName(); // slot 2
    virtual void SetActorName(const TCHAR *a_szName); // slot 3
    // Slot 4 takes the frame time (ANTWorldEntity's passes f1 on to slot 11;
    // ASSeqController's update passes it to the actors).
    virtual void TickActor(TFLOAT a_fDeltaTime) = 0;
    // Slot 5 starts a sequence's command for the actor (its type, then the
    // command, ASSeq.h); TTRUE when the actor takes it.
    virtual TBOOL StartSeqCommand(TINT a_iType, void *a_pCommand) = 0;
    // Slot 6 starts (a_iUnk1 != 0) or ends a sequence for the actor.
    virtual TBOOL SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor) = 0;
    // Slot 7 updates the running command (its type, the command, the frame
    // time). It returns TTRUE once the command is done.
    virtual TBOOL UpdateSeqCommand(TINT a_iType, void *a_pCommand, TFLOAT a_fDeltaTime) = 0;
    // TTRUE when the entity is idle (ANTWorldEntity::IsIdle tests the state at 0x30).
    virtual TBOOL IsIdle() = 0;
    virtual TINT Unk7F23A158(); // slot 9
    // Detaches an entity (ANTWorldEntityAnimated's reads r4).
    virtual void DetachEntity(class ANTWorldEntity *a_pEntity); // slot 10

    TINT m_iUnk00;        // 0x00: ASyndicateGrunt clears it on a prop's 0x38 entity
    TINT m_iEntityId;        // 0x04: the entity id (ANTEntityManager looks entities up by it; AActor stores its second argument here)
    // The world entity's name string: ANTWorldEntity's constructor builds it
    // at 0x8; AActorWanda's overwrites it with "wanda".
    TString8 m_strActorName; // 0x08
};

// The base of the game's world entities (ANTWorldEntityAnimated, AActor...):
// 0xD0 bytes, TObject at 0x18. The code is in src/game/ANTWorldEntity.cpp.
// The virtual functions are declared in the order of its main vtable
// (_vt.14ANTWorldEntity, at 0x14); the bodies written here are the
// original's inline ones, which the original emits after the unit's static
// initialiser in this declaration order (slot 4 between slots 54 and 55,
// slots 29, 25 and 31 last). Each slot keeps the name of ANTWorldEntity's
// own function; a type is a guess unless a comment gives the code that
// shows it.
class ANTWorldEntity : public ASSeqActor, public TObject, public T2SList<ANTWorldEntity>::Node {
    TDECLARE_CLASS();

public:
    // The entities with a name ("Name" property), for FindEntity.
    typedef T2Map<TPString8, ANTWorldEntity *, TPString8::Comparator> NameMap;

    ANTWorldEntity();
    // The rotation (0x50) and translation (0x60) as a matrix.
    TMatrix44 GetTransform();
    // Rotates (0, 0, 1) by the entity's rotation and returns it.
    TVector4 GetFacing() const;
    // Copies the translation at 0x60 into a vector.
    void GetPosition(TVector4 &a_rOut);
    // Sets or clears bit 2 of the byte at 0xB8 and adds the entity to the
    // entity hash or takes it out.
    void SetInHash(TBOOL a_bSet);
    // Advances the timers of the components whose 0x10 is 1 and calls their
    // slot 9 when one runs out.
    void UpdateComponentTimers(TFLOAT a_fDeltaTime);
    // Finds a world entity by its pooled name (ASBL1SandyEscortState looks
    // up "sandy" with it).
    static ANTWorldEntity *FindEntity(const TPString8 &a_rName);
    // The model callback in this unit: calls slot 55 on the entity in r3.
    static void UpdateAttachmentsCallback(void *a_pArg);
    // Stores the magnitude of the vector from slot 28 at 0x80.
    void UpdateRadius();
    // Calls slot 8 of every component.
    void ResetComponents();
    // AJellyFish's slot 97 passes a normalised direction, the frame time, a
    // float written through r5 and five tuning floats (ANTCharEntity's call
    // sets f1 up before r5, so the frame time comes first).
    TINT TurnToDirection(const TVector4 &a_rcDirection, TFLOAT a_fDeltaTime, TFLOAT &a_rfOut,
                     TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4, TFLOAT a_f5);
    // The index of a knockback name ("kb_none"...), 0 if unknown.
    TINT GetKnockbackType(const TCHAR *a_szName);
    // The translation with its y lowered by slot 36.
    TVector4 GetEyePosition();
    // TTRUE if the collision object (0x20) has its 0x38 set.
    TBOOL IsCollidable();
    // Normalises the rotation quaternion.
    void NormaliseRotation();
    virtual ~ANTWorldEntity(); // slot 1

    virtual TBOOL StartSeqCommand(TINT a_iType, void *a_pCommand); // slot 5
    virtual TBOOL SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor); // slot 6: ANTCharEntity's returns 1 or 0; ATimmy tests it
    virtual TBOOL UpdateSeqCommand(TINT a_iType, void *a_pCommand, TFLOAT a_fDeltaTime); // slot 7
    virtual TBOOL IsIdle(); // slot 8
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11: the overrides read f1
    // Slot 12 sets the rotation (0x50) and the translation (0x60) from a
    // matrix; GetTransform returns them as one.
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    // Slot 13 turns the entity to face a direction (TMatrix44::LookAtDirection
    // builds the rotation from both vectors).
    virtual void SetFacing(const TVector4 &a_rcDirection, const TVector4 &a_rcUp); // slot 13
    // Sets the position (copies a_rcPosition to 0x60).
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual TBOOL OnFellOutOfWorld() { return TFALSE; } // slot 15
    virtual void OnPathObstructed(class ACollisionObject *a_pObstacle) {} // slot 16: AAIPathFinder passes its probe's collision object
    virtual TINT IsVisible() { return 0; } // slot 17: APropSnapTo's override returns 1
    virtual void SetVisible(TINT a_iVisible) {} // slot 18: AActorCarl passes 1
    // Called by APropSeesaw's slot 34 after it has set up the animation.
    // Slot 19 sets or clears bit 4 of the byte at 0xB8 and passes the flag on
    // to every component.
    virtual void OnVisibilityChanged(TBOOL a_bOn); // slot 19
    // Slot 20: the per-frame visibility update (ANTEntityManager passes the
    // view planes and their count on).
    virtual void UpdateVisibility(void *a_pPlanes, TINT a_iCount); // slot 20
    // Slot 21: TTRUE when the entity's sphere (slot 29's centre, the radius
    // at 0x80) is inside all a_iCount planes.
    virtual TBOOL IsInFrustum(const TVector4 *a_pPlanes, TINT a_iCount); // slot 21
    virtual void PreRenderUpdate(); // slot 22: moves the markers to the entity
    virtual void SetOpacity(TFLOAT a_fOpacity) {} // slot 23: ANTWorldEntityStaticMesh's override stores f1
    virtual TINT GetState() { return m_iEntityState; } // slot 24: AFleabotBossSchedule compares it with 0x63
    // Slot 25 sets the state at 0x88 with its time, the time at 0x8C to 0
    // and clears bit 0 of m_ucEntityBits. Inline: AZombieBase's override calls
    // it by name and keeps the state in r4 only through it.
    virtual void SetState(TINT a_iState, TFLOAT a_fTime); // slot 25
    virtual void SetStateTimeOut(TFLOAT a_fStateDuration) { m_fStateDuration = a_fStateDuration; } // slot 26
    virtual TFLOAT GetGroundCheckRadius() { return 0.25f; } // slot 27
    // ABoxGhost reads the vector this returns (0x70).
    virtual TVector4 *GetHalfSize() { return &m_vEntityHalfSize; } // slot 28
    // Slot 29: the centre (the translation lowered by 0x74).
    virtual TVector4 GetCentre(); // slot 29
    virtual TINT Unk7F084648() { return 0; } // slot 30: AAvoidanceBarrier's override returns 0
    // Slot 31: returns a vector by value (r3); the base returns (0, 0, 0, 1),
    // ANTCharEntity's override reads a_rcVec (r5).
    // The second argument is the motor component asking: AGndMotorComponent
    // passes itself (its only callers, in Unk7F0B6614.s: mr r6, r28).
    virtual TVector4 GetReactionForce(const TVector4 &a_rcVec, AMotorComponent *a_pMotor); // slot 31
    // Slot 32: a_rObject is the other object (ANTWorldEntity's own version
    // hits it with slot 33 when it is an ANTCharEntity and this entity does
    // damage) and a_pUnk is passed on to its slot 33.
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition) {} // slot 33
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34: reads the entity's properties
    virtual void PostCreate() {} // slot 35
    virtual TFLOAT GetEyeHeight(); // slot 36: the float at 0x74 times 1.9
    virtual void RemoveNetworkNodes() {} // slot 37
    // Slot 38: the AI network editor calls it on every entity each frame
    // with the frame time.
    virtual void UpdateNetworkEdit(TFLOAT a_fDeltaTime) {} // slot 38
    virtual void AddNetworkNodes() {} // slot 39
    virtual TINT CanBeShrunk() { return 0; } // slot 40
    // Slot 41 returns a real bool: the player's target filter (AEnemyInRangeCallback::Accept)
    // negates it with xori. AProjectileFlareFalling tests the result.
    virtual bool IsResizing() { return 0; } // slot 41
    virtual TINT IsResized() { return 0; } // slot 42: AProjectileFlare tests the result
    // Slot 43: APropShrinkableWithTrigger calls it on another entity with
    // itself and 0; AActorTokenMiniGame's override reads a_pUnk2 as a
    // struct (a word, then an entity whose position it takes).
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData) {} // slot 43
    // AProjectileVlad tests this slot's result.
    virtual TBOOL IsCharacter() { return TFALSE; } // slot 44
    virtual TINT IsDead() { return 1; } // slot 45: tested != 0 by ASBL1SandyEscortState
    virtual void OnDeath() {} // slot 46
    virtual TBOOL IsAttackableProp() { return TFALSE; } // slot 47
    virtual TBOOL CanInteract() { return TFALSE; } // slot 48
    virtual TBOOL CanBePickedUpBy(ANTWorldEntity *a_pOther) { return TFALSE; } // slot 49: a_pOther is the entity asking (callers pass themselves or TNULL; no override reads it)
    // APlanktonSchedule::UpdateTask compares this slot's float result with the task's time.
    virtual TINT IsPlayer() { return 0; } // slot 50: every override returns a word in r3 (the collision queries test it)
    virtual TINT IsWater() { return 0; } // slot 51
    virtual TBOOL IsHostile() { return TFALSE; } // slot 52
    virtual TINT Unk7F0846C4() { return 0; } // slot 53: APropBreakable compares the result with 1
    virtual TINT PushesCharacters() { return 0; } // slot 54: AAbilityPod's override returns 1
    virtual void TickActor(TFLOAT a_fDeltaTime) { Tick(a_fDeltaTime); } // slot 4
    virtual void UpdateAttachments() {} // slot 55
    virtual TINT CanBeFrozen() { return 0; } // slot 56
    // Writes the vector of slot 28 scaled and turned to screen axes.
    virtual void GetIceCubeSize(TVector4 &a_rOut); // slot 57
    virtual void OnFrozen(TINT a_iFrozen) {} // slot 58 (overrides store or test r4)
    virtual void OnIceCubeBroken() {} // slot 59
    virtual TINT ShowsIceCube() { return 1; } // slot 60
    // Writes a position to a_rOut (r4): the base copies slot 29's vector there.
    virtual void GetTargetPosition(TVector4 &a_rOut) { a_rOut = GetCentre(); } // slot 61
    // Slots 62 to 64 manage the entity's two marker objects (at 0x3C and
    // 0x40; the object's kind, at its 0x20, is the argument of the other
    // two). Slot 62 takes a marker and returns 1 when it kept it, slot 63
    // tells whether the entity has a marker of that kind and slot 64 hands
    // it back.
    virtual TINT AddMarker(ATargetMarker *a_pMarker); // slot 62
    virtual TBOOL HasMarker(TINT a_iKind); // slot 63
    virtual ATargetMarker *RemoveMarker(TINT a_iKind); // slot 64
    // Slot 65: ANTWorldEntity's slot 20 calls it when the level of detail
    // at 0xCC changes (the old one in r4, the new one in r5); other callers
    // pass a vector (AFleabotBoss, APropDoorElectric) or a model and 0, so
    // the first argument stays untyped.
    virtual void OnLODChanging(TINT a_iOldLOD, TINT a_iNewLOD) {} // slot 65
    // Slot 66: ACrystalFireCrack passes TVector4(0.4f, 0.3f, 0.4f, 1.0f).
    virtual void SetHalfSize(const TVector4 &a_rcColour); // slot 66
    virtual void OnStateTimedOut() {} // slot 67
    virtual void StopActions(void *, TINT, const TVector4 *) {} // slot 68: ABob's override reads r4-r6
    // AActorCosmo returns 0.8f from its own constant in this slot.
    virtual TFLOAT GetMarkerHeight() { return 0.4f; } // slot 69
    // Slot 70: where the first marker goes (the centre lowered by 0x74 and
    // slot 69). APropSnapTo's override writes the returned vector through
    // r3 (the hidden return pointer), with no explicit arguments.
    virtual TVector4 GetMarkerPosition(); // slot 70
    // Slot 71: the offset of the two markers from slot 70's point, along x
    // or z, whichever faces the camera less.
    virtual TVector4 GetMarkerOffset(); // slot 71

    // Collision proximity test on this entity's position.
    TBOOL CanBeSeenFrom(const TVector4 *a_pPosition);
    const TVector4 &GetTranslation() const TSTRIPPED;
    // The word at 0x24, which the sweep and box tests take as their mask.
    TINT GetCollisionFlags() const TSTRIPPED;
    // The model at 0x20 and the radius at 0x80. Read through these getters
    // from a derived class whose ANTWorldEntity part isn't at offset 0, the
    // base address is shared with the virtual calls' `this` (AMiniFleabot
    // AMiniFleabot::UpdateJump); the members written directly add the full offset.
    class ACollisionObject *GetCollision() const TSTRIPPED;
    TFLOAT GetEntityRadius() const TSTRIPPED;

    // The first component of class T (TNULL if none). Inline: the
    // behaviours' slot 12 overrides (AJackFentonBehaviour's SelectSchedule)
    // and AAIBehaviour's SelectSchedule walk the list the same way.
    template <class T>
    T *FindComponent()
    {
        TClass *pClass = &T::ms_oClass;
        T2SList<ANTEntityComponent>::Iterator end = m_oComponentList.End();
        for (T2SList<ANTEntityComponent>::Iterator it = m_oComponentList.Begin(); it != end; it++) {
            if (it->GetClass()->IsA(pClass) == TTRUE)
                return (T *)(ANTEntityComponent *)it;
        }
        return TNULL;
    }

    // ANTEntityManager's entity-list node is this base at 0x1C; returning it
    // from a member avoids a null check on the base conversion.
    T2SList<ANTWorldEntity>::Node *GetEntityNode() TSTRIPPED;

    static NameMap ms_oNameMap;

    class ACollisionObject *m_pCollision;  // 0x20
    TINT m_iCollisionFlags;                 // 0x24: flags (| 0xA in ACalamitousCollisionEntity)
    T2SList<ANTEntityComponent> m_oComponentList; // 0x28: the components
    // 0x2C: the ASSeqController slot that keeps the entity's state while a
    // scripted sequence runs (slot 6).
    struct ASSeqActorSlot *m_pActorSlot;
    // 0x30: what the running sequence has the entity do (not the command's
    // number: a Goto command is SEQACTION_MOVE).
    enum SeqAction { SEQACTION_NONE, SEQACTION_MOVE, SEQACTION_TURN, SEQACTION_ANIM };
    TINT m_iSeqAction;
    TFLOAT m_fCameraDistanceSq;               // 0x34: the squared distance to the camera
    // APropCrockerValve's SetShielded calls Explode on this effect.
    AIceCube *m_pIceCube;           // 0x38
    ATargetMarker *m_pMarker;       // 0x3C: the first marker (slot 62)
    ATargetMarker *m_pMarker2;      // 0x40: the second marker
    TUINT8 m_aUnk44[0xC];          // 0x44..0x4F
    TQuaternion m_qRotation;       // 0x50
    TVector4 m_vTranslation;       // 0x60
    // 0x70: the entity's size (y: the height); APropShakable reads a spawned
    // entity's here.
    TVector4 m_vEntityHalfSize;
    TFLOAT m_fEntityRadius;               // 0x80: the radius (scaled by APickupSolid's CreateTrail)
    // 0x84: flags, a TBitField (Set gives the zero-index lwzx/stwx). Bit 0
    // (path finder: fly?), 1 network, 2 jump (cleared by Vlad, Patrick,
    // Popper, Gorilla, the Doomsday trooper), 4 walk.
    TBitField<32> m_oEntityFlags;
    TINT m_iEntityState;                 // 0x88: the state (slot 25; AJellyFish's animation state)
    TFLOAT m_fTimeInState;               // 0x8C: the time in the state
    TFLOAT m_fStateDuration;               // 0x90: the state's time (slot 11 calls slot 67 when it runs out)
    TUINT m_uiQueryStamp;               // 0x94: AEntityHash's query stamp
    class AEntityHashRef *m_pHashRefs; // 0x98: the entity's hash links
    AEntityComponentList m_oComponents;   // 0x9C..0xB3: the motor, AI and actor components
    // 0xB4: the "Name" property (the key in ms_oNameMap). APropDoorTrigger's
    // slot 43 copies it and compares it with the door's "PermanentTrigger".
    TPString8 m_strEntityName;
    // 0xB8: flag bits: 1 the state time ran out, 2 "CameraFade", 4 in the
    // entity hash, 8 slot 17 at the start of a sequence, 0x10 visible, 0x40
    // set/cleared by AGiantClamSchedule. A signed byte: clearing a bit
    // (`&= ~0x20`) then gives the original's `rlwinm`. Clearing bit 0 with
    // an unsigned mask (`&= ~1u`) gives the original's `rlwinm 24,30`;
    // `&= 0xFE` gives `clrrwi` (AZombieBase, AJellyFish).
    TINT8 m_ucEntityBits;
    // Clears bit 6 (0x40) of m_ucEntityBits. A member: called through a derived
    // pointer, the base adjustment is a separate `addi` (AZombieBase).
    void ClearEntityBit6() TSTRIPPED;
    // Sets the same bit (AEnemyManager's spawn: through the base address).
    void SetEntityBit6() TSTRIPPED;
    // TTRUE if a bit of m_ucEntityBits is set (an inline call: the original
    // builds the TBOOL with a branch).
    TBOOL TestEntityBits(TINT a_iMask) const TSTRIPPED;
    // Sets or clears a bit of m_ucEntityBits (the same if/else is written for five
    // of its bits; ANTWorldEntityStaticMesh's callback needs the call).
    void SetEntityBits(TINT a_iMask, TBOOL a_bSet) TSTRIPPED;
    // Sets the level of detail at 0xCC, calling slot 65 when it changes.
    void SetEntityLOD(TINT a_iDetail) TSTRIPPED;
    TUINT8 m_aUnkB9[0x3];           // 0xB9..0xBB
    AToshiAnimationInterface *m_pSeeThroughNode;     // 0xBC: second effect list
    TFLOAT m_fTurnTime;                // 0xC0: the time of the running turn
    TINT m_iTouchKnockback;                  // 0xC4: the "Knockback" index; the fleabot boss compares it with 0x61/0x62
    TINT m_iTouchDamage;                  // 0xC8: "Damage"
    // 0xCC: the level of detail (0 visible, 1 near, 2 far; slot 20).
    TINT m_iLOD;
};

inline const TVector4 &ANTWorldEntity::GetTranslation() const { return m_vTranslation; }
inline TINT ANTWorldEntity::GetCollisionFlags() const { return m_iCollisionFlags; }
inline ACollisionObject *ANTWorldEntity::GetCollision() const { return m_pCollision; }
inline TFLOAT ANTWorldEntity::GetEntityRadius() const { return m_fEntityRadius; }

inline T2SList<ANTWorldEntity>::Node *ANTWorldEntity::GetEntityNode() { return this; }

inline void ANTWorldEntity::ClearEntityBit6()
{
    m_ucEntityBits &= ~0x40;
}

inline void ANTWorldEntity::SetEntityBit6()
{
    m_ucEntityBits |= 0x40;
}

inline void ANTWorldEntity::SetEntityBits(TINT a_iMask, TBOOL a_bSet)
{
    if (a_bSet)
        m_ucEntityBits |= a_iMask;
    else
        m_ucEntityBits &= ~a_iMask;
}

inline TBOOL ANTWorldEntity::TestEntityBits(TINT a_iMask) const { return (m_ucEntityBits & a_iMask) ? TTRUE : TFALSE; }

inline void ANTWorldEntity::SetEntityLOD(TINT a_iDetail)
{
    if (a_iDetail != m_iLOD)
        OnLODChanging(m_iLOD, a_iDetail);
    m_iLOD = a_iDetail;
}

// The inline virtual functions defined outside the class: the original
// emits them last, in this order.
inline TVector4 ANTWorldEntity::GetCentre()
{
    TVector4 vCentre;
    vCentre = m_vTranslation;
    vCentre.y -= m_vEntityHalfSize.y;
    return vCentre;
}

inline void ANTWorldEntity::SetState(TINT a_iState, TFLOAT a_fTime)
{
    m_iEntityState = a_iState;
    m_fTimeInState = 0.0f;
    m_fStateDuration = a_fTime;
    m_ucEntityBits &= ~1u;
}

inline TVector4 ANTWorldEntity::GetReactionForce(const TVector4 &a_rcVec, AMotorComponent *a_pMotor)
{
    return TVector4(0.0f, 0.0f, 0.0f, 1.0f);
}

// Used by the visibility callbacks of ANTWorldEntityAnimated and
// ANTWorldEntityStaticMesh.
// The sphere's centre moved by the model's translation (w 1.0f). Through
// the reference, &vCentre is computed where the original has it.
static inline TVector4 &TranslateCentre(TVector4 &rCentre, const TVector3 &rcOrigin, const TVector3 &rcTranslation)
{
    rCentre.x = rcOrigin.x + rcTranslation.x;
    rCentre.y = rcOrigin.y + rcTranslation.y;
    rCentre.z = rcOrigin.z + rcTranslation.z;
    rCentre.w = 1.0f;
    return rCentre;
}

#endif
