#ifndef GAME_ANTWORLDENTITY_H
#define GAME_ANTWORLDENTITY_H

#include "toshi/T2SList.h"
#include "game/ANTEntityComponent.h"
#include "game/TUnk7F074AB4.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"
#include "toshi/TBitField.h"

class AAIBehaviour;
class TUnk7F0247A4;
class AIceCube;
class AAIMoveProbe;
class AAISteer;
class AAINavigator;
class AMotorComponent;
class APlayerBehaviour;
class ASSeq;
class TUnk7F0882E4;

// ANTWorldEntity's first base: 0x14 bytes of data, then its vtable pointer
// at 0x14 (GCC puts it after the data of the class that introduces virtual
// functions). Its name is unknown: named after its destructor. Its vtable
// (lbl_800A7A20, 10 slots) and its inline functions are written after the
// static initialiser of game/ASSeq's unit.
class TUnk7F23A0D8 {
public:
    virtual ~TUnk7F23A0D8(); // slot 1: fn_7F23A0D8
    // ANTEntityManager::Unk7F081798 calls this slot and passes the returned
    // pointer to TString8::CompareNoCase; fn_7F23A12C leaves that pointer in r3.
    virtual TString8 *Unk7F23A12C(); // slot 2
    virtual void Unk7F23A134(const TCHAR *a_szName); // slot 3
    // Slot 4 takes the frame time (ANTWorldEntity's passes f1 on to slot 11;
    // ASSeqController's update passes it to the actors).
    virtual void Unk4(TFLOAT a_fDeltaTime) = 0;
    // The original passes a mode and a properties pointer to slot 5, and
    // three words to slot 6 (fn_7F082CF4, fn_7F082F30 read them). Slot 5
    // returns a TBOOL (ANTWorldEntityAnimated's returns fn_7F082CF4's).
    virtual TBOOL Unk5(TINT a_iUnk, void *a_pUnk) = 0;
    virtual TBOOL Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3) = 0;
    // Slot 7 takes a mode in r4, a script instance in r5 and a float in f1
    // (fn_7F083184 tests r4, keeps r5 and f1; ASSeq's update calls it). It
    // returns TTRUE once the instruction is done (ANTCharEntity's and
    // ACrocker's set r3; ASSeq ignores it).
    virtual TBOOL Unk7(TINT a_iMode, void *a_pInstance, TFLOAT a_fUnk) = 0;
    // TTRUE when the entity is idle (fn_7F083348 tests the state at 0x30).
    virtual TBOOL Unk8() = 0;
    virtual TINT Unk7F23A158(); // slot 9
    // Detaches an entity (ANTWorldEntityAnimated's reads r4).
    virtual void Unk7F23A160(class ANTWorldEntity *a_pEntity); // slot 10

    TINT m_iUnk00;        // 0x00: ASyndicateGrunt clears it on a prop's 0x38 entity
    TINT m_iUnk04;        // 0x04: the entity id (ANTEntityManager looks entities up by it; AActor stores its second argument here)
    // The world entity's name string: ANTWorldEntity's constructor builds it
    // at 0x8; AActorWanda's overwrites it with "wanda".
    TString8 m_strUnk8; // 0x08
};

// The base of the game's world entities (ANTWorldEntityAnimated, AActor...):
// 0xD0 bytes, TObject at 0x18. Its unit, game/Unk7F081F8C.cpp, is not
// decompiled yet. The virtual functions are declared in the order of its
// main vtable (lbl_80054DD8, at 0x14): each keeps the name of ANTWorldEntity's
// own function in that slot, and its type is a guess (void with no
// arguments) unless a comment gives the code that shows it. When your code
// calls a slot, fix its type here from the call. The members are the ones
// decompiled code reads, with padding between them.
class ANTWorldEntity : public TUnk7F23A0D8, public TObject, public T2SList<ANTWorldEntity>::Node {
    TDECLARE_CLASS();

public:
    ANTWorldEntity() __asm__("fn_7F082024");
    // Rotates (0, 0, 1) by the entity's rotation and returns it (fn_7F084050).
    TVector4 Unk7F084050() const __asm__("fn_7F084050");
    // Copies the translation at 0x60 into a vector (fn_7F0840F0).
    void Unk7F0840F0(TVector4 &a_rOut) __asm__("fn_7F0840F0");
    // Sets or clears bit 2 of the byte at 0xB8. fn_7F0823C4 calls
    // fn_7F0753E4, or fn_7F075594 with 0, when the bit changes.
    void Unk7F0823C4(TBOOL a_bSet) __asm__("fn_7F0823C4");

    // Finds a world entity by its pooled name (ASBL1SandyEscortState looks
    // up "sandy" with it).
    static ANTWorldEntity *Unk7F0835F0(const TPString8 &a_rName) __asm__("fn_7F0835F0");
    // The model callback in this unit: calls slot 55 on the entity in r3.
    static void Unk7F083E9C(void *a_pArg) __asm__("fn_7F083E9C");
    // The rotation (0x50) and translation (0x60) as a matrix.
    TMatrix44 Unk7F083F24() __asm__("fn_7F083F24");
    // Stores the magnitude of the vector from slot 28 at 0x80.
    void Unk7F0827A0() __asm__("fn_7F0827A0");
    // Walks the component list (game/Unk7F081F8C.cpp).
    void Unk7F082720() __asm__("fn_7F082720");
    // AJellyFish's slot 97 passes a normalised direction, a float written
    // through r5, the frame time and five tuning floats (fn_7F082520).
    TINT Unk7F082520(const TVector4 &a_rcDirection, TFLOAT &a_rfOut, TFLOAT a_fDeltaTime,
                     TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4, TFLOAT a_f5) __asm__("fn_7F082520");
    virtual ~ANTWorldEntity(); // slot 1: fn_7F0821E4

    virtual void Unk4(TFLOAT a_fDeltaTime) __asm__("fn_7F0846D4"); // slot 4
    virtual TBOOL Unk5(TINT a_iUnk, void *a_pUnk) __asm__("fn_7F082CF4"); // slot 5
    virtual TBOOL Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3) __asm__("fn_7F082F30"); // slot 6: ANTCharEntity's returns 1 or 0; ATimmy tests it
    virtual TBOOL Unk7(TINT a_iMode, void *a_pInstance, TFLOAT a_fUnk) __asm__("fn_7F083184"); // slot 7
    virtual TBOOL Unk8() __asm__("fn_7F083348"); // slot 8
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F082B5C"); // slot 11: the overrides read f1
    // Slot 12 sets the rotation (0x50) and the translation (0x60) from a
    // matrix; fn_7F083F24 returns them as one.
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform) __asm__("fn_7F083FF4"); // slot 12
    // Slot 13 turns the entity to face a direction (fn_7F0840B4 builds the
    // rotation with TMatrix44::Unk7F2933F8 from both vectors).
    virtual void Unk7F0840B4(const TVector4 &a_rcDirection, const TVector4 &a_rcUp) __asm__("fn_7F0840B4"); // slot 13
    // Sets the position (copies a_rcPosition to 0x60).
    virtual void Unk7F084118(const TVector4 &a_rcPosition) __asm__("fn_7F084118"); // slot 14
    virtual TBOOL Unk7F084608() __asm__("fn_7F084608"); // slot 15: fn_7F084608 returns 0
    virtual void Unk7F084610(class TUnk7F068444 *a_pUnk) __asm__("fn_7F084610"); // slot 16: AAIPathFinder passes its probe's collision object
    virtual TINT Unk7F084614() __asm__("fn_7F084614"); // slot 17: APropSnapTo's override returns 1
    virtual void Unk7F08461C(TINT a_iUnk) __asm__("fn_7F08461C"); // slot 18: AActorCarl passes 1
    // Called by APropSeesaw's slot 34 after it has set up the animation.
    // Slot 19 sets or clears bit 4 of the byte at 0xB8 and passes the flag on
    // to every component (fn_7F082814 reads it in r4).
    virtual void Unk7F082814(TBOOL a_bOn) __asm__("fn_7F082814"); // slot 19
    virtual void Unk7F083414(void *a_pUnk, TINT a_iCount) __asm__("fn_7F083414"); // slot 20: fn_7F083414 passes r4 and r5 on
    virtual TINT Unk7F083358() __asm__("fn_7F083358"); // slot 21: the ghost tests the result
    virtual void Unk7F083C50() __asm__("fn_7F083C50"); // slot 22
    virtual void Unk7F084620(TFLOAT a_fUnk) __asm__("fn_7F084620"); // slot 23: ANTWorldEntityStaticMesh's override stores f1
    virtual TINT Unk7F084624() __asm__("fn_7F084624"); // slot 24: AFleabotBossSchedule compares it with 0x63
    virtual void Unk7F084810(TINT a_iState, TFLOAT a_fTime) __asm__("fn_7F084810"); // slot 25
    virtual void Unk7F08462C(TFLOAT a_fUnk) __asm__("fn_7F08462C"); // slot 26: stores f1 at 0x90
    virtual TFLOAT Unk7F084634() __asm__("fn_7F084634"); // slot 27
    // fn_7F084724 and ABoxGhost read the vector this returns (+0x70).
    virtual TVector4 *Unk7F084640() __asm__("fn_7F084640"); // slot 28
    virtual TVector4 Unk7F0847A8() __asm__("fn_7F0847A8"); // slot 29: out-of-line return by value
    virtual TINT Unk7F084648() __asm__("fn_7F084648"); // slot 30: AAvoidanceBarrier's override returns 0
    // Slot 31: returns a vector by value (r3); the base returns a constant
    // one, ANTCharEntity's override reads a_rcVec (r5).
    // The second argument is the motor component asking: AGndMotorComponent
    // passes itself (its only callers, in Unk7F0B6614.s: mr r6, r28).
    virtual TVector4 Unk7F084834(const TVector4 &a_rcVec, AMotorComponent *a_pMotor) __asm__("fn_7F084834"); // slot 31
    // Slot 32: a_rObject is the other object (ANTWorldEntity's own version
    // reacts when it is an ANTCharEntity) and a_pUnk is passed on to its
    // slot 33.
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3) __asm__("fn_7F0836B8"); // slot 32
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F084650"); // slot 33
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties) __asm__("fn_7F0828CC"); // slot 34: APropGlowStatic reads its properties
    virtual void Unk7F084654() __asm__("fn_7F084654"); // slot 35
    virtual TFLOAT Unk7F082CE0() __asm__("fn_7F082CE0"); // slot 36: the float at 0x74 times a constant
    virtual void Unk7F084658() __asm__("fn_7F084658"); // slot 37
    // Slot 38: the AI network editor calls it on every entity each frame
    // with the frame time.
    virtual void Unk7F08465C(TFLOAT a_fDeltaTime) __asm__("fn_7F08465C"); // slot 38
    virtual void Unk7F084660() __asm__("fn_7F084660"); // slot 39
    virtual TINT Unk7F084664() __asm__("fn_7F084664"); // slot 40: the original returns 1
    virtual TINT Unk7F08466C() __asm__("fn_7F08466C"); // slot 41: AProjectileFlareFalling tests the result
    virtual TINT Unk7F084674() __asm__("fn_7F084674"); // slot 42: AProjectileFlare tests the result
    // Slot 43: APropShrinkableWithTrigger calls it on another entity with
    // itself and 0; AActorTokenMiniGame's override reads a_pUnk2 as a
    // struct (a word, then an entity whose position it takes).
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2) __asm__("fn_7F08467C"); // slot 43
    // AProjectileVlad tests this slot's result (the original returns 1).
    virtual TBOOL Unk7F084680() __asm__("fn_7F084680"); // slot 44
    virtual TINT Unk7F084688() __asm__("fn_7F084688"); // slot 45: tested != 0 by ASBL1SandyEscortState
    virtual void Unk7F084690() __asm__("fn_7F084690"); // slot 46
    virtual TBOOL Unk7F084694() __asm__("fn_7F084694"); // slot 47
    virtual TBOOL Unk7F08469C() __asm__("fn_7F08469C"); // slot 48: fn_7F19E364 returns 1
    virtual TBOOL Unk7F0846A4(ANTWorldEntity *a_pOther) __asm__("fn_7F0846A4"); // slot 49: a_pOther is the entity asking (callers pass themselves or TNULL; no override reads it)
    // fn_7F10AAC8 compares this slot's float result with the task's time.
    virtual TINT Unk7F0846AC() __asm__("fn_7F0846AC"); // slot 50: every override returns a word in r3 (the collision queries test it)
    virtual TINT Unk7F0846B4() __asm__("fn_7F0846B4"); // slot 51
    virtual TBOOL Unk7F0846BC() __asm__("fn_7F0846BC"); // slot 52
    virtual TINT Unk7F0846C4() __asm__("fn_7F0846C4"); // slot 53: APropBreakable compares the result with 1
    virtual TINT Unk7F0846CC() __asm__("fn_7F0846CC"); // slot 54: AAbilityPod's override returns 1
    virtual void Unk7F084708() __asm__("fn_7F084708"); // slot 55
    virtual TINT Unk7F08470C() __asm__("fn_7F08470C"); // slot 56: the original returns 0 or 1
    // fn_7F083758 writes a scaled direction to its argument.
    virtual void Unk7F083758(TVector4 &a_rOut) __asm__("fn_7F083758"); // slot 57
    virtual void Unk7F084714(TINT a_iUnk) __asm__("fn_7F084714"); // slot 58 (overrides store or test r4)
    virtual void Unk7F084718() __asm__("fn_7F084718"); // slot 59
    virtual TINT Unk7F08471C() __asm__("fn_7F08471C"); // slot 60: the original returns 1
    // Writes a position to a_rOut (r4): the base copies slot 29's vector there.
    virtual void Unk7F084724(TVector4 &a_rOut) __asm__("fn_7F084724"); // slot 61
    // Slots 62 to 64 manage the entity's two marker objects (at 0x3C and
    // 0x40; the object's kind, at its 0x20, is the argument of the other
    // two). Slot 62 takes a marker and returns 1 when it kept it, slot 63
    // tells whether the entity has a marker of that kind and slot 64 hands
    // it back.
    virtual TINT Unk7F083804(TUnk7F0882E4 *a_pMarker) __asm__("fn_7F083804"); // slot 62
    virtual TBOOL Unk7F08390C(TINT a_iKind) __asm__("fn_7F08390C"); // slot 63
    virtual TUnk7F0882E4 *Unk7F08394C(TINT a_iKind) __asm__("fn_7F08394C"); // slot 64
    virtual void Unk7F084790(void *a_pUnk, TINT a_iUnk) __asm__("fn_7F084790"); // slot 65: AEnemyBoss passes the 0xCC member and 0
    // Slot 66: ACrystalFireCrack passes TVector4(0.4f, 0.3f, 0.4f, 1.0f).
    virtual void Unk7F082B04(const TVector4 &a_rcColour) __asm__("fn_7F082B04"); // slot 66
    virtual void Unk7F084794() __asm__("fn_7F084794"); // slot 67
    virtual void Unk7F084798(TINT, TINT, TINT) __asm__("fn_7F084798"); // slot 68: ABob's override reads r4-r6
    // The original returns a float from 0x80055068 (AActorCosmo returns
    // 0.8f from its own constant in this slot).
    virtual TFLOAT Unk7F08479C() __asm__("fn_7F08479C"); // slot 69
    // APropSnapTo's override writes the returned vector through r3 (the
    // hidden return pointer), with no explicit arguments.
    virtual TVector4 Unk7F083A18() __asm__("fn_7F083A18"); // slot 70
    virtual void Unk7F083B04(void *a_pUnk) __asm__("fn_7F083B04"); // slot 71

    // Collision proximity test (fn_7F1B713C) on this entity's position.
    TBOOL Unk7F1B713C(const TVector4 *a_pPosition) __asm__("fn_7F1B713C");
    const TVector4 &GetTranslation() const { return m_vTranslation; }

    // The first component of class T (TNULL if none). Inline: the
    // behaviours' slot 12 overrides (AJackFentonBehaviour's fn_7F0FA970)
    // and AAIBehaviour's fn_7F1B7760 walk the list the same way.
    template <class T>
    T *FindComponent()
    {
        TClass *pClass = &T::ms_oClass;
        T2SList<ANTEntityComponent>::Iterator end = &m_oRoot;
        for (T2SList<ANTEntityComponent>::Iterator it = m_oRoot.Next(); it != end; it++) {
            if (it->GetClass()->IsA(pClass) == TTRUE)
                return (T *)(ANTEntityComponent *)it;
        }
        return TNULL;
    }

    // ANTEntityManager's entity-list node is this base at 0x1C; returning it
    // from a member avoids a null check on the base conversion.
    T2SList<ANTWorldEntity>::Node *GetEntityNode() { return this; }

    class TUnk7F068444 *m_pUnk20;  // 0x20
    TINT m_iUnk24;                 // 0x24: flags (| 0xA in ACalamitousCollisionEntity)
    T2GenericSList::Node m_oRoot;  // 0x28: the list of components
    // 0x2C: the ASSeqController slot that keeps the entity's state while a
    // scripted sequence runs (ACalamitous's slot 6).
    struct TUnk7F23BF28 *m_pUnk2C;
    // Read as the collision-query argument by AProjectileCrockerToyBlast.
    TINT m_iUnk30;                 // 0x30
    TObject *m_pUnk34;             // 0x34: AProjectilePocketPoofer's search result
    // APropCrockerValve's fn_7F129380 calls Unk7F1FD024 on this effect.
    AIceCube *m_pUnk38;           // 0x38
    TINT m_iUnk3C;                 // 0x3C: the search result's type
    TUINT8 m_aUnk40[0x10];         // 0x40..0x4F
    TVector4 m_vRotation;          // 0x50..0x5F: passed to TUnk7F059C10 with the translation
    TVector4 m_vTranslation;       // 0x60
    TVector4 m_vUnk70;             // 0x70..0x7F: APropShakable reads a spawned entity's position here
    TFLOAT m_fUnk80;               // 0x80: scaled by APickupSolid's fn_7F148100
    // 0x84: flags, a TBitField (Set gives the zero-index lwzx/stwx). Bit 0
    // (path finder: fly?), 1 network, 2 jump (cleared by Vlad, Patrick,
    // Popper, Gorilla, the Doomsday trooper), 4 walk.
    TBitField<32> m_oUnk84;
    TINT m_iUnk88;                 // 0x88: AJellyFish's animation state
    TFLOAT m_fUnk8C;               // 0x8C
    TFLOAT m_fUnk90;               // 0x90
    TUINT m_uiUnk94;               // 0x94: AEntityHash's query stamp
    class AEntityHashRef *m_pHashRefs; // 0x98: the entity's hash links
    TUnk7F074AC0 m_oComponents;   // 0x9C..0xB3: the motor, AI and actor components
    // APropDoorTrigger's slot 43 copies this pooled string and compares it
    // with the door's "PermanentTrigger" property.
    TPString8 m_strUnkB4;          // 0xB4
    // 0xB8: flag bits (bit 6 is set/cleared by AGiantClamSchedule). A signed
    // byte: clearing a bit (`&= ~0x20`) then gives the original's `rlwinm`.
    // Clearing bit 0 with an unsigned mask (`&= ~1u`) gives the original's
    // `rlwinm 24,30`; `&= 0xFE` gives `clrrwi` (AZombieBase, AJellyFish).
    TINT8 m_ucUnkB8;
    // Clears bit 6 (0x40) of m_ucUnkB8. A member: called through a derived
    // pointer, the base adjustment is a separate `addi` (AZombieBase).
    void ClearUnkB8Bit6() TSTRIPPED;
    // Sets the state at 0x88 with its time, the time at 0x8C to 0 and
    // clears bit 0 of m_ucUnkB8. Inline: AZombieBase's slot 25 keeps the
    // state in r4 only through it.
    void SetUnk88(TINT a_iState, TFLOAT a_fTime) TSTRIPPED;
    TUINT8 m_aUnkB9[0x3];           // 0xB9..0xBB
    TUnk7F0247A4 *m_pUnkBCList;     // 0xBC: second effect list
    TUnk7F0247A4 *m_pUnkC0List;     // 0xC0: third effect list
    TINT m_iUnkC4;                  // 0xC4: the fleabot boss compares it with 0x61/0x62
    TUINT8 m_aUnkC8[0x4];           // 0xC8..0xCB
    void *m_pUnkCC;                 // 0xCC: AEnemyBoss clears the pointer; the static mesh keeps a state word here
};

inline void ANTWorldEntity::ClearUnkB8Bit6()
{
    m_ucUnkB8 &= ~0x40;
}

inline void ANTWorldEntity::SetUnk88(TINT a_iState, TFLOAT a_fTime)
{
    m_iUnk88 = a_iState;
    m_fUnk8C = 0.0f;
    m_fUnk90 = a_fTime;
    m_ucUnkB8 &= ~1u;
}

#endif
