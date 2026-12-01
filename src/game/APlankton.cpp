// Unit 0x7F106104-0x7F109C5C: APlankton (include/game/APlankton.h).
#include <new>
#include "game/APlankton.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/ATimmyWeapon.h"
#include "game/AWeaponGhostFist.h"
#include "game/ASoundManager.h"
#include "game/TUnk7F23AC6C.h"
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

static TPString8Static s_strPlankton = "plankton";
static TPString8Static s_strIdleLp = "idle_lp";
static TPString8Static s_strDashIn = "dash_in";
static TPString8Static s_strDashCharge = "dash_charge";
static TPString8Static s_strDash = "dash";
static TPString8Static s_strDashOut = "dash_out";
static TPString8Static s_strStunnedLoop = "stunned_loop";
static TPString8Static s_strStunnedIn = "stunned_in";
static TPString8Static s_strStunnedOut = "stunned_out";
static TPString8Static s_strStunnedFlinch = "stunned_flinch";
static TPString8Static s_strClaws = "claws";
static TPString8Static s_strBlock = "block";
static TPString8Static s_strSlam = "slam";
static TPString8Static s_strSlamLand = "slamland";
static TPString8Static s_strFastMissile = "fastmissile";
static TPString8Static s_strSlowMissile = "slowmissile";
static TPString8Static s_strSummon = "summon";
static TPString8Static s_strFlee = "flee";
static TPString8Static s_strFleeUp = "fleeup";
static TPString8Static s_strFleeDown = "fleedown";
static TPString8Static s_strFleeLand = "fleeland";
static TPString8Static s_strTurnLeft = "turnleft";
static TPString8Static s_strTurnRight = "turnright";
static TPString8Static s_strLaserBeam = "laserbeam";
static TPString8Static s_strLaserPulseCharge = "laserpulsecharge";
static TPString8Static s_strLaserPulse = "laserpulse";
static TPString8Static s_strBubbleBlow = "bubbleblow";
static TPString8Static s_strL8CS2 = "L8_CS2";

TDEFINE_CLASS(APlankton, AEnemyBoss, 0x10000, 16);

extern TUnk80195AE0 *lbl_80195AE0 __asm__("lbl_80195AE0");
extern TUnk7F0115C4 *lbl_80195650 __asm__("lbl_80195650");
extern const TFLOAT lbl_801984CC __asm__("lbl_801984CC");
extern ASSeqController *lbl_80195F00 __asm__("lbl_80195F00");
extern TPString8 lbl_80196FE0 __asm__("lbl_80196FE0");
extern TPString8 lbl_80196FE4 __asm__("lbl_80196FE4");
extern TPString8 lbl_8019707C __asm__("lbl_8019707C");
extern TFLOAT lbl_801973EC __asm__("lbl_801973EC");
extern TINT lbl_801973F0 __asm__("lbl_801973F0");
extern const TQuaternion lbl_8012EEC0 __asm__("lbl_8012EEC0");
extern void *lbl_80195B10 __asm__("lbl_80195B10");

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
    // Not decompiled yet: the original is 0x68 bytes.
}

inline APlankton::~APlankton()
{
    // Not decompiled yet: the original is 0x100 bytes.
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
            if (lbl_80195F00->Unk7F23AC40() == 0)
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
    // Not decompiled yet: the original is 0x78 bytes.
}

void APlankton::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    // Not decompiled yet: the original is 0xD8 bytes.
}

void APlankton::Unk7F07C2F0(TINT a_iUnk)
{
    // Not decompiled yet: the original is 0x210 bytes.
}

void APlankton::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    ANTCharEntity::Unk7F083FF4(a_rcTransform);
}

void APlankton::Unk7F084118(const TVector4 &a_rcPosition)
{
    ANTCharEntity::Unk7F084118(a_rcPosition);
}

TINT APlankton::Unk180(void *a_pUnk)
{
    // Not decompiled yet: the original is 0x21C bytes.
}

TINT APlankton::Unk7F107A98()
{
    // Not decompiled yet: the original is 0x11C bytes.
}

void APlankton::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x514 bytes.
}

void APlankton::Unk7F1080C8() {}

TINT APlankton::Unk7F108260(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x118 bytes.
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

void APlankton::Unk7F084690()
{
    // Not decompiled yet: the original is 0x1B0 bytes.
}

void APlankton::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    // Not decompiled yet: the original is 0x220 bytes.
}

void APlankton::Unk7F10886C()
{
    // Not decompiled yet: the original is 0x8C bytes.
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
    // Not decompiled yet: the original is 0x7C bytes.
}

void APlankton::Unk7F109158(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x148 bytes.
}

void APlankton::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    // Not decompiled yet: the original is 0xD8 bytes.
}

void *APlankton::Unk7F079730()
{
    // Not decompiled yet: the original is 0x78 bytes.
}

void APlankton::Unk7F0797A4()
{
    // Not decompiled yet: the original is 0x74 bytes.
}

TINT APlankton::Unk7F109538()
{
    return lbl_80195AE0->Unk7F0C4768(5) + lbl_80195AE0->Unk7F0C4768(4);
}

TBOOL APlankton::Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    TBOOL bResult = ANTCharEntity::Unk6(a_iUnk1, a_pUnk2, a_iUnk3);
    if (a_iUnk1 == 0)
        Unk7F08461C(1);
    return bResult;
}

void APlankton::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x194 bytes.
}

void APlankton::Unk7F109378()
{
    // Not decompiled yet: the original is 0x1C0 bytes.
}
