// Unit 0x7F10AF08-0x7F111658 (was game/Unk7F10AF08.cpp): ACrocker.
// The wand-wielding boss. The stage changes the pattern of power drains,
// missiles, toy blasts and grunt spawns; the wand has bone-attached effects.

#include <new>
// The original's .rodata has TRenderName.h's message after "bad_alloc".
#include "toshi/TRenderName.h"
// The two strings of this header sit between the TRenderName message and
// the first string this file uses.
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"
#include "game/ACrocker.h"
#include "game/ACrockerBehaviour.h"
#include "game/ACrockerSchedule.h"
#include "game/TUnk7F1FE320.h"
#include "game/AAnimatableObject.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/APlayerEntity.h"
#include "game/ASoundManager.h"
#include "game/APropCrockerValve.h"
#include "game/TUnk80195B1C.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195AE0.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195960.h"
#include "game/TUnk7F111F98.h"
#include "game/TUnk7F16D5C4.h"
#include "game/TUnk7F10F500.h"
#include "game/TUnk7F110914.h"
#include "game/AApplication.h"
#include "game/AAISteer.h"
#include "game/APlayerBehaviour.h"
#include "game/ARandom.h"
#include "game/ASSeqState.h"
#include "toshi/TMatrix44.h"
#include "game/AActorComponent.h"
#include "game/ASSeqController.h"
#include "game/TUnk7F074AB4.h"
#include "game/AModelInstance.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ALetterBoxHudElement.h"
#include "game/AFloatHudElement.h"
#include "game/TUnk80195718.h"
#include "game/AWeaponShrinkGun.h"
#include "game/AParticleSystemGeneric.h"
#include "game/AParticleEmitter.h"
#include "toshi/TMath.h"

// Functions of other units that the code calls but whose class is not known.
class TUnk7F01C4FC;
void Unk7F1C79A4() __asm__("fn_7F1C79A4");
void Unk7F1C7C14() __asm__("fn_7F1C7C14");
// AFadeTransitionState's destructor, called with the delete flag by the
// crocker state's.
void AFadeTransitionStateDtor(void *a_pState, TINT a_iFlag) __asm__("_._20AFadeTransitionState");
TINT Unk7F1C7A24() __asm__("fn_7F1C7A24");
TFLOAT Unk7F312518(TFLOAT a_fValue) __asm__("fn_7F312518");

// The pooled animation and locator names, in the order of the static
// initialiser (all are TPString8Statics in .bss).
TPString8Static s_strCrockerBoss = "crocker_boss";
TPString8Static s_strCrockerIdle = "idle_lp";
TPString8Static s_strCrockerLaugh = "laugh";
TPString8Static s_strCrockerStrafestart = "strafe_start";
TPString8Static s_strCrockerStrafe = "strafe";
TPString8Static s_strCrockerStrafeend = "strafe_end";
TPString8Static s_strCrockerRecharge = "recharge";
TPString8Static s_strCrockerKnockback = "knock_back";
TPString8Static s_strCrockerFlyright = "fly_right";
TPString8Static s_strCrockerFlyleft = "fly_left";
TPString8Static s_strCrockerFallstart = "fall_start";
TPString8Static s_strCrockerFallloop = "fall_loop";
TPString8Static s_strCrockerFallend = "fall_end";
TPString8Static s_strCrockerReturn = "return";
TPString8Static s_strCrockerAttackpowerdrain = "attack_power_drain";
TPString8Static s_strCrockerAttackrapidmissiles = "attack_rapid_missiles";
TPString8Static s_strCrockerAttacktoyblast = "attack_toy_blast";
TPString8Static s_strCrockerAttackspawngrunts = "attack_spawn_grunts";
TPString8Static s_strCrockerSpawngruntfire = "spawn_grunt_fire";
TPString8Static s_strCrockerPowerdrainfireleft = "power_drain_fire_left";
TPString8Static s_strCrockerPowerdrainfireright = "power_drain_fire_right";
TPString8Static s_strCrockerToyblastfire = "toy_blast_fire";
TPString8Static s_strCrockerRapidmissilefire = "rapid_missile_fire";
TPString8Static s_strCrockerKnockbackend = "knockback_end";
TPString8Static s_strCrockerStrafebegincharge = "strafe_begin_charge";

extern "C" void *memset(void *a_pDst, int a_iValue, unsigned int a_uiSize, ...);

// The strafe lines: the number of each line's first point (its
// "Stage%dstrafe_%.2d" entity) and its direction.
struct TUnk80129B00 {
    TUnk80129B00(TINT a_iPoint, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
    {
        memset(this, 0, sizeof(*this));
        m_iPoint = a_iPoint;
        m_vDirection.Set(a_fX, a_fY, a_fZ, 1.0f);
    }

    TINT m_iPoint;             // 0x0
    TUINT8 m_aUnk4[0xC];       // 0x4..0xF
    TVector4 m_vDirection;     // 0x10
};

TUnk80129B00 s_aStrafeLines[3] __asm__("lbl_80129B00") = {
    TUnk80129B00(3, 0.0f, 0.0f, 1.0f),
    TUnk80129B00(4, 0.0f, 0.0f, 1.0f),
    TUnk80129B00(5, 0.0f, 0.0f, 1.0f),
};

extern TFLOAT lbl_801973F8 __asm__("lbl_801973F8");
extern TFLOAT lbl_801973FC __asm__("lbl_801973FC");
extern TPString8 lbl_800E86DC __asm__("lbl_800E86DC");
extern TPString8 lbl_80196EFC __asm__("lbl_80196EFC");
extern TPString8 lbl_80196F08 __asm__("lbl_80196F08");

// The boss's behaviour, through the entity (an inline the original
// expands with its own copy of the base pointer).
static inline ACrockerBehaviour *GetBehaviour(ANTCharEntity *a_pEntity)
{
    return (ACrockerBehaviour *)a_pEntity->m_oComponents.GetBehaviour();
}

// The entity's model, through its animated object (an inline the original
// expands with its own copy of the base pointer).
static inline TRef<AModelInstance> GetModelRef(ANTWorldEntityAnimated *a_pEntity)
{
    return a_pEntity->m_pAnimD0->GetModelRef();
}

// The entity's animated object, through the base pointer.
static inline AAnimatableObject *GetAnim(ANTWorldEntityAnimated *a_pEntity) { return a_pEntity->m_pAnimD0; }

// Sets or clears bit 3 of the entity's flag byte at 0xB8.
static inline void SetUnkB8Bit3(ANTWorldEntity *a_pEntity, TBOOL a_bSet)
{
    if (a_bSet)
        a_pEntity->m_ucUnkB8 |= 8;
    else
        a_pEntity->m_ucUnkB8 &= ~8;
}

extern TPString8 lbl_80196EF0 __asm__("lbl_80196EF0");
extern TPString8 lbl_80196EE4 __asm__("lbl_80196EE4");
extern TUnk80195C20 *lbl_80195C20 __asm__("lbl_80195C20");
extern TUnk80195960 *lbl_80195960 __asm__("lbl_80195960");
TINT g_aCrockerStateVtable[31];
// TUnk7F110C64's vtable (its one function is Unk7F110CF4).
extern TINT lbl_80070448[] __asm__("lbl_80070448");

TClass *ACrocker::GetClass() const { return &ms_oClass; }
TObject *ACrocker::CreateTObject() { return new ACrocker(); }
TObject *ACrocker::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACrocker(); }
void ACrocker::InitialiseClass() {}
void ACrocker::DeinitialiseClass() {}

ACrocker::ACrocker()
    : AEnemyBoss(s_strCrockerBoss.m_oString)
    , m_iUnk410(0)
    , m_iUnk414(0)
    , m_iUnk42C(0)
    , m_iUnk44C(-1)
    , m_pUnk554(TNULL)
    , m_iUnk558(0)
    , m_fUnk568(0.0f)
    , m_iUnk56C(-1)
    , m_oUnk570(0.0f, 1.33f)
    , m_iUnk584(-1)
    , m_iUnk588(-1)
    , m_pUnk58C(TNULL)
    , m_pUnk590(TNULL)
    , m_oUnk5B0(1.2f, 3.0f, 0.3f, 30.0f)
    , m_bUnk630(TTRUE)
    , m_iUnk634(0)
    , m_iUnk638(0)
    , m_pUnk678(TNULL)
    , m_pUnk67C(TNULL)
    , m_iUnk680(-1)
{
    m_pUnk674 = new TUnk7F10F500;
    ANTCharEntity *pChar = this;
    pChar->ANTWorldEntityAnimated::Unk7F08461C(1);
    pChar->Unk7F079494();
    pChar->Unk7F079564();
    pChar->Unk7F082720();
    pChar->Unk7F07A5C4(0);
    pChar->ANTCharEntity::Unk7F082B04(TVector4(1.0f, 2.5f, 0.5f, 1.0f));
    m_iUnk418 = GetModelRef(this)->Unk7F05C1C0(TString8("ch_locatorlhand"));
    m_iUnk41C = GetModelRef(this)->Unk7F05C1C0(TString8("ch_locatorrhand"));
    m_iUnk420 = GetModelRef(this)->Unk7F05C1C0(TString8("ch_locator_wandl"));
    m_iUnk424 = GetModelRef(this)->Unk7F05C1C0(TString8("ch_locator_wandr"));
    m_iUnk56C = GetModelRef(this)->Unk7F05C1C0(TString8("c_pelvis"));

    m_oWand55C = (AModelInstance *)lbl_801958A0->Unk7F05F25C(TString8("crocker_wand"));
    m_oWand560 = (AModelInstance *)lbl_801958A0->Unk7F05F25C(TString8("crocker_wand"));
    m_oWand55C->Unk7F05C010(1);
    m_oWand560->Unk7F05C010(1);
    m_oRecharge564 = (AModelInstance *)lbl_801958A0->Unk7F05F25C(TString8("fx_crockerrecharge"));
    m_oRecharge564->Unk7F05C010(0);
    m_oRecharge564->Unk7F05C808();
    m_oRecharge564->m_uiUnk14 |= 0x10;
    m_oRecharge564->Unk7F05C5A0(0.0f);
    m_oRecharge564->Unk7F05D584(TVector4::VEC_NEGY);
    m_oRecharge564->Unk7F05CEC8(0, 0);
    m_iUnk428 = m_oWand55C->Unk7F05C1C0(TString8("ch_locator_missile"));

    TINT iHealth = g_pUnk80195B1C->m_piUnk0[5];
    pChar->m_iUnk17C = iHealth;
    m_iUnk180 = iHealth;
    m_strUnk8 = "crocker";
    Unk7F0C3B14((TUnk7F01C4FC *)new TUnk7F01B184(static_cast<ANTCharEntity *>(this)));
    AEnemyBoss::Unk7F0BCCC0(1);
    GetAnim(this)->PlayAnimation(s_strCrockerIdle.m_oString);
    m_pUnk404->Unk7F0181B0(0);
    m_iUnk584 = GetModelRef(this)->Unk7F05C1C0(TString8("ch_locatorrfoot"));
    m_iUnk588 = GetModelRef(this)->Unk7F05C1C0(TString8("ch_locatorlfoot"));
    m_pUnk58C = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196EE4, TVector4::VEC_ZERO, TVector4::VEC_POSY, TTRUE);
    m_pUnk590 = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196EE4, TVector4::VEC_ZERO, TVector4::VEC_POSY, TTRUE);
    Unk7F10FFF0();
    m_oComponents.m_pMotor->SetUnk10(0);
    GetModelRef(this)->Unk7F05D948(Unk7F10D084, this);
    m_oUnk5B0.Unk7F1E2310();
    Unk7F0C37D0();
    Unk7F0C3BF4(0x25B);
    Unk7F0C3C08(TUnk80195718::ms_pSingleton->m_pUnkC->m_iUnk00, TUnk80195718::ms_pSingleton->m_pUnkC->m_fUnk04,
                TUnk80195718::ms_pSingleton->m_pUnkC->m_fUnk08);
}

ACrocker::~ACrocker()
{
    Unk7F1104A4(TFALSE);
    {
        AModelInstance *pModel = m_oWand560;
        m_oWand560 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    {
        AModelInstance *pModel = m_oWand55C;
        m_oWand55C = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_oRecharge564 != TNULL) {
        AModelInstance *pModel = m_oRecharge564;
        m_oRecharge564 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_pUnk58C) {
        m_pUnk58C->Unk7F22CF78();
        m_pUnk58C = TNULL;
    }
    if (m_pUnk590) {
        m_pUnk590->Unk7F22CF78();
        m_pUnk590 = TNULL;
    }
    if (m_pUnk678) {
        delete[] m_pUnk678;
        m_pUnk678 = TNULL;
    }
    if (m_pUnk67C) {
        delete m_pUnk67C;
        m_pUnk67C = TNULL;
    }
    Unk7F10E9D8();
    if (m_pUnk674) {
        delete m_pUnk674;
        m_pUnk674 = TNULL;
    }
}

// Helpers built from the object's state flags.
void TUnk7F10F500::Unk7F10F654() { m_iUnkC = 1; }
void TUnk7F10F500::Unk7F10F660() { m_iUnkC = 0; }

void Unk7F110914(TUnk7F110914 *a_pRecord, const TCHAR *a_szName);
void Unk7F110B14(TUnk7F110AD4 *a_pRecord, TUnk7F110914 *a_pValue);
void Unk7F110B24(TUnk7F110AD4 *a_pRecord);

// ---- waypoint-list helpers -----------------------------------------------

static void Unk7F110958(TUnk7F110914 *a_pRecord);
static void Unk7F110988(TUnk7F110914 *a_pRecord, const TCHAR *a_szName);
static void Unk7F111074(TUnk7F111074 *a_pList, TINT a_iFirst, TINT a_iLast);
static TINT Unk7F1110AC(const TUnk7F111074 *a_pList);
static TINT Unk7F1110B4(const TUnk7F111074 *a_pList, TINT a_iIndex);
static void Unk7F1110C0(TUnk7F111074 *a_pList, TINT a_iIndex);
static void Unk7F11051C(ACrocker *a_pBoss);

TFLOAT Unk7F110898(const ACrocker *a_pBoss)
{
    switch (a_pBoss->m_iUnk410) {
    case 2: return 11.5f;
    default: return 8.5f;
    }
}

TUnk7F110914::TUnk7F110914()
    : m_iUnk0(0)
{
}

TUnk7F110914::~TUnk7F110914()
{
    Unk7F110958(this);
}

void Unk7F110914(TUnk7F110914 *a_pRecord, const TCHAR *a_szName)
{
    if (a_pRecord->m_iUnk0 == 0) {
        a_pRecord->m_iUnkD0 = 0;
        Unk7F110988(a_pRecord, a_szName);
        a_pRecord->m_iUnk0 = 1;
    }
}

void Unk7F110958(TUnk7F110914 *a_pRecord)
{
    if (a_pRecord->m_iUnk0)
        a_pRecord->m_iUnk0 = 0;
}

TINT Unk7F110970(const TUnk7F110914 *a_pRecord) { return a_pRecord->m_iUnkD0; }

TVector4 *Unk7F110978(TUnk7F110914 *a_pList, TINT a_iIndex)
{
    return &a_pList->m_avUnk10[a_iIndex];
}

void Unk7F110988(TUnk7F110914 *a_pRecord, const TCHAR *a_szName)
{
    // Not decompiled yet: the original is 0x14C bytes.
}

TUnk7F110AD4::TUnk7F110AD4()
    : m_pUnk0(TNULL), m_pUnk4(TNULL)
{
}

void Unk7F110B14(TUnk7F110AD4 *a_pRecord, TUnk7F110914 *a_pValue) { a_pRecord->m_pUnk0 = a_pValue; }
void Unk7F110B1C(TUnk7F110AD4 *a_pRecord, TUnk7F110B68Node *a_pValue) { a_pRecord->m_pUnk4 = a_pValue; }

void Unk7F110B24(TUnk7F110AD4 *a_pRecord)
{
    Unk7F111074(&a_pRecord->m_oUnk8, 0, Unk7F110970(a_pRecord->m_pUnk0));
}

TBOOL Unk7F110B68(TUnk7F110AD4 *a_pRecord, TVector4 &a_rOut)
{
    // Not decompiled yet: the original is 0xFC bytes.
}

// ---- the state that plays the stage's cut scene --------------------------

TUnk7F110EBC *Unk7F110EBC(TUnk7F110EBC *a_pState, ACrocker *a_pBoss)
{
    Unk7F1C79A4();
    a_pState->m_pUnk0 = (void *)g_aCrockerStateVtable;
    a_pState->m_pUnk64 = a_pBoss;
    return a_pState;
}

// The state's destructor: restores its vtable and passes the delete flag on
// to AFadeTransitionState's.
void Unk7F110F00(TUnk7F110EBC *a_pState, TINT a_iFlag)
{
    a_pState->m_pUnk0 = (void *)g_aCrockerStateVtable;
    AFadeTransitionStateDtor(a_pState, a_iFlag);
}

void Unk7F110F30(TUnk7F110EBC *a_pState)
{
    Unk7F11051C(a_pState->m_pUnk64);
}

void Unk7F110F54()
{
    for (TINT i = 0; i < 4; ++i)
        TUnk7F1FE320::ms_pSingleton->Unk7F1FE384(TUnk80195D14::ms_pSingleton->GetPlayer(i));
}

void Unk7F110FB0()
{
    TINT i = 0;
    Unk7F1C7C14();
    for (; i < 4; ++i)
        TUnk7F1FE320::ms_pSingleton->Unk7F1FE384(TUnk80195D14::ms_pSingleton->GetPlayer(i));
}

TINT Unk7F111010(TFLOAT a_fDeltaTime)
{
    TINT iResult = Unk7F1C7A24();
    g_oTheApp.m_pUnk30->Update(a_fDeltaTime);
    TUnk7F1FE320::ms_pSingleton->Unk7F1FE4A4(a_fDeltaTime);
    return iResult;
}

TUnk7F111074::TUnk7F111074() { SetCount(0); }

void Unk7F111074(TUnk7F111074 *a_pList, TINT a_iFirst, TINT a_iLast)
{
    for (TINT i = 0; i < a_iLast - a_iFirst; ++i)
        *a_pList->At(i) = a_iFirst + i;
    a_pList->SetCount(a_iLast - a_iFirst);
}

TINT Unk7F1110AC(const TUnk7F111074 *a_pList) { return a_pList->Count(); }

TINT Unk7F1110B4(const TUnk7F111074 *a_pList, TINT a_iIndex) { return *a_pList->At(a_iIndex); }

void Unk7F1110C0(TUnk7F111074 *a_pList, TINT a_iIndex)
{
    *a_pList->At(a_iIndex) = *a_pList->At(a_pList->Count() - 1);
    a_pList->SetCount(a_pList->Count() - 1);
}

void ACrocker::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    // Not decompiled yet: the original is 0xF4 bytes.
}

// Not written yet: the original function is still linked from the game bytes.

// Not written yet: the original function is still linked from the game bytes.

// Not written yet: the original function is still linked from the game bytes.

// Not written yet: the original function is still linked from the game bytes.

void ACrocker::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    // Not decompiled yet: the original is 0x14C bytes.
}

void ACrocker::Unk7F084810(TINT a_iState, TFLOAT a_fTime)
{
    // Not decompiled yet: the original is 0x594 bytes.
}

void ACrocker::Unk7F07C2F0(TINT a_iUnk)
{
    // Not decompiled yet: the original is 0x388 bytes.
}

void ACrocker::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    // Near miss: the original keeps this in r31 and the ANTCharEntity part in
    // r30; here they are swapped.
    ANTCharEntity *pChar = this;
    if (pChar->Unk7F084624() == 1) {
        switch (m_iUnk414) {
        case 1:
            if (!pChar->m_pAnimD0->Unk7F020E64(s_strCrockerFlyleft.m_oString))
                pChar->m_pAnimD0->PlayAnimation(s_strCrockerFlyleft.m_oString);
            break;
        case 2:
            if (!pChar->m_pAnimD0->Unk7F020E64(s_strCrockerFlyright.m_oString))
                pChar->m_pAnimD0->PlayAnimation(s_strCrockerFlyright.m_oString);
            break;
        }
    }
}

TVector4 ACrocker::Unk7F0847A8()
{
    TVector4 v = m_vTranslation;
    v.y -= 3.0f;
    return v;
}

APlayerEntity *ACrocker::Unk7F10E47C()
{
    TFLOAT fClosest = lbl_801984EC;
    TINT iClosest = -1;
    APlayerEntity *pClosest = TNULL;
    for (TINT i = 0; i <= 3; i++) {
        TBOOL bTargeted = TFALSE;
        for (TINT j = 0; j < 3; j++) {
            if (m_aiUnk440[j] == i) {
                bTargeted = TTRUE;
                break;
            }
        }
        APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
        if (pPlayer && bTargeted != TTRUE) {
            const TVector4 &rcPosition = m_vTranslation;
            TFLOAT fX = pPlayer->m_vTranslation.x - rcPosition.x;
            TFLOAT fZ = pPlayer->m_vTranslation.z - rcPosition.z;
            TFLOAT fDistanceSq = fX * fX + fZ * fZ;
            if (!(fDistanceSq >= fClosest)) {
                fClosest = fDistanceSq;
                pClosest = pPlayer;
                iClosest = i;
            }
        }
    }
    for (TINT j = 0; j < 3; j++) {
        if (m_aiUnk440[j] == -1) {
            m_aiUnk440[j] = iClosest;
            break;
        }
    }
    return pClosest;
}

// Once every valve of the stage is open (0x178 is 1), moves on: stages 0
// and 1 push the cut-scene state, stage 2 plays "L11_CS2" once.
void ACrocker::Unk7F10E594()
{
    ANTWorldEntity *apValves[4];
    TINT iCount;
    Unk7F10EA60(&iCount, apValves);
    TINT iOpen = 0;
    for (TINT i = 0; i < iCount; i++) {
        if (((APropCrockerValve *)apValves[i])->m_iUnk178 == 1)
            iOpen++;
    }
    if (iOpen < iCount)
        return;
    switch (m_iUnk410) {
    case 0:
    case 1:
        TUnk7F0115C4::ms_pSingleton->Unk7F011918(
            Unk7F110EBC((TUnk7F110EBC *)TMalloc(sizeof(TUnk7F110EBC), TNULL, TNULL, -1), this));
        break;
    case 2:
        if (m_iUnk638 == 0) {
            m_iUnk638 = 1;
            TString8 sName("L11_CS2");
            TUnk7F0115C4::ms_pSingleton->Unk7F011918(new ASSeqState(sName, 1));
            Unk7F1104A4(TFALSE);
        }
        break;
    }
}

void ACrocker::Unk7F10E6CC(TFLOAT a_fDeltaTime)
{
    TVector4 vOffset;
    m_pUnk674->Unk7F10F524(a_fDeltaTime);
    m_pUnk674->Unk7F10F5DC(vOffset);
    TMatrix44 oMatrix = Unk7F083F24();
    // The reference keeps vOffset's address in a register, as the original does.
    TVector4 &rOffset = vOffset;
    TMatrix44::RotateVector(rOffset, oMatrix, rOffset);
    Unk7F084118(m_vUnk610 + rOffset);
}

void ACrocker::Unk7F10E7A8(TINT a_iEffect)
{
    if (m_iUnk558 != a_iEffect || !m_pUnk554) {
        Unk7F10E9D8();
        m_iUnk558 = a_iEffect;
        switch (a_iEffect) {
        case 1:
            m_pUnk554 = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196EFC, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
            break;
        case 2:
            m_pUnk554 = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F08, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
            break;
        case 3:
            m_pUnk554 = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196EF0, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
            break;
        default:
            return;
        }
        Unk7F10E89C();
        if (!m_pUnk554)
            return;
    }
    m_pUnk554->Unk7F22CE88(lbl_80196EFC)->Unk7F233D80();
}

void ACrocker::Unk7F10E89C()
{
    if (!m_pUnk554)
        return;
    TINT iBone;
    switch (m_iUnk558) {
    case 1:
        iBone = m_iUnk41C;
        break;
    case 2:
    case 3:
        iBone = m_iUnk418;
        break;
    default:
        return;
    }
    TVector4 vPosition;
    TMatrix44 oMatrix;
    GetModelRef(this)->Unk7F05C25C(iBone, oMatrix);
    vPosition = oMatrix.GetTranslation();
    m_pUnk554->m_vUnk20 = vPosition;
}

void ACrocker::Unk7F10E9D8()
{
    if (m_pUnk554) {
        m_pUnk554->Unk7F22CF48(0, 1);
        m_pUnk554 = TNULL;
        m_iUnk558 = 0;
    }
}

void ACrocker::Unk7F10EA24()
{
    // Near miss: the original reads m_iUnk17C after loading the slot.
    Unk7F07DA44(m_iUnk17C);
}

void ACrocker::Unk7F10EA60(TINT *a_pCount, ANTWorldEntity **a_pEntities) const
{
    TString8 sName;
    TINT iStage = m_iUnk410;
    for (TINT i = 0; i < 4; ++i) {
        sName.Format("Stage%dvalve_0%d", iStage + 1, i + 1);
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), sName, TNULL);
        a_pEntities[i] = ANTWorldEntity::Unk7F0835F0(oName);
    }
    *a_pCount = 4;
}

void ACrocker::Unk7F10EB40(TINT a_iUnk)
{
    ANTWorldEntity *apValves[4];
    TINT iCount;
    Unk7F10EA60(&iCount, apValves);
    for (TINT i = 0; i < iCount; i++)
        ((APropCrockerValve *)apValves[i])->Unk7F129380(a_iUnk);
}

TBOOL ACrocker::Unk7F10EBA8() const { return m_vUnk610.y <= m_fUnk63C; }
TBOOL ACrocker::Unk7F10EBC4() const
{
    TVector4 vDiff;
    Unk7F10EC74(vDiff);
    vDiff.Substract(m_vUnk610);
    return vDiff.MagnitudeSq() < 0.3f;
}

// The position of this stage's recharge point ("Stage%drecharge").
void ACrocker::Unk7F10EC74(TVector4 &a_rOut) const
{
    static TString8 s_strRechargeName;
    s_strRechargeName.Format("Stage%drecharge", m_iUnk410 + 1);
    ANTWorldEntity *pEntity = ANTWorldEntity::Unk7F0835F0(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), s_strRechargeName, TNULL));
    a_rOut = pEntity->m_vTranslation;
}

// Picks the strafe line whose plane is closest to all four players: for each
// line, the distance of every player from the line's plane plus a twentieth
// of its distance from the line's first point. Returns that point and the
// line's direction.
// Near miss (74 of 210 differ, register allocation): the original keeps
// avPlayers' address relative to avPoints inside the outer loop instead of in
// a register of its own, and only the high half of the table's address.
void ACrocker::Unk7F10ED68(TVector4 &a_rOut1, TVector4 &a_rOut2)
{
    TVector4 avPoints[3];
    for (TINT i = 0; i < 3; i++) {
        TString8 sName;
        sName.Format("Stage%dstrafe_%.2d", m_iUnk410 + 1, s_aStrafeLines[i].m_iPoint + 1);
        ANTWorldEntity *pEntity = ANTWorldEntity::Unk7F0835F0(
            TPString8::Create(TUnk80196050::GetTPString8Pool(), sName, TNULL));
        avPoints[i] = pEntity->m_vTranslation;
    }
    TVector4 avPlayers[4];
    for (TINT j = 0; j < 4; j++)
        avPlayers[j] = TUnk80195D14::ms_pSingleton->GetPlayer(j)->m_vTranslation;
    TVector4 vUp;
    vUp.Set(0.0f, 1.0f, 0.0f, 1.0f);
    TFLOAT fBest = 0.0f;
    TINT iBest = -1;
    for (TINT k = 0; k < 3; k++) {
        TVector4 vNormal;
        vNormal.CrossProduct(s_aStrafeLines[k].m_vDirection, vUp);
        vNormal.Normalise();
        const TVector4 &rcPoint = avPoints[k];
        TFLOAT fPlane = vNormal.Unk7F299154(rcPoint);
        TFLOAT fScore = 0.0f;
        TVector4 *pPlayer = avPlayers;
        for (TINT l = 0; l < 4; l++, pPlayer++) {
            fScore += TMath::Abs(vNormal.Unk7F299154(*pPlayer) - fPlane);
            TVector4 vOffset = *pPlayer - rcPoint;
            fScore += vOffset.Magnitude() * 0.05f;
        }
        if (fScore < fBest || iBest == -1) {
            iBest = k;
            fBest = fScore;
        }
    }
    a_rOut1 = avPoints[iBest];
    a_rOut2 = s_aStrafeLines[iBest].m_vDirection;
}

TBOOL ACrocker::Unk7F10F0B0() const { return (m_vUnk610 - m_vUnk640).MagnitudeSq() >= 0.01f; }
TBOOL ACrocker::Unk7F10F14C() const { return m_fUnk660 >= 40.0f; }
void ACrocker::Unk7F10F16C(TFLOAT a_fValue) { m_fUnk66C = a_fValue; }
TBOOL ACrocker::Unk7F10F174() const { return m_fUnk66C <= 0.0f; }

void Unk7F16F818(TUnk7F16D7CC *a_pShot, const TVector4 &a_rVelocity) __asm__("fn_7F16F818");

// Fires a missile from the wand in a_iHand (0 or 1) along the strafe
// direction, curving it sideways.
void ACrocker::Unk7F10F194(TINT a_iHand)
{
    TVector4 vPosition;
    TMatrix44 oMatrix;
    switch (a_iHand) {
    case 0:
        m_oWand560->Unk7F05C25C(m_iUnk428, oMatrix);
        break;
    case 1:
        m_oWand55C->Unk7F05C25C(m_iUnk428, oMatrix);
        break;
    }
    vPosition = oMatrix.GetTranslation();
    TVector4 vDirection = m_vUnk650;
    vDirection.y = 1.6f;
    vDirection.Normalise();
    vDirection.Multiply(7.5f);
    TUnk7F16D7CC *pShot = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x1D, vPosition, vDirection);
    if (pShot) {
        TVector4 vVelocity;
        switch (a_iHand) {
        case 0:
            vVelocity.CrossProduct(TVector4(0.0f, 1.0f, 0.0f, 1.0f), vDirection);
            break;
        case 1:
            vVelocity.CrossProduct(TVector4(0.0f, -1.0f, 0.0f, 1.0f), vDirection);
            break;
        }
        vVelocity.Normalise();
        vVelocity.Multiply(3.0f);
        vVelocity.Add(m_vUnk650 * 13.0f * 0.3f);
        pShot->m_pUnk44 = (ANTWorldEntity *)this;
        Unk7F16F818(pShot, vVelocity);
    }
}

// Puts the strafe point 20 units below the stage's recharge point.
void ACrocker::Unk7F10F3E4()
{
    TVector4 vRecharge;
    Unk7F10EC74(vRecharge);
    TVector4 vUp;
    switch (m_iUnk410) {
    case 0:
    case 1:
    case 2:
        vUp.Set(0.0f, 1.0f, 0.0f, 1.0f);
        break;
    }
    const TVector4 &rcRecharge = vRecharge;
    m_vUnk610 = rcRecharge - vUp * 20.0f;
}

TUnk7F10F500::TUnk7F10F500()
{
    m_fUnk0 = 0.0f;
    m_fUnk4 = 0.0f;
    m_fUnk8 = 0.0f;
    m_iUnkC = 0;
}

void TUnk7F10F500::Unk7F10F524(TFLOAT a_fDeltaTime)
{
    switch (m_iUnkC) {
    case 0:
        m_fUnk8 -= a_fDeltaTime;
        if (!(m_fUnk8 >= 0.0f))
            m_fUnk8 = 0.0f;
        break;
    case 1:
        m_fUnk8 += a_fDeltaTime;
        if (!(m_fUnk8 <= 1.0f))
            m_fUnk8 = 1.0f;
        break;
    }
    m_fUnk0 += a_fDeltaTime * lbl_801973F8;
    TFLOAT fTwoPi = lbl_801984C8 * 2.0f;
    if (!(m_fUnk0 <= fTwoPi))
        m_fUnk0 -= fTwoPi;
    m_fUnk4 += a_fDeltaTime * lbl_801973FC;
    if (!(m_fUnk4 <= fTwoPi))
        m_fUnk4 -= fTwoPi;
}

void TUnk7F10F500::Unk7F10F5DC(TVector4 &a_rOut)
{
    Unk7F312518(m_fUnk0);
    a_rOut.x = 0.0f;
    a_rOut.y = Unk7F312518(m_fUnk4) * m_fUnk8 * 0.4f;
    a_rOut.z = 0.0f;
    a_rOut.w = 1.0f;
}

void ACrocker::Unk7F10FD78()
{
    TVector4 v;
    AAIBehaviour *pBehaviour = static_cast<ANTWorldEntity &>(*this).m_oComponents.m_pBehaviour;
    static_cast<ACrockerBehaviour *>(pBehaviour)->Unk7F111D2C(v);
    m_vUnk610 = v;
}

void ACrocker::Unk7F10FDD4(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x21C bytes.
}

void ACrocker::Unk7F10FFF0()
{
    // Not decompiled yet: the original is 0x2F8 bytes.
}

void ACrocker::Unk7F1104A4(TBOOL a_bOn)
{
    if (a_bOn == 1) {
        if (m_iUnk680 == -1)
            m_iUnk680 = ASoundManager::ms_pSingleton->Unk7F03CE84(0xA1, *(const TVector3 *)&static_cast<ANTWorldEntity &>(*this).m_vTranslation, -1.0f);
    } else if (m_iUnk680 != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iUnk680);
        m_iUnk680 = -1;
    }
}

// Slot 35 (the level has loaded): the behaviour builds its waypoints, the
// boss moves to its start point, and the three stages' spawn points and
// waypoint records are looked up by name.
void ACrocker::Unk7F084654()
{
    ACrockerBehaviour *pBehaviour = GetBehaviour(this);
    pBehaviour->Unk7F111F98();
    TVector4 vStart;
    pBehaviour->Unk7F111D2C(vStart);
    Unk7F084118(vStart);
    m_vUnk610 = m_vTranslation;

    TString8 oName((T2Allocator *)TNULL);
    m_iUnk450 = 5;
    m_iUnk454 = 5;
    m_iUnk458 = 4;
    for (TINT i = 0; i < m_iUnk450; i++) {
        oName.Format("Stage1spawn_0%d", i + 1);
        ANTWorldEntity *pPoint = ANTWorldEntity::Unk7F0835F0(
            TPString8::Create(TUnk80196050::GetTPString8Pool(), oName, (TBOOL *)TNULL));
        m_aavUnk460[0][i] = pPoint->m_vTranslation;
    }
    for (TINT i = 0; i < m_iUnk454; i++) {
        oName.Format("Stage2spawn_0%d", i + 1);
        ANTWorldEntity *pPoint = ANTWorldEntity::Unk7F0835F0(
            TPString8::Create(TUnk80196050::GetTPString8Pool(), oName, (TBOOL *)TNULL));
        m_aavUnk460[1][i] = pPoint->m_vTranslation;
    }
    for (TINT i = 0; i < m_iUnk458; i++) {
        oName.Format("Stage3spawn_0%d", i + 1);
        ANTWorldEntity *pPoint = ANTWorldEntity::Unk7F0835F0(
            TPString8::Create(TUnk80196050::GetTPString8Pool(), oName, (TBOOL *)TNULL));
        m_aavUnk460[2][i] = pPoint->m_vTranslation;
    }

    TUnk80195AE0::ms_pSingleton->Unk7F0C404C(0, 4);
    TUnk80195AE0::ms_pSingleton->Unk7F0C404C(2, 8);
    TUnk80195AE0::ms_pSingleton->Unk7F0C404C(1, 8);

    m_pUnk678 = new TUnk7F110914[3];
    for (TINT i = 0; i < 3; i++) {
        TString8 oFormat((T2Allocator *)TNULL);
        oFormat.Format("Stage%dspawn_%%.2d", i + 1);
        Unk7F110914(&m_pUnk678[i], oFormat);
    }
    m_pUnk67C = new TUnk7F110AD4;
    Unk7F110B14(m_pUnk67C, m_pUnk678);
    ANTWorldEntityAnimated::Unk7F084654();
}

void ACrocker::Unk7F07BFF8(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0xAC bytes.
}

void ACrocker::Unk7F10D084(void *a_pArg)
{
    ((ACrocker *)a_pArg)->Unk7F084708();
}

void ACrocker::Unk7F083C50()
{
    ANTCharEntity::Unk7F083C50();
    if (m_oRecharge564 != TNULL)
        m_oRecharge564->Unk7F05D8B4();
}

void ACrocker::Unk7F082814(TBOOL a_bOn)
{
    ANTCharEntity::Unk7F082814(a_bOn);
    if (a_bOn) {
        if (!m_pUnk58C)
            m_pUnk58C = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196EE4, TVector4::VEC_ZERO, TVector4::VEC_POSY, TTRUE);
        if (!m_pUnk590)
            m_pUnk590 = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196EE4, TVector4::VEC_ZERO, TVector4::VEC_POSY, TTRUE);
    } else {
        if (m_pUnk58C) {
            m_pUnk58C->Unk7F22CF78();
            m_pUnk58C = TNULL;
        }
        if (m_pUnk590) {
            m_pUnk590->Unk7F22CF78();
            m_pUnk590 = TNULL;
        }
    }
}

void *ACrocker::Unk7F079730()
{
    ACrockerBehaviour *pBehaviour = (ACrockerBehaviour *)ACrockerBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(static_cast<ANTCharEntity *>(this));
    pBehaviour->m_pUnk0C = static_cast<ANTCharEntity *>(this);
    pBehaviour->InsertAfter(&m_oRoot);
    m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void ACrocker::Unk7F0797A4()
{
    ACrockerSchedule *pSchedule = (ACrockerSchedule *)ACrockerSchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(static_cast<ANTCharEntity *>(this));
    pSchedule->m_pUnk0C = static_cast<ANTCharEntity *>(this);
    pSchedule->InsertAfter(&m_oRoot);
    m_oComponents.Unk7F074AB4(pSchedule);
}

void ACrocker::Unk7(TINT a_iMode, void *a_pInstance, TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x150 bytes.
}

static void Unk7F11051C(ACrocker *a_pBoss)
{
    // Not decompiled yet: the original is 0x37C bytes.
}

TUnk7F110C64::TUnk7F110C64(const TVector4 &a_r1, const TVector4 &a_r2, const TVector4 &a_r3)
{
    m_pUnk0 = (void *)lbl_80070448;
    m_vUnk10 = a_r1;
    m_vUnk20 = a_r2;
    m_vUnk30 = a_r3;
}

TBOOL Unk7F110CF4(TUnk7F110C64 *a_pObj, const TVector4 &a_rPos)
{
    // Not decompiled yet: the original is 0x1C8 bytes.
}

TINT Unk7F1115F8() { return 1; }

TClass ACrocker::ms_oClass("ACrocker", &AEnemyBoss::ms_oClass, ACrocker::CreateTObject,
                           ACrocker::CreateTObjectInPlace, ACrocker::InitialiseClass,
                           ACrocker::DeinitialiseClass, 0x10000, sizeof(ACrocker), 16);

inline TINT ACrocker::Unk145() { return 0x18; }

// Slot 6, as ACalamitous's: a scripted sequence takes (a_iUnk1 != 0) or
// gives back control. Taking it saves the transform and which components
// were on in an ASSeqController slot and turns them off; giving it back
// restores them, and the transform unless actor a_iUnk3 keeps its sequence
// position.
TBOOL ACrocker::Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    if (a_iUnk1 != 0) {
        if (FindComponent<AActorComponent>()->m_iUnk10 == 0) {
            m_pUnk2C = ASSeqController::ms_pSingleton->Unk7F23BF28();
            SetUnkB8Bit3(this, Unk7F084614());
            Unk7F084810(5, -1.0f);
            m_pUnk2C->m_oUnk10 = Unk7F083F24();
            Unk7F08461C(1);
            m_iUnk30 = 0;
            TINT i = 0;
            T2SList<ANTEntityComponent>::Iterator end = &m_oRoot;
            for (T2SList<ANTEntityComponent>::Iterator it = m_oRoot.Next(); it != end; it++) {
                m_pUnk2C->m_oUnk50.SetBit(i, it->m_iUnk10);
                it->SetUnk10(0);
                i++;
            }
            FindComponent<AActorComponent>()->SetUnk10(1);
            return TTRUE;
        }
    } else if (FindComponent<AActorComponent>()->m_iUnk10 != 0) {
        m_iUnk30 = 0;
        TINT i = 0;
        T2SList<ANTEntityComponent>::Iterator end = &m_oRoot;
        for (T2SList<ANTEntityComponent>::Iterator it = m_oRoot.Next(); it != end; it++) {
            it->SetUnk10(m_pUnk2C->m_oUnk50.IsBitSet(i));
            i++;
        }
        if (!ASSeqController::ms_pSingleton->Unk7F23B050(a_iUnk3, 0)) {
            Unk7F083FF4(m_pUnk2C->m_oUnk10);
            TVector4 vDirection = m_pUnk2C->m_oUnk10.AsBasisVector4(BASISVECTOR_FORWARD);
            vDirection.w = 1.0f;
            Unk7F085164(&vDirection);
            m_oComponents.m_pMotor->Unk25(vDirection);
            GetAnim(this)->GetModelRef()->Unk7F05BD54(m_vTranslation, Unk7F084050());
        }
        GetAnim(this)->Unk7F0210AC();
        Unk7F084810(2, -1.0f);
        FindComponent<AActorComponent>()->SetUnk10(0);
        ASSeqController::ms_pSingleton->Unk7F23BF64(m_pUnk2C);
        return TTRUE;
    }
    return TFALSE;
}

void ACrocker::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0xAF8 bytes.
}

void ACrocker::Unk7F084708()
{
    // Not decompiled yet: the original is 0x1E0 bytes.
}

void ACrocker::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    // Not decompiled yet: the original is 0x5C0 bytes.
}
