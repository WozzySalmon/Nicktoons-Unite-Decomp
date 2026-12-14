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
#include "game/TUnk7F0958F0.h"
#include "game/AFloatHudElement.h"
#include "game/TUnk80195718.h"
#include "game/AWeaponShrinkGun.h"
#include "game/AParticleSystemGeneric.h"
#include "game/AParticleEmitter.h"
#include "game/AProjectileCrockerToyBlast.h"
#include "game/AProjectileCrockerSpawnGrunt.h"
#include "game/AAnimationBreakpointFrame.h"
#include "toshi/TMath.h"

// Functions of other units that the code calls but whose class is not known.
class TUnk7F01C4FC;

TFLOAT Unk7F312518(TFLOAT a_fValue) __asm__("fn_7F312518");

TClass ACrocker::ms_oClass("ACrocker", &AEnemyBoss::ms_oClass, ACrocker::CreateTObject,
                           ACrocker::CreateTObjectInPlace, ACrocker::InitialiseClass,
                           ACrocker::DeinitialiseClass, 0x10000, sizeof(ACrocker), 16);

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

// TMath::PI, read from memory.
extern const TFLOAT lbl_801984C8 __asm__("lbl_801984C8");

// The two turn speeds of TUnk7F10F500 (radians per second), set by the
// static initialiser. As const, Unk7F10F524 reads them in the original's
// order, but our pool then ends with an unreferenced copy of 0.9f and 0.5f
// the original lacks (only matters once the unit links).
extern const TFLOAT lbl_801973F8 __asm__("lbl_801973F8");
const TFLOAT lbl_801973F8 = lbl_801984C8 * 0.9f;

extern const TFLOAT lbl_801973FC __asm__("lbl_801973FC");
const TFLOAT lbl_801973FC = lbl_801984C8 * 0.5f;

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
static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.017453294f; }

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

extern TUnk80195960 *lbl_80195960 __asm__("lbl_80195960");


void Unk7F110914(TUnk7F110914 *a_pRecord, const TCHAR *a_szName);
void Unk7F110B1C(TUnk7F110AD4 *a_pRecord, TUnk7F110B68Node *a_pValue);
TBOOL Unk7F110B68(TUnk7F110AD4 *a_pRecord, TVector4 &a_rOut);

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

TBOOL Unk7F0776EC(TINT a_iUnk) __asm__("fn_7F0776EC");

TINT Unk7F0768D4(TINT a_iUnk) __asm__("fn_7F0768D4");

// AProjectileCrockerPowerDrain::Unk7F16F818 (sets the missile's velocity).
void Unk7F16F818(TUnk7F16D7CC *a_pShot, const TVector4 &a_rVelocity) __asm__("Unk7F16F818__28AProjectileCrockerPowerDrainRC8TVector4");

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

void ACrocker::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (!m_iUnk634)
        Unk7F1104A4(TTRUE);

    switch (Unk7F084624()) {
    case 1:
    case 0x95: {
        TVector4 vMove;
        Unk7F10E9D8();
        ((ACrockerBehaviour *)m_oComponents.GetBehaviour())->Unk7F111D2C(vMove);
        vMove -= m_vUnk610;
        m_fUnk550 += a_fDeltaTime * 15.0f;
        if (!(m_fUnk550 <= 10.0f))
            m_fUnk550 = 10.0f;
        TFLOAT fSpeed = vMove.Magnitude() * 4.0f + 1.0f;
        if (!(fSpeed <= m_fUnk550))
            fSpeed = m_fUnk550;
        vMove.ClampLength(fSpeed * a_fDeltaTime);
        vMove.Add(m_vUnk610);
        vMove.w = 1.0f;
        m_vUnk610 = vMove;
        break;
    }
    case 0x93:
    case 0x94: {
        m_oUnk5B0.Unk7F1E2370(a_fDeltaTime);
        TVector4 vMove = m_vUnk620;
        vMove -= m_vUnk5A0;
        TFLOAT fSpeed = vMove.Magnitude() + 1.0f;
        if (!(fSpeed <= 6.0f))
            fSpeed = 6.0f;
        vMove.ClampLength(fSpeed * a_fDeltaTime);
        vMove.Add(m_vUnk5A0);
        vMove.w = 1.0f;
        m_vUnk5A0 = vMove;

        // The reference gives the original's copy order (x direct, the rest
        // through a pointer).
        const TVector4 &rcOffset = m_oUnk5B0.m_vUnk20;
        TVector4 vOffset = rcOffset;
        vOffset.x *= 5.0f;
        TMatrix44 oMatrix = Unk7F083F24();
        TMatrix44::RotateVector(vOffset, oMatrix, vOffset);
        GetModelRef(this)->Unk7F05C25C(m_iUnk584, oMatrix);
        TVector4 vUp = oMatrix.AsBasisVector4(BASISVECTOR_UP);
        m_vUnk600.Add(vUp * a_fDeltaTime * 30.0f);
        m_vUnk600.ClampLength(10.0f);
        TVector4 vScale;
        vScale.Set(2.0f, 0.5f, 0.5f, 1.0f);
        TMatrix44::RotateVector(vScale, Unk7F083F24(), vScale);
        TVector4 vVelocity = m_vUnk600;
        vVelocity.y *= 0.5f;
        m_vUnk610.Add((vVelocity + vScale) * a_fDeltaTime);
        break;
    }
    case 0x81: {
        if (m_pUnk554) {
            m_pUnk554->Unk7F22CF48(0, 1);
            m_pUnk554 = TNULL;
        }
        TVector4 vMove = m_vUnk620;
        vMove -= m_vUnk610;
        TFLOAT fSpeed = vMove.Magnitude() * 4.0f + 1.0f;
        if (!(fSpeed <= 6.0f))
            fSpeed = 6.0f;
        vMove.ClampLength(fSpeed * a_fDeltaTime);
        vMove.Add(m_vUnk610);
        vMove.w = 1.0f;
        m_vUnk610 = vMove;
        break;
    }
    case 0x96:
    case 0x98:
    case 0x99:
    case 0x9A:
        m_bUnk630 = TFALSE;
        break;
    case 0x97:
        m_bUnk630 = TTRUE;
        break;
    case 0x9B:
        m_vUnk610.y -= a_fDeltaTime * 7.0f;
        break;
    case 0x9C: {
        TVector4 vMove;
        Unk7F10E9D8();
        Unk7F10EC74(vMove);
        vMove -= m_vUnk610;
        m_fUnk550 += a_fDeltaTime * 15.0f;
        if (!(m_fUnk550 <= 10.0f))
            m_fUnk550 = 10.0f;
        TFLOAT fSpeed = vMove.Magnitude() * 4.0f + 1.0f;
        if (!(fSpeed <= m_fUnk550))
            fSpeed = m_fUnk550;
        vMove.ClampLength(fSpeed * a_fDeltaTime);
        vMove.Add(m_vUnk610);
        vMove.w = 1.0f;
        m_vUnk610 = vMove;
        break;
    }
    case 0x9E: {
        Unk7F10E9D8();
        TVector4 vMove = m_vUnk640;
        vMove -= m_vUnk610;
        m_fUnk550 += a_fDeltaTime * 15.0f;
        if (!(m_fUnk550 <= 10.0f))
            m_fUnk550 = 10.0f;
        TFLOAT fSpeed = vMove.Magnitude() * 4.0f + 1.0f;
        if (!(fSpeed <= m_fUnk550))
            fSpeed = m_fUnk550;
        vMove.ClampLength(fSpeed * a_fDeltaTime);
        vMove.Add(m_vUnk610);
        vMove.w = 1.0f;
        m_vUnk610 = vMove;
        break;
    }
    case 0x9F: {
        TVector4 vMove = m_vUnk640 + m_vUnk650 * m_fUnk660;
        m_vUnk610 = vMove;
        if (m_iUnk664)
            m_fUnk660 += a_fDeltaTime * 13.0f;
        break;
    }
    case 0xA0:
        m_fUnk660 += m_fUnk670 * a_fDeltaTime;
        m_fUnk670 -= a_fDeltaTime * 3.25f;
        if (!(m_fUnk670 >= 0.0f))
            m_fUnk670 = 0.0f;
        break;
    case 2:
    case 0x9D:
        break;
    }

    Unk7F10FFF0();
    Unk7F10FDD4(a_fDeltaTime);
    if (m_oComponents.GetUnk14()->m_iUnk10 == 0)
        Unk7F10E6CC(a_fDeltaTime);
    Unk7F07C86C(a_fDeltaTime);
    Unk7F07BFF8(a_fDeltaTime);
    Unk7F10E89C();
    ANTCharEntity *pChar = this;
    if (pChar->m_iUnk294 != 0)
        pChar->Unk7F07D8B4(a_fDeltaTime);
    ((TUnk7F0958F0 *)&m_aUnk304[0xC])->Unk7F095B2C(a_fDeltaTime);
    m_pUnk404->Update(a_fDeltaTime);
    TVector4 vPosition = Unk7F0847A8();
    m_pUnk20->m_vUnk10 = vPosition;
    ANTWorldEntityAnimated::Unk7F082B5C(a_fDeltaTime);
    Unk7F10E594();
    if (!(m_fUnk66C <= 0.0f))
        m_fUnk66C -= a_fDeltaTime;
}

// Slot 144: while the boss is busy, it turns to face the arena's centre.
// Near miss (14 of 43 differ): the original negates m_vTranslation.x
// (fneg) where this subtracts it from 0, and orders the stores differently.
void ACrocker::Unk7F07BFF8(TFLOAT a_fDeltaTime)
{
    if (m_bUnk668) {
        TVector4 vDirection;
        Unk7F0840F0(vDirection);
        vDirection.x = 0.0f;
        vDirection.z = 0.0f;
        vDirection -= GetTranslation();
        vDirection.y = 0.0f;
        vDirection.NormaliseXZ();
        Unk7F085164(vDirection);
    }
}

// Slot 55: puts the two wands on their bones, turned round.
void ACrocker::Unk7F084708()
{
    TMatrix44 oMatrix;
    m_pAnimD0->GetModelRef()->Unk7F05C25C(m_iUnk420, oMatrix);
    oMatrix.Unk7F293218(DegreesToRadians(180.0f));
    m_oWand55C->Unk7F05BBDC(oMatrix);
    GetModelRef(this)->Unk7F05C25C(m_iUnk424, oMatrix);
    oMatrix.Unk7F293218(DegreesToRadians(180.0f));
    m_oWand560->Unk7F05BBDC(oMatrix);
    Unk7F086264();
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
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void ACrocker::Unk7F0797A4()
{
    ACrockerSchedule *pSchedule = (ACrockerSchedule *)ACrockerSchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(static_cast<ANTCharEntity *>(this));
    pSchedule->m_pUnk0C = static_cast<ANTCharEntity *>(this);
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pSchedule);
}

// A hit: outside the attack and knockback states, the first hit after the
// boss was opened up costs it health; at none left the valves close. The
// behaviour hears about every hit.
void ACrocker::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (!Unk7F0776EC(a_iUnk))
        return;
    switch (Unk7F084624()) {
    case 0x81:
    case 0x93:
    case 0x94:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
    case 0x9E:
    case 0x9F:
    case 0xA0:
        return;
    }
    if (!m_bUnk630)
        return;
    m_bUnk630 = TFALSE;
    m_iUnk180 -= Unk7F0768D4(a_iUnk);
    if (m_iUnk180 <= 0) {
        m_iUnk180 = 0;
        Unk7F10EB40(0);
    }
    GetBehaviour(this)->Unk7F1B88AC((TObject *)a_pUnk, a_iUnk, *a_pOut);
}

// Slot 138: the attack animations' fire frames.
void ACrocker::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = (AAnimationBreakpointFrame *)a_pUnk;
    if (!((TObject *)a_pUnk)->IsExactly(&AAnimationBreakpointFrame::ms_oClass))
        return;
    switch (Unk7F084624()) {
    case 0x97:
        // Rapid missiles: from the right hand, backwards along the hand,
        // homing on the closest player nobody else is after.
        if (pFrame->m_strName == s_strCrockerRapidmissilefire.m_oString) {
            TVector4 vPosition;
            TVector4 vDirection;
            TMatrix44 oMatrix;
            GetModelRef(this)->Unk7F05C25C(m_iUnk41C, oMatrix);
            vPosition = oMatrix.GetTranslation();
            vDirection = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
            vDirection.Negate3();
            vDirection.Multiply(10.0f);
            TUnk7F16D7CC *pShot = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x1A, vPosition, vDirection);
            if (pShot) {
                pShot->m_iUnk54 = (TINT)Unk7F10E47C();
                ANTWorldEntity *pEntity = this;
                pShot->m_iUnk50 = (TINT)pEntity;
                Unk7F10E7A8(1);
            }
        }
        break;
    case 0x9F:
        if (pFrame->m_strName == s_strCrockerPowerdrainfireleft.m_oString) {
            Unk7F10F194(0);
        } else if (pFrame->m_strName == s_strCrockerPowerdrainfireright.m_oString) {
            Unk7F10F194(1);
        } else if (pFrame->m_strName == s_strCrockerStrafebegincharge.m_oString) {
            m_iUnk664 = 1;
            Unk7F0C3BC8(0x25C, TUnk80195718::ms_pSingleton->m_pUnkC->m_iUnk0C);
        }
        break;
    case 0x99:
        // Spawns a grunt from the left hand at a free waypoint: any in the
        // first two stages, one past the line in the last.
        if (pFrame->m_strName == s_strCrockerSpawngruntfire.m_oString) {
            TVector4 vPosition;
            TMatrix44 oMatrix;
            GetModelRef(this)->Unk7F05C25C(m_iUnk418, oMatrix);
            vPosition = oMatrix.GetTranslation();
            TUnk80070460 oAnyPoint;
            TUnk7F110C64 oPastLine(vPosition, TVector4(0.0f, -42.0f, 0.0f, 1.0f), TVector4(3.5f, 6.5f, 2.0f, 1.0f));
            switch (m_iUnk410) {
            case 0:
            case 1:
                Unk7F110B1C(m_pUnk67C, &oAnyPoint);
                break;
            case 2:
                Unk7F110B1C(m_pUnk67C, &oPastLine);
                break;
            }
            TVector4 vTarget;
            if (Unk7F110B68(m_pUnk67C, vTarget)) {
                TUnk7F16D7CC *pShot = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x1B, vPosition, TVector4::VEC_ZERO);
                if (pShot) {
                    ((AProjectileCrockerSpawnGrunt *)pShot)->Unk7F170C28(vTarget);
                    pShot->m_pUnk40 = this;
                    Unk7F10E7A8(3);
                    Unk7F0C3BC8(0x25D, TUnk80195718::ms_pSingleton->m_pUnkC->m_iUnk10);
                }
            }
        }
        break;
    case 0x98:
        // The toy blast: from the left hand at the player near the boss.
        if (pFrame->m_strName == s_strCrockerToyblastfire.m_oString) {
            TVector4 vPosition;
            TMatrix44 oMatrix;
            GetModelRef(this)->Unk7F05C25C(m_iUnk418, oMatrix);
            vPosition = oMatrix.GetTranslation();
            TUnk7F16D7CC *pShot = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x1C, vPosition, TVector4::VEC_ZERO);
            if (pShot) {
                ((AProjectileCrockerToyBlast *)pShot)->Unk7F171D3C(
                    TUnk80195D14::ms_pSingleton->Unk7F1C6644(m_vTranslation, 0)->m_vTranslation);
                pShot->m_pUnk44 = this;
                Unk7F10E7A8(2);
            }
        }
        break;
    }
}

// Not written yet: the original function is still linked from the game bytes.

// Not written yet: the original function is still linked from the game bytes.

// Not written yet: the original function is still linked from the game bytes.

// Not written yet: the original function is still linked from the game bytes.

// Animation events: the fall start loops into the fall, the knockback ends
// in state 2 and the strafe start goes on into the strafe.
void ACrocker::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);

    if (Unk7F084624() == 0x93 && pFrame->m_strName == s_strCrockerFallstart.m_oString) {
        GetAnim(this)->PlayAnimation(s_strCrockerFallloop.m_oString);
        GetAnim(this)->Unk7F021050(s_strCrockerFallloop.m_oString, 0.8f);
    } else if (Unk7F084624() == 0x81 && pFrame->m_strName == s_strCrockerKnockback.m_oString) {
        Unk7F084810(2, -1.0f);
    } else if (Unk7F084624() == 0x9F && pFrame->m_strName == s_strCrockerStrafestart.m_oString) {
        GetAnim(this)->PlayAnimation(s_strCrockerStrafe.m_oString);
    } else {
        AEnemy::Unk7F07BB8C(a_pBreakpoint, a_pEntry);
    }
}

// Slot 25: entering a state.
// Near miss (6 of 357 differ): in state 1 the original copies the matrix's
// right vector with r10, r11 and r9 instead of r11, r9 and r10.
void ACrocker::Unk7F084810(TINT a_iState, TFLOAT a_fTime)
{
    m_bUnk668 = TTRUE;
    switch (a_iState) {
    case 0x93:
        // Falls back from the aim point, away from where it faces.
        m_vUnk620 = Unk7F084050();
        m_vUnk620.Negate3();
        m_vUnk620.Multiply(6.0f);
        m_vUnk620.Add(m_vUnk610);
        m_vUnk620.w = 1.0f;
        m_pUnk674->Unk7F10F660();
        m_oUnk5B0.Unk7F1E2310();
        m_vUnk5A0 = m_vUnk610;
        m_vUnk600 = TVector4::VEC_ZERO;
        break;
    case 0x95:
        m_pUnk674->Unk7F10F654();
        m_fUnk550 = 0.0f;
        break;
    case 0x97:
        m_aiUnk440[0] = -1;
        m_aiUnk440[1] = -1;
        m_aiUnk440[2] = -1;
        m_pUnk674->Unk7F10F654();
        break;
    case 0x99:
        Unk7F110B24(m_pUnk67C);
    case 0x96:
    case 0x98:
    case 0x9A:
        m_pUnk674->Unk7F10F654();
        break;
    case 2:
        m_iUnk414 = 0;
        m_bUnk630 = TTRUE;
        m_pUnk674->Unk7F10F654();
        m_bUnk668 = TFALSE;
        break;
    case 1: {
        // Flies left or right, whichever side the behaviour's target is on.
        m_bUnk630 = TTRUE;
        TVector4 vTarget;
        GetBehaviour(this)->Unk7F111D2C(vTarget);
        const TVector4 &rcPosition = m_vTranslation;
        vTarget -= rcPosition;
        vTarget.y = 0.0f;
        vTarget.NormaliseXZ();
        TVector4 vLeft = Unk7F083F24().AsBasisVector4(BASISVECTOR_RIGHT);
        vLeft.Negate3(vLeft);
        if (!(vTarget.Unk7F299154(vLeft) >= 0.0f))
            m_iUnk414 = 2;
        else
            m_iUnk414 = 1;
        m_fUnk550 = 0.0f;
        m_pUnk674->Unk7F10F654();
        break;
    }
    case 0x81:
        m_vUnk620 = Unk7F084050();
        m_vUnk620.Negate3();
        m_vUnk620.Multiply(3.0f);
        m_vUnk620.Add(m_vUnk610);
        m_vUnk620.w = 1.0f;
        m_vUnk620.y -= 1.0f;
        m_pUnk674->Unk7F10F660();
        break;
    case 0x9B: {
        m_pUnk674->Unk7F10F660();
        if (!GetAnim(this)->Unk7F020E64(s_strCrockerIdle.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerIdle.m_oString);
        TFLOAT fDrop = 5.0f;
        if (m_iUnk410 == 2)
            fDrop += fDrop;
        m_bUnk668 = TFALSE;
        m_fUnk63C = m_vTranslation.y - fDrop;
        break;
    }
    case 0x9D:
        m_pUnk674->Unk7F10F654();
        if (!GetAnim(this)->Unk7F020E64(s_strCrockerIdle.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerIdle.m_oString);
        Unk7F10EA24();
        Unk7F10EB40(1);
        m_bUnk668 = TFALSE;
        break;
    case 0x9E:
        Unk7F10ED68(m_vUnk640, m_vUnk650);
        m_vUnk610 = m_vUnk640;
        m_vUnk610.y -= 10.0f;
        break;
    case 0x9F:
        m_fUnk660 = 0.0f;
        m_iUnk664 = 0;
        m_bUnk668 = TFALSE;
        break;
    case 0xA0:
        m_bUnk668 = TFALSE;
        m_fUnk670 = 13.0f;
        break;
    case 0x9C: {
        m_bUnk668 = TFALSE;
        Unk7F085164(TVector4(0.0f, 0.0f, 1.0f, 1.0f));
        Unk7F10F3E4();
        break;
    }
    }
    AEnemy::Unk7F084810(a_iState, a_fTime);
}

// Starts the animation of a new state (unless it is already playing).
void ACrocker::Unk7F07C2F0(TINT a_iState)
{
    switch (a_iState) {
    case 2:
        if (!GetAnim(this)->Unk7F020E64(s_strCrockerIdle.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerIdle.m_oString);
        break;
    case 0x81:
        if (!GetAnim(this)->Unk7F020E64(s_strCrockerKnockback.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerKnockback.m_oString);
        break;
    case 0:
    case 1:
        switch (m_iUnk414) {
        case 1:
            if (!GetAnim(this)->Unk7F020E64(s_strCrockerFlyleft.m_oString))
                GetAnim(this)->PlayAnimation(s_strCrockerFlyleft.m_oString);
            break;
        case 2:
            if (!GetAnim(this)->Unk7F020E64(s_strCrockerFlyright.m_oString))
                GetAnim(this)->PlayAnimation(s_strCrockerFlyright.m_oString);
            break;
        }
        break;
    case 0x93:
        if (!GetAnim(this)->Unk7F020E64(s_strCrockerFallstart.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerFallstart.m_oString);
        break;
    case 0x94:
        if (!GetAnim(this)->Unk7F020E64(s_strCrockerFallend.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerFallend.m_oString);
        break;
    case 0x95:
        if (!GetAnim(this)->Unk7F020E64(s_strCrockerReturn.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerReturn.m_oString);
        break;
    case 0x96:
        if (!GetAnim(this)->Unk7F020E64(s_strCrockerAttackpowerdrain.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerAttackpowerdrain.m_oString);
        break;
    case 0x97:
        if (!GetAnim(this)->Unk7F020E64(s_strCrockerAttackrapidmissiles.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerAttackrapidmissiles.m_oString);
        break;
    case 0x98:
        if (!GetAnim(this)->Unk7F020E64(s_strCrockerAttacktoyblast.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerAttacktoyblast.m_oString);
        break;
    case 0x99:
        if (!GetAnim(this)->Unk7F020E64(s_strCrockerAttackspawngrunts.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerAttackspawngrunts.m_oString);
        break;
    case 0x9A:
        if (!GetAnim(this)->Unk7F020E64(s_strCrockerLaugh.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerLaugh.m_oString);
        break;
    case 0x9F:
        if (!GetAnim(this)->Unk7F020E64(s_strCrockerStrafestart.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerStrafestart.m_oString);
        break;
    case 0xA0:
        if (!GetAnim(this)->Unk7F020E64(s_strCrockerStrafeend.m_oString))
            GetAnim(this)->PlayAnimation(s_strCrockerStrafeend.m_oString);
        break;
    case 0x9D:
        if (!GetAnim(this)->Unk7F020E64(s_strCrockerRecharge.m_oString)) {
            GetAnim(this)->PlayAnimation(s_strCrockerRecharge.m_oString);
            if (m_oRecharge564) {
                m_oRecharge564->Unk7F05C010(1);
                m_fUnk568 = 0.0f;
                Unk7F10FDD4(m_fUnk568);
            }
        }
        break;
    }
}

void ACrocker::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    if (Unk7F084624() == 1) {
        switch (m_iUnk414) {
        case 1:
            if (!GetAnim(this)->Unk7F020E64(s_strCrockerFlyleft.m_oString))
                GetAnim(this)->PlayAnimation(s_strCrockerFlyleft.m_oString);
            break;
        case 2:
            if (!GetAnim(this)->Unk7F020E64(s_strCrockerFlyright.m_oString))
                GetAnim(this)->PlayAnimation(s_strCrockerFlyright.m_oString);
            break;
        }
    }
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
            new TUnk7F110EBC(this));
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
    m_pUnk554->GetEmitter(lbl_80196EFC)->Unk7F233D80();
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
    m_pUnk554->m_vPosition = vPosition;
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
    ANTCharEntity *pChar = this;
    Unk7F07DA44(pChar->m_iUnk17C);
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
            fScore += TMath::Abs(TVector4::DotProduct3(vNormal, *pPlayer) - fPlane);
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

TBOOL ACrocker::Unk7F10F0B0() const { return (m_vUnk610 - m_vUnk640).MagnitudeSq() < 0.3f; }

TBOOL ACrocker::Unk7F10F14C() const { return m_fUnk660 >= 40.0f; }

void ACrocker::Unk7F10F16C(TFLOAT a_fValue) { m_fUnk66C = a_fValue; }

TBOOL ACrocker::Unk7F10F174() const { return m_fUnk66C <= 0.0f; }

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

// Helpers built from the object's state flags.
void TUnk7F10F500::Unk7F10F654() { m_iUnkC = 1; }

void TUnk7F10F500::Unk7F10F660() { m_iUnkC = 0; }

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
            T2SList<ANTEntityComponent>::Iterator end = &m_oComponentList.m_oRoot;
            for (T2SList<ANTEntityComponent>::Iterator it = m_oComponentList.m_oRoot.Next(); it != end; it++) {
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
        T2SList<ANTEntityComponent>::Iterator end = &m_oComponentList.m_oRoot;
        for (T2SList<ANTEntityComponent>::Iterator it = m_oComponentList.m_oRoot.Next(); it != end; it++) {
            it->SetUnk10(m_pUnk2C->m_oUnk50.IsBitSet(i));
            i++;
        }
        if (!ASSeqController::ms_pSingleton->Unk7F23B050(a_iUnk3, 0)) {
            Unk7F083FF4(m_pUnk2C->m_oUnk10);
            TVector4 vDirection = m_pUnk2C->m_oUnk10.AsBasisVector4(BASISVECTOR_FORWARD);
            vDirection.w = 1.0f;
            Unk7F085164(vDirection);
            m_oComponents.m_pMotor->Unk25(vDirection);
            GetAnim(this)->GetModelRef()->Unk7F05BD54(m_vTranslation, Unk7F084050());
        }
        GetAnim(this)->KillAllAnimations();
        Unk7F084810(2, -1.0f);
        FindComponent<AActorComponent>()->SetUnk10(0);
        ASSeqController::ms_pSingleton->Unk7F23BF64(m_pUnk2C);
        return TTRUE;
    }
    return TFALSE;
}

void ACrocker::Unk7F10FD78()
{
    TVector4 v;
    AAIBehaviour *pBehaviour = static_cast<ANTWorldEntity &>(*this).m_oComponents.m_pBehaviour;
    static_cast<ACrockerBehaviour *>(pBehaviour)->Unk7F111D2C(v);
    m_vUnk610 = v;
}

// Updates the recharge effect: it fades in over the first second, stays,
// fades out until 3.66 seconds and then stops. It follows the pelvis.
void ACrocker::Unk7F10FDD4(TFLOAT a_fDeltaTime)
{
    if (m_oRecharge564 && (m_oRecharge564->m_uiUnk14 & 1)) {
        // A direct (not virtual) call through a reference keeps the
        // member's address in a register, as the original does.
        TUnk7F1F6E64 &rFade = m_oUnk570;
        rFade.TUnk7F1F6E64::Unk7F1F6ED4(a_fDeltaTime);
        m_oRecharge564->Unk7F05CFAC(rFade.m_fUnk0, 0, rFade.m_fUnk4, 0);
        m_fUnk568 += a_fDeltaTime;
        TFLOAT fAlpha = 0.0f;
        if (!(m_fUnk568 > 1.0f))
            fAlpha = 1.0f - (1.0f - m_fUnk568);
        else if (!(m_fUnk568 > 3.0f))
            fAlpha = 1.0f;
        else if (!(m_fUnk568 > 3.66f))
            fAlpha = 1.0f - (m_fUnk568 - 3.0f) * 1.5151513f;
        else
            m_oRecharge564->Unk7F05C010(0);
        m_oRecharge564->Unk7F05C5A0(fAlpha);
        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        GetModelRef(this)->Unk7F05C25C(m_iUnk56C, oMatrix);
        m_oRecharge564->Unk7F05BEC0(oMatrix.GetTranslation());
    }
}

// Keeps the two shield effects on the feet, blowing down along each foot.
// Near miss (4 of 190 differ): the original loads the 1.0f into f11, not f12.
void ACrocker::Unk7F10FFF0()
{
    if (m_pUnk58C) {
        TVector4 vDown;
        TMatrix44 oMatrix;
        m_pAnimD0->GetModelRef()->Unk7F05C25C(m_iUnk584, oMatrix);
        m_pUnk58C->m_vPosition = oMatrix.GetTranslation();
        vDown = oMatrix.AsBasisVector4(BASISVECTOR_UP);
        vDown.Negate3();
        vDown.w = 1.0f;
        m_pUnk58C->GetEmitter(lbl_80196EE4)->m_pUnkC->m_vUnk90 = vDown;
    }
    if (m_pUnk590) {
        TVector4 vDown;
        TMatrix44 oMatrix;
        m_pAnimD0->GetModelRef()->Unk7F05C25C(m_iUnk588, oMatrix);
        m_pUnk590->m_vPosition = oMatrix.GetTranslation();
        vDown = oMatrix.AsBasisVector4(BASISVECTOR_UP);
        vDown.Negate3();
        vDown.w = 1.0f;
        m_pUnk590->GetEmitter(lbl_80196EE4)->m_pUnkC->m_vUnk90 = vDown;
    }
}

TVector4 ACrocker::Unk7F0847A8()
{
    TVector4 v = m_vTranslation;
    v.y -= 3.0f;
    return v;
}

// Slot 7: a script's move instruction (mode 2) walks the boss towards the
// instruction's point at up to 3 units a second; it is done once the boss is
// within 0.1 of it on the ground plane.
TBOOL ACrocker::Unk7(TINT a_iMode, void *a_pInstance, TFLOAT a_fDeltaTime)
{
    if (a_iMode == 2) {
        const TFLOAT *pfData = (const TFLOAT *)a_pInstance;
        TVector4 vMove(pfData[3], pfData[4], pfData[5], 1.0f);
        ANTWorldEntity *pEntity = this;
        vMove.Multiply(-1.0f);
        vMove.x = -vMove.x;
        const TVector4 &rcPosition = pEntity->m_vTranslation;
        vMove -= rcPosition;
        if (!(vMove.MagnitudeSqXZ() >= 0.010000001f)) {
            m_iUnk30 = 0;
            return TTRUE;
        }
        vMove.ClampLength(a_fDeltaTime * 3.0f);
        vMove.Add(rcPosition);
        Unk7F084118(vMove);
        return TFALSE;
    }
    return ANTCharEntity::Unk7(a_iMode, a_pInstance, a_fDeltaTime);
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

// The end of a stage's cut scene: clears the players' teleports, resets the
// three spawners, moves the four players to the next stage's spawn points
// and moves the boss on to that stage.
// Near miss (register allocation): the original works out iStage + 2 once for
// the first spawn point and again, kept, for the other three.
static void Unk7F11051C(ACrocker *a_pBoss)
{
    TString8 sName;
    TINT iOldStage = a_pBoss->m_iUnk410;
    if (TUnk80195D14::ms_pSingleton->m_apPlayers[2]->m_pUnk44C)
        TUnk80195D14::ms_pSingleton->m_apPlayers[2]->Unk7F0A5E1C();
    if (TUnk80195D14::ms_pSingleton->m_apPlayers[3]->m_pUnk44C)
        TUnk80195D14::ms_pSingleton->m_apPlayers[3]->Unk7F0A5E1C();
    if (TUnk80195D14::ms_pSingleton->m_apPlayers[0]->m_pUnk44C)
        TUnk80195D14::ms_pSingleton->m_apPlayers[0]->Unk7F0A5E1C();
    if (TUnk80195D14::ms_pSingleton->m_apPlayers[1]->m_pUnk44C)
        TUnk80195D14::ms_pSingleton->m_apPlayers[1]->Unk7F0A5E1C();
    TUnk80195AE0::ms_pSingleton->Unk7F0C4894(0);
    TUnk80195AE0::ms_pSingleton->Unk7F0C4894(2);
    TUnk80195AE0::ms_pSingleton->Unk7F0C4894(1);
    lbl_80195960->m_iUnk178 = 1;
    switch (a_pBoss->m_iUnk410) {
    case 0:
    case 1: {
        ANTWorldEntity *pSpawn;
        TINT iStage = a_pBoss->m_iUnk410;
        sName.Format("Stage%dbobspawn", iStage + 2);
        pSpawn = ANTWorldEntity::Unk7F0835F0(TPString8::Create(TUnk80196050::GetTPString8Pool(), sName, TNULL));
        TUnk80195D14::ms_pSingleton->m_apPlayers[2]->Unk7F084118(pSpawn->m_vTranslation);
        sName.Format("Stage%ddannyspawn", iStage + 2);
        pSpawn = ANTWorldEntity::Unk7F0835F0(TPString8::Create(TUnk80196050::GetTPString8Pool(), sName, TNULL));
        TUnk80195D14::ms_pSingleton->m_apPlayers[3]->Unk7F084118(pSpawn->m_vTranslation);
        sName.Format("Stage%djimmyspawn", iStage + 2);
        pSpawn = ANTWorldEntity::Unk7F0835F0(TPString8::Create(TUnk80196050::GetTPString8Pool(), sName, TNULL));
        TUnk80195D14::ms_pSingleton->m_apPlayers[0]->Unk7F084118(pSpawn->m_vTranslation);
        sName.Format("Stage%dtimmyspawn", iStage + 2);
        pSpawn = ANTWorldEntity::Unk7F0835F0(TPString8::Create(TUnk80196050::GetTPString8Pool(), sName, TNULL));
        TUnk80195D14::ms_pSingleton->m_apPlayers[1]->Unk7F084118(pSpawn->m_vTranslation);
        ((ACrockerBehaviour *)a_pBoss->m_oComponents.GetBehaviour())->Unk7F111DEC(iStage + 1);
        a_pBoss->Unk7F10FD78();
        a_pBoss->Unk7F10EA24();
        a_pBoss->m_iUnk410 = iStage + 1;
        break;
    }
    }
    if (a_pBoss->m_iUnk410 != iOldStage)
        Unk7F110B14(a_pBoss->m_pUnk67C, &a_pBoss->m_pUnk678[a_pBoss->m_iUnk410]);
}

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

// Reads the positions of the entities a_szFormat names (with 1, 2, ...)
// until one is missing.
void Unk7F110988(TUnk7F110914 *a_pRecord, const TCHAR *a_szFormat)
{
    a_pRecord->m_iUnkD0 = 0;
    TString8 sName;
    for (TINT i = 0;; i++) {
        sName.Format(a_szFormat, i + 1);
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), sName, TNULL);
        ANTWorldEntity *pEntity = TNULL;
        if (oName.GetString8().Length() != 0) {
            ANTWorldEntity *pFound = ANTWorldEntity::Unk7F0835F0(oName);
            if (pFound)
                pEntity = pFound;
        }
        if (!pEntity)
            break;
        pEntity->Unk7F0840F0(a_pRecord->m_avUnk10[a_pRecord->m_iUnkD0++]);
    }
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

// Takes random waypoints out of the list until one passes the record's test
// and returns its position; TFALSE once the list is empty.
TBOOL Unk7F110B68(TUnk7F110AD4 *a_pRecord, TVector4 &a_rOut)
{
    TUnk7F111074 *pList = &a_pRecord->m_oUnk8;
    for (;;) {
        if (!Unk7F1110AC(pList))
            return TFALSE;
        TINT iPick = ARandom::GetSingleton()->m_oRandom.GetInt(Unk7F1110AC(pList));
        TINT iIndex = Unk7F1110B4(pList, iPick);
        Unk7F1110C0(pList, iPick);
        if (a_pRecord->m_pUnk4 && a_pRecord->m_pUnk4->Unk7F110CF4(*Unk7F110978(a_pRecord->m_pUnk0, iIndex))) {
            a_rOut = *Unk7F110978(a_pRecord->m_pUnk0, iIndex);
            return TTRUE;
        }
    }
}

TUnk7F110C64::TUnk7F110C64(const TVector4 &a_r1, const TVector4 &a_r2, const TVector4 &a_r3)
{
    m_vUnk10 = a_r1;
    m_vUnk20 = a_r2;
    m_vUnk30 = a_r3;
}

// Accepts a position unless the vertical plane through m_vUnk10 and it
// separates m_vUnk10 from m_vUnk20 by more than the box m_vUnk30 allows.
TBOOL TUnk7F110C64::Unk7F110CF4(const TVector4 &a_rcPosition)
{
    TVector4 vDiff = a_rcPosition - m_vUnk10;
    TVector4 vNormal;
    vNormal.CrossProduct(vDiff, TVector4::VEC_POSY);
    vNormal.Normalise();
    TFLOAT fStart = m_vUnk10.Unk7F299154(vNormal);
    TVector4 vSide;
    vSide.CrossProduct(vNormal, TVector4::VEC_POSY);
    TFLOAT fSideStart = vSide.Unk7F299154(m_vUnk10);
    TFLOAT fSideEnd = vSide.Unk7F299154(a_rcPosition);
    TVector4 vAbs;
    vAbs.Abs4(vNormal);
    TFLOAT fExtent = vAbs.Unk7F299154(m_vUnk30);
    if (TMath::Abs(vNormal.Unk7F299154(m_vUnk20) - fStart) > fExtent)
        return TTRUE;
    vAbs.Abs4(vSide);
    fExtent = TMath::Abs(vAbs.Unk7F299154(m_vUnk30));
    TFLOAT fToStart = vSide.Unk7F299154(m_vUnk20) - fSideStart;
    if (TMath::Abs(fToStart) > fExtent)
        return TTRUE;
    TFLOAT fToEnd = vSide.Unk7F299154(m_vUnk20) - fSideEnd;
    if (TMath::Abs(fToEnd) > fExtent)
        return TTRUE;
    return fToStart * fToEnd > 0.0f;
}

// ---- the state that plays the stage's cut scene --------------------------

TUnk7F110EBC::TUnk7F110EBC(ACrocker *a_pBoss)
{
    m_pUnk64 = a_pBoss;
}

TUnk7F110EBC::~TUnk7F110EBC() {}

void TUnk7F110EBC::Unk28()
{
    Unk7F11051C(m_pUnk64);
}

void TUnk7F110EBC::Unk29()
{
    for (TINT i = 0; i < 4; ++i)
        TUnk7F1FE320::ms_pSingleton->Unk7F1FE384(TUnk80195D14::ms_pSingleton->GetPlayer(i));
}

void TUnk7F110EBC::OnInsertion()
{
    TINT i = 0;
    AFadeTransitionState::OnInsertion();
    for (; i < 4; ++i)
        TUnk7F1FE320::ms_pSingleton->Unk7F1FE384(TUnk80195D14::ms_pSingleton->GetPlayer(i));
}

TBOOL TUnk7F110EBC::OnUpdate(TFLOAT a_fDeltaTime)
{
    TBOOL bResult = AFadeTransitionState::OnUpdate(a_fDeltaTime);
    g_oTheApp.m_pUnk30->Unk7F21F4C8(a_fDeltaTime);
    TUnk7F1FE320::ms_pSingleton->Unk7F1FE4A4(a_fDeltaTime);
    return bResult;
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

inline TINT ACrocker::Unk145() { return 0x18; }

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT ACrocker_StrippedConstant()
{
    return -1.0f;
}

// 0.9f and 0.5f end the original's .rodata, after the static initialiser's
// strings: constants of inline functions the linker removed (written out
// with the class's vtable; TSTRIPPED drops the code).
inline TFLOAT ACrocker::UnkStrippedConstant1() { return 0.9f; }
inline TFLOAT ACrocker::UnkStrippedConstant2() { return 0.5f; }
