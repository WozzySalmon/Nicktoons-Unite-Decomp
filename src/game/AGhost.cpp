// Unit 0x7F0D6434-0x7F0D9524: AGhost (include/game/AGhost.h), the shared
// base of the ghost enemies. It owns the ghost's weapon, its animation
// listener and the phase/swing timers, and starts the ribbon effect on the
// guard baton.

#include <new>
// Nothing here uses these strings directly, but the original's .rodata has
// TRenderName.h's message and TTextureFactory.h's two HAL names after
// "bad_alloc", so the file includes them or a header that does.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "toshi/TMath.h"
#include "toshi/TRef.h"
#include "toshi/TMemory.h"
#include "game/AGhost.h"
#include "game/AGhostBehaviour.h"
#include "game/AGhostSchedule.h"
#include "game/AAIPathFinder.h"
#include "game/AGndMotorComponent.h"
#include "game/AAINavigator.h"
#include "game/AMotorComponent.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "game/AWeapon.h"
#include "game/AWeaponGhostPhaseable.h"
#include "game/ADanny.h"
#include "game/AZombieBase.h"
#include "game/TUnk80195B28.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk7F0247A4.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk800A6170.h"
#include "game/APlayerBehaviour.h"
#include "game/TUnk7F1E5D34.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F076068.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AEntityHash.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195C20.h"
#include "game/AAISchedule.h"

// The pooled strings are this unit's TPString8Statics at 0x80128738 through
// 0x80128804, in this order.
static TPString8Static s_strAGhostIdle = "idle_lp";
static TPString8Static s_strAGhostRun = "run_lp";
static TPString8Static s_strAGhostWalk = "walk_lp";
static TPString8Static s_strAGhostStunned = "stunned_lp";
static TPString8Static s_strAGhostStunnedFlinch = "stunned_flinch";
static TPString8Static s_strAGhostStunnedAwaken = "stunned_awaken";
static TPString8Static s_strAGhostRecoil = "recoil";
static TPString8Static s_strAGhostUnpossess = "unpossess";
static TPString8Static s_strAGhostSwing = "ghost_swing";
static TPString8Static s_strAGhostCharge = "ghost_charge";
static TPString8Static s_strAGhostPossess = "ghost_possess";
static TPString8Static s_strAGhostImpactStart = "ImpactStart";
static TPString8Static s_strAGhostImpactEnd = "ImpactEnd";
static TPString8Static s_strAGhostTrailStart = "TrailStart";
static TPString8Static s_strAGhostTrailEnd = "TrailEnd";
static TPString8Static s_strAGhostChargeStart = "ChargeStart";
static TPString8Static s_strAGhostChargeEnd = "ChargeEnd";
static TPString8Static s_strAGhostTrigger = "Trigger";

TDEFINE_CLASS_NORUNTIME(AGhost, AEnemy, 0x10000, 1);

// Functions of still-undecompiled units; their names are their addresses.
void Unk7F07B1D0(ANTCharEntity *a_pEntity) __asm__("fn_7F07B1D0");
extern TFLOAT lbl_801981D4 __asm__("lbl_801981D4");

#define GHOST_CHAR (static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this)))

AGhost::AGhost(const TPString8 &a_rName)
    : AEnemy(a_rName), m_iUnk414(1), m_iUnk428(-1), m_pUnk460(TNULL), m_fUnk468(0.0f)
{
    m_pUnk400 = TNULL;
    m_iUnk408 = 0;
    m_iUnk40C = 1;
    m_iUnk410 = 1;
    m_iUnk41C = -1;
    m_uiUnk420 = 0;
    m_fUnk424 = 0.0f;
    m_iUnk434 = 0;
    m_fUnk438 = 0.0f;
    m_fUnk43C = 0.0f;
    m_iUnk440 = 0;
    m_fUnk444 = 0.0f;
}

AGhost::~AGhost()
{
    if (m_pUnk3B4 != TNULL)
        m_pUnk3B4->Unk7F1E5FC0(3);
}

void AGhost::Unk7F0D6570()
{
    ANTCharEntity *pChar = GHOST_CHAR;

    pChar->Unk7F079494();
    pChar->Unk7F079564();
    pChar->Unk7F082720();
}

void AGhost::Unk7F0D65B0()
{
    // Not decompiled yet: the original is 0x378 bytes.
}

void *AGhost::Unk7F079730()
{
    ANTCharEntity *pChar = GHOST_CHAR;
    AGhostBehaviour *pBehaviour =
        static_cast<AGhostBehaviour *>(AGhostBehaviour::ms_oClass.CreateObject());

    pBehaviour->Unk10(pChar);
    pBehaviour->m_pUnk0C = pChar;
    pBehaviour->InsertAfter(&m_oRoot);
    pChar->m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void AGhost::Unk7F0797A4()
{
    ANTCharEntity *pChar = GHOST_CHAR;
    AGhostSchedule *pSchedule =
        (AGhostSchedule *)AGhostSchedule::ms_oClass.CreateObject();

    pSchedule->Unk10(pChar);
    pSchedule->m_pUnk0C = pChar;
    pSchedule->InsertAfter(&m_oRoot);
    pChar->m_oComponents.Unk7F074AB4(pSchedule);
}

void AGhost::Unk7F0BCCC0(TINT a_iUnk)
{
    AEnemy::Unk7F0BCCC0(a_iUnk);
    m_pUnk42C = TNULL;
    if (a_iUnk == 1) {
        Unk7F0D7B20(0);
        Unk7F084810(2, -1.0f);
    } else {
        Unk7F0D7B20(7);
    }

    if (m_pUnk400 != TNULL) {
        m_pUnk400->Unk7F18B490(a_iUnk);
        m_pUnk400->Unk7F18B468()->Unk7F05C5A0(1.0f);
        if (a_iUnk != 0)
            Unk7F084708();
    }
}

void AGhost::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x1E0 bytes.
}

void AGhost::Unk7F084650(void *a_pUnk, TINT a_iState, TVector4 *a_pOut)
{
    // Not decompiled yet: the original is 0x1EC bytes.
}

TINT AGhost::Unk7F0BD6E0()
{
    TINT iResult = 0;
    if (AEnemy::Unk7F0BD6E0() != 0) {
        AGhostBehaviour *pBehaviour2 = static_cast<AGhostBehaviour *>(static_cast<AAIBehaviour *>(GHOST_CHAR->m_oComponents.m_pBehaviour));
        iResult = (pBehaviour2->m_pUnk124 == TNULL);
    }
    return iResult;
}

void AGhost::Unk7F0C0834(ANTWorldEntity *a_pEntity)
{
    // Not decompiled yet: the original is 0x22C bytes.
}

void AGhost::Unk7F0BE57C(TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    AEnemy::Unk7F0BE57C(a_fUnk1, a_fUnk2);
    if (m_pUnk400 != TNULL) {
        AModelInstance *pModel = m_pUnk400->Unk7F18B468();
        pModel->Unk7F05C5A0(1.0f - a_fUnk1 / a_fUnk2);
    }
}

void AGhost::Unk7F0D71A4(TINT a_iUnk1, TINT a_iUnk2, const TVector4 *a_pVector)
{
    // Not decompiled yet: the original is 0x3C4 bytes.
}

void AGhost::Unk7F084690()
{
    Unk7F0BE268(0);
    Unk7F0D7B20(7);
    static_cast<AGhostBehaviour *>(static_cast<AAIBehaviour *>(GHOST_CHAR->m_oComponents.m_pBehaviour))->Unk7F0DA148();
    AEnemy::Unk7F084690();
}

void AGhost::Unk7F0BE470()
{
    // Not decompiled yet: the original is 0xDC bytes.
}

void AGhost::Unk7F0D76A4(TINT a_iUnk)
{
    // Not decompiled yet: the original is 0x104 bytes.
}

void AGhost::Unk7F0D77A8(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x98 bytes.
}

TFLOAT AGhost::Unk7F0D7840()
{
    // Not decompiled yet: the original is 0x174 bytes.
}

void AGhost::Unk7F0D79B4(TINT a_iUnk)
{
    // Not decompiled yet: the original is 0x150 bytes.
}

void AGhost::Unk7F0804C0()
{
    ANTCharEntity *pChar = GHOST_CHAR;

    if (pChar->m_pUnk224 != TNULL)
        m_pUnk20->m_iUnk38 = 0x10;
}

void AGhost::Unk7F0D7B20(TINT a_iUnk)
{
    // Not decompiled yet: the original is 0x43C bytes.
}

TBOOL AGhost::Unk7F0D7F5C()
{
    TUnk7F074AC0 &rComponents = GHOST_CHAR->m_oComponents;

    if (rComponents.m_pBehaviour->Unk7F1B9338() != TNULL) {
        ANTCharEntity *pTarget = static_cast<ANTCharEntity *>(rComponents.m_pBehaviour->Unk7F1B9338());
        if (pTarget->Unk7F0803B8() == TNULL && m_iUnk430 == 0)
            Unk7F0D7B20(3);
        else if (pTarget->Unk7F0803B8() != TNULL && m_iUnk430 != 0)
            Unk7F0D7B20(0);
        return TTRUE;
    }
    return TFALSE;
}

void AGhost::Unk7F07A364(TFLOAT a_fDeltaTime)
{
    GHOST_CHAR->ANTCharEntity::Unk7F07A364(a_fDeltaTime);
    AModelInstance *pModel = m_pUnk400->Unk7F18B468();
    TFLOAT fScale = GHOST_CHAR->m_fUnk240;
    pModel->m_vUnk20.Set(fScale, fScale, fScale, 1.0f);
}

void AGhost::Unk7F0BF248()
{
    AEnemy::Unk7F0BF248();
    if (m_pUnk3B8 != TNULL)
        m_pUnk400->Unk7F18B490(0);
}

void AGhost::Unk7F0BF42C()
{
    if (m_pUnk3B8 != TNULL)
        m_pUnk400->Unk7F18B490(1);
    AEnemy::Unk7F0BF42C();
}

void AGhost::Unk7F0D8158()
{
    // The original calls AGhostBehaviour::Unk7F0DAB34 on the behaviour
    // without setting its argument (r4 passes through).
    // Not decompiled yet: the original is 0x24 bytes.
}

TBOOL AGhost::Unk7F0803DC(TINT a_iState)
{
    if (a_iState == 0xE) {
        ANTCharEntity *pChar = GHOST_CHAR;
        pChar->m_iUnk164 = Unk7F0803CC() | 4;
    }
    m_iUnk174 = a_iState;
    return TTRUE;
}

TINT AGhost::Unk7F0BE9C8(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4)
{
    if (AEnemy::Unk7F0BE9C8(a_iUnk1, a_iUnk2, a_iUnk3, a_iUnk4) == 0)
        return 0;
    Unk7F0D7B20(1);
    return 1;
}

void AGhost::Unk7F0BEED0()
{
    AEnemy::Unk7F0BEED0();
    Unk7F0D7B20(3);
}

void AGhost::Unk7F07C2F0(TINT a_iUnk)
{
    // Not decompiled yet: the original is 0x140 bytes.
}

void AGhost::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    // Not decompiled yet: the original is 0x148 bytes.
}

void AGhost::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    // Not decompiled yet: the original is 0x420 bytes.
}

void AGhost::Unk7F0D8904()
{
    // Not decompiled yet: the original is 0x268 bytes.
}

void AGhost::Unk7F0C0908(ANTWorldEntity *a_pEntity, TINT a_iUnk)
{
    // Not decompiled yet: the original is 0x168 bytes.
}

void AGhost::Unk7F08048C()
{
    if (m_iUnk430 != 3)
        Unk7F0D7B20(3);

    ANTCharEntity *pChar = GHOST_CHAR;
    Unk7F0803DC(0xD);
    Unk7F084810(0x32, -1.0f);

    TUnk7F076068 oCallback(pChar);
    TUINT32 uiCount;
    AEntityHashResult *pFound = AEntityHash::ms_pSingleton->Unk7F075B94(
        &pChar->m_vTranslation, &uiCount, &oCallback, 0, 0x1F4, 0, 1.0f);
    m_pUnk16C = TNULL;
    for (TUINT32 i = 0; i < uiCount; ++i) {
        if (pFound[i].m_pEntity->GetClass()->IsA(&AEnemy::ms_oClass))
            m_pUnk16C = pFound[i].m_pEntity;
    }
    pChar->Unk7F07B1D0();
}

TFLOAT AGhost::Unk7F080490(TINT a_iUnk)
{
    if (m_iUnk430 != 3)
        Unk7F0D7B20(3);
    Unk7F0803DC(0xC);
    Unk7F084810(0x33, -1.0f);
    // The original returns without loading f1 again.
    return -1.0f;
}

void AGhost::Unk7F07FC00(TINT a_iUnk)
{
    TINT iState = a_iUnk;

    AEnemy::Unk7F07FC00(a_iUnk);
    if (iState == 0) {
        Unk7F0D7B20(3);
        return;
    }
    Unk7F0D7B20(0);
}

void AGhost::Unk7F0D8EE0()
{
    // Not decompiled yet: the original is 0x154 bytes.
}

void AGhost::Unk7F0D9034()
{
    if (m_pUnk460 != TNULL) {
        m_pUnk460->Unk7F229B44();
        m_pUnk460 = TNULL;
    }
}

void AGhost::Unk7F084610()
{
    // The original reads a record in r4 (its words at 0x38 and 0x3C), so
    // slot 16 takes an argument that ANTWorldEntity.h doesn't declare yet.
    // Not decompiled yet: the original is 0x4C bytes.
}

// Inline in the original: emitted after the static initialiser.
inline TINT AGhost::Unk7F08470C()
{
    TINT iResult = 0;

    if (Unk7F0803B8() == TNULL && AEnemy::Unk7F08470C() != 0)
        iResult = 1;
    return iResult;
}

inline TINT AGhost::Unk7F080474() { return m_iUnk434; }

inline void AGhost::Unk7F0D9464(TINT a_iUnk) { m_iUnk434 = a_iUnk; }

inline TFLOAT AGhost::Unk7F080494() { return 2.2f; }

inline TINT AGhost::Unk7F080484() { return 1; }

inline void AGhost::Unk7F0804C4()
{
    ANTCharEntity *pChar = GHOST_CHAR;

    pChar->m_fUnk178 = TUnk80195B28::ms_pSingleton->m_pUnk0->m_fUnk18;
}

inline TFLOAT AGhost::Unk7F07FAB0()
{
    TFLOAT fResult = m_fUnk468;

    if (fResult == 0.0f)
        fResult = GHOST_CHAR->ANTCharEntity::Unk7F07FAB0();
    return fResult;
}
