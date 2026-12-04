// Unit 0x7F0FAB60-0x7F0FDE58: AMiniFleabot, the small flying fleabot that
// fires a homing missile and then dashes at its target. The code is in
// include/game/AMiniFleabot.h.

#include <new>
// The original's .rodata has these headers' strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8.h"
#include "toshi/TPString8Static.h"
#include "toshi/TString8.h"
#include "toshi/TMath.h"
#include "toshi/TRef.h"
#include "toshi/TVector2.h"
#include "game/AMiniFleabot.h"
#include "game/AMiniFleabotBehaviour.h"
#include "game/APlayerBehaviour.h"
#include "game/AMiniFleabotSchedule.h"
#include "game/AAIPathFinder.h"
#include "game/AMotorComponent.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F074AB4.h"
#include "game/TUnk7F16D5C4.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F1ACC00.h"
#include "game/TUnk7F1E6E18.h"
#include "game/TUnk7F1F6E64.h"
#include "game/TUnk80195B58.h"
#include "game/TUnk80195C20.h"
#include "game/AAINetwork.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk80195DB8.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk8019599C.h"
#include "game/AProjectileFleabotBomb.h"
#include "game/AProjectile.h"
#include "game/AEntityHash.h"
#include "game/ARandom.h"
#include "game/AEnemyBehaviour.h"
#include "game/AAIWaypoint.h"
#include "game/AShield.h"
#include "game/APropInteractable.h"
#include "game/AIceCube.h"
#include "game/AAnimationBreakpointParticles.h"

extern TPString8 lbl_80197138;
TVector4 Unk7F082C48(ANTWorldEntity *a_pEntity) __asm__("fn_7F082C48");
extern TPString8 lbl_801970CC __asm__("lbl_801970CC");
extern TPString8 lbl_801970D8 __asm__("lbl_801970D8");
extern TPString8 lbl_801970EC __asm__("lbl_801970EC");
extern TPString8 lbl_80196F44 __asm__("lbl_80196F44");
extern TPString8 lbl_801970A0 __asm__("lbl_801970A0");
extern TPString8 lbl_801970A8 __asm__("lbl_801970A8");
extern TPString8 lbl_80196FCC __asm__("lbl_80196FCC");
extern TPString8 lbl_80196F48;
extern TPString8 lbl_80196F14 __asm__("lbl_80196F14");
extern TPString8 lbl_80196F18 __asm__("lbl_80196F18");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
extern TPooledString8 *lbl_80197220 __asm__("lbl_80197220");
extern TPooledString8 *lbl_80197244 __asm__("lbl_80197244");
extern const TFLOAT lbl_801984C8;
extern TINT lbl_80195B08 __asm__("lbl_80195B08");

TDEFINE_CLASS(AMiniFleabot, AEnemy, 0x10000, 16);

AMiniFleabot::AMiniFleabot()
    : AEnemy(lbl_80197138), m_iUnk400(0), m_iUnk404(0), m_iUnk408(0),
      m_iUnk40C(1), m_iUnk410(-1), m_iUnk414(-1), m_pUnk478(TNULL),
      m_fUnk470(0.0f), m_fUnk474(0.0f), m_fUnk484(0.0f), m_fUnk488(0.0f),
      m_fUnk48C(0.0f),
      // The effect's second argument is loaded as an integer, as in
      // AProjectileAirBlastGrenade and AProjectileFreezeRayCharged.
      m_oUnk490(), m_oUnk4B0(lbl_80196F48,
                             *(TINT *)&TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk04,
                             0.25f)
{
    // Not decompiled yet: the original is 0x598 bytes.
}

AMiniFleabot::~AMiniFleabot()
{
    Unk7F0FDB98();
}

// The entity's model, through its animated object (an inline the original
// expands with its own copy of the base pointer).
static inline TRef<AModelInstance> GetModelRef(ANTWorldEntityAnimated *a_pEntity)
{
    return a_pEntity->m_pAnimD0->GetModelRef();
}

static inline TBOOL IsFlagSet(TUINT a_uiFlags, TUINT a_uiFlag) { return (a_uiFlags & a_uiFlag) != 0; }

void AMiniFleabot::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk400 != 0 && m_oUnk420.m_iUnk3C != 0)
        Unk7F0FB6CC(a_fDeltaTime);

    if (IsFlagSet(m_uiUnk3D4, 8) && m_iUnk400 != 0) {
        Unk7F084810(0x63, -1.0f);
        m_oUnk420.m_iUnk3C = 0;
    }

    TVector4 vTarget;
    if (m_pUnk478 != TNULL && m_oComponents.GetBehaviour()->Unk7F1B9338() != TNULL) {
        m_oComponents.GetBehaviour()->Unk7F1B7F84(&vTarget);
        vTarget.Substract(m_vUnk70);
        vTarget.NormaliseXZ();
        TVector4 vForward = Unk7F084050();
        vForward.NormaliseXZ();
        if (vForward.GetAngleBetweenVector(vTarget) > lbl_801984C8 * 0.2f) {
            Unk7F0FBA10();
            ((ANTWorldEntity *)this)->FindComponent<AMiniFleabotSchedule>()->Unk7F1C1548(0x64);
        }
    }

    if (Unk7F084624() == 0x60) {
        m_oComponents.m_pMotor->Unk17(vTarget);
        if (vTarget.y > 0.0f)
            Unk7F084810(0x62, -1.0f);
    } else if (Unk7F084624() == 0x62) {
        Unk7F0BFDC4();
    } else if (Unk7F084624() == 0x63) {
        m_oComponents.m_pMotor->Unk18(TVector4::VEC_ZERO);
    }

    vTarget.Set(0.0f, a_fDeltaTime * 10.0f, 0.0f, 1.0f);
    if (m_pUnk478 != TNULL) {
        m_fUnk470 += a_fDeltaTime;
        if (m_fUnk470 > 5.0f)
            Unk7F0FBA10();
    }
    Unk7F0FD650(a_fDeltaTime);
    AEnemy::Unk7F082B5C(a_fDeltaTime);
}

void AMiniFleabot::Unk7F0FB6CC(TFLOAT a_fDeltaTime)
{
    TFLOAT fLookAhead = 0.0f;
    TVector4 vTarget;
    TUnk7F1ACC00 *pPlanner = &m_oUnk420;
    pPlanner->Unk7F1ACF14(a_fDeltaTime);
    pPlanner->Unk7F1ACF3C(vTarget, fLookAhead);
    if (!(pPlanner->m_fUnk30 <= pPlanner->m_fUnk34)) {
        Unk7F084810(0x63, -1.0f);
        pPlanner->m_iUnk3C = 0;
        return;
    }

    TVector4 vDirection = vTarget - GetTranslation();
    vDirection.Normalise();
    TFLOAT fDistance = TVector4::Distance(GetTranslation(), vTarget) + m_fUnk80;
    TVector4 vStart = Unk7F0847A8() - Unk7F084050() * 0.3f;

    TUnk7F063540Hits oHits;
    oHits.m_iCount = 0;
    TUnk7F0649Hit *pRecord = oHits.m_aHits;
    for (TINT i = 0x100; i != 0; i--, pRecord++) {
        pRecord->m_iUnk0 = 0;
        pRecord->m_iUnk4 = -1;
        pRecord->m_iUnk8 = -1;
        pRecord->m_fUnkC = -1.0f;
        pRecord->m_iUnk10 = 0;
    }

    TUnk7F068444 *pHit1 = TUnk801958E8::GetSingleton()->Unk7F063540(Unk7F0847A8(), vDirection, fDistance, &oHits,
                                                                   m_pUnk20, TNULL, TNULL, -0x93, 4);
    fDistance = TVector4::Distance(GetTranslation(), vTarget) + m_fUnk80;
    TUnk7F068444 *pHit2 = TUnk801958E8::GetSingleton()->Unk7F063540(vStart, vDirection, fDistance, &oHits,
                                                                   m_pUnk20, TNULL, TNULL, -0x93, 4);
    if (pHit1 != TNULL || pHit2 != TNULL || !Unk7F1B713C(&vTarget)) {
        Unk7F084810(0x63, -1.0f);
        m_oUnk420.m_iUnk3C = 0;
    } else {
        Unk7F084118(vTarget);
    }
}

void AMiniFleabot::Unk7F0FBA10()
{
    if (m_pUnk478 != TNULL) {
        m_fUnk470 = 0.0f;
        m_pUnk478->Unk06();
        m_pUnk478 = TNULL;
    }
}

AMiniFleabotBehaviour *AMiniFleabot::Unk7F079730()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    AMiniFleabotBehaviour *pBehaviour =
        static_cast<AMiniFleabotBehaviour *>(AMiniFleabotBehaviour::ms_oClass.CreateObject());

    pBehaviour->Unk10(pChar);
    pBehaviour->m_pUnk0C = pChar;
    pBehaviour->InsertAfter(&m_oRoot);
    pChar->m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void AMiniFleabot::Unk7F0797A4()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    AMiniFleabotSchedule *pSchedule =
        static_cast<AMiniFleabotSchedule *>(AMiniFleabotSchedule::ms_oClass.CreateObject());

    pSchedule->Unk10(pChar);
    pSchedule->m_pUnk0C = pChar;
    pSchedule->InsertAfter(&m_oRoot);
    pChar->m_oComponents.Unk7F074AB4(pSchedule);
}

void AMiniFleabot::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if ((TUINT32)(a_iUnk - 6) > 1 && (m_iUnk400 == 0 || a_iUnk == 0x11))
        AEnemy::Unk7F084650(a_pUnk, a_iUnk, a_pOut);
}

void AMiniFleabot::Unk7F07BE88(TINT a_iUnk, TVector4 &a_rOut)
{
    static TVector4 s_vUnk(lbl_801984C8, 0.5f, 3.5f, 9.0f);
    a_rOut = s_vUnk;
}

void AMiniFleabot::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    if (pFrame->GetClass() == pClass && pFrame->m_strName.m_pPtr == lbl_80197220 && m_pUnk478 != TNULL) {
        TVector4 vVelocity;
        ANTCharEntity *pChar = this;
        ANTWorldEntity *pTarget = (ANTWorldEntity *)m_oComponents.GetBehaviour()->Unk7F1B9338();
        if (pTarget != TNULL) {
            TMatrix44 oMatrix;
            TVector4 vUnused;
            TVector4 vGun;
            {
                TRef<AModelInstance> oModel(GetModelRef(this));
                oModel->Unk7F05C25C(m_iUnk414, oMatrix);
            }
            oMatrix.GetTranslation(vGun);
            vVelocity = (pTarget->GetTranslation() + Unk7F082C48(pTarget)) / 2.0f - vGun;
            TFLOAT fMagnitude = vVelocity.Magnitude();
            vVelocity.Normalise();
            vVelocity.Multiply(fMagnitude * 1.2f);
            vVelocity.y = -5.0f;
        } else {
            TVector4 vDirection = pChar->Unk7F084050() * 6.0f;
            vVelocity = vDirection;
            vVelocity.y = -5.0f;
        }
        m_fUnk470 = 0.0f;
        m_pUnk478->Unk7F181800(vVelocity);
        m_pUnk478 = TNULL;
    }
}

void AMiniFleabot::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    if (pFrame->m_strName.m_pPtr == lbl_80197244)
        static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->Unk7F084810(2, -1.0f);
    AEnemy::Unk7F07BB8C(a_pBreakpoint, a_pEntry);
}

void AMiniFleabot::Unk7F07C2F0(TINT a_iUnk)
{
    if (m_pUnk478 != TNULL)
        Unk7F0FBA10();

    switch (a_iUnk) {
    case 0x65: {
        if (m_pAnimD0->Unk7F020E64(lbl_80196FCC) == 0)
            m_pAnimD0->PlayAnimation(lbl_80196FCC);
        TVector4 vGun;
        TVector4 vDirection;
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(GetModelRef(this));
            oModel->Unk7F05C25C(m_iUnk414, oMatrix);
        }
        ANTCharEntity *pChar = this;
        oMatrix.GetTranslation(vGun);
        vDirection = pChar->Unk7F084050();
        m_pUnk478 = (AProjectileFleabotBomb *)TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x18, vGun, vDirection);
        if (m_pUnk478 != TNULL) {
            m_fUnk470 = 0.0f;
            m_pUnk478->m_pOwner40 = pChar;
            m_pUnk478->FollowBone(m_iUnk414);
        }
        return;
    }
    case 0x60:
        if (m_pAnimD0->Unk7F020E64(lbl_801970EC) == 0)
            m_pAnimD0->PlayAnimation(lbl_801970EC);
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F44, m_vTranslation, TVector4::VEC_NEGY, TTRUE);
        m_vUnk460 = m_vTranslation;
        m_iUnk408 = 0;
        Unk7F0FC574();
        m_iUnk400 = 1;
        return;
    case 0x62:
        if (m_pAnimD0->Unk7F020E64(lbl_801970CC) == 0)
            m_pAnimD0->PlayAnimation(lbl_801970CC);
        return;
    case 0x63: {
        if (m_pAnimD0->Unk7F020E64(lbl_801970D8) == 0)
            m_pAnimD0->PlayAnimation(lbl_801970D8);
        m_iUnk400 = 0;
        TVector4 vFoot;
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(GetModelRef(this));
            oModel->Unk7F05C25C(m_iUnk410, oMatrix);
        }
        oMatrix.GetTranslation(vFoot);
        Unk7F0FD15C();
        m_oComponents.m_pMotor->Unk18(TVector4::VEC_ZERO);
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F44, m_vTranslation, TVector4::VEC_NEGY, TTRUE);
        return;
    }
    case 0x61:
        break;
    }
    AEnemy::Unk7F07C2F0(a_iUnk);
}

void AMiniFleabot::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    switch (Unk7F084624()) {
    case 2:
        m_fUnk474 -= a_fDeltaTime;
        if (!(m_fUnk474 > 0.0f)) {
            if (m_pAnimD0->Unk7F020E64(lbl_801970A0) == 0) {
                m_pAnimD0->PlayAnimation(lbl_801970A0);
                TFLOAT fMin = 2.0f;
                TFLOAT fMax = 6.0f;
                m_fUnk474 = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(fMin, fMax);
            }
        } else if (m_pAnimD0->Unk7F020E64(lbl_801970A8) == 0) {
            m_pAnimD0->PlayAnimation(lbl_801970A8);
        }
        return;
    case 0x65:
        if (m_pAnimD0->Unk7F020E64(lbl_80196FCC) == 1) {
            AAnimatableObject *pAnim = m_pAnimD0;
            pAnim->Unk7F021050(lbl_80196FCC, pAnim->Unk7F020F98(lbl_80196FCC) / g_pUnk80195B58->m_pUnk0->m_fUnk20);
        }
        break;
    }
    AEnemy::Unk7F07C86C(a_fDeltaTime);
}

void AMiniFleabot::Unk7F0FC574()
{
    // Not decompiled yet: the original is 0x9DC bytes.
}

void AMiniFleabot::Unk7F084690()
{
    TUnk80195DB8::GetSingleton()->Unk7F1FF90C(Unk7F0847A8(), lbl_80196F18, lbl_80196F14,
                                               TString8("fx_ddaytrooperexplosion"),
                                               TString8("fx_ddaytrooperexplosionadd"), 0,
                                               TVector4(0.99215698f, 0.55686003f, 0.29803899f, 1.0f), 1, 0.75f);
    Unk7F0FBA10();
    Unk7F08461C(0);
    AEnemy::Unk7F084690();
}

void AMiniFleabot::Unk7F0BCCC0(TINT a_iUnk)
{
    AEnemy::Unk7F0BCCC0(a_iUnk);
    ((ANTWorldEntity *)this)->FindComponent<AMiniFleabotSchedule>()->Unk7F1C1548(0x13);
}

void AMiniFleabot::Unk7F0FD15C()
{
    // Not decompiled yet: the original is 0x4F4 bytes.
}

void AMiniFleabot::Unk7F0FD650(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x548 bytes.
}

void AMiniFleabot::Unk7F0FDB98()
{
    AModelInstance *pShock = m_oModelRefs[0].Get();
    if (pShock) {
        m_oModelRefs[0] = TNULL;
        lbl_801958A0->Unk7F05F410(pShock);
    }
    AModelInstance *pLight = m_oModelRefs[1].Get();
    if (pLight) {
        m_oModelRefs[1] = TNULL;
        lbl_801958A0->Unk7F05F410(pLight);
    }
}

// The original's remaining inline virtuals follow the static initialiser.
inline TINT AMiniFleabot::Unk7F08470C()
{
    TINT iResult = 0;
    if (m_iUnk400 == 0 && AEnemy::Unk7F08470C() != 0)
        iResult = 1;
    return iResult;
}
inline TINT AMiniFleabot::Unk145() { return 0x15; }
inline TBOOL AMiniFleabot::Unk7F080464() { return ((AEnemy *)this)->Unk7F0C0840() ^ 1; }
inline TBOOL AMiniFleabot::Unk7F08046C() { return ((AEnemy *)this)->Unk7F0C0840() ^ 1; }

