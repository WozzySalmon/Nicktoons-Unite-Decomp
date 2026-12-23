// APlayerEntity: the player character base class (ADanny, ATimmy, ABob, ...
// derive from it). Its constructor is fn_7F09B190.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/APlayerEntity.h"
#include "game/AShield.h"
#include "game/ACamera.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/TUnk80195B1C.h"
#include "game/AShieldInvulnerability.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk7F1E5D34.h"
#include "game/TUnk7F0154C0.h"
#include "game/TUnk801956B8.h"
#include "game/AEnemy.h"
#include "game/AEnemyBoss.h"
#include "game/AJellyFishHarvester.h"
#include "game/AWeapon.h"
#include "game/AMotorComponent.h"
#include "game/TUnk7F074AB4.h"
#include "game/APropBomb.h"
#include "game/TUnk80195D14.h"
#include "game/AAbilityPod.h"
#include "game/APlayerInputComponent.h"
#include "game/APlayerBehaviour.h"
#include "game/AGndMotorComponent.h"
#include "game/AAINavigator.h"
#include "game/TUnk7F28FEA4.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "game/TUnk80195718.h"
#include "game/AEntityHash.h"
#include "game/TUnk7F0A8010.h"
#include "game/APropWater.h"
#include "game/APropInteractable.h"
#include "game/APropDoor.h"
#include "game/APropSnapTo.h"
#include "game/APropSwitch.h"
#include "game/APropLever.h"
#include "game/APropGoddard.h"
#include "game/APropTutorial.h"
#include "game/ABikiniBottomRebelEntity.h"
#include "game/AActorTokenMiniGame.h"
#include "game/AFairy.h"
#include "game/TUnk7F0895D8.h"
#include "game/TUnk7F087F70.h"
#include "game/TUnk7F08A78C.h"
#include "game/TUnk7F0899C0.h"
#include "game/TUnk7F08B260.h"
#include "game/TUnk7F21B410.h"
#include "game/TUnk7F14BA28.h"
#include "game/TUnk7F068444.h"
#include "game/TUnk7F076240Elem.h"
#include "game/TUnk80197CFC.h"
#include "game/TUnkRecordArray.h"
#include "game/Unk7F1AA84C.h"
#include "game/ANTEntityManager.h"
#include "game/APickupNickToken.h"
#include "game/APickupSolid.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/TUnk80195960.h"
#include "game/AAIBehaviour.h"
#include "game/AZombieBase.h"
#include "game/TUnk7F1277E8.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk7F08AB2C.h"
#include "game/APickupInvulnerability.h"
#include "game/APropSeesaw.h"
#include "game/TUnk7F1F8870.h"
#include "game/TUnk7F1E6BEC.h"
#include "game/TUnk80195D0C.h"
#include "game/ANickToonsWorldState.h"
#include "game/APlayerSchedule.h"
#include "toshi/TUnk7F28DF4C.h"
#include "game/TUnk80195D1C.h"
#include "game/TUnk80195D48.h"
#include "game/TUnk80195DB8.h"
#include "game/TUnk80195958.h"
#include "game/TUnk7F1F9CB0.h"
#include "game/TUnk7F1EA950.h"
#include "game/APickup2.h"
#include "toshi/PPropertyReader.h"
#include "game/TUnk801958E8.h"
#include "game/AWorldPropAnimated.h"
#include "toshi/T2Allocator.h"
#include "toshi/TPString8Static.h"
#include "game/AConsoleVar.h"
#include "game/TUnk80195AE0.h"
#include "game/ASSeqController.h"
#include "game/APropPlayerTeleport.h"
#include "game/TUnk8019565C.h"

// "SelectArrow" follows TTextureFactory's strings in the original's .rodata,
// read by no code: a string of a function the linker removed (TSTRIPPED,
// include/toshi/Defines.h), most likely an inline of a GUI header the
// original included. This stand-in gives it.
static TSTRIPPED const TCHAR *APlayerEntity_StrippedArrow() { return "SelectArrow"; }

TDEFINE_CLASS_NORUNTIME(APlayerEntity, ANTCharEntity, 0x10000, 1);

static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

// The animation and event names the player looks up (the static table at
// 0x80127410).
TPString8Static s_strAPlayerEntityRestart = "restart";
TPString8Static s_strAPlayerEntityKnockdown = "knockdown";
TPString8Static s_strAPlayerEntityDeathStart = "death_start";
TPString8Static s_strAPlayerEntityDeathIdle = "death_idle";
TPString8Static s_strAPlayerEntityDefendLp = "defend_lp";
TPString8Static s_strAPlayerEntityDefendLeft = "defend_left";
TPString8Static s_strAPlayerEntityDefendRight = "defend_right";
TPString8Static s_strAPlayerEntityPlayerJumpAttackApex = "jumpAttack_Apex";
TPString8Static s_strAPlayerEntityPlayerJumpAttackEnd = "jumpAttack_End";
TPString8Static s_strAPlayerEntityPickupStart = "pickup_start";
TPString8Static s_strAPlayerEntityPickupIdle = "pickup_idle";
TPString8Static s_strAPlayerEntityPickupRun = "pickup_run";
TPString8Static s_strAPlayerEntityPickupEnd = "pickup_end";
TPString8Static s_strAPlayerEntityPickupThrow = "pickup_throw";
TPString8Static s_strAPlayerEntityTouchObject = "touchObject";
TPString8Static s_strAPlayerEntityReleaseObject = "releaseObject";
TPString8Static s_strAPlayerEntitySkid = "skid";
TPString8Static s_strAPlayerEntitySkidTurn = "skidTurn";
TPString8Static s_strAPlayerEntityAllowRotation = "allowRotation";
TPString8Static s_strAPlayerEntityLeverPull = "lever_pull";
TPString8Static s_strAPlayerEntityActivateLever = "activateLever";
TPString8Static s_strAPlayerEntityJumpButtonTest = "JumpButtonTest";
TPString8Static s_strAPlayerEntityShakeCamera = "ShakeCamera";
TPString8Static s_strAPlayerEntityEndJumpAttack = "EndJumpAttack";
// The colour of the "LocationIcon" frame (0xFFC4007F), set by the static initialiser.
static TINT s_iIconColour = MakeColour(0xFF, 0xC4, 0x00, 0x7F);

// The entity-search callbacks that fn_7F0A0CE8 passes to the hash (the
// target finder for each kind of target). Each holds the searching player
// at 4, and answers whether an entity is a valid target. GCC writes their
// inline functions after the static initialiser.
class TUnk7F0A77A4 : public AEntityHashCallback {
public:
    TUnk7F0A77A4(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class TUnk7F0A7864 : public AEntityHashCallback {
public:
    TUnk7F0A7864(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class TUnk7F0A78AC : public AEntityHashCallback {
public:
    TUnk7F0A78AC(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class TUnk7F0A7938 : public AEntityHashCallback {
public:
    TUnk7F0A7938(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class TUnk7F0A7A64 : public AEntityHashCallback {
public:
    TUnk7F0A7A64(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class TUnk7F0A7B3C : public AEntityHashCallback {
public:
    TUnk7F0A7B3C(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class TUnk7F0A7BC0 : public AEntityHashCallback {
public:
    TUnk7F0A7BC0(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class TUnk7F0A7C68 : public AEntityHashCallback {
public:
    TUnk7F0A7C68(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class TUnk7F0A7CCC : public AEntityHashCallback {
public:
    TUnk7F0A7CCC(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer) {}
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity) __asm__("fn_7F0A7CCC");
    APlayerEntity *m_pPlayer; // 0x4
};

extern TINT lbl_80195A04 __asm__("lbl_80195A04");
extern TFLOAT lbl_80195A38 __asm__("lbl_80195A38");
// The original's callers leave the argument of these virtuals in r4; their
// code reads it, so they are written as functions that take it.
void Unk7F0A2DE0Impl(APlayerEntity *a_pPlayer, TINT a_iPlayer) __asm__("fn_7F0A2DE0");

TINT Unk7F09D14CImpl(APlayerEntity *a_pPlayer, TINT a_iOn, TINT a_iRetry) __asm__("fn_7F09D14C");

// The dot product of the x and z parts.
static inline TFLOAT DotXZ(const TVector4 &a_rcA, const TVector4 &a_rcB)
{
    return a_rcA.x * a_rcB.x + a_rcA.z * a_rcB.z;
}

// The state kinds (game/TUnk7F074AC0's free functions), and the debug
// toggle that triples the ribbon effect's size.
TBOOL Unk7F074A60(TINT a_iState);

TBOOL Unk7F074A30(TINT a_iState);

extern TINT lbl_80195A14 __asm__("lbl_80195A14");

// The collision flag constants (ACalamitousCollisionEntity uses them too).
extern const TINT lbl_80197CF8;

extern const TINT lbl_80197CFC;

// How many directions (and how far past both boxes) slot 145 tries when it
// puts a held prop down.
extern TINT lbl_80195A24 __asm__("lbl_80195A24");

extern TFLOAT lbl_80195A28 __asm__("lbl_80195A28");

extern const TFLOAT lbl_801984D0;

// The pooled animation names "run", "walk" and "idle" (game/Unk7F045B60.cpp's
// table), and the slowest a walk or run animation plays.
extern TPString8 lbl_801971EC __asm__("lbl_801971EC");

extern TPString8 lbl_801972C4 __asm__("lbl_801972C4");

extern TPString8 lbl_801970A8 __asm__("lbl_801970A8");

extern TPString8 lbl_80196EC0 __asm__("lbl_80196EC0");

// "chained_struggle" and the particle effect "dust_skid".
extern TPString8 lbl_80196EC4 __asm__("lbl_80196EC4");

extern TPString8 lbl_80196F50 __asm__("lbl_80196F50");

extern TFLOAT lbl_80195A2C __asm__("lbl_80195A2C");

extern TFLOAT lbl_80195A30 __asm__("lbl_80195A30");

// The player's animation a_rcName if it is playing, else TNULL.
static inline TUnk7F02496C *FindPlayingAnimation(APlayerEntity *a_pPlayer, const TPString8 &a_rcName)
{
    return a_pPlayer->m_pAnimD0->m_oUnk18.Unk7F024B3C(a_pPlayer->m_pAnimD0->m_oUnk18.m_llAnimRefs, a_rcName);
}

// The animation's ref in either of the player's animation lists.
static inline TUnk7F02496C *FindAnimation(AAnimatableObject *a_pAnim, const TPString8 &a_rcName)
{
    TUnk7F02496C *pRef = a_pAnim->m_oUnk18.Unk7F024B3C(a_pAnim->m_oUnk18.m_llAnimRefs, a_rcName);
    if (pRef == TNULL) {
        pRef = a_pAnim->m_oUnk18.Unk7F024B3C(a_pAnim->m_oUnk18.m_llOverlayAnimRefs, a_rcName);
    }
    return pRef;
}

// The query record slot 173 fills in: the best target so far (0x8) is
// the result of the finder. m_fUnk0 is the best facing (the motor's facing
// dotted with the direction to it), m_fRadius the best distance.
struct TUnk7F09D4ECQuery {
    TFLOAT m_fUnk0;
    TFLOAT m_fRadius;
    ANTWorldEntity *m_pBest;
    TINT m_iUnkC;
};

TBOOL Unk7F1B6FD8(ANTWorldEntity *a_pOwner, const TVector4 &a_rvPosition, ANTWorldEntity *a_pTarget,
                  TFLOAT a_fRadius) __asm__("fn_7F1B6FD8");

using TMath::AABBVsAABB;

// The game's "PowerupData" (game/Unk7F18ADD0.cpp): the energy floats.
extern TFLOAT *g_pfUnk80195C34 __asm__("lbl_80195C34");

TINT Unk7F0A0CD4() __asm__("fn_7F0A0CD4");

TFLOAT Unk7F312088(TFLOAT a_fValue) __asm__("fn_7F312088");

extern T2GlobalAllocator lbl_80197624;

extern TINT lbl_80195A1C __asm__("lbl_80195A1C");

extern TFLOAT lbl_80195A20 __asm__("lbl_80195A20");

extern const TFLOAT lbl_801984D0;

// The entity-state tests (the original's small functions in ANTCharEntity's
// unit).
TBOOL Unk7F077700Event(TINT a_iEvent) __asm__("fn_7F077700");

TBOOL Unk7F077714Event(TINT a_iEvent) __asm__("fn_7F077714");

TBOOL Unk7F0777D0Event(TINT a_iEvent) __asm__("fn_7F0777D0");


void Unk7F076240(TUnk7F076240Elem *a_pElems, TINT a_iCount, T2DynamicVector<TUnk7F076240Elem *> *a_pVector);

extern "C" void *memset(void *a_pDst, int a_iValue, unsigned int a_uiSize, ...);

extern TFLOAT lbl_80195A34;

// The seesaw whose TObject part is a_pObject (no null check in the original).
static inline APropSeesaw *SeesawOf(TObject *a_pObject)
{
    return (APropSeesaw *)((TUINT8 *)a_pObject - 0x18);
}

// ADanny's TClass (ADanny.h's includes would put the "[ERROR]" header string
// before the unit's "" in .rodata).
extern TClass g_oDannyClass __asm__("_6ADanny.ms_oClass");

// How many nodes, and how far from the leader, fn_7F0A6A28 searches; and the
// largest float (the first path's cost always wins).
extern TINT lbl_80195A3C __asm__("lbl_80195A3C");

extern const TFLOAT lbl_801984EC __asm__("lbl_801984EC");

// The box test of the collision object's mesh list (as in Unk7F062D44.cpp).
TBOOL Unk7F068318(TUnk7F067DE0 *a_pList, const TVector4 &a_rCentre, TVector4 *a_pHalf, TINT a_iType,
                  void *a_pFilter) __asm__("Unk7F068318__12TUnk7F067DE0iiii");

extern TINT lbl_80195A10 __asm__("lbl_80195A10");

extern TQuaternion g_oIdentityQuat __asm__("lbl_8012EEC0");

// The original has these small virtuals after the static initialiser, as
// inline functions (written out with the vtable), so they are defined inline.
// The search callbacks' Unk1 functions follow them for the same reason.

// Slot 94.
inline TINT APlayerEntity::Unk7F0803D4()
{
    return m_iUnk31C != 0;
}

// Slot 97.
inline TINT APlayerEntity::Unk7F08045C()
{
    return m_iUnk3A4;
}

// Slot 104.
inline TBOOL APlayerEntity::Unk7F080464()
{
    return 1;
}

// Slot 105.
inline TBOOL APlayerEntity::Unk7F08046C()
{
    return 1;
}

// Slot 159.
inline void APlayerEntity::Unk7F0A7654()
{
}

// Slot 82.
inline TINT APlayerEntity::Unk7F0803B0()
{
    TINT iResult = 0;
    if (lbl_80195A04 != 0 || m_iUnk22C != 0) {
        iResult = 1;
    }
    return iResult;
}

// Slot 84.
inline TBOOL APlayerEntity::Unk7F07DB8C()
{
    TBOOL bResult = 0;
    if (m_pUnk3AC != TNULL) {
        if (m_pUnk3AC->Unk7F1ED4DC()) {
            bResult = 1;
        }
    }
    return bResult;
}

// Slot 50.
inline TINT APlayerEntity::Unk7F0846AC()
{
    return 1;
}

// Slot 162.
inline void APlayerEntity::Unk7F0A76E4(TINT)
{
}

// Slot 167.
inline void APlayerEntity::Unk7F0A76E8()
{
}

// Slot 168.
inline void APlayerEntity::Unk7F0A76EC(TINT)
{
}

// Slot 170.
inline TINT APlayerEntity::Unk7F0A76F0()
{
    return m_iUnk388;
}

// Slot 171.
inline void APlayerEntity::Unk7F0A76F8()
{
}

// Slot 172.
inline TINT APlayerEntity::Unk7F0A76FC(ANTWorldEntity *a_pOther)
{
    return 0;
}

// Slot 188.
inline void APlayerEntity::Unk7F0A7704()
{
}

// Slot 192.
inline TBOOL APlayerEntity::Unk7F0A7708()
{
    return 0;
}

// Slot 193.
inline void APlayerEntity::Unk7F0A7710(TINT)
{
}

// Slot 194.
inline AWeapon *APlayerEntity::Unk7F0A7714()
{
    return m_pUnk444;
}

// Slot 196.
inline TINT APlayerEntity::Unk7F0A771C()
{
    return 0;
}

// Slot 197.
inline TINT APlayerEntity::Unk7F0A7724(TINT)
{
    return 0;
}

// Slot 198.
inline TINT APlayerEntity::Unk7F0A772C()
{
    return 1;
}











APlayerEntity::APlayerEntity(TINT a_iPlayer, const TPString8 &a_rName)
    : ANTCharEntity(a_rName)
    , m_iUnk2E0(100)
    , m_iUnk2E4(100)
    , m_iUnk2E8(0)
    , m_fUnk2EC(0.0f)
    , m_fUnk2F0(0.01f)
    , m_iUnk2F4(0)
    , m_iUnk2F8(0)
    , m_fUnk2FC(10.0f)
    , m_fUnk300(0.0f)
    , m_iUnk304(0)
    , m_fUnk308(10.0f)
    , m_fUnk30C(0.0f)
    , m_iUnk310(0)
    , m_iUnk314(4)
    , m_pUnk318(a_iPlayer)
    , m_iUnk31C(0)
    , m_pUnk320(TNULL)
    , m_vUnk330(TVector4::VEC_ZERO)
    , m_iUnk340(0)
    , m_iUnk344(0)
    , m_iUnk380(0)
    , m_fUnk384(0.0f)
    , m_iUnk388(0)
    , m_fUnk38C(0.0f)
    , m_iUnk390(1)
    , m_iUnk394(0)
    , m_fUnk398(0.0f)
    , m_iUnk39C(0)
    , m_iUnk3A0(5)
    , m_iUnk3A4(0)
    , m_pUnk3A8(TNULL)
    , m_pUnk3AC(TNULL)
    , m_pUnk3B0(TNULL)
    , m_iUnk3B8(0)
    , m_iUnk3BC(-1)
    , m_iUnk3C8(-1)
    , m_iUnk3CC(-1)
    , m_iUnk3D0(-1)
    , m_iUnk3D4(-1)
    , m_fUnk3D8(0.0f)
    , m_iUnk3DC(1)
    , m_fUnk3E0(0.0f)
    , m_iUnk3E4(-1)
    , m_fUnk3E8(0.0f)
    , m_iUnk400(1)
    , m_iUnk404(0)
    , m_fUnk408(0.0f)
    , m_iUnk40C(0)
    , m_pUnk410(TNULL)
    , m_iUnk430(0)
    , m_pUnk434(TNULL)
    , m_fUnk43C(0.0f)
    , m_iUnk440(0)
    , m_pUnk444(TNULL)
    , m_iUnk448(0)
    , m_pUnk44C(TNULL)
    , m_iUnk454(0)
    , m_pUnk458(TNULL)
    , m_iUnk4DC(0)
    , m_pUnk4E0(TNULL)
    , m_iUnk4E4(0)
    , m_iUnk4EC(0)
    , m_iUnk4F0(0)
    , m_fUnk4F4(0.0f)
    , m_iUnk4F8(2)
    , m_pUnk4FC(TNULL)
    , m_fUnk504(0.0f)
    , m_iUnk508(0)
    , m_fUnk518(0.0f)
    , m_pUnk51C(TNULL)
    , m_fUnk520(0.0f)
    , m_iUnk524(0)
    , m_uiFlags528(0)
    , m_fUnk530(0.0f)
    , m_fUnk534(0.0f)
{
    m_ucUnkB8 |= 0x40;
    Unk7F07F010(0, 1);
    TBOOL bTuning = TUnk7F14BA28::ms_pSingleton != TNULL;
    if (bTuning == 1) {
        m_fUnk2FC = TUnk7F14BA28::ms_pSingleton->Unk7F14BEE8(7);
        m_fUnk308 = TUnk7F14BA28::ms_pSingleton->Unk7F14BEE8(8);
    }
    m_fUnk3C4 = Unk7F0A3E70();
    m_iUnk164 = 1;
    m_pUnk510 = new T2DynamicVector<TUnk7F08861C *>(&lbl_80197624, 4, 1);
    TUnk7F08861C *pComponent;
    pComponent = new TUnk7F0895D8(this);
    pComponent->Unk7F08875C();
    AddComponent(pComponent);
    pComponent = new TUnk7F087F70(this);
    pComponent->Unk7F08875C();
    AddComponent(pComponent);
    pComponent = new TUnk7F08A78C(this);
    pComponent->Unk7F08875C();
    AddComponent(pComponent);
    pComponent = new TUnk7F0899C0(this);
    pComponent->Unk7F08875C();
    AddComponent(pComponent);
    pComponent = new TUnk7F08B260(this);
    pComponent->Unk7F08875C();
    AddComponent(pComponent);
    m_pUnk20->m_iUnk38 = (lbl_80197CF8 & ~0x10) | 0x100;
    m_iUnk24 = TUnk80197CFC::ms_iFlags | 0x108;
    m_pUnk51C = new TUnk7F0A8010(this);
    Unk7F0803DC(0);
}

// The inline callback functions.
inline TBOOL TUnk7F0A77A4::Unk1(ANTWorldEntity *a_pEntity)
{
    if (m_pPlayer == a_pEntity) {
        return 0;
    }
    TClass *pClass = &AAbilityPod::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pClass)) {
        TBOOL bResult = 0;
        AAbilityPod *pPod = static_cast<AAbilityPod *>(a_pEntity);
        if (pPod->Unk7F121038() == 1 || m_pPlayer->m_pUnk318 == pPod->m_iUnk190) {
            bResult = 1;
        }
        return bResult;
    }
    return a_pEntity->Unk7F08469C();
}

inline TBOOL TUnk7F0A7864::Unk1(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (m_pPlayer == a_pEntity) {
        bResult = 0;
    } else {
        bResult = a_pEntity->Unk7F0846AC();
    }
    return bResult;
}

inline TBOOL TUnk7F0A78AC::Unk1(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (m_pPlayer != a_pEntity) {
        TClass *pClass = &APropWater::ms_oClass;
        if (a_pEntity->GetClass()->IsA(pClass)) {
            APropWater *pWater = static_cast<APropWater *>(a_pEntity);
            bResult = 0;
            if (pWater->m_iUnk11C != 0) {
                bResult = pWater->m_iUnk160 == 0;
            }
        } else {
            bResult = 0;
        }
    } else {
        bResult = 0;
    }
    return bResult;
}

inline TBOOL TUnk7F0A7938::Unk1(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (m_pPlayer != a_pEntity) {
        bResult = 0;
        if (a_pEntity->Unk7F08469C() != 0 || a_pEntity->IsA(&APropInteractable::ms_oClass) ||
            a_pEntity->Unk7F0846AC() != 0 || a_pEntity->Unk7F0846BC() != 0 || a_pEntity->Unk7F0846B4() != 0 ||
            a_pEntity->IsA(&APropDoor::ms_oClass)) {
            bResult = 1;
        }
    } else {
        bResult = 0;
    }
    return bResult;
}

inline TBOOL TUnk7F0A7A64::Unk1(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    TClass *pPlayer = &APlayerEntity::ms_oClass;
    if (m_pPlayer->GetClass()->IsA(pPlayer) && m_pPlayer->m_pUnk44C == a_pEntity) {
        return 0;
    }
    if (m_pPlayer != a_pEntity) {
        bResult = 0;
        if (a_pEntity->Unk7F0846BC() != 0) {
            bResult = a_pEntity->Unk7F084688() == 0;
        }
    } else {
        bResult = 0;
    }
    return bResult;
}

inline TBOOL TUnk7F0A7B3C::Unk1(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (m_pPlayer != a_pEntity) {
        bResult = 0;
        if (a_pEntity->Unk7F084694() != 0) {
            bResult = a_pEntity->Unk7F084688() == 0;
        }
    } else {
        bResult = 0;
    }
    return bResult;
}

inline TBOOL TUnk7F0A7BC0::Unk1(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (m_pPlayer != a_pEntity) {
        bResult = 0;
        if (a_pEntity->Unk7F0846BC() != 0 || a_pEntity->Unk7F084694() != 0 || a_pEntity->Unk7F08469C() != 0) {
            bResult = 1;
        }
    } else {
        bResult = 0;
    }
    return bResult;
}

inline TBOOL TUnk7F0A7C68::Unk1(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (a_pEntity == m_pPlayer) {
        bResult = 0;
    } else {
        TClass *pClass = &APropSnapTo::ms_oClass;
        bResult = a_pEntity->GetClass()->IsA(pClass);
    }
    return bResult;
}

// The enemies the player's search ability may pick (kind 7 of the target
// finder): in range, alive and not a boss, or a jellyfish harvester that
// is open.
inline TBOOL TUnk7F0A7CCC::Unk1(ANTWorldEntity *a_pEntity)
{
    TFLOAT fZ = m_pPlayer->m_vTranslation.z - a_pEntity->m_vTranslation.z;
    TFLOAT fX = m_pPlayer->m_vTranslation.x - a_pEntity->m_vTranslation.x;
    TFLOAT fDistance = Unk7F312088(fX * fX + fZ * fZ) - a_pEntity->m_fUnk80;
    if (TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk98 < fDistance || m_pPlayer == a_pEntity) {
        return 0;
    }
    TClass *pEnemy = &AEnemy::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pEnemy)) {
        ANTWorldEntity &rEntity = *a_pEntity;
        AEnemy *pAsEnemy = static_cast<AEnemy *>(&rEntity);
        if (pAsEnemy->Unk7F084688() != 0)
            return 0;
        TClass *pBoss = &AEnemyBoss::ms_oClass;
        if (a_pEntity->GetClass()->IsA(pBoss)) {
            TClass *pHarvester = &AJellyFishHarvester::ms_oClass;
            if (a_pEntity->GetClass()->IsA(pHarvester))
                return !a_pEntity->Unk7F08466C();
        } else {
            if (pAsEnemy->Unk7F0C0840())
                return 1;
            return 0;
        }
    } else {
        return a_pEntity->Unk7F084664();
    }
    return 0;
}


// Slot 35: the player's setup once the level is loaded: an invulnerability
// shield when the level has invulnerability pickups, the snap-to component
// when it has snap-to points, and the "LocationIcon" picture (in the AI
// colour) when the character has a name.
void APlayerEntity::Unk7F084654()
{
    if (ANTEntityManager::ms_pSingleton->Unk7F080938(&APickupInvulnerability::ms_oClass)) {
        m_pUnk3AC = new AShieldInvulnerability(this);
    }
    if (ANTEntityManager::ms_pSingleton->Unk7F080938(&APropSnapTo::ms_oClass)) {
        TUnk7F08AB2C *pComponent = new TUnk7F08AB2C(this);
        pComponent->Unk7F08875C();
        AddComponent(pComponent);
    }
    if (Unk195() != TNULL) {
        m_pUnk4FC = new TUnk7F21B410(this, Unk195());
        m_pUnk4FC->Unk7F21BED8(s_iIconColour);
    }
    ANTWorldEntityAnimated::Unk7F084654();
}

APlayerEntity::~APlayerEntity()
{
    if (m_pUnk4FC)
        delete m_pUnk4FC;
    if (m_pUnk3AC)
        delete m_pUnk3AC;
    if (m_pUnk51C)
        m_pUnk51C->Unk7F0A806C(3);
    if (m_iUnk310) {
        TUnk7F0154C0::ms_pSingleton->RemoveMessageBox((AHudElement *)m_iUnk310);
        if (m_iUnk310)
            delete (AHudElement *)m_iUnk310;
    }
    if (m_pUnk458) {
        TUnk7F0154C0::ms_pSingleton->RemoveMessageBox(m_pUnk458);
        if (m_pUnk458)
            delete m_pUnk458;
    }
    if (m_iUnk440) {
        ((TUnk7F1F8870 *)m_iUnk440)->Unk7F1F9684();
        m_iUnk440 = 0;
    }
    T2DynamicVector<TUnk7F08861C *>::Iterator oIt = m_pUnk510->Begin();
    while (oIt != m_pUnk510->End()) {
        TUnk7F08861C *pComponent = oIt.Value();
        if (pComponent)
            delete pComponent;
        ++oIt;
    }
    m_pUnk510->Clear();
    if (m_pUnk510)
        delete m_pUnk510;
}

void APlayerEntity::AddComponent(TUnk7F08861C *a_pComponent)
{
    m_pUnk510->PushBack(a_pComponent);
}

// Slot 135.
void *APlayerEntity::Unk7F079814()
{
    AGndMotorComponent *pMotor = (AGndMotorComponent *)AGndMotorComponent::ms_oClass.CreateObject();
    pMotor->Unk10(this);
    pMotor->m_pUnk0C = this;
    pMotor->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pMotor);
    m_oComponents.m_pMotor->Unk19(7.0f);
    return FindComponent<AMotorComponent>();
}

// Slot 148: the action button (a_iUnk 1: released, which ends the charge
// started at 0x448). Holding a prop, the player throws it towards the
// nearest target (kind 9) when it is in front, else straight ahead; otherwise
// the player uses the nearest usable thing (slot 164), or with nothing to use
// starts a charge (slot 192) when not possessing.
void APlayerEntity::Unk7F09B9C8(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        if (m_iUnk448 != 0) {
            Unk7F0A7710(1);
            m_iUnk448 = 0;
        }
        return;
    }
    if (Unk7F084688() != 0 || m_iUnk3A4 == 1 || m_iUnk380 == 1 || m_fUnk534 > 0.0f) {
        return;
    }
    if (m_iUnk340 == 1) {
        switch (Unk7F084624()) {
        case 0:
        case 1:
        case 2: {
            TVector4 vDirection;
            ANTWorldEntity *pTarget = Unk7F0A0CE8(9, 1);
            if (pTarget != TNULL) {
                vDirection = pTarget->m_vTranslation - GetTranslation();
                vDirection.NormaliseXZ();
                if (!(DotXZ(vDirection, Unk7F084050()) >= 0.0f)) {
                    vDirection = Unk7F084050();
                }
            } else {
                vDirection = Unk7F084050();
            }
            if (Unk7F0A52D4(&vDirection) == 1) {
                Unk7F084810(9, -1.0f);
            }
            break;
        }
        }
        return;
    }
    if (Unk7F07B170()) {
        return;
    }
    if (TUnk80195D14::ms_pSingleton->Unk7F1C7358() == 1) {
        Unk7F0A2940(this);
        return;
    }
    TINT iUsed = 0;
    ANTWorldEntity *pTarget = Unk7F0A0CE8(0, 0);
    if (pTarget != TNULL) {
        switch (Unk7F084624()) {
        case 0:
        case 1:
        case 2:
        case 15:
        case 16:
            if (m_iUnk380 == 0) {
                iUsed = Unk7F09BDF0(pTarget);
            }
            break;
        }
    }
    if (iUsed != 0) {
        return;
    }
    TBOOL bCharge = Unk7F0A7708();
    if (bCharge == 1 && a_iUnk == 0 && (m_pUnk44C == TNULL || m_iUnk454 == 0)) {
        Unk7F0A7710(0);
        m_iUnk448 = bCharge;
    }
}

// Slot 18.
void APlayerEntity::Unk7F08461C(TINT a_iUnk)
{
    if (Unk7F084688() != 0) {
        if (a_iUnk == 1 && m_pUnk3B4->m_iUnk18 == 0) {
            m_pUnk3B4->Unk7F1E5FF8();
        } else if (a_iUnk == 0 && m_pUnk3B4->m_iUnk18 == 1) {
            m_pUnk3B4->Unk7F1E6144();
        }
    }
    ANTCharEntity::Unk7F08461C(a_iUnk);
}

// Slot 164: the player tries to use a_pTarget (a lever, a door, a pod ...).
// NonMatching: the instructions are the same, but jump2's cross-jumping keeps
// the pod block's `li r3,1` as the one every `return 1` jumps to; the
// original keeps the fairy block's (after its call), so one instruction sits
// elsewhere and the branches between differ. Here the pod's join label is
// gone (the merged m_iUnk40C stores leave `stw; li r3,1`) before its jump is
// tried, and the fairy's `return 1` is merged into it later.
TINT APlayerEntity::Unk7F09BDF0(void *a_pTargetVoid)
{
    ANTWorldEntity *a_pTarget = static_cast<ANTWorldEntity *>(a_pTargetVoid);
    TClass *pSwitch = &APropSwitch::ms_oClass;
    TClass *pLever;
    if (a_pTarget->GetClass()->IsA(pSwitch) || (pLever = &APropLever::ms_oClass, a_pTarget->GetClass()->IsA(pLever))) {
        TVector4 *pTargetPos = &a_pTarget->m_vTranslation;
        if (TVector4::Distance(*pTargetPos, m_vTranslation) > m_fUnk80 + a_pTarget->m_fUnk80) {
            return 0;
        }
        TClass *pLever2 = &APropLever::ms_oClass;
        if (a_pTarget->GetClass()->IsA(pLever2)) {
            TVector4 vDirection = a_pTarget->Unk7F084050();
            vDirection.Normalise();
            TVector4 vPosition = *pTargetPos;
            TVector4 vOffset = vDirection * 0.655f;
            vPosition.Substract(vOffset);
            Unk7F0A4400(&vPosition, &vDirection);
            m_pUnk434 = a_pTarget;
            m_iUnk430 = 1;
        }
        return 1;
    }
    TClass *pGoddard = &APropGoddard::ms_oClass;
    if (a_pTarget->GetClass()->IsA(pGoddard)) {
        a_pTarget->Unk7F084650(static_cast<TObject *>(this), 0x72, TNULL);
        return 1;
    }
    TClass *pTutorial = &APropTutorial::ms_oClass;
    if (a_pTarget->GetClass()->IsA(pTutorial)) {
        a_pTarget->Unk7F084650(static_cast<TObject *>(this), 0x73, TNULL);
        return 1;
    }
    TClass *pRebel = &ABikiniBottomRebelEntity::ms_oClass;
    TClass *pToken;
    if (a_pTarget->GetClass()->IsA(pRebel) || (pToken = &AActorTokenMiniGame::ms_oClass, a_pTarget->GetClass()->IsA(pToken))) {
        a_pTarget->Unk7F084650(static_cast<TObject *>(this), 0x8D, TNULL);
        return 1;
    }
    TClass *pPod = &AAbilityPod::ms_oClass;
    if (a_pTarget->GetClass()->IsA(pPod)) {
        AAbilityPod *pAbilityPod = static_cast<AAbilityPod *>(a_pTarget);
        if (pAbilityPod->Unk7F121038() == 1) {
            a_pTarget->Unk7F084650(static_cast<TObject *>(this), 0x75, TNULL);
            return 1;
        }
        TINT i = 0;
        TVector4 vStep = GetTranslation() - a_pTarget->GetTranslation();
        vStep.NormaliseXZ();
        while (m_iUnk400 == 1 && i < lbl_80195A1C) {
            i++;
            m_vUnk420 = a_pTarget->GetTranslation() + vStep * (a_pTarget->m_fUnk80 + lbl_80195A20);
            TVector4 vFace = a_pTarget->GetTranslation() - m_vUnk420;
            vFace.NormaliseXZ();
            Unk7F0A4400(&m_vUnk420, &vFace);
            vStep.RotateY(lbl_801984D0 / (TFLOAT)lbl_80195A1C);
        }
        if (i == lbl_80195A1C && m_iUnk400 == 1) {
            m_iUnk40C = 0;
            m_pUnk410 = TNULL;
        } else {
            m_iUnk40C = 1;
            m_pUnk410 = static_cast<AAbilityPod *>(a_pTarget);
        }
        return 1;
    }
    if (a_pTarget->Unk7F0846AC() != 0 && a_pTarget->Unk7F084688() != 0) {
        a_pTarget->Unk7F084650(static_cast<TObject *>(this), 0x84, TNULL);
        return 1;
    }
    if (a_pTarget->Unk7F0846A4(this) != 0 && m_pUnk320 == TNULL && m_pUnk44C == TNULL) {
        TVector4 vTargetPos = a_pTarget->m_vTranslation;
        TFLOAT fDistance = TVector4::Distance(vTargetPos, m_vTranslation);
        TFLOAT fHeight = TMath::Abs(vTargetPos.y - GetTranslation().y);
        if (fDistance > m_fUnk80 + a_pTarget->m_fUnk80 || fHeight > 0.3f) {
            return 0;
        }
        TVector4 vDirection = vTargetPos - m_vTranslation;
        vDirection.NormaliseXZ();
        m_oComponents.m_pMotor->Unk25(vDirection);
        m_vUnk330 = *Unk7F084640();
        m_pUnk320 = static_cast<APropBomb *>(a_pTarget);
        if (Unk7F0803B8() == (void *)1) {
            m_pUnk320->Unk84(1);
        }
        m_pUnk320->m_pUnk20->m_iUnk38 = 0;
        Unk7F084810(8, -1.0f);
        Unk7F0A76EC(0);
        m_pUnk320->Unk7F084650(static_cast<TObject *>(this), 0x88, TNULL);
        return 1;
    }
    TClass *pFairy = &AFairy::ms_oClass;
    if (a_pTarget->GetClass()->IsA(pFairy)) {
        TFLOAT fDz = m_vTranslation.z - a_pTarget->m_vTranslation.z;
        TFLOAT fDx = m_vTranslation.x - a_pTarget->m_vTranslation.x;
        if (fDx * fDx + fDz * fDz >= 0.5625f) {
            return 0;
        }
        a_pTarget->Unk7F084650(static_cast<TObject *>(this), 0x8E, TNULL);
        return 1;
    }
    a_pTarget->Unk7F084650(static_cast<TObject *>(this), 0x8E, TNULL);
    return 0;
}

// Slot 163.
// Slot 153: uses the weapon in hand on a_pOther when slot 163 allows it (an
// enemy target is told first, through its slot 155); otherwise the aiming
// stops (slot 176, or just the flag at 0x380).
TBOOL APlayerEntity::Unk7F09C650(TINT a_iUnk, ANTWorldEntity *a_pOther)
{
    if (!Unk7F09C768((TINT)a_pOther)) {
        if (m_iUnk3B8 != 0) {
            Unk7F0A3240();
        } else {
            m_iUnk380 = 0;
        }
        return 0;
    }
    TClass *pEnemyClass;
    if (a_pOther != TNULL && (pEnemyClass = &AEnemy::ms_oClass, a_pOther->GetClass()->IsA(pEnemyClass))) {
        AEnemy &rEnemy = static_cast<AEnemy &>(*a_pOther);
        rEnemy.Unk7F0C0834(this, m_iUnk174);
    }
    Unk7F0A76E4(a_iUnk);
    return 1;
}

// Slot 174.
void APlayerEntity::Unk7F09C758()
{
    m_fUnk384 = 0.0f;
}


TBOOL APlayerEntity::Unk7F09C768(TINT)
{
    if (m_iUnk31C != 1 && m_iUnk3A4 != 1 && m_iUnk430 == 0 && m_iUnk40C == 0) {
        switch (Unk7F084624()) {
        case 0:
        case 1:
        case 2:
        case 15:
        case 16:
            return 1;
        }
    }
    return 0;
}


// Slot 175.
TBOOL APlayerEntity::Unk7F09C7FC()
{
    if (Unk7F0A7714() != TNULL) {
        if (Unk7F0A0C94(Unk7F0A7714()->Unk7F18B524(1, 0)) == 1) {
            return Unk7F0A7714()->Unk7F18B4BC();
        }
    }
    return 0;
}

void APlayerEntity::Unk7F09C8C8()
{
    static_cast<TUnk7F1EA950 *>(m_pUnk4E0)->Unk7F1EB01C();
    if (m_pUnk4E0 != TNULL) {
        if (Unk7F084624() != 0x11) {
            if (Unk7F084624() != 3) {
                Unk7F084810(0x11, -1.0f);
            }
        }
    }
}


// Slot 149: called every frame with 1 while the player is holding the
// action button and with 0 otherwise.
void APlayerEntity::Unk7F09C968(TINT a_iPressed)
{
    const TFLOAT fMinCharge = 0.1f;
    if (m_pUnk44C != TNULL) {
        Unk7F0A63B8(a_iPressed);
        return;
    }
    if (Unk7F084674() != 0) {
        if (a_iPressed == 0) {
            TINT iReady = 0;
            if (m_iUnk52C != 0 && Unk7F07CC04() != 0) {
                iReady = 1;
            }
            if (iReady == 0) {
                return;
            }
            Unk7F07CB10(1.0f);
        }
    }
    if (a_iPressed != 0) {
        if (m_iUnk50C != 0) {
            if (m_iUnk380 == 1) {
                Unk7F0A3240();
            }
            return;
        }
        if (m_iUnk380 != 0) {
            m_iUnk380 = m_iUnk50C;
            if (Unk7F084688() == 0 && m_iUnk390 == 1) {
                Unk7F09D298(m_fUnk384 > 1.2f);
            }
        }
        if (m_iUnk390 == 0) {
            m_iUnk390 = 1;
        }
        m_iUnk3B8 = 0;
        m_fUnk384 = 0.0f;
        return;
    }
    m_iUnk50C = a_iPressed;
    if (m_fUnk38C < fMinCharge || m_iUnk3A4 == 1) {
        m_iUnk50C = 1;
        return;
    }
    TINT iBusy = Unk7F084688();
    if (iBusy != 0) {
        m_iUnk50C = 1;
        return;
    }
    if ((m_oComponents.m_pMotor->Unk15() == 0 && m_oComponents.m_pMotor->Unk14(0.5f, TNULL) == 0)
        || Unk7F084624() == 0x8E) {
        if (Unk7F0A3260() == 1) {
            Unk7F0A3318();
            return;
        }
        if (Unk7F09C7FC() != 0) {
            m_iUnk380 = 1;
            m_fUnk384 = 0.0f;
            return;
        }
        m_iUnk50C = 1;
        return;
    }
    TFLOAT fZero = 0.0f;
    m_fUnk38C = fZero;
    if (m_iUnk340 == 1) {
        TFLOAT fReach = TMath::Max(m_vUnk330.x, m_vUnk330.z);
        TINT iOut;
        TVector4 vHit;
        TVector4 vForward = Unk7F084050();
        vForward.NormaliseXZ();
        TVector4 vBomb = m_pUnk320->Unk7F0847A8();
        vBomb.y = m_pUnk320->Unk7F084640()->y;
        TUnk801958E8 *pWorld = TUnk801958E8::ms_pSingleton;
        if (pWorld->Unk7F063110(
                m_pUnk320->Unk7F0847A8(), *m_pUnk320->Unk7F084640(), vForward, &fReach, &vHit, fZero, &iOut,
                m_pUnk20, TNULL, 0, m_pUnk320->GetUnk24(), 0x27) != TNULL) {
            return;
        }
        if (Unk7F084624() == 8) {
            return;
        }
        TClass *pAnimated = &AWorldPropAnimated::ms_oClass;
        if (m_pUnk320->GetClass()->IsA(pAnimated) != 1) {
            return;
        }
        if (m_pUnk320->Unk85() == 1) {
            Unk7F084810(10, -1.0f);
            return;
        }
        ANTWorldEntity *pFound = Unk7F0A0CE8(9, 1);
        TVector4 vFace;
        if (pFound != TNULL) {
            {
                TVector4 vToFound = pFound->m_vTranslation - GetTranslation();
                vFace = vToFound;
            }
            vFace.NormaliseXZ();
            TVector4 vAhead = Unk7F084050();
            if (!(vFace.x * vAhead.x + vFace.z * vAhead.z >= fZero)) {
                vFace = Unk7F084050();
            }
        } else {
            vFace = Unk7F084050();
        }
        if (Unk7F0A52D4(&vFace) == 1) {
            Unk7F084810(9, -1.0f);
        }
        return;
    }
    if (m_iUnk31C == 1 || Unk7F084624() == 0x84) {
        if (Unk7F09C7FC() != 0) {
            m_fUnk384 = fZero;
            m_iUnk380 = 1;
        } else {
            m_iUnk50C = 1;
        }
    } else {
        if (Unk7F09C7FC() != 0) {
            m_fUnk384 = fZero;
            m_iUnk380 = 1;
        } else {
            Unk7F09D298(0);
            m_iUnk50C = 1;
        }
    }
}

// Slot 147: TTRUE when the player can use the weapon in hand: not aiming
// (0x380), slot 94 off, the motor's slot 15 on, something left to pay with,
// no prop held, not in the slot 42 state unless 0x52C and the base test
// allow it, in a standing or running state, and the invulnerability shield
// not up.
TBOOL APlayerEntity::Unk7F09CFE4()
{
    if (m_iUnk380 == 1 || Unk7F0803D4() == 1 || !m_oComponents.m_pMotor->Unk15() || IsEmpty() == TTRUE ||
        m_iUnk340 == 1) {
        return 0;
    }
    if (Unk7F084674()) {
        TBOOL bAllowed = TFALSE;
        if (m_iUnk52C != 0 && ANTCharEntity::Unk7F07CC04()) {
            bAllowed = TTRUE;
        }
        if (!bAllowed) {
            return 0;
        }
    }
    switch (Unk7F084624()) {
    case 0:
    case 1:
    case 2:
    case 15:
    case 16: {
        TBOOL bResult = TFALSE;
        if (m_pUnk3AC == TNULL || !m_pUnk3AC->Unk7F1ED4DC()) {
            bResult = TTRUE;
        }
        return bResult;
    }
    }
    return 0;
}


// Slot 150.
TINT Unk7F09D14CImpl(APlayerEntity *a_pPlayer, TINT a_iOn, TINT a_iRetry)
{
    if (a_iOn == 1) {
        if (a_pPlayer->m_iUnk3A4 == 0) {
            a_pPlayer->m_iUnk4F0 = 0;
        } else {
            a_pPlayer->Unk7F0A5668(0);
            a_pPlayer->Unk7F084810(2, -1.0f);
            a_pPlayer->m_pUnk3A8->Unk7F1ECBF8();
        }
    } else if (a_pPlayer->Unk7F084624() != 0x92 && a_pPlayer->m_iUnk3A4 == 0) {
        if (a_pPlayer->Unk7F09CFE4() == 0) {
            if (a_iRetry != 0) {
                a_pPlayer->m_iUnk4F0 = 1;
            }
            return 0;
        }
        a_pPlayer->Unk7F084810(0x92, -1.0f);
        a_pPlayer->Unk7F0A5668(1);
        a_pPlayer->m_pUnk3A8->Unk7F1ECAC4();
    }
    return 1;
}


// Slot 165: picks the target for the weapon in hand (when it can pay for
// a_iUnk's shot, else slot 185): the current one at 0x16C if it is still in
// the behaviour's range (slot 25), within 60 degrees of the motor's facing,
// not busy (slot 45) and a target (slot 52 or 47), else a new one (kind 5);
// then slot 153 with it.
void APlayerEntity::Unk7F09D298(TINT a_iUnk)
{
    if (Unk7F0A7714() != TNULL && !Unk7F0A0C94(Unk7F0A7714()->Unk7F18B524(a_iUnk, 0))) {
        Unk7F0A41E4();
        return;
    }
    TFLOAT fMin;
    TFLOAT fMax;
    m_oComponents.m_pBehaviour->Unk7F1B7F64(&fMin, &fMax);
    if (m_pUnk16C != TNULL) {
        TVector4 vDirection = m_pUnk16C->m_vTranslation - GetTranslation();
        TFLOAT fDistance = vDirection.NormaliseXZ();
        TFLOAT fDot = DotXZ(m_oComponents.m_pMotor->Unk24(), vDirection);
        if (fDistance > fMax || fDistance < fMin || fDot < 0.5f || m_pUnk16C->Unk7F084688() != 0 ||
            (m_pUnk16C->Unk7F0846BC() == 0 && m_pUnk16C->Unk7F084694() == 0)) {
            m_pUnk16C = Unk7F0A0CE8(5, 0);
        }
    } else {
        m_pUnk16C = Unk7F0A0CE8(5, 0);
    }
    Unk7F09C650(a_iUnk, m_pUnk16C);
}

// Slot 173: a_pEntity becomes the query's best target when it is closer (and,
// unless it is a slot 51 target or a_iMode is 1, faced more) than the one so
// far. a_iMode 1 also takes ignored entities but needs their boxes to touch;
// a_iFlag 1 needs a clear line to it.
// NonMatching: 7 words off. bIgnored and bAnyFacing swap registers (r24 and
// r25); everything else matches. decomp-permuter only matched it by wrapping
// `bIgnored = TTRUE` in a do-while(0), which makes GCC weight that variable
// higher; no natural form found yet.
void APlayerEntity::Unk7F09D4EC(ANTWorldEntity *a_pEntity, TUnk7F09D4ECQuery *a_pQuery, TINT a_iMode, TINT a_iFlag)
{
    if (Unk7F09D7D0(a_pEntity) == TFALSE && a_iMode != 1)
        return;
    TBOOL bIgnored = TFALSE;
    if ((((AAIBehaviour *)m_pUnk170)->Unk7F1B833C((ANTCharEntity *)a_pEntity) != 0 || a_pEntity->Unk7F084694() ||
         Unk7F0A76FC(a_pEntity) != 0) &&
        !a_pEntity->Unk7F0846A4(this)) {
        bIgnored = TTRUE;
    }
    if (!bIgnored && a_pQuery->m_iUnkC != 0 && a_iMode == 0)
        return;
    if (a_iFlag == 1) {
        TVector4 vPosition = Unk7F082C48();
        if (!Unk7F1B6FD8(this, vPosition, a_pEntity, -1.0f))
            return;
    }
    TVector4 vDirection = a_pEntity->GetTranslation() - GetTranslation();
    TFLOAT fDistance = vDirection.NormaliseMag();
    TFLOAT fDot = m_oComponents.m_pMotor->Unk24().Unk7F299154(vDirection);
    TBOOL bAnyFacing = TFALSE;
    if (a_pEntity->Unk7F0846B4() == 1 || a_iMode == 1) {
        bAnyFacing = TTRUE;
    }
    if (a_iMode == 1) {
        if (fDistance >= a_pQuery->m_fRadius)
            return;
        if (!AABBVsAABB(m_vTranslation, *Unk7F084640(), a_pEntity->m_vTranslation, *a_pEntity->Unk7F084640(), TNULL))
            return;
    } else if (!(fDistance >= m_fUnk80 + a_pEntity->m_fUnk80) && fDistance < a_pQuery->m_fRadius) {
        // Touching and in range: taken whatever the facing.
        a_pQuery->m_fUnk0 = fDot;
        a_pQuery->m_fRadius = fDistance;
        a_pQuery->m_pBest = a_pEntity;
        a_pQuery->m_iUnkC = bIgnored;
        return;
    } else {
        if (!bAnyFacing && fDot <= a_pQuery->m_fUnk0)
            return;
        if (fDistance >= a_pQuery->m_fRadius)
            return;
    }
    a_pQuery->m_fUnk0 = fDot;
    a_pQuery->m_fRadius = fDistance;
    a_pQuery->m_pBest = a_pEntity;
    a_pQuery->m_iUnkC = bIgnored;
}

// Slot 169: TTRUE if the player ignores a_pEntity (its behaviour says so,
// slots 47, 48, 49, 172 or 40, water, snap-to points, zombies, or a slot 50
// entity that is busy).
TBOOL APlayerEntity::Unk7F09D7D0(ANTWorldEntity *a_pEntity)
{
    TBOOL bIgnore = TFALSE;
    TClass *pWater;
    TClass *pSnapTo;
    TClass *pZombie;
    if (static_cast<AAIBehaviour *>(m_pUnk170)->Unk7F1B833C(static_cast<ANTCharEntity *>(a_pEntity)) != 0 ||
        a_pEntity->Unk7F084694() || a_pEntity->Unk7F08469C() || a_pEntity->Unk7F0846A4(this) ||
        Unk7F0A76FC(a_pEntity) != 0 || a_pEntity->Unk7F084664() != 0 ||
        (pWater = &APropWater::ms_oClass, a_pEntity->GetClass()->IsA(pWater)) ||
        (pSnapTo = &APropSnapTo::ms_oClass, a_pEntity->GetClass()->IsA(pSnapTo)) ||
        (pZombie = &AZombieBase::ms_oClass, a_pEntity->GetClass()->IsA(pZombie)) ||
        (a_pEntity->Unk7F0846AC() != 0 && a_pEntity->Unk7F084688() != 0)) {
        bIgnore = TTRUE;
    }
    return bIgnore;
}




// Slot 55.
void APlayerEntity::Unk7F084708()
{
    if (m_iUnk340 == 1) {
        Unk7F09EE98();
    }
    Unk7F086264();
}

// Slot 11: the player's update.
void APlayerEntity::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_pUnk4FC != TNULL) {
        TINT iVisible = 0;
        if (!ASSeqController::ms_pSingleton->Unk7F23AC40() && TUnk80195960::ms_pSingleton->m_iUnk160 != 4)
            iVisible = 1;
        m_pUnk4FC->m_iUnk6C = iVisible;
    }
    m_pUnk51C->Unk7F0A81DC();
    if (!(m_fUnk534 <= 0.0f))
        m_fUnk534 -= a_fDeltaTime;
    Unk7F0A6600(a_fDeltaTime);

    if (Unk7F084688() && Unk7F084624() != 0x83) {
        if (m_iUnk310 != 0)
            ((TUnk7F01D234 *)m_iUnk310)->Unk7F01D4C0();
        TUnk80195958::ms_pSingleton->Unk7F06E690(5);
        TUnk80195958::ms_pSingleton->Unk7F06E780();
        FindComponent<AAISchedule>()->SetUnk10(1);
        FindComponent<AAIBehaviour>()->SetUnk10(1);
        FindComponent<AAINavigator>()->SetUnk10(1);
        Unk7F082720();
        FindComponent<APlayerSchedule>()->Unk7F1C1548(0x75);
    }

    if (Unk7F084688()) {
        if (m_iUnk508 == 0) {
            m_fUnk504 = TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk5C;
            m_iUnk508 = 1;
        } else if (!(m_fUnk504 <= 0.0f)) {
            m_fUnk504 -= a_fDeltaTime;
        } else {
            m_pUnk458->Unk7F01DFF4(0);
            Unk7F0A2758(TNULL);
        }
    }
    if (m_iUnk344 == 1)
        Unk7F09F0B0(0);
    m_fUnk38C += a_fDeltaTime;
    if (m_iUnk294 != 0)
        Unk7F07D8B4(a_fDeltaTime);
    if (m_iUnk2F4 != 0)
        Unk7F0A01F4(a_fDeltaTime);
    if (Unk7F0803D4())
        Unk7F0A76F8();

    if (m_iUnk380 != 0) {
        m_fUnk384 += a_fDeltaTime;
        if (m_iUnk3B8 == 0 && !(m_fUnk384 <= 0.2f)) {
            TINT iResult;
            if (m_iUnk31C == 0 && Unk7F084624() != 0x84 &&
                (iResult = m_oComponents.m_pMotor->Unk14(0.5f, TNULL)) == 1 && !Unk7F074A30(Unk7F084624())) {
                Unk7F0A76E8();
                m_iUnk3B8 = iResult;
            } else {
                m_fUnk384 = 0.0f;
            }
        }
        if (m_iUnk3B8 == 1) {
            m_fUnk3E8 += a_fDeltaTime;
            if (!(m_fUnk384 <= 1.2f))
                Unk7F09EE1C(1);
            if (!(TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnkB4 + 1.2f >= m_fUnk3E8))
                Unk7F09EE1C(0);
        }
    } else {
        Unk7F09EE1C(0);
        m_fUnk3E8 = 0.0f;
    }

    if (m_iUnk3A4 != 0) {
        FindComponent<AGndMotorComponent>()->Unk37(1);
        m_pUnk3A8->Unk7F082B5C(a_fDeltaTime);
        if (IsEmpty() == TTRUE)
            Unk7F09D14C(1, 1);
    } else if (m_iUnk2F4 == 0) {
        if (!(m_iUnk2E4 >= g_pfUnk80195C34[4] * 100.0f)) {
            m_fUnk2EC -= a_fDeltaTime;
            if (m_iUnk500 != 0 && !(m_fUnk2EC >= 0.0f)) {
                m_fUnk2EC = g_pfUnk80195C34[5] * 0.01f + m_fUnk2EC;
                Unk7F0A0190(1);
            } else if (!(m_fUnk2EC >= -g_pfUnk80195C34[3])) {
                m_iUnk500 = 1;
                m_fUnk2EC = 0.0f;
            }
        } else if (m_iUnk500 != 0) {
            m_iUnk500 = 0;
        }
    }

    TBOOL bUnk294 = m_iUnk294 != 0;
    if (!bUnk294 && !Unk7F084688()) {
        if (!(m_iUnk180 >= m_iUnk17C * TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk218)) {
            if (!(m_fUnk3E0 >= TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnkB0)) {
                m_fUnk3E0 += a_fDeltaTime;
            } else {
                m_fUnk3E0 = 0.0f;
                TUnk801956B8::ms_pSingleton->Unk7F02F6F4(m_pUnk318, 2, 2, 3, 0);
            }
            Unk7F0A428C();
        } else {
            m_iUnk3DC = 1;
            m_fUnk3E0 = 0.0f;
        }
    }

    if (m_iUnk3D4 != -1) {
        if (!(m_fUnk3D8 <= 0.0f)) {
            m_fUnk3D8 -= a_fDeltaTime;
        } else {
            ASoundManager *pSound = ASoundManager::ms_pSingleton;
            if (!pSound->Unk7F03E3D0(m_iUnk3C8)) {
                m_iUnk3C8 = pSound->Unk7F03CE84(m_iUnk3D4, m_vTranslation.AsVector3(), -1.0f);
                pSound->Unk7F03CFA8(m_iUnk3C8, 1, Unk7F0A43C8, this);
            }
            m_fUnk3D8 = 0.0f;
            m_iUnk3D4 = -1;
        }
    }
    if (!(m_fUnk300 <= 0.0f)) {
        m_fUnk300 -= a_fDeltaTime;
    } else {
        m_fUnk300 = 0.0f;
        if (Unk7F0A0334(0) == 1 && m_iUnk440 != 0) {
            ((TUnk7F1F8870 *)m_iUnk440)->Unk7F1F9684();
            m_iUnk440 = 0;
        }
    }
    if (!(m_fUnk30C <= 0.0f)) {
        m_fUnk30C -= a_fDeltaTime;
    } else {
        m_fUnk30C = 0.0f;
        if (Unk7F0A0374(0) == 1 && m_iUnk440 != 0) {
            ((TUnk7F1F8870 *)m_iUnk440)->Unk7F1F9684();
            m_iUnk440 = 0;
        }
    }
    if (!(m_fUnk2AC <= 0.0f)) {
        m_fUnk2AC -= a_fDeltaTime;
    } else {
        m_fUnk2AC = 0.0f;
        Unk7F07DB44(0);
    }
    m_pUnk3B0->Unk7F1E6BA4(a_fDeltaTime);
    m_pUnk3B4->Unk7F1E621C(a_fDeltaTime);
    if (m_iUnk400 == 0)
        Unk7F0A46B0(a_fDeltaTime);

    TVector4 vRight = Unk7F083F24().AsBasisVector4(BASISVECTOR_RIGHT);
    ANTCharEntity::Unk7F082B5C(a_fDeltaTime);

    if (Unk7F084624() == 0x85) {
        TVector4 vVelocity;
        FindComponent<AGndMotorComponent>()->Unk17(vVelocity);
        if (m_oComponents.m_pMotor->Unk15() || (m_oComponents.m_pMotor->Unk38() && !(vVelocity.y > 0.2f)))
            Unk7F084810(0x86, -1.0f);
    }

    if (m_iUnk4F0 != 0 && Unk7F084624() != 0x92 && Unk7F09CFE4() == TTRUE) {
        m_iUnk4F0 = 0;
        if (Unk7F080388() == TTRUE) {
            Unk7F084810(0x92, -1.0f);
            Unk7F0A5668(1);
            m_pUnk3A8->Unk7F1ECAC4();
        }
    }

    if (m_iUnk3A4 != 0) {
        TVector4 vForward = Unk7F084050();
        TFLOAT fSide = vForward.x * vRight.x + vForward.z * vRight.z;
        if (!(fSide >= -0.01f)) {
            m_pAnimD0->Unk7F020DF4(s_strAPlayerEntityDefendRight.m_oString);
            m_pAnimD0->Unk7F020DF4(s_strAPlayerEntityDefendLp.m_oString);
            if (!m_pAnimD0->Unk7F020E64(s_strAPlayerEntityDefendLeft.m_oString))
                m_pAnimD0->PlayAnimation(s_strAPlayerEntityDefendLeft.m_oString);
        } else if (!(fSide <= 0.01f)) {
            m_pAnimD0->Unk7F020DF4(s_strAPlayerEntityDefendLeft.m_oString);
            m_pAnimD0->Unk7F020DF4(s_strAPlayerEntityDefendLp.m_oString);
            if (!m_pAnimD0->Unk7F020E64(s_strAPlayerEntityDefendRight.m_oString))
                m_pAnimD0->PlayAnimation(s_strAPlayerEntityDefendRight.m_oString);
        } else {
            m_pAnimD0->Unk7F020DF4(s_strAPlayerEntityDefendRight.m_oString);
            m_pAnimD0->Unk7F020DF4(s_strAPlayerEntityDefendLeft.m_oString);
            if (!m_pAnimD0->Unk7F020E64(s_strAPlayerEntityDefendLp.m_oString))
                m_pAnimD0->PlayAnimation(s_strAPlayerEntityDefendLp.m_oString);
        }
    }

    if (m_iUnk4EC != 0) {
        switch (m_iUnk4F8) {
        case 2:
            ANickToonsWorldState::ms_pSingleton->m_fUnk7C = 0.0f;
            ANickToonsWorldState::ms_pSingleton->SetColourIndex(1);
            ANickToonsWorldState::ms_pSingleton->m_iUnk80 = 2;
            m_iUnk4F8 = 1;
            break;
        case 0:
            ANickToonsWorldState::ms_pSingleton->m_iUnk80 = 1;
            m_iUnk4F8 = 2;
            m_iUnk4EC = 0;
            break;
        case 1:
            if (ANickToonsWorldState::ms_pSingleton->m_iUnk80 == 0) {
                APropPlayerTeleport oTeleport;
                oTeleport.SetRespawnPoint(TUnk80195D14::ms_pSingleton->m_vecUnk2F0);
                oTeleport.Unk7F1326CC();
                TUnk80195D14::ms_pSingleton->Unk7F1C7358();
                m_iUnk4F8 = 0;
            }
            break;
        }
    }

    if (!(m_fUnk3C4 <= 0.0f)) {
        m_fUnk3C4 -= a_fDeltaTime;
    } else {
        if (Unk7F0A3E30() == TTRUE && !ASSeqController::ms_pSingleton->Unk7F23AC40())
            Unk7F0A3F30();
        m_fUnk3C4 = Unk7F0A3E70();
    }
    if (!(m_fUnk168 <= TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk70))
        Unk7F0804B0(1);
    if (m_iUnk40C != 0)
        Unk7F0A4FF4();
    if (m_iUnk430 != 0) {
        if (m_iUnk430 == 1) {
            if (m_iUnk400 == 1) {
                if (m_iUnk404 != 0) {
                    Unk7F084810(6, -1.0f);
                    m_iUnk430 = 0;
                } else {
                    m_iUnk430 = 0;
                    m_pUnk434 = TNULL;
                }
            }
        } else {
            m_iUnk430 = 0;
            m_pUnk434 = TNULL;
        }
    }
    if (!(m_fUnk4F4 <= 0.0f))
        m_fUnk4F4 -= a_fDeltaTime;
    if (Unk7F07DB8C())
        m_pUnk3AC->Unk7F082B5C(a_fDeltaTime);

    for (T2DynamicVector<TUnk7F08861C *>::Iterator oIt = m_pUnk510->Begin(); oIt != m_pUnk510->End(); ++oIt)
        oIt.Value()->Unk7F0887D8();

    if (m_pUnk4E0 != TNULL) {
        m_oComponents.m_pMotor->Unk37(1);
        m_oComponents.m_pMotor->Unk7F0BB160(1);
    } else {
        m_oComponents.m_pMotor->Unk7F0BB160(0);
    }

    if (m_oComponents.GetUnk14()->m_iUnk10 == 0 && Unk7F084624() == 2 && m_iUnk524 == 0 && m_iUnk31C == 0) {
        m_fUnk520 += a_fDeltaTime;
        if (!(m_fUnk520 <= 10.0f)) {
            TINT iCount = Unk7F0A771C();
            if (iCount > 0) {
                TINT iPick = ARandom::ms_pSingleton->m_oRandom.GetInt(iCount);
                m_iUnk524 = Unk7F0A7724(iPick);
            }
            m_fUnk520 = 0.0f;
        }
    } else if (!(m_fUnk520 <= 0.0f)) {
        m_fUnk520 = 0.0f;
    }

    if (!(m_fUnk530 <= 0.0f)) {
        TBOOL bResult = Unk7F0A2B08();
        if (bResult == TTRUE) {
            m_oComponents.m_pMotor->Unk7F0BB150(0);
            m_iUnk4E4 = bResult;
            m_fUnk530 = 0.0f;
        } else {
            m_fUnk530 -= a_fDeltaTime;
        }
    }

    if (TUnk80195C40::ms_pSingleton->Unk7F194FCC(m_pUnk318) != m_iUnk174 && Unk7F0A3BDC() == TTRUE)
        Unk7F0803DC(TUnk80195C40::ms_pSingleton->Unk7F194FCC(m_pUnk318));
    if (ASSeqController::ms_pSingleton->Unk7F23AC40() == TTRUE)
        m_pUnk458->Unk7F01DFF4(0);
}

// Slot 141: the movement animation for the motor state (1 run, 0 walk,
// 2 idle): "chained" while held by a walker's chains, the pickup ones while
// carrying, else the plain ones; walk and run play at the motor's speed
// ratio, at least 0.4.

void APlayerEntity::Unk7F09EE1C(TINT a_iOn)
{
    if (a_iOn == 1) {
        if (m_iUnk3E4 == -1) {
            m_iUnk3E4 = TUnk801956B8::ms_pSingleton->Unk7F02F6F4(m_pUnk318, 2, 2, 4, 1);
        }
    } else if (m_iUnk3E4 != -1) {
        TUnk801956B8::ms_pSingleton->Unk7F02F6A8(m_iUnk3E4);
        m_iUnk3E4 = -1;
    }
}

// Moves the carried bomb to the player's right hand ("ch_r_locator"), no
// higher than the player's own position.
void APlayerEntity::Unk7F09EE98()
{
    TINT iBone = m_pAnimD0->GetModelRef()->Unk7F05C1C0(TString8("ch_r_locator"));
    TMatrix44 oHand;
    m_pAnimD0->GetModelRef()->Unk7F05C25C(iBone, oHand);
    TMatrix44 oMatrix = Unk7F083F24();
    TVector3 vHand = oHand.GetTranslation3();
    oMatrix.GetTranslation3() = vHand;
    if (!(oMatrix.m_f42 <= m_vTranslation.y))
        oMatrix.m_f42 = m_vTranslation.y;
    m_pUnk320->Unk7F083FF4(oMatrix);
}




// Recomputes the box (centre at 0x370, half sizes at 0x360, offset at 0x350)
// that the player's collision object takes while it carries a_pUnk320. The
// box covers the player and the carried object.
void APlayerEntity::Unk7F09F0B0(TINT a_iUnk)
{
    TVector4 vBase = GetTranslation() - TVector4(0.0f, m_vUnk330.y, 0.0f, 1.0f);
    TVector4 vOffset = m_pUnk320->Unk7F0847A8();
    TVector4 vBox = *m_pUnk320->Unk7F084640();
    if (m_pAnimD0->Unk7F020E64(s_strAPlayerEntityPickupEnd.m_oString)) {
        vBox.Add(TVector4(0.1f, 0.1f, 0.1f, 1.0f));
        vOffset = TVector4(0.0f, 0.0f, 0.35f, 1.0f);
        vOffset.z += vBox.z;
        TVector4 vForward = Unk7F084050();
        TMatrix44 oMatrix;
        oMatrix.Unk7F2933F8(vForward, TVector4::VEC_NEGY);
        oMatrix.GetTranslation() = m_vTranslation;
        TMatrix44::TransformVector(vOffset, oMatrix, vOffset);
        vOffset.y -= vBox.y;
    }
    TVector4 vMax;
    TVector4 vMin;
    vMax.y = TMath::Min(vBase.y - m_vUnk330.y, vOffset.y - vBox.y);
    vMin.y = TMath::Max(vBase.y + m_vUnk330.y, vOffset.y + vBox.y);
    vMax.z = TMath::Max(vBase.z + m_vUnk330.z, vOffset.z + vBox.z);
    vMin.z = TMath::Min(vBase.z - m_vUnk330.z, vOffset.z - vBox.z);
    vMax.x = TMath::Max(vBase.x + m_vUnk330.x, vOffset.x + vBox.x);
    vMin.x = TMath::Min(vBase.x - m_vUnk330.x, vOffset.x - vBox.x);
    TVector4 vHalf = (vMax - vMin) / 2.0f;
    TVector4 vCenter = vMin + vHalf;
    vHalf.Abs4();
    vCenter.w = 1.0f;
    vHalf.w = 1.0f;
    if (a_iUnk != 1
        && TUnk801958E8::ms_pSingleton->Unk7F062DA0(vCenter, &vHalf, m_pUnk20, TNULL, 0, m_iUnk24, 0x27) != TNULL) {
        TVector4 vSum = vBase + m_vUnk350;
        m_vUnk370 = vSum;
    } else {
        m_vUnk360 = vHalf;
        m_vUnk370 = vCenter;
        TVector4 vDelta = m_vUnk370 - vBase;
        m_vUnk350 = vDelta;
    }
    Unk7F0827A0();
    m_pUnk20->m_vUnk20 = m_vUnk360;
    m_pUnk20->m_vUnk10 = m_vUnk370;
}

// Slot 28.
TVector4 *APlayerEntity::Unk7F084640()
{
    if (m_iUnk344 == 1) {
        return &m_vUnk360;
    }
    return &m_vUnk70;
}


// Slot 29.
TVector4 APlayerEntity::Unk7F0847A8()
{
    if (m_iUnk344 == 1) {
        return m_vUnk370;
    }
    return ANTWorldEntity::Unk7F0847A8();
}

// Slot 14.
void APlayerEntity::Unk7F084118(const TVector4 &a_rcPosition)
{
    if (m_iUnk344 == 1) {
        TVector4 vOffset = m_vUnk370 - GetTranslation();
        vOffset.y += m_vUnk360.y;
        TVector4 vNew = a_rcPosition - vOffset;
        ANTWorldEntityAnimated::Unk7F084118(vNew);
        Unk7F09F0B0(0);
    } else {
        ANTWorldEntityAnimated::Unk7F084118(a_rcPosition);
    }
}

void APlayerEntity::Unk7F09F8C8()
{
    m_pUnk458 = new TUnk7F01DBCC((TINT)this);
    TUnk7F0154C0::ms_pSingleton->AddMessageBox(m_pUnk458);
    m_pUnk458->Unk7F01DFF4(0);
}

// Slot 6: the player's reset (a_iUnk1 1: a restart). A held prop is put
// down where the player stands (a bomb goes back to the bomb manager, any
// other prop gets its slot 18), else the player picks the prop up again;
// then the collision flags, the model's offset, the HUD, the shield and the
// hand effect are reset before ANTCharEntity's slot 6.
TBOOL APlayerEntity::Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    Unk7F0A3240();
    if (a_iUnk1 == 1) {
        if (m_iUnk340 == 1) {
            m_iUnk340 = 0;
            m_iUnk344 = 0;
            m_pUnk20->m_vUnk20 = m_vUnk330;
            m_pUnk20->m_vUnk10 = m_vTranslation;
            TClass *pBomb = &APropBomb::ms_oClass;
            if (m_pUnk320->GetClass()->IsA(pBomb)) {
                TUnk7F1277E8::ms_pSingleton->Unk7F127998(m_pUnk320);
                m_pUnk320 = TNULL;
            } else {
                m_pUnk320->Unk7F08461C(0);
            }
        } else if (m_pUnk320 != TNULL) {
            m_pUnk320 = TNULL;
            m_pAnimD0->KillAllAnimations();
        }
    } else if (m_pUnk320 != TNULL) {
        m_iUnk340 = 1;
        m_iUnk344 = 1;
        m_pUnk320->Unk7F08461C(1);
        Unk7F0A76EC(0);
    }
    m_iUnk24 = lbl_80197CFC | 0x108;
    m_pAnimD0->GetModelRef()->m_vUnk50 = TVector4::VEC_ZERO;
    Unk7F0A33DC();
    m_iUnk380 = 0;
    if (m_pUnk458 != TNULL) {
        m_pUnk458->Unk7F01DFF4(a_iUnk1 ^ 1);
    }
    if (m_pUnk3A8->Unk7F1ED4DC()) {
        m_pUnk3A8->Unk7F1ECBF8();
    }
    Unk7F07DB44(0);
    if (m_pUnk3B4->m_iUnk18 != 0) {
        m_pUnk3B4->Unk7F1E6144();
    }
    return ANTCharEntity::Unk6(a_iUnk1, a_pUnk2, a_iUnk3);
}

// Slot 145: a_iUnk 1 hands the player to a human (the camera's key 5, the
// player's own icon colour), else to the AI: the HUD element hides, a jump
// attack stops, a possession ends, the AI walk starts, and a held prop is
// put down in the first of lbl_80195A24 directions around the player where
// it fits (else dropped at the player's feet).
void APlayerEntity::Unk7F09FC4C(TINT a_iUnk)
{
    if (m_pUnk3A8 != TNULL) {
        m_pUnk3A8->Unk7F1ECBF8();
    }
    if (m_iUnk3A4 == 1) {
        Unk7F0A5668(0);
    }
    if (a_iUnk == 1) {
        if (TUnk80195958::IsSingletonCreated() == TTRUE) {
            TUnk80195958::ms_pSingleton->Unk7F06E690(5);
            TUnk80195958::ms_pSingleton->Unk7F06E780();
        }
        if ((TINT)Unk7F0803B8() == 1) {
            m_pUnk20->m_iUnk38 = 0x10;
            m_iUnk24 = 0xD0;
        } else {
            m_iUnk24 = lbl_80197CFC | 0x188;
        }
        if (m_pUnk4FC != TNULL) {
            m_pUnk4FC->Unk7F21BED8(TUnk80195D14::ms_pSingleton->Unk7F1C7440(m_iUnk314));
        }
    } else {
        if (m_pUnk4FC != TNULL) {
            m_pUnk4FC->Unk7F21BED8(s_iIconColour);
        }
        if (TUnk80195958::IsSingletonCreated() == TTRUE && m_iUnk310 != 0) {
            ((TUnk7F01D234 *)m_iUnk310)->Unk7F01D4C0();
        }
        m_iUnk24 = lbl_80197CFC | 0x88;
        if ((TINT)Unk7F0803B8() == 1) {
            m_pUnk20->m_iUnk38 = 0x10;
            m_iUnk24 = 0x1D0;
        } else {
            m_iUnk24 = lbl_80197CFC | 0x180;
        }
        if (m_iUnk380 != 0) {
            Unk7F0A3240();
        }
        if (Unk7F084624() == 0x85) {
            m_pAnimD0->Unk7F020DF4(s_strAPlayerEntityPlayerJumpAttackApex.m_oString);
            m_pAnimD0->Unk7F020DF4(s_strAPlayerEntityPlayerJumpAttackEnd.m_oString);
            m_oComponents.m_pMotor->Unk42(1.0f);
        }
        if (m_pUnk318 == 3 && m_iUnk454 == 0) {
            Unk7F0A5E1C();
        }
        if (m_iUnk400 == 0) {
            Unk7F0A4940();
        }
        m_iUnk40C = 0;
        m_iUnk430 = 0;
        if (m_pUnk320 != TNULL) {
            TVector4 vDirection = Unk7F084050();
            TBOOL bPlaced = TFALSE;
            vDirection.NormaliseXZ();
            for (TINT i = 0; i < lbl_80195A24; i++) {
                if (Unk7F0A52D4(&vDirection)) {
                    bPlaced = TTRUE;
                    m_oComponents.m_pMotor->Unk25(vDirection);
                    Unk7F085164(vDirection);
                    Unk7F084810(9, -1.0f);
                    break;
                }
                vDirection.RotateY(lbl_801984D0 / (TFLOAT)lbl_80195A24);
            }
            if (!bPlaced) {
                APropBomb *pProp = m_pUnk320;
                Unk7F0A5498(0);
                Unk7F0A76EC(1);
                TVector4 vPosition = Unk7F0847A8();
                vPosition.y -= Unk7F084640()->y + pProp->Unk7F084640()->y + lbl_80195A28;
                pProp->Unk7F084118(vPosition);
            }
        }
        m_iUnk4F0 = 0;
        m_fUnk530 = 0.0f;
    }
    m_oComponents.m_pMotor->Unk43(1);
    ANTCharEntity::Unk7F07A5C4(a_iUnk);
}

void APlayerEntity::Unk7F0A00C4(TUnkHudPair a_oPos, TUnkHudPair a_oSize, TFLOAT a_f0, TFLOAT a_f1,
                                TFLOAT a_f2, TINT a_i4, TINT a_i5, TINT a_i6)
{
    TUnk7F01D234 *pElement = new TUnk7F01D234((TINT)this, a_oPos, a_oSize, a_f0, a_f1, a_f2, a_i4, a_i5, a_i6);
    m_iUnk310 = (TINT)pElement;
    TUnk7F0154C0::ms_pSingleton->AddMessageBox(pElement);
}

void APlayerEntity::Unk7F0A0190(TINT a_iUnk)
{
    TINT bBusy = 0;
    if (m_iUnk2F8 != 0 || m_iUnk2E8 != 0 || lbl_80195A0C != 0) {
        bBusy = 1;
    }
    if (bBusy != 1 || a_iUnk >= 0) {
        m_iUnk2F4 += a_iUnk;
        if (a_iUnk <= 0 && m_iUnk500 == 1) {
            m_iUnk500 = 0;
        }
    }
}

void APlayerEntity::Unk7F0A01F4(TFLOAT a_fDeltaTime)
{
    TINT bBusy = 0;
    if (m_iUnk2F8 != 0 || m_iUnk2E8 != 0 || lbl_80195A0C != 0) {
        bBusy = 1;
    }
    if (bBusy == 1 && m_iUnk2F4 < 0) {
        m_iUnk2F4 = 0;
        return;
    }
    // Every 0.01 seconds, move one step of the pending amount (0x2F4) into
    // 0x2E4, then keep 0x2E4 within 0..100.
    if (m_fUnk2F0 < 0.0f || !((m_fUnk2F0 -= a_fDeltaTime) >= 0.0f)) {
        m_fUnk2F0 += 0.01f;
        TINT iPending = m_iUnk2F4;
        if (iPending > 0) {
            if (iPending < TUnk8019599C::ms_pSingleton->m_pUnk0C->m_iUnk20) {
                m_iUnk2E4 += iPending;
                m_iUnk2F4 = 0;
            } else {
                m_iUnk2E4 += TUnk8019599C::ms_pSingleton->m_pUnk0C->m_iUnk20;
                m_iUnk2F4 = iPending - TUnk8019599C::ms_pSingleton->m_pUnk0C->m_iUnk20;
            }
        } else if (iPending < 0) {
            if (iPending > -TUnk8019599C::ms_pSingleton->m_pUnk0C->m_iUnk20) {
                m_iUnk2E4 += iPending;
                m_iUnk2F4 = 0;
            } else {
                m_iUnk2E4 -= TUnk8019599C::ms_pSingleton->m_pUnk0C->m_iUnk20;
                m_iUnk2F4 = iPending + TUnk8019599C::ms_pSingleton->m_pUnk0C->m_iUnk20;
            }
        }
    }
    if (m_iUnk2E4 < 0)
        m_iUnk2E4 = 0;
    if (m_iUnk2E4 > 100)
        m_iUnk2E4 = 100;
}

TBOOL APlayerEntity::Unk7F0A0334(TINT a_iOn)
{
    if (a_iOn != 1) {
        m_fUnk300 = 0.0f;
        if (m_iUnk2F8 == 1) {
            m_iUnk2F8 = a_iOn;
            return 1;
        }
    } else {
        m_fUnk300 = m_fUnk2FC;
    }
    m_iUnk2F8 = a_iOn;
    return 0;
}

TBOOL APlayerEntity::Unk7F0A0374(TINT a_iOn)
{
    m_fUnk30C = (a_iOn == 1) ? m_fUnk308 : 0.0f;
    if (m_iUnk304 == 1 && a_iOn == 0) {
        m_iUnk304 = a_iOn;
        return 1;
    }
    m_iUnk304 = a_iOn;
    return 0;
}

// Slot 133: the animation for the state a_iUnk (the pickup ones while a prop
// is held at 0x340); others go to ANTCharEntity's.
void APlayerEntity::Unk7F07C2F0(TINT a_iUnk)
{
    if (m_iUnk340 == 1) {
        switch (a_iUnk) {
        case 2:
            if (!m_pAnimD0->Unk7F020E64(s_strAPlayerEntityPickupIdle.m_oString))
                m_pAnimD0->PlayAnimation(s_strAPlayerEntityPickupIdle.m_oString);
            break;
        case 0:
        case 1:
            if (!m_pAnimD0->Unk7F020E64(s_strAPlayerEntityPickupRun.m_oString))
                m_pAnimD0->PlayAnimation(s_strAPlayerEntityPickupRun.m_oString);
            break;
        case 9:
            m_pAnimD0->Unk7F020DF4(s_strAPlayerEntityPickupRun.m_oString);
            m_pAnimD0->PlayAnimation(s_strAPlayerEntityPickupEnd.m_oString);
            break;
        case 10:
            m_pAnimD0->Unk7F020DF4(s_strAPlayerEntityPickupRun.m_oString);
            m_pAnimD0->PlayAnimation(s_strAPlayerEntityPickupThrow.m_oString);
            break;
        default:
            ANTCharEntity::Unk7F07C2F0(a_iUnk);
            break;
        }
        return;
    }
    switch (a_iUnk) {
    case 0x84:
        m_pAnimD0->Unk7F020DF4(lbl_801972C4);
        m_pAnimD0->Unk7F020DF4(lbl_801971EC);
        break;
    case 0x83:
        if (!m_pAnimD0->Unk7F020E64(s_strAPlayerEntityDeathIdle.m_oString) &&
            !m_pAnimD0->Unk7F020E64(s_strAPlayerEntityDeathStart.m_oString))
            m_pAnimD0->PlayAnimation(s_strAPlayerEntityDeathStart.m_oString);
        break;
    case 8:
        m_pAnimD0->Unk7F020DF4(lbl_801972C4);
        m_pAnimD0->Unk7F020DF4(lbl_801971EC);
        m_pAnimD0->PlayAnimation(s_strAPlayerEntityPickupStart.m_oString);
        break;
    case 0x92:
        if (!m_pAnimD0->Unk7F020E64(s_strAPlayerEntityDefendLp.m_oString))
            m_pAnimD0->PlayAnimation(s_strAPlayerEntityDefendLp.m_oString);
        break;
    case 0x85:
        if (!m_pAnimD0->Unk7F020E64(s_strAPlayerEntityPlayerJumpAttackApex.m_oString))
            m_pAnimD0->PlayAnimation(s_strAPlayerEntityPlayerJumpAttackApex.m_oString);
        break;
    case 0x86:
        if (!m_pAnimD0->Unk7F020E64(s_strAPlayerEntityPlayerJumpAttackEnd.m_oString)) {
            m_pAnimD0->PlayAnimation(s_strAPlayerEntityPlayerJumpAttackEnd.m_oString);
            FindAnimation(m_pAnimD0, s_strAPlayerEntityPlayerJumpAttackEnd.m_oString);
        }
        break;
    case 0xF:
        if (!m_pAnimD0->Unk7F020E64(s_strAPlayerEntitySkid.m_oString)) {
            m_pAnimD0->PlayAnimation(s_strAPlayerEntitySkid.m_oString);
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F50, m_vTranslation, Unk7F084050(), TTRUE);
        }
        break;
    case 0x10:
        if (!m_pAnimD0->Unk7F020E64(s_strAPlayerEntitySkidTurn.m_oString)) {
            m_oComponents.m_pMotor->Unk43(0);
            m_pAnimD0->PlayAnimation(s_strAPlayerEntitySkidTurn.m_oString);
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F50, m_vTranslation, Unk7F084050(), TTRUE);
        }
        break;
    case 6:
        if (!m_pAnimD0->Unk7F020E64(s_strAPlayerEntityLeverPull.m_oString)) {
            Unk7F0A76EC(0);
            m_pAnimD0->PlayAnimation(s_strAPlayerEntityLeverPull.m_oString);
            Unk7F08462C(m_pAnimD0->Unk7F020F98(s_strAPlayerEntityLeverPull.m_oString));
        }
        break;
    case 0x11:
        if (!m_pAnimD0->Unk7F020E64(lbl_80196EC4))
            m_pAnimD0->PlayAnimation(lbl_80196EC4);
        break;
    case 0x12:
        if (!m_pAnimD0->Unk7F020E64(lbl_801970A8))
            m_pAnimD0->PlayAnimation(lbl_801970A8);
        break;
    default:
        ANTCharEntity::Unk7F07C2F0(a_iUnk);
        break;
    }
}

// Slot 25: the player's state change. State 0x85 starts the jump attack
// (0x86 ends it, with the ribbon effect and a rumble), states 15 and 16
// (skids) are refused while a prop is held, and state 9 (throwing) turns
// the player to the nearest target in front.
// NonMatching: 59 words off, all in the state 9 block: the original keeps
// the facing fallback's temporary at 0x28 in r28 (and the state in r27);
// here the two swap. decomp-permuter found nothing that keeps the meaning.
void APlayerEntity::Unk7F084810(TINT a_iState, TFLOAT a_fTime)
{
    if (a_iState != Unk7F084624() && a_iState == 0x83) {
        Unk7F084690();
    }
    if (m_iUnk3A4 != 0) {
        Unk7F09D14C(1, 0);
    }
    if (a_iState == 0x85) {
        const TFLOAT fSpeed = 7.0f;
        m_fUnk228 = 0.25f;
        m_oComponents.m_pMotor->Unk42(fSpeed);
        m_oComponents.m_pMotor->Unk18(TVector4::VEC_ZERO);
        m_oComponents.m_pMotor->Unk39(1);
        m_oComponents.m_pMotor->Unk37(1);
    }
    if (a_iState != 3 && a_iState != 0x81 && a_iState != 0xB) {
        m_oComponents.m_pMotor->Unk7F0BB174(1);
        m_oComponents.m_pMotor->Unk43(1);
    }
    if ((a_iState == 15 || a_iState == 16) && m_iUnk340 == 1) {
        return;
    }
    if (!Unk7F074A60(a_iState) && !Unk7F074A30(a_iState) && a_iState != 2 && Unk7F084674()) {
        TBOOL bAllowed = TFALSE;
        if (m_iUnk52C != 0 && ANTCharEntity::Unk7F07CC04()) {
            bAllowed = TTRUE;
        }
        if (bAllowed) {
            Unk7F07CB10(1.0f);
        }
    }
    if (a_iState == 0x86) {
        m_oComponents.m_pMotor->Unk42(1.0f);
        if (lbl_80195A14 != 0) {
            m_pUnk3B0->Unk7F1E6A38(m_vTranslation, (TINT)Unk7F0803B8(), 3.0f);
        } else {
            m_pUnk3B0->Unk7F1E6A38(m_vTranslation, (TINT)Unk7F0803B8(), 1.0f);
        }
        TUnk801956B8::ms_pSingleton->Unk7F02F6F4(m_pUnk318, 1, 2, 2, 0);
    }
    if (a_iState == 9) {
        m_oComponents.m_pMotor->Unk26();
        ANTWorldEntity *pTarget = Unk7F0A0CE8(9, 1);
        // The second test shares the no-target path; the facing test's
        // temporary lives until the end of the if statement, so the call in
        // the else branch gets a new slot.
        TVector4 vDirection;
        if (pTarget != TNULL) {
            vDirection = pTarget->m_vTranslation - GetTranslation();
            vDirection.NormaliseXZ();
        }
        if (pTarget != TNULL && !(DotXZ(vDirection, Unk7F084050()) <= 0.0f)) {
            Unk7F085164(vDirection);
            m_oComponents.m_pMotor->Unk25(vDirection);
        } else {
            m_oComponents.m_pMotor->Unk25(Unk7F084050());
        }
        m_oComponents.m_pMotor->Unk43(0);
        m_oComponents.m_pMotor->Unk41(1);
    }
    ANTCharEntity::Unk7F084810(a_iState, a_fTime);
}

TBOOL APlayerEntity::Unk7F0A0C94(TINT a_iCost)
{
    TBOOL bResult = 0;
    if (m_iUnk2E8 != 0 || m_iUnk2F8 != 0 || lbl_80195A0C != 0 || m_iUnk2E4 >= a_iCost) {
        bResult = 1;
    }
    return bResult;
}

TINT Unk7F0A0CD4()
{
    lbl_80195A0C ^= 1;
    return 1;
}

// The sorted list of search results (a T2DynamicVector of result pointers).
class TUnk7F0A0CE8Results : public T2DynamicVector<TUnk7F076240Elem *> {
public:
    TUnk7F0A0CE8Results(T2Allocator *a_pAllocator, TINT a_iInitialSize)
        : T2DynamicVector<TUnk7F076240Elem *>(a_pAllocator, a_iInitialSize, 0)
    {
    }
    virtual ~TUnk7F0A0CE8Results() {}
};

// The target finder: kind 0 is the nearest object to use, 6 the nearest
// grabbable one, 3 anything the player can touch, 5 and 10 a pickup (5
// prefers the one the player faces), 1 a switch, 7 an enemy, 8 water, 9
// a snap point. a_iMode goes on to slot 173, which scores each candidate.
ANTWorldEntity *APlayerEntity::Unk7F0A0CE8(TINT a_iKind, TINT a_iMode)
{
    TFLOAT fRadius = 2.0f;
    TINT iFlag = 0;
    if (Unk7F084674() != 0) {
        TINT iReady = 0;
        if (m_iUnk52C != 0 && Unk7F07CC04() != 0) {
            iReady = 1;
        }
        if (iReady != 0) {
            Unk7F07CB10(1.0f);
        }
    }
    TUINT32 uiCount = 0;
    AEntityHashResult *pFound = TNULL;
    if (a_iKind == 0) {
        TUnk7F0A77A4 oCallback(this);
        pFound = AEntityHash::ms_pSingleton->Unk7F075B94(&m_vTranslation, &uiCount, fRadius, &oCallback, 0, 0x1F4, 0);
    }
    if (a_iKind == 6) {
        TUnk7F0A7864 oCallback(this);
        pFound = AEntityHash::ms_pSingleton->Unk7F075B94(&m_vTranslation, &uiCount, fRadius, &oCallback, 0, 0x1F4, 0);
    }
    if (a_iKind == 3) {
        TUnk7F0A7938 oCallback(this);
        pFound = AEntityHash::ms_pSingleton->Unk7F075B94(&m_vTranslation, &uiCount, fRadius, &oCallback, 0, 0x1F4, 0);
    }
    if (a_iKind == 5) {
        TVector4 *pPosition = &m_vTranslation;
        TUINT32 *puiCount = &uiCount;
        TFLOAT fUnused = 0.0f;
        TFLOAT fReach = 0.0f;
        m_oComponents.m_pBehaviour->Unk7F1B7F64(&fUnused, &fReach);
        fRadius = fReach;
        TUnk7F0A7A64 oFirst(this);
        pFound = AEntityHash::ms_pSingleton->Unk7F075B94(&m_vTranslation, &uiCount, fRadius, &oFirst, 0, 0x1F4, 0);
        if (uiCount != 0) {
            TUnk7F09D4ECQuery oQuery;
            memset(&oQuery, 0, 0x10);
            TUINT32 i = 0;
            oQuery.m_fUnk0 = 0.5f;
            oQuery.m_fRadius = fRadius;
            for (; i < uiCount; i++) {
                Unk7F09D4EC(pFound[i].m_pEntity, &oQuery, a_iMode, 0);
            }
            if (oQuery.m_pBest != TNULL) {
                return oQuery.m_pBest;
            }
        }
        if (m_iUnk174 == 0 && m_pUnk318 == 1) {
            fRadius = TUnk8019599C::ms_pSingleton->m_pUnk48->m_fUnk0C;
        }
        TUnk7F0A7B3C oSecond(this);
        pFound = AEntityHash::ms_pSingleton->Unk7F075B94(pPosition, puiCount, fRadius, &oSecond, 0, 0x1F4, 0);
    }
    if (a_iKind == 10) {
        TUINT32 *puiCount = &uiCount;
        TFLOAT fUnused = 0.0f;
        TFLOAT fReach = 0.0f;
        m_oComponents.m_pBehaviour->Unk7F1B7F64(&fUnused, &fReach);
        fRadius = fReach;
        TUnk7F0A7B3C oFirst(this);
        pFound = AEntityHash::ms_pSingleton->Unk7F075B94(&m_vTranslation, &uiCount, fRadius, &oFirst, 0, 0x1F4, 0);
        if (uiCount != 0) {
            TUnk7F09D4ECQuery oQuery;
            memset(&oQuery, 0, 0x10);
            TUINT32 i = 0;
            oQuery.m_fUnk0 = 0.5f;
            oQuery.m_fRadius = fRadius;
            for (; i < uiCount; i++) {
                Unk7F09D4EC(pFound[i].m_pEntity, &oQuery, a_iMode, 0);
            }
            if (oQuery.m_pBest != TNULL) {
                return oQuery.m_pBest;
            }
        }
        TUnk7F0A7A64 oSecond(this);
        pFound = AEntityHash::ms_pSingleton->Unk7F075B94(&m_vTranslation, puiCount, fRadius, &oSecond, 0, 0x1F4, 0);
    }
    if (a_iKind == 1) {
        TUnk7F0A7BC0 oCallback(this);
        TFLOAT fUnused = 0.0f;
        TFLOAT fReach = 0.0f;
        m_oComponents.m_pBehaviour->Unk7F1B7F64(&fUnused, &fReach);
        fRadius = fReach;
        pFound = AEntityHash::ms_pSingleton->Unk7F075B94(&m_vTranslation, &uiCount, fRadius, &oCallback, 0, 0x1F4, 0);
    }
    if (a_iKind == 7) {
        TUnk7F0A7CCC oCallback(this);
        TUnk8019599CEntry *pTuning = TUnk8019599C::ms_pSingleton->m_pUnk08;
        iFlag = 1;
        fRadius = pTuning->m_fUnk98 + pTuning->m_fUnk9C;
        pFound = AEntityHash::ms_pSingleton->Unk7F075B94(&m_vTranslation, &uiCount, fRadius, &oCallback, 0, 0x1F4, 0);
    }
    if (a_iKind == 8) {
        TUnk7F0A78AC oCallback(this);
        pFound = AEntityHash::ms_pSingleton->Unk7F075B94(&m_vTranslation, &uiCount, fRadius, &oCallback, 0, 0x1F4, 0);
    }
    if (a_iKind == 9) {
        TUnk7F0A7C68 oCallback(this);
        fRadius = 20.0f;
        pFound = AEntityHash::ms_pSingleton->Unk7F075B94(&m_vTranslation, &uiCount, fRadius, &oCallback, 0, 0x1F4, 0);
    }
    if (uiCount == 0) {
        return TNULL;
    }
    TUnk7F09D4ECQuery oQuery;
    memset(&oQuery, 0, 0x10);
    oQuery.m_fUnk0 = 0.5f;
    oQuery.m_fRadius = fRadius;
    if (uiCount > 1) {
        TUnk7F0A0CE8Results oResults(&lbl_80197624, uiCount);
        Unk7F076240((TUnk7F076240Elem *)pFound, uiCount, &oResults);
        for (TINT i = 0; i < oResults.Size(); i++)
            Unk7F09D4EC((ANTWorldEntity *)oResults.At(i)->m_pUnk0, &oQuery, a_iMode, iFlag);
    } else {
        Unk7F09D4EC(pFound[0].m_pEntity, &oQuery, a_iMode, iFlag);
    }
    return oQuery.m_pBest;
}

// Slot 33: an entity (a pickup, an enemy...) tells the player what it did
// to it. a_pUnk is the other entity's TObject part.
void APlayerEntity::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_oComponents.m_pUnk14->m_iUnk10 == 1) {
        return;
    }
    TObject &rObject = *static_cast<TObject *>(a_pUnk);
    switch (a_iUnk) {
    case 4:
    case 0x6F:
        return;
    case 0x68:
        if (m_iUnk340 == 1) {
            APropBomb *pBomb = m_pUnk320;
            Unk7F0A5498(0);
            Unk7F0A76EC(1);
            pBomb->Unk7F084650(a_pUnk, 0x68, a_pOut);
            Unk7F07C2F0(2);
        }
        break;
    case 5:
        Unk7F0A6F44(1);
        return;
    case 0x65:
        Unk7F0A6F44(0);
        return;
    case 0x84:
        Unk7F0A2758(&static_cast<ANTWorldEntity &>(rObject));
        break;
    case 0x79: {
        APickup2 *pPickup = static_cast<APickup2 *>(&static_cast<ANTWorldEntity &>(rObject));
        Unk7F07DA44(pPickup->Unk73());
        for (TINT i = 0; i <= 3; i++) {
            if (i != m_pUnk318) {
                APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
                if (pPlayer->Unk7F084688() == 0) {
                    pPlayer->Unk7F07DA44(5);
                }
            }
        }
        TUnk7F1F9CB0::ms_pSingleton->Unk7F1F9D14(4, this);
        break;
    }
    case 0x77: {
        APickup2 *pPickup = static_cast<APickup2 *>(&static_cast<ANTWorldEntity &>(rObject));
        Unk7F07DA44(pPickup->Unk73());
        for (TINT i = 0; i <= 3; i++) {
            if (i != m_pUnk318) {
                APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
                if (pPlayer->Unk7F084688() == 0) {
                    pPlayer->Unk7F07DA44(0x19);
                }
            }
        }
        TUnk7F1F9CB0::ms_pSingleton->Unk7F1F9D14(0xA, this);
        break;
    }
    case 0x7A: {
        APickup2 *pPickup = static_cast<APickup2 *>(&static_cast<ANTWorldEntity &>(rObject));
        Unk7F0A0190(pPickup->Unk73());
        for (TINT i = 0; i <= 3; i++) {
            if (i != m_pUnk318) {
                TUnk80195D14::ms_pSingleton->GetPlayer(i)->Unk7F0A0190(5);
            }
        }
        TUnk7F1F9CB0::ms_pSingleton->Unk7F1F9D14(6, this);
        break;
    }
    case 0x78: {
        APickup2 *pPickup = static_cast<APickup2 *>(&static_cast<ANTWorldEntity &>(rObject));
        Unk7F0A0190(pPickup->Unk73());
        for (TINT i = 0; i <= 3; i++) {
            if (i != m_pUnk318) {
                TUnk80195D14::ms_pSingleton->GetPlayer(i)->Unk7F0A0190(0x19);
            }
        }
        TUnk7F1F9CB0::ms_pSingleton->Unk7F1F9D14(0xB, this);
        break;
    }
    case 0x7C:
    case 0x7D:
    case 0x7E: {
        APickup2 *pPickup = static_cast<APickup2 *>(&static_cast<ANTWorldEntity &>(rObject));
        TUnk80195D1C *pCounters = TUnk80195D1C::ms_pSingleton;
        TUnk7F0124B0 *pText = &m_oUnk45C;
        TINT iPlayer = m_iUnk314;
        pCounters->Unk7F1C7740(iPlayer, pPickup->Unk73());
        {
            PPropertyValue oValue(TUnk80195D1C::ms_pSingleton->Unk7F1C77F8(m_iUnk314));
            pText->Unk7F0124B0(0x40, 0x5D, oValue);
        }
        m_pUnk458->Unk7F01E2D4(pText->m_wszText);
        m_pUnk458->Unk7F01E788();
        break;
    }
    case 0x82: {
        APickup2 *pPickup = static_cast<APickup2 *>(&static_cast<ANTWorldEntity &>(rObject));
        TUnk80195D0C *pLives = TUnk80195D0C::ms_pSingleton;
        pLives->Unk7F1C549C(pPickup->Unk73());
        TUnk7F1FE5D0 *pEffect;
        {
            TUnk80195DB8 *pEffects = TUnk80195DB8::ms_pSingleton;
            TVector4 vPosition = Unk7F0847A8();
            TString8 strEmpty("");
            TString8 strEffect("fx_lifepickupeffect");
            TVector4 vColour(0.52f, 0.96f, 0.0f, 1.0f);
            pEffect = pEffects->Unk7F1FF90C(vPosition, *(const TPString8 *)TNULL, *(const TPString8 *)TNULL,
                                            strEmpty, strEffect, -1, vColour, 0, 0.6f);
        }
        if (pEffect != TNULL) {
            pEffect->Unk7F1FF110(this);
        }
        break;
    }
    case 0x80:
        Unk7F07DB44(1);
        TUnk7F1F9CB0::ms_pSingleton->Unk7F1F9D14(8, this);
        if (m_iUnk440 != 0) {
            ((TUnk7F1F8870 *)m_iUnk440)->Unk7F1F9684();
            m_iUnk440 = 0;
        }
        m_iUnk440 = (TINT)TUnk7F1F9CB0::ms_pSingleton->Unk7F1F9D14(3, this);
        TUnk80195D48::ms_pSingleton->Unk7F1D9898(this, 3, 0);
        break;
    case 0x7F:
        Unk7F0A0334(1);
        Unk7F0A0190(0x64);
        TUnk7F1F9CB0::ms_pSingleton->Unk7F1F9D14(9, this);
        if (m_iUnk440 != 0) {
            ((TUnk7F1F8870 *)m_iUnk440)->Unk7F1F9684();
            m_iUnk440 = 0;
        }
        m_iUnk440 = (TINT)TUnk7F1F9CB0::ms_pSingleton->Unk7F1F9D14(2, this);
        TUnk80195D48::ms_pSingleton->Unk7F1D9898(this, 3, 0);
        break;
    case 0x81:
        Unk7F0A0374(1);
        TUnk7F1F9CB0::ms_pSingleton->Unk7F1F9D14(7, this);
        if (m_iUnk440 != 0) {
            ((TUnk7F1F8870 *)m_iUnk440)->Unk7F1F9684();
            m_iUnk440 = 0;
        }
        m_iUnk440 = (TINT)TUnk7F1F9CB0::ms_pSingleton->Unk7F1F9D14(1, this);
        TUnk80195D48::ms_pSingleton->Unk7F1D9898(this, 3, 0);
        break;
    case 0x5D:
        if (m_iUnk340 == 0 || m_pUnk320 != TNULL) {
            Unk7F0A6334();
        }
        break;
    }
    if (Unk7F0777D0Event(a_iUnk) != 0) {
        TUnk80195958::ms_pSingleton->Unk7F06E690(5);
        TUnk80195958::ms_pSingleton->Unk7F06E780();
    }
    if (Unk7F077700Event(a_iUnk) != 0) {
        if (m_pUnk4E0 != TNULL) {
            TUnk7F1EA950 *pWalker = static_cast<TUnk7F1EA950 *>(m_pUnk4E0);
            TBOOL bActive = pWalker->m_iUnkF4 != 0;
            if (bActive) {
                pWalker->Unk7F1EAA00();
            }
            Unk7F0A26D0(0);
        }
    }
    if (m_iUnk40C == 0 && m_iUnk430 == 0) {
        if (Unk7F084624() != 6
            && (m_iUnk22C == 0 || Unk7F07DB8C() == 0
                || (Unk7F077700Event(a_iUnk) == 0 && Unk7F077714Event(a_iUnk) == 0))) {
            ANTCharEntity::Unk7F084650(a_pUnk, a_iUnk, a_pOut);
        }
    }
}

// Slot 138: the player's animation breakpoints.
void APlayerEntity::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;

    if (pFrame->GetClass() == pClass) {
        if (pFrame->m_strName == s_strAPlayerEntityTouchObject.m_oString) {
            if (m_pUnk320 != TNULL) {
                m_iUnk340 = 1;
                Unk7F09EE98();
            }
        } else if (pFrame->m_strName == s_strAPlayerEntityReleaseObject.m_oString) {
            if (m_iUnk340 == 1)
                Unk7F0A5498(m_pAnimD0->Unk7F020E64(s_strAPlayerEntityPickupThrow.m_oString));
        } else if (pFrame->m_strName == s_strAPlayerEntityAllowRotation.m_oString) {
            m_oComponents.m_pMotor->Unk43(1);
        } else if (pFrame->m_strName == s_strAPlayerEntityEndJumpAttack.m_oString) {
            m_oComponents.m_pMotor->Unk37(0);
            m_fUnk228 = 0.0f;
            m_oComponents.m_pMotor->Unk39(0);
            Unk7F084810(2, -1.0f);
        } else if (pFrame->m_strName == s_strAPlayerEntityActivateLever.m_oString) {
            m_pUnk434->Unk7F084650(static_cast<TObject *>(this), 0x71, TNULL);
            m_pUnk434 = TNULL;
        } else if (pFrame->m_strName == s_strAPlayerEntityJumpButtonTest.m_oString) {
        } else if (pFrame->m_strName == s_strAPlayerEntityShakeCamera.m_oString) {
            TUnk80195960::ms_pSingleton->Unk7F071F60(2, 0.1f, 0.4f);
        }
    }
}

void APlayerEntity::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    TUnk7F074AB4 *pMotor = m_oComponents.m_pMotor;
    switch (Unk7F084624()) {
    case 1: {
        TUnk7F02496C *pAnim;
        if (m_pUnk4E0 != TNULL) {
            pAnim = FindPlayingAnimation(this, lbl_80196EC0);
            if (pAnim == TNULL)
                pAnim = m_pAnimD0->PlayAnimation(lbl_80196EC0);
        } else if (m_iUnk340 == 1) {
            pAnim = FindPlayingAnimation(this, s_strAPlayerEntityPickupRun.m_oString);
            if (pAnim == TNULL)
                pAnim = m_pAnimD0->PlayAnimation(s_strAPlayerEntityPickupRun.m_oString);
        } else {
            pAnim = FindPlayingAnimation(this, lbl_801971EC);
            if (pAnim == TNULL)
                pAnim = m_pAnimD0->PlayAnimation(lbl_801971EC);
        }
        if (pAnim != TNULL) {
            TFLOAT fRatio = pMotor->Unk11() / pMotor->Unk12();
            pAnim->Unk7F0246C8(TMath::Max(fRatio, lbl_80195A2C));
        }
        break;
    }
    case 0: {
        TUnk7F02496C *pAnim;
        if (m_pUnk4E0 != TNULL) {
            pAnim = FindPlayingAnimation(this, lbl_80196EC0);
            if (pAnim == TNULL)
                pAnim = m_pAnimD0->PlayAnimation(lbl_80196EC0);
        } else if (m_iUnk340 == 1) {
            pAnim = FindPlayingAnimation(this, s_strAPlayerEntityPickupRun.m_oString);
            if (pAnim == TNULL)
                pAnim = m_pAnimD0->PlayAnimation(s_strAPlayerEntityPickupRun.m_oString);
        } else {
            pAnim = FindPlayingAnimation(this, lbl_801972C4);
            if (pAnim == TNULL)
                pAnim = m_pAnimD0->PlayAnimation(lbl_801972C4);
        }
        if (pAnim != TNULL) {
            TFLOAT fRatio = pMotor->Unk11() / pMotor->Unk12();
            pAnim->Unk7F0246C8(TMath::Max(fRatio, lbl_80195A30));
        }
        break;
    }
    case 2:
        if (m_pUnk4E0 != TNULL) {
            if (!m_pAnimD0->Unk7F020E64(lbl_80196EC0)) {
                m_pAnimD0->PlayAnimation(lbl_80196EC0);
            }
        } else if (m_iUnk340 == 1) {
            if (!m_pAnimD0->Unk7F020E64(s_strAPlayerEntityPickupIdle.m_oString)) {
                m_pAnimD0->PlayAnimation(s_strAPlayerEntityPickupIdle.m_oString);
            }
        } else if (m_pAnimD0->m_oUnk18.Unk7F024BC8() == TNULL) {
            m_pAnimD0->PlayAnimation(lbl_801970A8);
        }
        break;
    }
}

// Slot 140: the player's animation ends. a_pBreakpoint is the animated
// object (AJimmy reads it the same way). A knockdown gets up, a death start
// idles and ends the game or the life, the jump attack and pickups finish,
// skids stop, and a lever pull lets the lever go; other names go to
// ANTCharEntity's.
void APlayerEntity::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pEntry = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    AAnimatableObject *pAnim = (AAnimatableObject *)a_pBreakpoint;
    TBOOL bHandled = TFALSE;

    if (pEntry->m_strName == s_strAPlayerEntityKnockdown.m_oString) {
        bHandled = TTRUE;
        pAnim->PlayAnimation(s_strAPlayerEntityRestart.m_oString);
        m_oComponents.m_pMotor->Unk26();
    } else if (pEntry->m_strName == s_strAPlayerEntityDeathStart.m_oString) {
        pAnim->PlayAnimation(s_strAPlayerEntityDeathIdle.m_oString);
        if (TUnk80195D14::ms_pSingleton->Unk7F1C6B18()) {
            ANickToonsWorldState *pWorld = (ANickToonsWorldState *)TUnk80195958::ms_pSingleton;
            pWorld->m_iUnk124 = m_pUnk318;
            pWorld->Unk7F06E48C((TInputDevice *)TUnk80195D14::ms_pSingleton->m_aiControllers[m_pUnk318]);
        } else if (TUnk80195D0C::ms_pSingleton->Unk7F1C5550() == 1) {
            ANickToonsWorldState *pWorld = (ANickToonsWorldState *)TUnk80195958::ms_pSingleton;
            pWorld->m_iUnk124 = m_pUnk318;
            pWorld->Unk7F06E5E4((TInputDevice *)TUnk80195D14::ms_pSingleton->m_aiControllers[m_pUnk318]);
        }
        bHandled = TTRUE;
    } else if (pEntry->m_strName == s_strAPlayerEntityPlayerJumpAttackEnd.m_oString) {
        m_oComponents.m_pMotor->Unk37(0);
        m_fUnk228 = 0.0f;
        m_oComponents.m_pMotor->Unk39(0);
        if (Unk7F084624() == 0x86) {
            Unk7F084810(2, -1.0f);
        }
        bHandled = TTRUE;
    } else if (pEntry->m_strName == s_strAPlayerEntityPickupStart.m_oString) {
        if (m_pUnk320 != TNULL) {
            m_iUnk340 = 1;
            m_iUnk344 = 1;
            Unk7F09F0B0(1);
        } else {
            m_iUnk340 = 0;
            Unk7F0A76EC(1);
        }
        Unk7F084810(2, -1.0f);
        bHandled = TTRUE;
        m_oComponents.m_pMotor->Unk37(0);
    } else if (pEntry->m_strName == s_strAPlayerEntityPickupThrow.m_oString ||
               pEntry->m_strName == s_strAPlayerEntityPickupEnd.m_oString) {
        Unk7F084810(2, -1.0f);
        Unk7F0A76EC(1);
        if (m_iUnk340 == 1) {
            Unk7F0A5498(pEntry->m_strName == s_strAPlayerEntityPickupThrow.m_oString);
        }
        bHandled = TTRUE;
        m_oComponents.m_pMotor->Unk43(1);
        m_oComponents.m_pMotor->Unk41(0);
    } else if (pEntry->m_strName == s_strAPlayerEntitySkid.m_oString) {
        if (Unk7F084624() == 0xF) {
            m_oComponents.m_pMotor->Unk26();
            Unk7F084810(2, -1.0f);
        }
        bHandled = TTRUE;
    } else if (pEntry->m_strName == s_strAPlayerEntitySkidTurn.m_oString) {
        m_oComponents.m_pMotor->Unk43(1);
        if (Unk7F084624() == 0x10) {
            Unk7F084810(1, -1.0f);
        }
        bHandled = TTRUE;
    } else if (pEntry->m_strName == s_strAPlayerEntityLeverPull.m_oString) {
        m_oComponents.m_pMotor->Unk43(1);
        Unk7F0A76EC(1);
        m_pUnk434 = TNULL;
        bHandled = TTRUE;
    } else if (pEntry->m_strName == lbl_80196EC4) {
        Unk7F084810(2, -1.0f);
    }

    if (!bHandled) {
        ANTCharEntity::Unk7F07BB8C(a_pBreakpoint, a_pEntry);
    }
}

// Slot 68: stops the player's motor and drops the carried prop.
void APlayerEntity::Unk7F084798(TINT, TINT, TINT)
{
    m_fUnk228 = 0.0f;
    m_oComponents.m_pMotor->Unk42(1.0f);
    m_oComponents.m_pMotor->Unk37(0);
    m_oComponents.m_pMotor->Unk39(0);
    m_oComponents.m_pMotor->Unk41(0);
    Unk7F0A3240();
    if (m_pUnk320 != TNULL && m_iUnk340 == 0) {
        TBOOL bPickup = m_pAnimD0->Unk7F020E64(s_strAPlayerEntityPickupStart.m_oString);
        if (!bPickup) {
            m_pUnk320->Unk87();
            m_pUnk320->Unk84(0);
            m_pUnk320->m_pUnk20->m_iUnk38 = TUnk80197CFC::ms_iFlags;
            m_pUnk320 = TNULL;
            Unk7F0A76EC(1);
        }
    }
}

// Holds the walker's chains that caught this player; TNULL lets it go.
void APlayerEntity::Unk7F0A26D0(TUnk7F1EA950 *a_pChains)
{
    Unk7F0A3240();
    m_pUnk4E0 = a_pChains;
    if (a_pChains == TNULL) {
        m_pAnimD0->Unk7F020DF4(lbl_80196EC0);
        m_pAnimD0->Unk7F020DF4(lbl_80196EC4);
        m_oComponents.GetMotor()->Unk37(0);
    }
}

// The respawn: full health, the restart animation and the life pick-up
// effect.
void APlayerEntity::Unk7F0A2758(ANTWorldEntity *a_pSender)
{
    if (m_pUnk3B4->m_iUnk18 == 1)
        m_pUnk3B4->Unk7F1E6144();
    TINT iHealth = m_iUnk17C * TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk68;
    Unk7F07DA44(iHealth - (m_iUnk180 + m_iUnk294));
    TUnk80195958::ms_pSingleton->Unk7F06E690(5);
    TUnk80195958::ms_pSingleton->Unk7F06E780();
    m_pAnimD0->PlayAnimation(s_strAPlayerEntityRestart.m_oString);
    TUnk7F1FE5D0 *pEffect;
    {
        TUnk80195DB8 *pEffects = TUnk80195DB8::ms_pSingleton;
        TVector4 vPosition = Unk7F0847A8();
        TString8 strEmpty("");
        TString8 strEffect("fx_lifepickupeffect");
        TVector4 vColour(0.52f, 0.96f, 0.0f, 1.0f);
        pEffect = pEffects->Unk7F1FF90C(vPosition, *(const TPString8 *)TNULL, *(const TPString8 *)TNULL,
                                        strEmpty, strEffect, -1, vColour, 0, 0.6f);
    }
    ASoundManager::ms_pSingleton->Unk7F03CBE8(0xD);
    if (pEffect != TNULL) {
        pEffect->Unk7F1FF110(this);
    }
    Unk7F0A2940(a_pSender);
    m_iUnk508 = 0;
    m_fUnk504 = 0.0f;
}

// The tokens a_pSender's player loses when it knocks this one out: they
// drop around this player.
void APlayerEntity::Unk7F0A2940(ANTWorldEntity *a_pSender)
{
    if (a_pSender == TNULL)
        return;
    TINT iTokens = TUnk80195D1C::ms_pSingleton->Unk7F1C77F8(static_cast<APlayerEntity *>(a_pSender)->m_iUnk314);
    TUnk8019599CEntry *pTokens = TUnk8019599C::ms_pSingleton->m_pUnk2C;
    TINT iMin;
    TINT iMax = (TINT)pTokens->m_pUnk14;
    if (iTokens < iMax) {
        iMin = iTokens / 2;
        iMax = iTokens;
    } else {
        iMin = pTokens->m_iUnk10;
    }
    iTokens = Unk7F1AAE10(iMin, iMax);
    TUnk80195D1C::ms_pSingleton->Unk7F1C779C(static_cast<APlayerEntity *>(a_pSender)->m_iUnk314, iTokens);
    TVector4 vOffset;
    for (TINT i = 0; i < iTokens; i++) {
        ANTWorldEntity *pToken = ANTEntityManager::ms_pSingleton->Unk7F080774(&APickupNickToken::ms_oClass);
        pToken->Unk7F083FF4(Unk7F083F24());
        pToken->Unk7F084118(GetTranslation() + TVector4::VEC_NEGY);
        vOffset = Unk7F1AAA8C(2, 7.0f, 7.0f, 4);
        static_cast<APickupSolid *>(pToken)->Unk7F1429D8((TUnk801958E8 *)static_cast<ANTWorldEntity *>(this), vOffset);
        static_cast<APickupSolid *>(pToken)->Unk7F147E90();
    }
}

// Slot 177: in a jump (states 0x14 and 0x16) with the vertical speed between -5 and 3.5.
TBOOL APlayerEntity::Unk7F0A2B08()
{
    if (m_iUnk3A4 == 0 && Unk7F0803D4() == 0 && m_pUnk320 == TNULL && m_iUnk40C == 0 && m_iUnk380 == 0 &&
        m_oComponents.GetMotor()->Unk7F0BB158() != 0 &&
        (m_oComponents.GetMotor()->Unk7F0BB168().MagnitudeSq() > 0.0f ||
         (Unk7F084624() != 0x14 && Unk7F084624() != 0x16)))
        return TTRUE;
    return TFALSE;
}

// Slot 46.
void APlayerEntity::Unk7F084690()
{
    if (m_pUnk3B4->m_iUnk18 == 0)
        m_pUnk3B4->Unk7F1E5FF8();
    if (m_pUnk4E0 != TNULL) {
        static_cast<TUnk7F1EA950 *>(m_pUnk4E0)->Unk7F1EAA00();
        m_pUnk4E0 = TNULL;
    }
    if (m_iUnk340 == 1) {
        APropBomb *pBomb = m_pUnk320;
        Unk7F0A5498(0);
        TVector4 vPosition = Unk7F0847A8();
        vPosition.y -= Unk7F084640()->y + pBomb->Unk7F084640()->y + lbl_80195A34;
        pBomb->Unk7F084118(vPosition);
        Unk7F0A76EC(1);
    }
    TUnk80195D0C::ms_pSingleton->Unk7F1C54CC(1);
    Unk7F0A7704();
}

// Slot 151.
void APlayerEntity::Unk7F0A2D5C(TINT a_iUnk)
{
    if (a_iUnk == 0) {
        m_iUnk394 = 1;
        m_fUnk398 = 0.0f;
    } else if (m_iUnk394 != 0) {
        m_iUnk394 = 0;
        if (!(m_fUnk398 > lbl_80195A38)) {
            Unk7F0A2F74();
        } else {
            m_iUnk39C = 0;
        }
    }
}

// Slot 152.
void Unk7F0A2DE0Impl(APlayerEntity *a_pPlayer, TINT a_iPlayer)
{
    if (a_iPlayer != a_pPlayer->m_pUnk318 && a_iPlayer != 5) {
        if (TUnk80195D14::ms_pSingleton->GetPlayer(a_iPlayer)->Unk7F084688() != 1) {
            a_pPlayer->m_iUnk3A0 = a_iPlayer;
            if (TUnk80195D14::ms_pSingleton->Unk7F1C708C(a_iPlayer, a_pPlayer->m_pUnk318) != 0) {
                TUnk80195D14::ms_pSingleton->Unk7F1C6ED8(a_iPlayer, a_pPlayer->m_pUnk318);
            }
        }
    }
}

// Slot 166 helper.
void APlayerEntity::Unk7F0A2E8C()
{
    m_iUnk3A0 = 5;
    m_iUnk394 = 0;
    m_fUnk398 = 0.0f;
    FindComponent<APlayerInputComponent>()->m_iUnk3C = 0;
}

// Slot 166.
void APlayerEntity::Unk7F0A2F74()
{
    TUnkGroundHit oHit;
    if (m_oComponents.GetMotor()->Unk14(0.2f, &oHit) && oHit.m_pHit != TNULL &&
        (oHit.m_pHit->m_iUnk3C == 1 || oHit.m_pHit->m_iUnk3C == 2) &&
        oHit.m_pHit->m_pUnk34->IsExactly(&APropSeesaw::ms_oClass)) {
        Unk7F0A3124(SeesawOf(oHit.m_pHit->m_pUnk34));
    } else if (m_pUnk16C != TNULL && m_pUnk16C->Unk7F0846BC()) {
        Unk7F0A30A4();
    } else {
        Unk7F0A31BC();
    }
}

// Tells the behaviour of each target in m_pUnk51C about the entity at 0x16C.
void APlayerEntity::Unk7F0A30A4()
{
    TINT iCount = m_pUnk51C->Unk7F0A7104();
    for (TINT i = 0; i < iCount; i++) {
        TUnk7F0A8010Entry *pEntries = m_pUnk51C->m_aEntries;
        pEntries[i].m_pTarget->m_oComponents.m_pBehaviour->Unk7F0B10DC((TINT)this, m_pUnk16C);
    }
}

// Offers a_pSeesaw to the behaviour of each player not under AI until one takes it.
void APlayerEntity::Unk7F0A3124(APropSeesaw *a_pSeesaw)
{
    TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
    for (TINT i = 0; i <= 3; i++) {
        APlayerEntity *pPlayer = pPlayers->GetPlayer(i);
        if (!pPlayer->Unk7F080388() && pPlayer->m_oComponents.m_pBehaviour->Unk7F0B0F9C(this, a_pSeesaw))
            return;
    }
}

void APlayerEntity::Unk7F0A31BC()
{
    APlayerEntity **ppPlayer = TUnk80195D14::ms_pSingleton->m_apPlayers.GetArray();
    for (TINT i = 4; i != 0; i--) {
        APlayerEntity *pPlayer = *ppPlayer++;
        if (pPlayer->Unk7F080388() == 0) {
            pPlayer->m_oComponents.m_pBehaviour->Unk7F0B0E4C(this);
        }
    }
}

// Slot 176.
void APlayerEntity::Unk7F0A3240()
{
    m_fUnk384 = 0.0f;
    m_iUnk380 = 0;
    m_iUnk31C = 0;
    m_iUnk3B8 = 0;
}

TBOOL APlayerEntity::Unk7F0A3260()
{
    if (Unk7F084624() == 0x14 || Unk7F084624() == 0x16) {
        TVector4 vVelocity;
        m_oComponents.m_pMotor->Unk17(vVelocity);
        if (!(vVelocity.y < -5.0f) && vVelocity.y <= 3.5f)
            return TTRUE;
    }
    return TFALSE;
}

// Slot 178.
void APlayerEntity::Unk7F0A3318()
{
    if (Unk7F084624() == 0x8E) {
        Unk7F084810(0x90, -1.0f);
    } else {
        Unk7F084810(0x85, -1.0f);
    }
}

// Slot 122.
void APlayerEntity::Unk7F07DA44(TINT a_iUnk)
{
    if (!g_cvGodMode.GetBool()) {
        ANTCharEntity::Unk7F07DA44(a_iUnk);
    }
}

void APlayerEntity::Unk7F0A33DC()
{
    Unk7F082720();
    Unk7F084810(2, -1.0f);
    m_oComponents.m_pMotor->Unk26();
    m_iUnk380 = 0;
    m_fUnk384 = 0.0f;
    m_iUnk3B8 = 0;
    m_iUnk4F0 = 0;
    if (m_iUnk40C != 0) {
        Unk7F0A4940();
        if (m_iUnk40C == 4) {
            m_pUnk410->Unk7F11FD24(1);
        }
        m_iUnk40C = 0;
        m_pUnk410 = TNULL;
    }
}

TINT APlayerEntity::Unk7F0A34A8()
{
    ANTWorldEntity *pEntity = Unk7F0A0CE8(3, 1);
    if (pEntity != TNULL) {
        TUnk7F068444 *pObject = pEntity->m_pUnk20;
        if (pObject != TNULL) {
            const TVector4 &rPosition = m_vTranslation;
            TVector4 *pHalf = Unk7F084640();
            TBOOL bHit;
            if (pObject->m_pList != TNULL)
                bHit = Unk7F068318(pObject->m_pList, rPosition, pHalf, 0xFF, TNULL);
            else
                bHit = TMath::AABBVsAABB(rPosition, *pHalf, pObject->m_vUnk10, pObject->m_vUnk20, TNULL);
            if (bHit == TTRUE && pObject->TestUnk38(TUnk80197CFC::ms_iFlags | 0x188))
                return 1;
        }
    }
    return 0;
}

// Hands the player to its AI (a_iOn 1: the schedule, behaviour and navigator
// start and the player schedule gets task 7) or takes it back (they stop, the
// hand effect hides and the restart animation plays). APropStamper uses it
// while it carries a player.
void APlayerEntity::Unk7F0A357C(TINT a_iOn)
{
    if (a_iOn == 1) {
        FindComponent<AAISchedule>()->SetUnk10(1);
        FindComponent<AAIBehaviour>()->SetUnk10(1);
        FindComponent<AAINavigator>()->SetUnk10(1);
        Unk7F082720();
        FindComponent<APlayerSchedule>()->Unk7F1C1548(7);
    } else {
        FindComponent<AAISchedule>()->SetUnk10(0);
        FindComponent<AAIBehaviour>()->SetUnk10(0);
        FindComponent<AAINavigator>()->SetUnk10(0);
        if (m_pUnk3B4->m_iUnk18 == 1) {
            m_pUnk3B4->Unk7F1E6144();
        }
        m_pAnimD0->PlayAnimation(s_strAPlayerEntityRestart.m_oString);
    }
}

// Slot 154.
TINT APlayerEntity::Unk7F0A3AE0()
{
    return m_pUnk3B4->m_iUnk18;
}

// Slot 124.
TFLOAT APlayerEntity::Unk7F0804E0()
{
    switch (m_pUnk318) {
    case 3:
        return TUnk8019599C::ms_pSingleton->m_pUnk28->m_fUnk04;
    case 0:
        return TUnk8019599C::ms_pSingleton->m_pUnk28->m_fUnk00;
    case 1:
        return TUnk8019599C::ms_pSingleton->m_pUnk28->m_fUnk08;
    case 2:
        return TUnk8019599C::ms_pSingleton->m_pUnk28->m_fUnk0C;
    }
    return 0.001f;
}

// Slot 125.
TFLOAT APlayerEntity::Unk7F0804EC()
{
    switch (m_pUnk318) {
    case 3:
        return TUnk8019599C::ms_pSingleton->m_pUnk28->m_fUnk14;
    case 0:
        return TUnk8019599C::ms_pSingleton->m_pUnk28->m_fUnk10;
    case 1:
        return TUnk8019599C::ms_pSingleton->m_pUnk28->m_fUnk18;
    case 2:
        return TUnk8019599C::ms_pSingleton->m_pUnk28->m_fUnk1C;
    }
    return 0.001f;
}

// Slot 155.
TBOOL APlayerEntity::Unk7F0A3BDC()
{
    TBOOL bAttacking = TFALSE;
    TBOOL bPulling = m_pAnimD0->Unk7F020E64(s_strAPlayerEntityLeverPull.m_oString);
    if (m_iUnk31C == 1 || m_iUnk31C == 2 || Unk7F084624() == 0x84)
        bAttacking = TTRUE;
    TBOOL bUnk44C = TFALSE;
    if (m_pUnk44C != TNULL && m_iUnk454 != 0)
        bUnk44C = TTRUE;
    TBOOL bState83 = Unk7F084624() == 0x83;
    TBOOL bState12 = Unk7F084624() == 0x12;
    TBOOL bCarrying = m_pUnk320 != TNULL;
    return !bAttacking && !bPulling && !bCarrying && !bState83 && !bUnk44C && !bState12;
}

// Slot 156.
void APlayerEntity::Unk7F0A3CFC()
{
    m_iUnk4E4 = 0;
    TBOOL bResult = Unk7F0A2B08();
    if (bResult == 1) {
        m_iUnk4E4 = bResult;
        m_fUnk530 = 0.0f;
        m_oComponents.m_pMotor->Unk7F0BB150(0);
    } else {
        m_fUnk530 = 0.25f;
    }
}

// Slot 157: a_iUnk 0 sets 0x2B0 when the player falls fast enough with 0x4E4 set; otherwise clears it.
void APlayerEntity::Unk7F0A3D8C(TINT a_iUnk)
{
    if (a_iUnk == 0) {
        if (m_iUnk2B0 == 0 && lbl_80195A10 == 1) {
            TFLOAT fSpeed = 0.25f;
            TVector4 vVelocity;
            m_oComponents.m_pMotor->Unk17(vVelocity);
            if (!(vVelocity.y >= -fSpeed) && m_iUnk4E4 == 1)
                m_iUnk2B0 = 1;
        }
    } else {
        m_iUnk2B0 = 0;
    }
}

// Slot 179.
TBOOL APlayerEntity::Unk7F0A3E30()
{
    return ARandom::ms_pSingleton->m_oRandom.GetInt(TUnk8019599C::ms_pSingleton->m_pUnk38->m_iUnk00) == 1;
}

// Slot 180.
TFLOAT APlayerEntity::Unk7F0A3E70()
{
    TUnk8019599CObject38 *pRange = TUnk8019599C::ms_pSingleton->m_pUnk38;
    return ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(pRange->m_fUnk04, pRange->m_fUnk08);
}

// Slot 181.
void APlayerEntity::Unk7F0A3F30()
{
    if (m_iUnk3BC != -1) {
        TBOOL bCreated = 1;
        if (ASoundManager::ms_pSingleton == TNULL) {
            bCreated = 0;
        }
        if (bCreated == 1) {
            ASoundManager::ms_pSingleton->Unk7F03E3D0(m_iUnk3C8);
        }
    }
}

// Slot 182.
TBOOL APlayerEntity::Unk7F0A3F80()
{
    TFLOAT fChance = *(TFLOAT *)TUnk80195718::ms_pSingleton->m_pUnk0;
    return fChance * ARandom::ms_pSingleton->m_oRandom.GetFloat() < 1.0f;
}

// Slot 183.
TBOOL APlayerEntity::Unk7F0A4044()
{
    TFLOAT fChance = TUnk80195718::ms_pSingleton->m_pUnk0->m_fUnk04;
    TFLOAT fValue = fChance * ARandom::ms_pSingleton->m_oRandom.GetFloat();
    if (fValue >= 1.0f) {
        return 0;
    }
    if (m_iUnk3DC != 0) {
        return 1;
    }
    return 0;
}

// Slot 184.
TBOOL APlayerEntity::Unk7F0A4120()
{
    TFLOAT fChance = TUnk80195718::ms_pSingleton->m_pUnk0->m_fUnk08;
    return fChance * ARandom::ms_pSingleton->m_oRandom.GetFloat() < 1.0f;
}

// Slot 185.
void APlayerEntity::Unk7F0A41E4()
{
    if (Unk7F0A3F80() == 1 && m_iUnk3CC != -1) {
        ASoundManager *pSounds = ASoundManager::ms_pSingleton;
        if (pSounds->Unk7F03E3D0(m_iUnk3C8) == 0) {
            m_iUnk3C8 = ASoundManager::ms_pSingleton->Unk7F03CE84(m_iUnk3CC, m_vTranslation.AsVector3(), -1.0f);
            pSounds->Unk7F03CFA8(m_iUnk3C8, 1, Unk7F0A43C8, this);
        }
    }
}

// Slot 186.
void APlayerEntity::Unk7F0A428C()
{
    if (Unk7F0A4044() == 1 && m_iUnk3D0 != -1) {
        ASoundManager *pSounds = ASoundManager::ms_pSingleton;
        if (pSounds->Unk7F03E3D0(m_iUnk3C8) == 0) {
            m_iUnk3C8 = pSounds->Unk7F03CE84(m_iUnk3D0, m_vTranslation.AsVector3(), -1.0f);
            pSounds->Unk7F03CFA8(m_iUnk3C8, 1, Unk7F0A43C8, this);
        }
        m_iUnk3DC = 0;
    }
}

// Slot 187.
void APlayerEntity::Unk7F0A433C(TINT a_iUnk, TFLOAT a_fUnk)
{
    if (Unk7F0A4120() == 1 && a_iUnk != -1) {
        m_iUnk3D4 = a_iUnk;
        m_fUnk3D8 = a_fUnk;
    }
}

void APlayerEntity::Unk7F0A43A4()
{
    m_iUnk3D4 = -1;
    m_fUnk3D8 = 0.0f;
}

void APlayerEntity::Unk7F0A43BC()
{
    m_iUnk3C8 = -1;
}

void APlayerEntity::Unk7F0A43C8(void *, TINT a_iSound, void *a_pPlayer)
{
    if (((APlayerEntity *)a_pPlayer)->m_iUnk3C8 == a_iSound && a_pPlayer != TNULL) {
        ((APlayerEntity *)a_pPlayer)->Unk7F0A43BC();
    }
}

// Slot 189: walks the player to *a_pPosition under AI control (the input
// component off, the navigator woken), turning to *a_pDirection at the end
// (slot 190); slot 191 at once if the path is already done.
void APlayerEntity::Unk7F0A4400(const TVector4 *a_pPosition, const TVector4 *a_pDirection)
{
    if (a_pDirection != TNULL) {
        m_vUnk3F0 = *a_pDirection;
    } else {
        m_vUnk3F0.w = -1.0f;
    }
    m_iUnk400 = 0;
    m_iUnk404 = 0;
    Unk7F082720();
    FindComponent<AGndMotorComponent>()->Unk7F0BAC6C(1);
    FindComponent<APlayerInputComponent>()->SetUnk10(0);
    if (m_oComponents.GetNavigator()->m_iUnk10 == 0) {
        m_oComponents.GetNavigator()->SetUnk10(1);
        m_oComponents.GetNavigator()->Unk9(1.0f);
    }
    if (m_oComponents.GetNavigator()->Unk7F1BD1FC(*a_pPosition, TNULL, 0.01f, TNULL) == 1) {
        Unk7F0A4940();
        m_iUnk404 = 0;
    } else {
        Unk7F084810(1, -1.0f);
    }
}

// Slot 190: once the navigator has finished (state 2), turns the player to
// the direction at 0x3F0 through the motor (more than 0.1 off), or sets the
// ground motor's facing and calls slot 191; a failed path calls slot 191.
void APlayerEntity::Unk7F0A46B0(TFLOAT a_fDeltaTime)
{
    m_fUnk408 += a_fDeltaTime;
    if (m_oComponents.m_pNavigator->GetStateUnk18() == 2) {
        if (FindComponent<AAINavigator>()->GetResult() == AAINavigator::RESULT_Reached) {
            Unk7F084810(2, -1.0f);
            TFLOAT fAngle = 0.0f;
            if (m_vUnk3F0.w != -1.0f) {
                fAngle = Unk7F28FEA4(Unk7F084050(), m_vUnk3F0);
            }
            if (fAngle > 0.1f || !(fAngle >= -0.1f)) {
                m_oComponents.m_pMotor->Unk25(m_vUnk3F0);
            } else {
                FindComponent<AGndMotorComponent>()->Unk25(Unk7F084050());
                Unk7F0A4940();
            }
        } else {
            Unk7F0A4940();
        }
    }
}

// Slot 191: ends a walk started by slot 189 and gives the player back
// control (0x404: the goal was reached).
void APlayerEntity::Unk7F0A4940()
{
    Unk7F084810(2, -1.0f);
    m_iUnk400 = 1;
    m_iUnk404 = FindComponent<AAINavigator>()->GetResult() == AAINavigator::RESULT_Reached;
    FindComponent<APlayerInputComponent>()->Unk7F0BBC78();
    FindComponent<APlayerInputComponent>()->Unk7F0BBC9C();
    FindComponent<APlayerInputComponent>()->SetUnk10(1);
    FindComponent<AGndMotorComponent>()->Unk25(Unk7F084050());
    FindComponent<AGndMotorComponent>()->Unk7F0BAC6C(0);
    FindComponent<AAINavigator>()->SetUnk10(0);
}

// Slot 109.
void APlayerEntity::Unk7F07F678(TINT a_iUnk)
{
    ANTCharEntity::Unk7F07F678(a_iUnk);
    Unk7F0A5660()->Unk7F1ED4CC(a_iUnk);
}

// Slot 83.
TBOOL APlayerEntity::Unk7F07DB44(TINT a_iUnk)
{
    if (a_iUnk == 1 && m_iUnk22C == 0) {
        Unk7F09D14C(1, 1);
        m_pUnk3AC->Unk7F1ECAC4();
    } else if (a_iUnk == 0 && m_pUnk3AC != TNULL) {
        if (m_pUnk3AC->Unk7F1ED4DC() != 0) {
            m_pUnk3AC->Unk7F1ECBF8();
            if (m_iUnk440 != 0) {
                ((TUnk7F1F8870 *)m_iUnk440)->Unk7F1F9684();
                m_iUnk440 = a_iUnk;
            }
        }
    }
    return ANTCharEntity::Unk7F07DB44(a_iUnk);
}

void APlayerEntity::Unk7F0A4FAC()
{
    m_iUnk340 = 0;
    m_iUnk344 = 0;
    m_pUnk320 = TNULL;
    Unk7F0A76EC(1);
}











// Called every frame by slot 11 while 0x40C is set: the steps of using the
// ability pod at 0x410. 1: when the walk to it ends, take the input away and
// tell the pod (event 0x75); 2: when the pod is ready, walk onto it facing
// the camera; 3: when there, tell the pod again; 4: when the pod is done,
// walk back to 0x420; 5: when there, stop. A failed walk ends it.
void APlayerEntity::Unk7F0A4FF4()
{
    switch (m_iUnk40C) {
    case 1:
        if (m_iUnk400 == 1) {
            if (m_iUnk404 == 0) {
                m_iUnk40C = 0;
                m_pUnk410 = TNULL;
            } else {
                m_iUnk40C = 2;
                FindComponent<APlayerInputComponent>()->SetUnk10(0);
                m_pUnk410->Unk7F084650(static_cast<TObject *>(this), 0x75, TNULL);
            }
        }
        break;
    case 2:
        if (m_pUnk410->Unk7F120FA8()) {
            TVector4 vCamera = TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().GetTranslation();
            TVector4 vDirection = vCamera - GetTranslation();
            vDirection.NormaliseXZ();
            Unk7F0A4400(&m_pUnk410->m_vTranslation, &vDirection);
            m_iUnk40C = 3;
        }
        break;
    case 3:
        if (m_iUnk400 == 1) {
            if (m_iUnk404 == 0) {
                m_iUnk40C = 0;
                m_pUnk410 = TNULL;
            } else {
                m_pUnk410->Unk7F084650(static_cast<TObject *>(this), 0x75, TNULL);
                m_iUnk40C = 4;
            }
        }
        break;
    case 4:
        if (m_pUnk410->Unk7F120FF0()) {
            Unk7F0A4400(&m_vUnk420, TNULL);
            m_iUnk40C = 5;
        }
        break;
    case 5:
        if (m_iUnk400 == 1) {
            m_iUnk40C = 0;
        }
        break;
    }
}


// True when the carried bomb has room in front of the player, facing
// *a_pDirection: its box, grown by 0.15/0.3/0.15, placed 0.25 past its depth
// ahead of the player and resting on the ground, hits nothing.
TINT APlayerEntity::Unk7F0A52D4(TVector4 *a_pDirection)
{
    if (Unk7F0803B8() == (void *)1 && Unk7F0A34A8() == 1) {
        return 0;
    }
    TVector4 vBox = *m_pUnk320->Unk7F084640() + TVector4(0.15f, 0.3f, 0.15f, 1.0f);
    TVector4 vOffset(0.0f, 0.0f, 0.25f, 1.0f);
    vOffset.z += vBox.z;
    TMatrix44 oMatrix;
    oMatrix.Unk7F2933F8(*a_pDirection, TVector4::VEC_NEGY);
    oMatrix.GetTranslation() = m_vTranslation;
    TMatrix44::TransformVector(vOffset, oMatrix, vOffset);
    vOffset.y -= vBox.y;
    return TUnk801958E8::ms_pSingleton->Unk7F062DA0(vOffset, &vBox, m_pUnk20, TNULL, 0, -0xB1, 0x27) == TNULL;
}

void APlayerEntity::Unk7F0A5498(TINT a_iUnk)
{
    m_iUnk340 = 0;
    if (a_iUnk == 1) {
        m_pUnk320->Unk84(0);
        m_pUnk320->Unk7F084650(static_cast<TObject *>(this), 0x8A, TNULL);
    } else {
        m_pUnk320->Unk84(0);
        m_pUnk320->Unk7F084650(static_cast<TObject *>(this), 0x89, TNULL);
    }
    m_pUnk320->m_pUnk20->m_iUnk38 = TUnk80197CFC::ms_iFlags;
    Unk7F082B04(m_vUnk330);
    Unk7F0827A0();
    m_pUnk20->m_vUnk20 = m_vUnk330;
    m_pUnk20->m_vUnk10 = m_vTranslation;
    m_iUnk344 = 0;
    m_pUnk320 = TNULL;
}

void APlayerEntity::Unk7F0A55FC()
{
    if (m_iUnk340 == 1) {
        m_pUnk320->Unk84(0);
        m_pUnk320->m_pUnk20->m_iUnk38 = 0;
    }
}


AShield *APlayerEntity::Unk7F0A5660()
{
    return m_pUnk3A8;
}

void APlayerEntity::Unk7F0A5668(TINT a_iUnk)
{
    m_iUnk3A4 = a_iUnk;
    m_oComponents.m_pMotor->Unk37(a_iUnk);
}

// Slot 160.
TBOOL APlayerEntity::Unk7F0A56A8()
{
    if (m_iUnk40C != 0 || m_iUnk430 != 0 || Unk7F084624() == 6 || Unk7F084624() == 0x92 || m_pUnk320 != TNULL) {
        return 0;
    }
    return 1;
}

// Slot 21: tests the player's position against a_iCount planes (the original
// reads r4 and r5, which its callers don't set).
// Slot 21: TFALSE when the player's box (its slot 29 position and slot 28
// extents) is wholly behind one of the a_iCount planes.
TBOOL APlayerEntity::Unk7F083358(const TVector4 *a_pPlanes, TINT a_iCount)
{
    TUnk7F28DF4C oBox(Unk7F0847A8().AsVector3(), Unk7F084640()->AsVector3());
    for (TINT i = 0; i < a_iCount; i++) {
        if (oBox.ClassifyPlane(*(const TPlane *)&a_pPlanes[i]) == -1) {
            return 0;
        }
    }
    return 1;
}

// Slot 20.
void APlayerEntity::Unk7F083414(void *a_pUnk, TINT a_iCount)
{
    ANTWorldEntity::Unk7F083414(a_pUnk, a_iCount);
    if (m_pUnk3A8 != TNULL) {
        if (m_pUnk3A8->Unk7F1ED4DC() != 0) {
            m_pUnk3A8->Unk7F083C50();
        }
    }
    if (Unk7F07DB8C() != 0) {
        m_pUnk3AC->Unk7F083C50();
    }
}


// The direction a player aims in: towards the target at 0x16C (its slot 29
// position, the vertical part clipped to 0.0874 of the horizontal distance)
// unless that is more than 45 degrees off the player's facing; otherwise the
// facing, made level and square to the motor's up vector (slot 46).
// The direction a player aims in: towards the target at 0x16C (its slot 29
// position, the height clipped to 0.0874 of the level distance) unless that
// is more than 45 degrees off the player's facing; otherwise the facing,
// made level and square to the motor's up vector (slot 46).
TVector4 APlayerEntity::Unk7F0A58D0(APlayerEntity *a_pPlayer, const TVector4 &a_rcFrom)
{
    TVector4 vResult;
    if (a_pPlayer->m_pUnk16C != TNULL) {
        TVector4 vDiff = a_pPlayer->m_pUnk16C->Unk7F0847A8() - a_rcFrom;
        TFLOAT fLimit = vDiff.MagnitudeXZ() * 0.0874f;
        vResult = vDiff;
        TMath::Clip(vResult.y, -fLimit, fLimit);
        vResult.Normalise();
    }
    if (a_pPlayer->m_pUnk16C == TNULL || !(DotXZ(a_pPlayer->Unk7F084050(), vResult) >= 0.707f)) {
        vResult = a_pPlayer->Unk7F084050();
        vResult.NormaliseXZ();
        vResult.w = 1.0f;
        TVector4 vUp = a_pPlayer->m_oComponents.m_pMotor->Unk46();
        TVector4 vSide;
        vSide.CrossProduct(vUp, vResult);
        vResult.CrossProduct(vSide, vUp);
        vResult.Normalise();
    }
    return vResult;
}



// Starts a possession of a_pTarget (Danny's overshadow): fails (0) when one
// is already on, the character is busy (slot 45) or refuses the 0x8B message
// (0x2B4 stays 0). Otherwise the player's collision flags are cleared, the
// player's input drives the character's motor, the player's motor and
// behaviour stop, every player's behaviour gets slot 8, and the shield
// flashes scaled by the character's height over the player's.
TINT APlayerEntity::Unk7F0A5ACC(ANTCharEntity *a_pTarget)
{
    m_iUnk454 = 0;
    m_fUnk518 = 0.0f;
    if (m_pUnk44C != TNULL || a_pTarget->Unk7F084688() == 1) {
        return 0;
    }
    a_pTarget->Unk7F084650(static_cast<TObject *>(this), 0x8B, &m_vTranslation);
    if (a_pTarget->m_iUnk2B4 == 0) {
        return 0;
    }
    Unk7F084810(2, -1.0f);
    m_pUnk20->m_iUnk38 = 0;
    m_pUnk44C = a_pTarget;
    m_iUnk24 = 0;
    m_oComponents.m_pMotor->SetUnk10(0);
    FindComponent<APlayerInputComponent>()->m_pUnk18 = m_pUnk44C->m_oComponents.m_pMotor;
    m_pUnk44C->m_oComponents.m_pMotor->Unk8();
    m_oComponents.GetBehaviour()->SetUnk10(0);
    m_pAnimD0->KillAllAnimations();
    Unk7F08461C(0);
    m_pUnk44C->m_pUnk20->m_iUnk38 = (lbl_80197CF8 | 0x100) & ~0x10;
    m_pUnk44C->Unk7F0804C0();
    Unk7F082720();
    for (TUINT i = 0; i < 4; i++) {
        TUnk80195D14::ms_pSingleton->GetPlayer(i)->m_oComponents.m_pBehaviour->Unk8();
    }
    m_pUnk44C->Unk7F07E24C();
    Unk7F07F678(0);
    if (m_pUnk3AC != TNULL) {
        static_cast<AShieldInvulnerability *>(m_pUnk3AC)->Unk7F1F2A90(m_pUnk44C->Unk7F084640()->y /
                                                                       Unk7F084640()->y);
    }
    Unk7F084810(2, -1.0f);
    return 1;
}

// Ends a possession (0x44C): the player's and the character's collision
// flags go back, the player reappears above the character with its own
// input, motor and behaviour, and is thrown forward (3 times the character's
// facing, 5 up); the shield flashes; with 0x454 set the character (an
// AEnemy) gets its slot 146.
void APlayerEntity::Unk7F0A5E1C()
{
    if (m_pUnk44C == TNULL) {
        return;
    }
    m_pUnk20->m_iUnk38 = (lbl_80197CF8 & ~0x10) | 0x100;
    m_iUnk24 = lbl_80197CFC | 0x108;
    TVector4 vPosition = m_pUnk44C->m_vTranslation;
    TVector4 *pExtent = m_pUnk44C->Unk7F084640();
    vPosition.y -= pExtent->y + pExtent->y - g_cvCollisionVerticalPushback.m_fValue;
    Unk7F084118(vPosition);
    m_pUnk44C->Unk7F084650(static_cast<TObject *>(this), 0x8C, &m_vTranslation);
    m_pUnk44C->m_iUnk24 = lbl_80197CFC | 0xA;
    FindComponent<APlayerInputComponent>()->m_pUnk18 = m_oComponents.m_pMotor;
    m_oComponents.m_pMotor->SetUnk10(1);
    m_oComponents.m_pMotor->Unk37(0);
    m_oComponents.m_pMotor->Unk39(0);
    m_oComponents.GetBehaviour()->SetUnk10(1);
    Unk7F082720();
    Unk7F08461C(1);
    TVector4 vVelocity = m_pUnk44C->Unk7F084050() * TVector4(3.0f, 0.0f, 3.0f, 1.0f);
    vVelocity.y = 5.0f;
    ANTCharEntity *pCharacter = m_pUnk44C;
    m_pUnk44C = TNULL;
    Unk7F084810(2, -1.0f);
    m_oComponents.m_pMotor->Unk7F0BB150(1);
    m_oComponents.m_pMotor->Unk7F0BB154(vVelocity, 0.35f, -15.0f);
    vVelocity.NormaliseXZ();
    m_oComponents.m_pMotor->Unk25(vVelocity);
    Unk7F0803DC(m_iUnk174);
    if (m_pUnk3AC != TNULL) {
        static_cast<AShieldInvulnerability *>(m_pUnk3AC)->Unk7F1F2A90(1.0f);
    }
    if (m_iUnk454 != 0) {
        ANTCharEntity &rCharacter = *pCharacter;
        AEnemy &rEnemy = static_cast<AEnemy &>(rCharacter);
        rEnemy.Unk7F0C07D8();
    }
}

void APlayerEntity::Unk7F07DD00(TINT a_iUnk, const TVector4 *a_pUnk)
{
    if (Unk7F0804B8()) {
        switch (Unk7F07DBD4(a_iUnk, 1, a_pUnk)) {
        case 1:
            Unk7F0A62F0(2, 2, 5);
            break;
        case 2:
        case 5:
        case 6:
            Unk7F0A62F0(1, 1, 5);
            break;
        case 3:
        case 8:
        case 9:
            Unk7F0A62F0(0, 0, 5);
            break;
        }
        ANTCharEntity::Unk7F07DD00(a_iUnk, a_pUnk);
    }
}

void APlayerEntity::Unk7F0A62F0(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    TUnk801956B8::ms_pSingleton->Unk7F02F6F4(m_pUnk318, a_iUnk1, a_iUnk2, a_iUnk3, 0);
}

// Spawns the enemy of kind 0 at the player when it has none (fn_7F0C4380
// returns an AEnemy: its ANTCharEntity is at 0x10) and takes control of it.
void APlayerEntity::Unk7F0A6334()
{
    if (m_pUnk44C == TNULL) {
        AEnemy *pEnemy = reinterpret_cast<AEnemy *>(TUnk80195AE0::ms_pSingleton->Unk7F0C4380(
            0, m_vTranslation, g_oIdentityQuat, 0, 0, TNULL, 2, TNULL, 1));
        Unk7F0A5ACC(pEnemy);
        m_iUnk454 = 1;
    }
}


// Slot 149 while Danny possesses a character: holding the button for 0.2
// (m_fUnk450 counts up elsewhere) and letting go makes the character use its
// slot 113, or its slot 114 when its slot 115 is below 0. The character must
// stand on the ground (its ground motor's slot 15) and the player must have
// the ability (weapon 1).
void APlayerEntity::Unk7F0A63B8(TINT a_iPressed)
{
    if (m_pUnk44C != TNULL) {
        TBOOL bOnGround = TFALSE;
        if (TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(1), 1) > 0 &&
            m_pUnk44C->FindComponent<AGndMotorComponent>()->Unk15()) {
            bOnGround = TTRUE;
        }
        if (a_iPressed != 0) {
            if (m_fUnk450 < 0.2f || m_iUnk514 == 0) {
                m_pUnk44C->Unk7F08048C();
            } else if (!(m_pUnk44C->Unk7F080494() >= 0.0f) && bOnGround == TTRUE) {
                m_pUnk44C->Unk7F080490(1);
            } else if (!(m_fUnk450 >= m_pUnk44C->Unk7F080494()) && bOnGround == TTRUE) {
                m_pUnk44C->Unk7F08048C();
            }
            m_fUnk450 = -1.0f;
        } else {
            m_iUnk514 = a_iPressed;
            m_fUnk450 = 0.0f;
        }
    }
}


// Called every frame by slot 11 while Danny possesses a character (0x44C):
// the held button's charge (0x450) fires the character's slot 114 or 113
// once past 0.2; the possession costs one energy step a second (or lasts
// the tuning time when 0x454 is set) and copies the character's transform
// onto the player; it ends (Unk7F0A5E1C) when the character is busy, the
// time is up, or the player has nothing left to pay with.
void APlayerEntity::Unk7F0A6600(TFLOAT a_fDeltaTime)
{
    if (m_pUnk44C == TNULL) {
        return;
    }
    if (!(m_fUnk450 < 0.0f)) {
        TBOOL bOnGround = TFALSE;
        if (TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(1), 1) > 0 &&
            m_pUnk44C->FindComponent<AGndMotorComponent>()->Unk15()) {
            bOnGround = TTRUE;
        }
        m_fUnk450 += a_fDeltaTime;
        if (!(m_fUnk450 <= 0.2f) && m_iUnk514 == 0) {
            if (bOnGround) {
                m_pUnk44C->Unk7F080490(0);
            } else {
                m_pUnk44C->Unk7F08048C();
            }
            m_iUnk514 = 1;
        }
    }
    if (m_pUnk44C->Unk7F084688() != 0 ||
        (IsA(&g_oDannyClass) && GetUnk2E4() <= Unk7F0A6908() && m_iUnk454 == 0)) {
        Unk7F0A5E1C();
        return;
    }
    m_fUnk518 += a_fDeltaTime;
    if (m_iUnk454 != 0) {
        if (!(m_fUnk518 < g_pUnk80195B1C->m_pUnkC->m_fUnkE0)) {
            Unk7F0A5E1C();
            return;
        }
        Unk7F083FF4(m_pUnk44C->Unk7F083F24());
    } else {
        if (!(m_fUnk518 < 1.0f)) {
            Unk7F0A0190(-Unk7F0A6908());
            m_fUnk518 = 0.0f;
        }
        Unk7F083FF4(m_pUnk44C->Unk7F083F24());
    }
}

TINT APlayerEntity::Unk7F0A6908()
{
    return TUnk80195C40::ms_pSingleton->Unk7F1965B0(1, 1);
}

TBOOL APlayerEntity::Unk7F0A6934(TINT a_iState, TFLOAT a_fTime)
{
    if (m_pUnk44C != TNULL) {
        switch (a_iState) {
        case 15:
        case 16:
        case 20:
            break;
        default:
            m_pUnk44C->Unk7F084810(a_iState, a_fTime);
        }
        return 1;
    }
    return 0;
}

void APlayerEntity::Unk7F0A6998(ANTCharEntity *a_pTarget)
{
    m_pUnk51C->Unk7F0A8094(a_pTarget);
}

void APlayerEntity::Unk7F0A69BC(ANTWorldEntity *a_pOwner)
{
    m_pUnk51C->Unk7F0A8144(a_pOwner);
}

TINT APlayerEntity::Unk7F0A69E0()
{
    return m_pUnk51C->Unk7F0A7104();
}


void *APlayerEntity::Unk7F0A6A04(ANTCharEntity *a_pTarget)
{
    return m_pUnk51C->Unk7F0A80D0(a_pTarget);
}


// Where an AI-controlled player regroups (into a_rPosition, which starts as
// the player's own position): 0 when the player is visible or a spot was
// found, 1 when no player is visible to lead, 2 when no path node is near
// the leader or none of the lbl_80195A3C nodes around the leader is on
// camera, reachable and free for the player's box (the cheapest path wins).
TINT APlayerEntity::Unk7F0A6A28(TVector4 &a_rPosition)
{
    a_rPosition = m_vTranslation;
    if (!(m_ucUnkB8 & 0x10)) {
        APlayerEntity *pLeader = TNULL;
        APlayerEntity **ppPlayer = TUnk80195D14::ms_pSingleton->m_apPlayers.GetArray();
        for (TINT i = 0; i <= 3; i++, ppPlayer++) {
            if ((*ppPlayer)->m_ucUnkB8 & 0x10) {
                pLeader = *ppPlayer;
                break;
            }
        }
        if (pLeader == TNULL) {
            return 1;
        }
        TFLOAT fRange = TUnk80195960::ms_pSingleton->Unk7F073074();
        AAINetwork::ClosestNodes &rNodes =
            AAINetwork::GetSingleton()->GetClosestNodes2(pLeader->m_vTranslation, lbl_80195A3C, fRange, 0x80);
        AAINetwork::ClosestNodes::Iterator it;
        AAINetwork::ClosestNodes::Iterator itEnd;
        itEnd = rNodes.End();
        TFLOAT fBestCost = lbl_801984EC;
        AAINode *pBest = TNULL;
        AAINode *pLeaderNode = AAINetwork::GetSingleton()->GetClosestNode(pLeader->m_vTranslation, 20.0f, TNULL, 0);
        if (pLeaderNode == TNULL) {
            return 2;
        }
        AFreeCamera *pCamera = TUnk7F01FCE8::ms_pSingleton->GetUnk4();
        TVector4 vCameraUnk40 = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        TVector4 vCameraPosition = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
        T2DynamicVector<AAINode *> oPath(&lbl_80197624, 0x20, 0x20);
        TINT iStaleFlags = FindComponent<AAIPathFinder>()->m_iUnk1C;
        for (it = rNodes.Begin(); it != itEnd; ++it) {
            AAINode *pNode = it.Value().pNode;
            if (pNode->IsFlagged(0x100) || pNode == pLeaderNode || !pCamera->IsPointInsideFrustum(pNode->m_vPosition)) {
                continue;
            }
            TFLOAT fCost;
            if (!AAINetwork::GetSingleton()->FindPath(pNode, pLeaderNode, &oPath, this, iStaleFlags, 0, &fCost) ||
                fCost >= fBestCost) {
                continue;
            }
            TVector4 vPosition = pNode->m_vPosition;
            vPosition.y -= Unk7F084640()->y;
            if (TUnk801958E8::ms_pSingleton->Unk7F062DA0(vPosition, Unk7F084640(), m_pUnk20, TNULL, 2, m_iUnk24,
                                                         0x27) == TNULL) {
                fBestCost = fCost;
                pBest = pNode;
            }
        }
        if (pBest != TNULL) {
            a_rPosition = pBest->m_vPosition;
            return 0;
        }
        return 2;
    }
    return 0;
}

// Slot 140.
TBOOL APlayerEntity::Unk7F0803DC(TINT a_iState)
{
    if (m_iUnk310 != 0) {
        ((TUnk7F01D234 *)m_iUnk310)->Unk7F01D43C();
    }
    m_iUnk174 = a_iState;
    return 1;
}

TINT APlayerEntity::Unk7F0A6F0C()
{
    return Unk7F0A5660()->Unk7F1ED4DC();
}


void APlayerEntity::Unk7F0A6F44(TINT a_iUnk)
{
    if (Unk7F084674() != 0) {
        TINT iReady = 0;
        if (m_iUnk52C != 0 && Unk7F07CC04() != 0) {
            iReady = 1;
        }
        if (iReady == 0 && a_iUnk != 0) {
            return;
        }
    }
    if (m_pUnk3A8 != TNULL && m_pUnk3A8->Unk7F1ED4DC() == 1)
        return;
    m_fUnk230 = TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk80;
    Unk7F07CB10(TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk88);
    m_iUnk52C = a_iUnk;
    TUnk801956B8::ms_pSingleton->Unk7F02F6F4(m_pUnk318, 0, 2, 4, 0);
}


// Sets the player id at 0x314 and refreshes the HUD element at 0x310.
void APlayerEntity::Unk7F0A7040(TINT a_iId)
{
    m_iUnk314 = a_iId;
    reinterpret_cast<TUnk7F01D234 *>(m_iUnk310)->m_pElement->Unk7F20593C();
}

// Slot 161.
void APlayerEntity::Unk7F0A706C()
{
    APropBomb *pBomb = m_pUnk320;
    m_iUnk340 = 0;
    m_iUnk344 = 0;
    if (pBomb != TNULL) {
        pBomb->Unk7F084650(static_cast<TObject *>(this), 0x89, TNULL);
        Unk7F084810(2, -1.0f);
    }
    m_pUnk320 = TNULL;
    m_fUnk534 = 5.0f;
}

TINT TUnk7F0A8010::Unk7F0A7104()
{
    return m_iUnk00;
}

// The original's last constant, -1.0f, is read by no code: a constant of a
// function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT APlayerEntity_StrippedConstant()
{
    return -1.0f;
}
