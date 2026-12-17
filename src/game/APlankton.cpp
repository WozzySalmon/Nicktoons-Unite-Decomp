// Unit 0x7F106104-0x7F109C5C: APlankton (include/game/APlankton.h).
#include <new>
#include "game/APlankton.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/ATimmyWeapon.h"
#include "game/AWeaponGhostFist.h"
#include "game/ASoundManager.h"
#include "game/ASSeq.h"
#include "game/TUnk80195960.h"
#include "game/AAnimatableObject.h"
#include "game/AAIPathFinder.h"
#include "game/APlanktonBehaviour.h"
#include "game/APlanktonSchedule.h"
// Nothing here uses it, but its two HAL names follow the "[ERROR]" text in
// the original's .rodata.
#include "toshi/TTextureFactory.h"
#include "game/APropBomb.h"
#include "game/AAISteer.h"
#include "game/APlayerEntity.h"
#include "game/TUnk8019599C.h"
#include "game/AProjectilePlanktonPulseGrenade.h"
#include "game/ASSeqController.h"
#include "game/ASSeqState.h"
#include "game/AApplication.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F2A7624.h"
#include "game/ANamedAnimationSet.h"
#include "game/ARandom.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk7F0C4380.h"
#include "game/TUnk7F16D5C4.h"
#include "game/TUnk80195AE0.h"
#include "game/TUnk80195B1C.h"
#include "game/ACamera.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk80195718.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195C20.h"
#include "toshi/TMath.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"

TPString8Static s_strPlankton = "plankton";
TPString8Static s_strPlanktonIdleLp = "idle_lp";
TPString8Static s_strPlanktonDashIn = "dash_in";
TPString8Static s_strPlanktonDashCharge = "dash_charge";
TPString8Static s_strPlanktonDash = "dash";
TPString8Static s_strPlanktonDashOut = "dash_out";
TPString8Static s_strPlanktonStunnedLoop = "stunned_loop";
TPString8Static s_strPlanktonStunnedIn = "stunned_in";
TPString8Static s_strPlanktonStunnedOut = "stunned_out";
TPString8Static s_strPlanktonStunnedFlinch = "stunned_flinch";
TPString8Static s_strPlanktonClaws = "claws";
TPString8Static s_strPlanktonBlock = "block";
TPString8Static s_strPlanktonSlam = "slam";
TPString8Static s_strPlanktonSlamLand = "slamland";
TPString8Static s_strPlanktonFastMissile = "fastmissile";
TPString8Static s_strPlanktonSlowMissile = "slowmissile";
TPString8Static s_strPlanktonSummon = "summon";
TPString8Static s_strPlanktonFlee = "flee";
TPString8Static s_strPlanktonFleeUp = "fleeup";
TPString8Static s_strPlanktonFleeDown = "fleedown";
TPString8Static s_strPlanktonFleeLand = "fleeland";
TPString8Static s_strPlanktonTurnLeft = "turnleft";
TPString8Static s_strPlanktonTurnRight = "turnright";
TPString8Static s_strPlanktonLaserBeam = "laserbeam";
TPString8Static s_strPlanktonLaserPulseCharge = "laserpulsecharge";
TPString8Static s_strPlanktonLaserPulse = "laserpulse";
TPString8Static s_strPlanktonBubbleBlow = "bubbleblow";
TPString8Static s_strL8CS2 = "L8_CS2";

TDEFINE_CLASS(APlankton, AEnemyBoss, 0x10000, 16);

extern TUnk7F0115C4 *lbl_80195650 __asm__("_t10TSingleton1Z12TUnk7F0115C4.ms_pSingleton");
extern const TFLOAT lbl_801984CC __asm__("lbl_801984CC");
extern TPString8 lbl_80196FE0 __asm__("lbl_80196FE0");
extern TPString8 lbl_80196FE4 __asm__("lbl_80196FE4");
extern TPString8 lbl_8019707C __asm__("lbl_8019707C");
extern TFLOAT lbl_801973EC __asm__("lbl_801973EC");
extern TINT lbl_801973F0 __asm__("lbl_801973F0");
extern const TQuaternion lbl_8012EEC0 __asm__("lbl_8012EEC0");
extern void *lbl_80195B10 __asm__("lbl_80195B10");

static inline TRef<AModelInstance> GetModelRef(ANTWorldEntityAnimated *a_pEntity)
{
    return a_pEntity->m_pAnimD0->GetModelRef();
}

static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.017453294f; }

static inline TINT Unk7F05C1C0(AModelInstance *a_pModel, const TCHAR *a_szName)
{
    TString8 sName(a_szName, TNULL);
    return a_pModel->Unk7F05C1C0(sName);
}

APlankton::APlankton()
    : AEnemyBoss(s_strPlankton.m_oString)
    , m_iUnk428(0)
    , m_iUnk42C(6)
    , m_iUnk430(0)
    , m_iUnk434(0)
    , m_iUnk438(0)
    , m_iUnk43C(0)
    , m_iUnk440(1)
    , m_iUnk444(1)
    , m_iUnk448(0)
    , m_fUnk44C(TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnkE8)
    , m_iUnk450(0)
    , m_vUnk460(TVector4::VEC_ZERO)
    , m_v4D0(TVector4::VEC_ZERO)
    , m_pUnk4E0(TNULL)
    , m_iUnk4E4(0)
    , m_fUnk4F8(0.0f)
    , m_fUnk4FC(0.0f)
    , m_iUnk500(0)
    , m_vUnk690(TVector4::VEC_ZERO)
    , m_fUnk6A0(1.3f)
    , m_pUnk750(TNULL)
    , m_fUnk75C(1.0f)
    , m_fUnk760(0.01f)
    , m_iUnk764(1)
{
    ANTCharEntity *pChar = this;
    pChar->ANTWorldEntityAnimated::Unk7F08461C(1);
    pChar->Unk7F079494();
    pChar->Unk7F079564();
    pChar->Unk7F082720();
    pChar->Unk7F07A5C4(0);
    pChar->ANTCharEntity::Unk7F082B04(TVector4(1.4f, 1.0f, 1.4f, 1.0f));
    pChar->FindComponent<AAIPathFinder>()->m_iUnk1C = 4;
    pChar->m_fUnk158 = 5.5f;
    pChar->m_fUnk15C = 5.5f;
    TINT iHealth = TUnk80195B1C::ms_pUnk80195B1C->m_piUnk0[4];
    pChar->m_iUnk17C = iHealth;
    m_iUnk180 = iHealth;
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(pChar, 5.0f);
    Unk7F0C3B14((TUnk7F01C4FC *)new TUnk7F01CAE0(pChar));
    m_iUnk410 = GetModelRef(this)->Unk7F05C1C0(TString8("ch_l_locator"));
    m_iUnk414 = GetModelRef(this)->Unk7F05C1C0(TString8("ch_r_locator"));
    m_iUnk418 = GetModelRef(this)->Unk7F05C1C0(TString8("ch_l_eye"));
    m_iUnk41C = GetModelRef(this)->Unk7F05C1C0(TString8("ch_r_eye"));
    m_aiUnk420[0] = GetModelRef(this)->Unk7F05C1C0(TString8("mouthl"));
    m_aiUnk420[1] = GetModelRef(this)->Unk7F05C1C0(TString8("mouthr"));
    m_pUnk3B4 = new TUnk7F1E5D34(pChar, 1.8f);
    for (TINT i = 0; i < 4; i++)
        m_apUnk4E8[i] = TNULL;
    for (TINT i = 0; i < 2; i++) {
        m_aUnk510[i].Unk7F1DC960(1, 0.1f, 1.2f, 0.1f);
        m_aUnk510[i].SetOwner(pChar);
    }
    for (TINT i = 0; i < 2; i++)
        m_apUnk754[i] = TNULL;
    Unk7F0BCCC0(1);
    m_oComponents.m_pMotor->SetUnk10(0);
    Unk7F0C37D0();
    Unk7F0C3BF4(0x260);
    Unk7F0C3C08(TUnk80195718::ms_pSingleton->m_pUnk10->m_iUnk00, TUnk80195718::ms_pSingleton->m_pUnk10->m_fUnk04,
                TUnk80195718::ms_pSingleton->m_pUnk10->m_fUnk08);
    TModel *pModel;
    {
        TRef<AModelInstance> oRef(GetModelRef(this));
        pModel = oRef->m_pUnk04->m_pModelInstance->m_pModel;
    }
    // Doubles the radius the model is culled with.
    pModel->GetLOD(0).m_BoundingSphere.m_fRadius *= 2.0f;
    pModel->m_fUnk0C *= 2.0f;
}

// Slot 35: limits the minions to half the spawn count each, and finds the
// floor points, the centre and the alarm light by name.
void APlankton::Unk7F084654()
{
    TString8 oName((T2Allocator *)TNULL);
    ANTWorldEntity *pPoint;
    TUnk80195AE0::ms_pSingleton->Unk7F0C404C(4, m_iUnk42C / 2);
    TUnk80195AE0::ms_pSingleton->Unk7F0C404C(5, m_iUnk42C / 2);
    for (TINT i = 0; i < 6; i++) {
        oName.Format("floorway0%d", i + 1);
        pPoint = ANTWorldEntity::Unk7F0835F0(
            TPString8::Create(TUnk80196050::GetTPString8Pool(), oName, (TBOOL *)TNULL));
        // Near miss (8 of 141 differ): the original adds this before the
        // array offset when it forms the element address.
        TVector4 &rPoint = m_avUnk470[i];
        rPoint = pPoint->m_vTranslation;
        rPoint.w = 1.0f;
    }
    pPoint = ANTWorldEntity::Unk7F0835F0(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "centreway", (TBOOL *)TNULL));
    m_v4D0 = pPoint->m_vTranslation;
    m_vUnk460 = m_v4D0;
    m_pUnk4E0 = ANTWorldEntity::Unk7F0835F0(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "alarmlight01", (TBOOL *)TNULL));
}

void APlankton::Unk7F083C50()
{
    ANTCharEntity::Unk7F083C50();
    for (TINT i = 0; i < 2; i++) {
        if (m_aUnk510[i].IsUnk6CSet())
            m_aUnk510[i].Unk7F1DD880();
    }
}

inline APlankton::~APlankton()
{
    delete m_pUnk3B4;
    for (TINT i = 0; i < 2; i++) {
        if (m_apUnk754[i]) {
            m_apUnk754[i]->Unk7F22CF78();
            m_apUnk754[i] = TNULL;
        }
    }
}

void APlankton::Unk7F106ED4()
{
    for (TINT i = 0; i < 4; i++) {
        if (m_apUnk4E8[i]) {
            m_apUnk4E8[i]->Unk06();
            m_apUnk4E8[i] = TNULL;
        }
    }
}

// Slot 25: entering a state. The time is not used; the base always gets -1.
// The position is read through the ANTCharEntity pointer (so this + 0x10 is
// set up at entry), while case 0x16's virtual call goes through this.
void APlankton::Unk7F084810(TINT a_iState, TFLOAT a_fTime)
{
    ANTCharEntity *pChar = this;
    const TVector4 &rcPosition = pChar->m_vTranslation;
    TVector4 vPosition = rcPosition;
    switch (a_iState) {
    case 0:
    case 1:
        AEnemy::Unk7F084810(2, -1.0f);
        break;
    case 0x78: {
        for (TINT i = 0; i < 2; i++) {
            if (m_apUnk754[i]) {
                m_apUnk754[i]->Unk7F22CF48(0, 1);
                m_apUnk754[i] = TNULL;
            }
        }
        TVector4 vAhead = m_oComponents.m_pMotor->Unk24();
        vAhead.NormaliseXZ();
        vAhead.Multiply(10.0f);
        const TVector4 &rcStart = m_vTranslation;
        TVector4 vDestination = rcStart;
        vDestination.Add(vAhead);
        m_vUnk460 = vDestination;
        m_iUnk444 = 1;
        m_iUnk450++;
        break;
    }
    case 0x79:
        m_vUnk460 = m_avUnk470[0];
        break;
    case 0x16:
        Unk7F084118(m_vUnk460);
        break;
    case 0x1D:
        for (TINT i = 0; i < 2; i++) {
            if (m_apUnk754[i]) {
                m_apUnk754[i]->Unk7F22CF48(0, 1);
                m_apUnk754[i] = TNULL;
            }
        }
        break;
    case 0x1F:
        Unk7F0BE268(1);
        break;
    case 0x20:
        Unk7F0BE268(0);
        break;
    case 0x14:
    case 0x74:
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196FE4, rcPosition, TVector4::VEC_NEGY, TTRUE);
        break;
    case 0x75:
        Unk7F106ED4();
        if (m_iUnk428 == 1 && m_iUnk450 > 0)
            m_vUnk460 = m_avUnk470[ARandom::GetSingleton()->m_oRandom.GetInt(6)];
        break;
    case 0x67:
        m_iUnk440 = 1;
        m_iUnk450++;
        break;
    }
    AEnemy::Unk7F084810(a_iState, -1.0f);
}

TINT APlankton::Unk7F1072A0()
{
    switch (m_iUnk428) {
    case 0:
        m_vUnk460 = m_v4D0;
        if (!(TVector4::DistanceSq(m_vTranslation, m_vUnk460) <= 0.25f)) {
            m_fUnk44C = TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnkE8;
            if (ASSeqController::ms_pSingleton->Unk7F23AC40() == 0)
                Unk7F0C3BC8(0x264, TUnk80195718::ms_pSingleton->m_pUnk10->m_iUnk14);
            return 1;
        }
        break;
    case 1:
        if (m_iUnk440) {
            m_vUnk460 = m_avUnk470[ARandom::GetSingleton()->m_oRandom.GetInt(6)];
            m_iUnk440 = 0;
            return 1;
        }
        break;
    case 2:
        if (m_iUnk444) {
            m_vUnk460 = m_avUnk470[0];
            if (!(TVector4::DistanceSq(m_vTranslation, m_vUnk460) <= 0.25f)) {
                m_iUnk444 = 0;
                return 1;
            }
        }
        break;
    }
    return 0;
}

TFLOAT APlankton::Unk7F080494()
{
    TFLOAT fA = (TFLOAT)m_iUnk180;
    TFLOAT fB = (TFLOAT)m_iUnk17C * 0.5f;
    if (fA >= fB)
        return TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnkEC;
    return TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnkF0;
}

TFLOAT APlankton::Unk7F0C3D00()
{
    return m_fUnk75C;
}

TFLOAT APlankton::Unk7F1074C4() const
{
    return TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnkFC;
}

void APlankton::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (Unk7F0C0840()) {
        AEnemy::Unk7F084650(a_pUnk, a_iUnk, a_pOut);
        Unk7F0BFAB4(s_strPlanktonStunnedFlinch.m_oString);
    }
}

// In state 0x77 a bomb that touches the boss sticks to it.
void APlankton::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (Unk7F084624() == 0x77 && a_rObject.IsA(&APropBomb::ms_oClass)) {
        m_pUnk750 = static_cast<APropBomb *>(&a_rObject);
        m_pUnk750->Unk7F084118(m_vTranslation);
        m_pUnk750->m_iUnk278 = 1;
        Unk180(a_rObject, a_pUnk);
        m_iUnk448 = 1;
    }
}

// Plays the animation for a new state.
void APlankton::Unk7F07C2F0(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x14:
    case 0x16:
        break;
    case 2:
        Unk7F0BFAB4(ARandom::GetSingleton()->m_oRandom.GetInt(2) == 0 ? s_strPlanktonTurnLeft.m_oString
                                                                      : s_strPlanktonTurnRight.m_oString);
        break;
    case 0x76:
        Unk7F0BFAB4(s_strPlanktonDashIn.m_oString);
        break;
    case 0x77:
        Unk7F0BFAB4(s_strPlanktonDashCharge.m_oString);
        break;
    case 0x78:
        Unk7F0BFAB4(s_strPlanktonDash.m_oString);
        break;
    case 0x79:
        Unk7F0BFAB4(s_strPlanktonDashOut.m_oString);
        break;
    case 0x1D:
        Unk7F0BFAB4(s_strPlanktonStunnedIn.m_oString);
        break;
    case 0x1F:
        Unk7F0BFAB4(s_strPlanktonStunnedLoop.m_oString);
        break;
    case 0x1E:
        Unk7F0BFAB4(s_strPlanktonStunnedFlinch.m_oString);
        break;
    case 0x20:
        Unk7F0BFAB4(s_strPlanktonStunnedOut.m_oString);
        break;
    case 0x74:
        Unk7F0BFAB4(s_strPlanktonSlam.m_oString);
        break;
    case 0x67:
        Unk7F0BFAB4(s_strPlanktonFastMissile.m_oString);
        break;
    case 0x68:
        Unk7F0BFAB4(s_strPlanktonSlowMissile.m_oString);
        break;
    case 0x4E:
        Unk7F0BFAB4(s_strPlanktonSummon.m_oString);
        break;
    case 0x75:
        Unk7F0BFAB4(s_strPlanktonFlee.m_oString);
        break;
    default:
        AEnemy::Unk7F07C2F0(a_iUnk);
        break;
    }
}

void APlankton::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    ANTCharEntity::Unk7F083FF4(a_rcTransform);
}

void APlankton::Unk7F084118(const TVector4 &a_rcPosition)
{
    ANTCharEntity::Unk7F084118(a_rcPosition);
}

// Slot 180: a hit from a_pPosition pushes the boss away along the ground
// (unless it is in state 0x1F) and tells the schedule (0x8E).
TINT APlankton::Unk180(TObject &a_rObject, TVector4 *a_pPosition)
{
    if (Unk7F084624() == 0x1F)
        return 0;
    const TVector4 &rcPosition = m_vTranslation;
    TVector4 vAway = rcPosition - *a_pPosition;
    TVector4 vPush = vAway;
    vPush.y = 0.0f;
    vPush.Normalise();
    vPush.Multiply(TUnk8019599C::ms_pSingleton->m_pUnk14->m_fUnk00 / TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk00);
    m_oComponents.m_pMotor->Unk7F0BB154(vPush, TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk00, -15.0f);
    m_oComponents.m_pMotor->Unk7F0BB174(1);
    FindComponent<APlanktonSchedule>()->Unk7F1C1548(0x8E);
    return 1;
}


// The movement state machine: 0 waits at the centre, then dashes (2 once
// health is at least half, otherwise 1); 1 and 2 go back after three dashes.
TINT APlankton::Unk7F107A98()
{
    switch (m_iUnk428) {
    case 0:
        if (!(m_fUnk44C >= 0.0f)) {
            TFLOAT fHealth = (TFLOAT)m_iUnk180;
            TFLOAT fHalf = (TFLOAT)m_iUnk17C * 0.5f;
            m_iUnk428 = !(fHealth >= fHalf) ? 1 : 2;
            m_iUnk434 = 0;
        }
        break;
    case 1:
        if (m_iUnk450 > 3) {
            m_iUnk428 = 2;
            m_iUnk450 = 0;
            m_iUnk440 = 1;
        }
        break;
    case 2:
        if (m_iUnk450 > 3 || m_iUnk448 == 1) {
            m_iUnk428 = 0;
            m_iUnk450 = 0;
            m_iUnk448 = 0;
            m_iUnk444 = 1;
        }
        break;
    }
    return m_iUnk428;
}

// Slot 11: the per-frame update (skipped while a cutscene runs).
// Near miss (323 vs 325 instructions): in the beam loop the original copies
// x, y and z of the position into the end vector, adds, then copies the sum
// into the beam as words with w taken from the position. Assigning the end
// vector instead keeps its address in one more saved register.
void APlankton::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AEnemyBoss::Unk7F082B5C(a_fDeltaTime);
    if (ASSeqController::ms_pSingleton->Unk7F23AC40() == 1)
        return;
    if (lbl_80195B10)
        Unk7F1080C8();
    m_fUnk44C -= a_fDeltaTime;
    for (TINT i = 0; i < 2; i++)
        m_aUnk6B0[i].Unk7F1E8444(a_fDeltaTime);
    Unk7F1E8978(a_fDeltaTime);
    switch (Unk7F084624()) {
    case 0x16: {
        // Turn towards the behaviour's target, or the first floor point.
        ANTWorldEntity *pTarget = (ANTWorldEntity *)((APlanktonBehaviour *)m_oComponents.GetBehaviour())->Unk7F1B9338();
        TVector4 vDirection;
        if (pTarget) {
            const TVector4 &rcPosition = m_vTranslation;
            vDirection = pTarget->m_vTranslation - rcPosition;
        } else {
            const TVector4 &rcPosition = m_vTranslation;
            vDirection = m_avUnk470[0] - rcPosition;
        }
        vDirection.NormaliseXZ();
        m_oComponents.m_pMotor->Unk25(vDirection);
        break;
    }
    case 0x78:
        if (Unk7F108260(a_fDeltaTime))
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196FE0, m_vTranslation, TVector4::VEC_NEGY, TTRUE);
        break;
    case 0x68:
        m_fUnk4F8 -= a_fDeltaTime;
        if (!(m_fUnk4F8 <= 0.0f))
            Unk7F108DEC(a_fDeltaTime);
        break;
    case 0x67: {
        // The beams: their ends swing around the boss while they last.
        TVector4 avStarts[2];
        TMatrix44 aMatrices[2];
        TINT aiEyes[2] = { m_iUnk418, m_iUnk41C };
        for (TINT i = 0; i < 2; i++) {
            if (m_aUnk510[i].IsUnk6CSet()) {
                m_fUnk6A0 -= a_fDeltaTime;
                if (!(m_fUnk6A0 > 0.0f))
                    m_vUnk690.RotateY(a_fDeltaTime * 0.7f);
                const TVector4 &rcPosition = m_vTranslation;
                TVector4 vEnd(rcPosition);
                vEnd.Add(vEnd, m_vUnk690);
                m_aUnk510[i].m_vUnkA0.Set(vEnd.x, vEnd.y, vEnd.z, vEnd.w);
                GetModelRef(this)->Unk7F05C25C(aiEyes[i], aMatrices[i]);
                avStarts[i] = aMatrices[i].GetTranslation();
                m_aUnk510[i].Unk7F1DD090(avStarts[i], a_fDeltaTime);
            } else {
                m_fUnk6A0 = 1.3f;
            }
        }
        break;
    }
    case 0x1D:
        m_fUnk75C -= a_fDeltaTime * 0.5f;
        TMath::Clip(m_fUnk75C, 0.0f, 1.0f);
        break;
    case 0x20:
        m_fUnk75C += a_fDeltaTime * 0.5f;
        TMath::Clip(m_fUnk75C, 0.0f, 1.0f);
        break;
    }
    if (m_iUnk438)
        Unk7F109158(a_fDeltaTime);
    if (m_iUnk428 == 0 && !ASSeqController::ms_pSingleton->Unk7F23AC40())
        Unk7F0C3BC8(0x262, TUnk80195718::ms_pSingleton->m_pUnk10->m_iUnk0C);
}

void APlankton::Unk7F1080C8() {}

// Moves towards the destination; on arrival snaps onto it. Returns whether
// the boss has arrived.
TINT APlankton::Unk7F108260(TFLOAT a_fDeltaTime)
{
    const TVector4 &rcPosition = m_vTranslation;
    TVector4 vStep = m_vUnk460;
    vStep -= rcPosition;
    vStep.ClampLength(a_fDeltaTime * 30.0f);
    vStep.Add(rcPosition);
    Unk7F084118(vStep);
    TINT iArrived = Unk7F108378();
    if (iArrived)
        Unk7F084118(m_vUnk460);
    return iArrived;
}

TINT APlankton::Unk7F108378()
{
    return TVector4::DistanceSq(m_vTranslation, m_vUnk460) <= 0.25f;
}

void APlankton::Unk7F0BCCC0(TINT a_iUnk)
{
    AEnemyBoss::Unk7F0BCCC0(a_iUnk);
    FindComponent<APlanktonSchedule>()->Unk7F1C1548(0x8D);
}

// Slot 46 (defeat): keep the model's forward axis (reversed), drop the
// grenades and start the "L8_CS2" cutscene unless it is already running.
void APlankton::Unk7F084690()
{
    TVector4 vForward;
    TMatrix44 oMatrix;
    m_pAnimD0->GetModelRef()->Unk7F05BDBC(oMatrix);
    vForward = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    vForward.Multiply(-1.0f);
    m_vUnk3C0 = vForward;
    Unk7F106ED4();
    if (!ASSeqController::ms_pSingleton->Unk7F23AC6C(((const TString8 *)s_strL8CS2.m_oString)->m_pBuffer)->m_bUnk3C)
        TUnk7F0115C4::ms_pSingleton->Unk7F011918(new ASSeqState(*(const TString8 *)s_strL8CS2.m_oString, 1));
}

// Animation frame events.
void APlankton::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = (AAnimationBreakpointFrame *)a_pUnk;
    if (!((TObject *)a_pUnk)->IsExactly(&AAnimationBreakpointFrame::ms_oClass))
        return;
    if (pFrame->m_strName == s_strPlanktonSlamLand.m_oString) {
        TUnk80195960::ms_pSingleton->Unk7F071F60(2, 0.1f, 0.4f);
        Unk7F10886C();
    } else if (pFrame->m_strName == s_strPlanktonSummon.m_oString) {
        Unk7F1090DC();
    } else if (pFrame->m_strName == s_strPlanktonLaserBeam.m_oString) {
        Unk7F1088F8();
    } else if (pFrame->m_strName == s_strPlanktonLaserPulseCharge.m_oString) {
        Unk7F108B70();
    } else if (pFrame->m_strName == s_strPlanktonLaserPulse.m_oString) {
        Unk7F1090B8();
    } else if (pFrame->m_strName == s_strPlanktonFleeUp.m_oString) {
        Unk7F084810(0x14, -1.0f);
    } else if (pFrame->m_strName == s_strPlanktonFleeDown.m_oString) {
        Unk7F084810(0x16, -1.0f);
        if (!ASSeqController::ms_pSingleton->Unk7F23AC40())
            Unk7F0C3BC8(0x261, TUnk80195718::ms_pSingleton->m_pUnk10->m_iUnk10);
    } else if (pFrame->m_strName == s_strPlanktonFleeLand.m_oString) {
        TUnk80195960::ms_pSingleton->Unk7F071F60(2, 0.1f, 0.4f);
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196FE4, m_vTranslation, TVector4::VEC_NEGY, TTRUE);
        if (m_iUnk428 == 2)
            Unk7F10886C();
    } else if (pFrame->m_strName == s_strPlanktonBubbleBlow.m_oString) {
        if (m_pUnk750) {
            m_pUnk750->Unk7F1274CC();
            m_pUnk750 = TNULL;
        }
    }
}

// Slam landing: a dust burst under the boss and a shockwave ring in the
// first free slot.
void APlankton::Unk7F10886C()
{
    ANTCharEntity *pChar = this;
    TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196FE0, m_vTranslation, TVector4::VEC_NEGY, TTRUE);
    for (TINT i = 0; i < 2; i++) {
        if (!m_aUnk6B0[i].IsActive()) {
            m_aUnk6B0[i].Unk7F1E7F18(m_vTranslation, pChar->m_pUnk20, pChar);
            break;
        }
    }
}

// Starts a beam from each eye that has none: it runs from the eye to a
// point ahead of the boss, along its movement turned a little.
void APlankton::Unk7F1088F8()
{
    TMatrix44 aMatrices[2];
    TINT aiEyes[2] = { m_iUnk418, m_iUnk41C };
    TINT i = 0;
    ANTCharEntity *pChar = this;
    for (; i < 2 && !m_aUnk510[i].IsUnk6CSet(); i++) {
        pChar->m_pAnimD0->GetModelRef()->Unk7F05C25C(aiEyes[i], aMatrices[i]);
        TVector4 vStart = aMatrices[i].GetTranslation();
        m_vUnk690 = m_oComponents.m_pMotor->Unk24();
        m_vUnk690.Normalise();
        m_vUnk690.RotateY(lbl_801984CC * -0.3f);
        m_vUnk690.Multiply(TUnk80195B1C::ms_pUnk80195B1C->m_pUnk10->m_fUnk78);
        const TVector4 &rcPosition = m_vTranslation;
        TVector4 vEnd = rcPosition;
        vEnd.Add(m_vUnk690);
        m_aUnk510[i].Unk7F1DCDE4(vStart, vEnd);
        ASoundManager::ms_pSingleton->Unk7F03CE84(0x257, vStart.AsVector3(), -1.0f);
    }
}

// Fires four pulse grenades, two from each eye in turn.
void APlankton::Unk7F108B70()
{
    TVector4 avPositions[2];
    TMatrix44 oLeft;
    TMatrix44 oRight;
    TINT aiEyes[2] = { m_iUnk418, m_iUnk41C };
    GetModelRef(this)->Unk7F05C25C(m_iUnk418, oLeft);
    GetModelRef(this)->Unk7F05C25C(m_iUnk41C, oRight);
    oLeft.GetTranslation(avPositions[0]);
    oRight.GetTranslation(avPositions[1]);
    Unk7F106ED4();
    ANTCharEntity *pChar = this;
    for (TINT i = 0; i < 4; i++) {
        TINT iEye = i % 2;
        m_apUnk4E8[i] = (AProjectilePlanktonPulseGrenade *)TUnk80195C20::ms_pSingleton->Unk7F16D5C4(
            0x1F, avPositions[iEye], TVector4::VEC_ZERO);
        if (m_apUnk4E8[i]) {
            m_apUnk4E8[i]->m_pUnk40 = (TUnk7F177094 *)pChar;
            m_apUnk4E8[i]->Unk7F177094(aiEyes[iEye], 0);
            ASoundManager::ms_pSingleton->Unk7F03CE84(0x256, avPositions[iEye].AsVector3(), -1.0f);
        }
    }
}

// Throws the next charged pulse grenade every 0.225 seconds: towards the
// behaviour's target (a little short of it, by up to 2 units of its
// clamped distance), or ahead and upwards when there is none.
void APlankton::Unk7F108DEC(TFLOAT a_fDeltaTime)
{
    ANTCharEntity *pChar = this;
    ANTWorldEntity *pTarget = (ANTWorldEntity *)((APlanktonBehaviour *)m_oComponents.GetBehaviour())->Unk7F1B9338();
    m_fUnk4FC -= a_fDeltaTime;
    if (!(m_fUnk4FC >= 0.0f)) {
        // The original's constant is 0x3E666667, one bit above 0.225f: a
        // folded product (0.15f * 1.5f gives it; the real factors are unknown).
        m_fUnk4FC = 0.15f * 1.5f;
        if (m_apUnk4E8[m_iUnk500] && m_iUnk500 <= 3) {
            TVector4 vVelocity;
            vVelocity = pChar->Unk7F084050();
            if (pTarget) {
                vVelocity.y = -0.5f;
                const TVector4 &rcPosition = m_vTranslation;
                TVector4 vToTarget = pTarget->m_vTranslation;
                vToTarget -= rcPosition;
                TFLOAT fDistance = vToTarget.MagnitudeXZ();
                TMath::Clip(fDistance, 2.0f, 13.0f);
                vVelocity *= ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(fDistance - 2.0f, fDistance);
            } else {
                vVelocity.y = -1.5f;
                vVelocity *= ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(3.0f, 4.0f);
            }
            m_apUnk4E8[m_iUnk500]->Unk7F176360(vVelocity);
            m_apUnk4E8[m_iUnk500] = TNULL;
            m_iUnk500++;
        }
    }
}

void APlankton::Unk7F1090B8()
{
    m_fUnk4F8 = 1.1f;
    m_fUnk4FC = 0.275f;
    m_iUnk500 = 0;
}

void APlankton::Unk7F1090DC()
{
    m_iUnk430 = m_iUnk42C - Unk7F109538();
    if (!m_iUnk4E4) {
        m_pUnk4E0->Unk7F08467C(this, TNULL);
        m_iUnk4E4 = 1;
    }
    m_iUnk434 = 1;
    m_iUnk438 = 1;
}

// Spawns the minions at the waypoints in turn (enemy type 4 at the even
// ones, 5 at the odd ones), each a little later than the one before.
void APlankton::Unk7F109158(TFLOAT a_fDeltaTime)
{
    m_fUnk760 -= a_fDeltaTime;
    if (!(m_fUnk760 > 0.0f)) {
        m_fUnk760 = 1.5f / (TFLOAT)m_iUnk764++;
        TINT iRandom = ARandom::GetSingleton()->m_oRandom.GetInt(2);
        if ((m_iUnk43C & 1) == 0)
            TUnk80195AE0::ms_pSingleton->Unk7F0C4380(4, m_avUnk470[m_iUnk43C], lbl_8012EEC0, 1, 1, TNULL, iRandom,
                                                     TNULL, 1);
        else
            TUnk80195AE0::ms_pSingleton->Unk7F0C4380(5, m_avUnk470[m_iUnk43C], lbl_8012EEC0, 1, 1, TNULL, iRandom,
                                                     TNULL, 1);
        m_iUnk43C++;
        if (--m_iUnk430 <= 0) {
            m_iUnk43C = 0;
            m_iUnk438 = 0;
        }
    }
}

// The original's constants hold 50.0f, pi/180 and 3.2f here that no code
// reads: a function the linker removed, likely a twin of Unk7F109378 with
// 3.2f for its 5.0f (TSTRIPPED, include/toshi/Defines.h). This stand-in gives
// them.
static TSTRIPPED TFLOAT APlankton_StrippedConstants()
{
    return Unk7F312390(DegreesToRadians(50.0f)) * 3.2f;
}

// Animation events: "summon" turns the alarm light back off; a flinch
// while stunned stops the boss and goes back to the stunned loop.
void APlankton::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    if (pFrame->m_strName == s_strPlanktonSummon.m_oString) {
        if (m_iUnk4E4 == 1) {
            m_pUnk4E0->Unk7F08467C(this, TNULL);
            m_iUnk4E4 = 0;
        }
    } else if (pFrame->m_strName == s_strPlanktonStunnedFlinch.m_oString) {
        m_iUnk3BC = -1;
        m_oComponents.m_pMotor->Unk7F0BB174(1);
        Unk7F0BFAB4(s_strPlanktonStunnedLoop.m_oString);
    }
    AEnemy::Unk7F07BB8C(a_pBreakpoint, a_pEntry);
}

void *APlankton::Unk7F079730()
{
    APlanktonBehaviour *pBehaviour = (APlanktonBehaviour *)APlanktonBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(static_cast<ANTCharEntity *>(this));
    pBehaviour->m_pUnk0C = static_cast<ANTCharEntity *>(this);
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void APlankton::Unk7F0797A4()
{
    APlanktonSchedule *pSchedule = (APlanktonSchedule *)APlanktonSchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(static_cast<ANTCharEntity *>(this));
    pSchedule->m_pUnk0C = static_cast<ANTCharEntity *>(this);
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pSchedule);
}

TINT APlankton::Unk7F109538()
{
    return TUnk80195AE0::ms_pSingleton->Unk7F0C4768(5) + TUnk80195AE0::ms_pSingleton->Unk7F0C4768(4);
}

TBOOL APlankton::Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    TBOOL bResult = ANTCharEntity::Unk6(a_iUnk1, a_pUnk2, a_iUnk3);
    if (a_iUnk1 == 0)
        Unk7F08461C(1);
    return bResult;
}

// Per-frame effects by state: bubbles from both mouth corners (0x77), the
// stuck bomb (0x1D) and the beam (0x78).
// Near miss (99 vs 101 instructions): the original copies the entity
// pointer into a second register in every case and indexes both arrays
// with one offset register.
void APlankton::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    ANTCharEntity *pChar = this;
    switch (Unk7F084624()) {
    case 0x77:
        for (TINT i = 0; i < 2; i++) {
            if (!m_apUnk754[i]) {
                TMatrix44 oMatrix;
                pChar->m_pAnimD0->GetModelRef()->Unk7F05C25C(m_aiUnk420[i], oMatrix);
                m_apUnk754[i] = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_8019707C, oMatrix.GetTranslation(),
                                                                         TVector4::VEC_NEGY, TTRUE);
            }
        }
        break;
    case 0x1D:
        if (m_pUnk750)
            m_pUnk750->Unk7F127444();
        break;
    case 0x78:
        Unk7F109378();
        break;
    }
    pChar->ANTCharEntity::Unk7F07C86C(a_fDeltaTime);
}

// Fires the beam: aimed ahead, off to one side (up or down at random)
// and dipped, with a 50-degree spread.
void APlankton::Unk7F109378()
{
    if (lbl_801973F0 == 0) {
        lbl_801973EC = Unk7F312390(DegreesToRadians(50.0f));
        lbl_801973F0 = 1;
    }
    TVector4 vSide;
    TVector4 vUp;
    vUp = ARandom::GetSingleton()->m_oRandom.GetInt(2) == 0 ? TVector4::VEC_NEGY : TVector4::VEC_POSY;
    ANTCharEntity *pChar = this;
    vSide.CrossProduct(pChar->Unk7F084050(), vUp);
    vSide.Normalise();
    vSide.Multiply(TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnkF4);
    TVector4 vForward = pChar->Unk7F084050();
    vForward.Multiply(TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnkF4);
    vSide.Add(vForward);
    vSide.y -= TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnkF4;
    Unk7F0C00D4(pChar->Unk7F084050(), 5.0f, lbl_801973EC, 0x62, 0, vSide);
}

// A -1.0f follows Unk7F109378's constants, read by no code (TSTRIPPED
// stand-in, as above).
static TSTRIPPED TFLOAT APlankton_StrippedConstant()
{
    return -1.0f;
}
