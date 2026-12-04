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
#include "game/APropBomb.h"
#include "game/AAISteer.h"
#include "game/APlayerEntity.h"
#include "game/TUnk8019599C.h"
#include "game/AProjectilePlanktonPulseGrenade.h"
#include "game/ASSeqController.h"
#include "game/ASSeqState.h"
#include "game/AApplication.h"
#include "game/AModelInstance.h"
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

extern TUnk7F0115C4 *lbl_80195650 __asm__("lbl_80195650");
extern const TFLOAT lbl_801984CC __asm__("lbl_801984CC");
extern TPString8 lbl_80196FE0 __asm__("lbl_80196FE0");
extern TPString8 lbl_80196FE4 __asm__("lbl_80196FE4");
extern TPString8 lbl_8019707C __asm__("lbl_8019707C");
extern TFLOAT lbl_801973EC __asm__("lbl_801973EC");
extern TINT lbl_801973F0 __asm__("lbl_801973F0");
extern const TQuaternion lbl_8012EEC0 __asm__("lbl_8012EEC0");
extern void *lbl_80195B10 __asm__("lbl_80195B10");

static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.017453294f; }

static inline TINT Unk7F05C1C0(AModelInstance *a_pModel, const TCHAR *a_szName)
{
    TString8 sName(a_szName, TNULL);
    return a_pModel->Unk7F05C1C0(sName);
}

APlankton::APlankton()
    : AEnemyBoss(s_strPlankton.m_oString)
{
    // Not decompiled yet: the original is 0x99C bytes.
}

void APlankton::Unk7F084654()
{
    // Not decompiled yet: the original is 0x234 bytes.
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
            ((AProjectilePlanktonPulseGrenade *)m_apUnk4E8[i])->Unk06();
            m_apUnk4E8[i] = TNULL;
        }
    }
}

void APlankton::Unk7F084810(TINT a_iState, TFLOAT a_fTime)
{
    // Not decompiled yet: the original is 0x368 bytes.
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
            m_vUnk460 = (&m_v470)[ARandom::GetSingleton()->m_oRandom.GetInt(6)];
            m_iUnk440 = 0;
            return 1;
        }
        break;
    case 2:
        if (m_iUnk444) {
            m_vUnk460 = m_v470;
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

TINT APlankton::Unk180(TObject &a_rObject, TVector4 *a_pPosition)
{
    // Not decompiled yet: the original is 0x21C bytes.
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

void APlankton::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x514 bytes.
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

void APlankton::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    // Not decompiled yet: the original is 0x220 bytes.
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

void APlankton::Unk7F1088F8()
{
    // Not decompiled yet: the original is 0x278 bytes.
}

void APlankton::Unk7F108B70()
{
    // Not decompiled yet: the original is 0x27C bytes.
}

void APlankton::Unk7F108DEC(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x2CC bytes.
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
            TUnk80195AE0::ms_pSingleton->Unk7F0C4380(4, (&m_v470)[m_iUnk43C], lbl_8012EEC0, 1, 1, TNULL, iRandom,
                                                     TNULL, 1);
        else
            TUnk80195AE0::ms_pSingleton->Unk7F0C4380(5, (&m_v470)[m_iUnk43C], lbl_8012EEC0, 1, 1, TNULL, iRandom,
                                                     TNULL, 1);
        m_iUnk43C++;
        if (--m_iUnk430 <= 0) {
            m_iUnk43C = 0;
            m_iUnk438 = 0;
        }
    }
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
    pBehaviour->InsertAfter(&m_oRoot);
    m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void APlankton::Unk7F0797A4()
{
    APlanktonSchedule *pSchedule = (APlanktonSchedule *)APlanktonSchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(static_cast<ANTCharEntity *>(this));
    pSchedule->m_pUnk0C = static_cast<ANTCharEntity *>(this);
    pSchedule->InsertAfter(&m_oRoot);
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
