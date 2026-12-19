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
#include "game/AGndMotorComponent.h"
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
#include "game/TUnk7F068444.h"
#include "game/AAINode.h"
#include "game/AAnimationBreakpointParticles.h"

extern TPString8 lbl_80197138;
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
      m_oUnk490(0.5f, 0.0f), m_oUnk4B0(lbl_80196F48, TUnk8019599C::ms_pSingleton->m_pUnk34->m_iUnk04, 0.25f)
{
    m_oModelRefs[0] = TNULL;
    m_oModelRefs[1] = TNULL;

    ANTWorldEntityAnimated::Unk7F08461C(1);
    Unk7F079494();
    Unk7F079564();
    Unk7F082720();
    Unk7F07A5C4(0);
    ANTCharEntity::Unk7F082B04(TVector4(0.4f, 0.3f, 0.4f, 1.0f));
    FindComponent<AAIPathFinder>()->m_iUnk1C = 4;
    ANTCharEntity *pChar = this;
    pChar->m_fUnk158 = 6.0f;
    pChar->m_fUnk15C = 6.0f;
    pChar->m_iUnk17C = g_pUnk80195B58->m_pUnk0->m_iUnk0;
    m_iUnk180 = pChar->m_iUnk17C;
    FindComponent<AMotorComponent>()->Unk13(6.0f);
    m_oUnk84.Set(2, TFALSE);
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimD0->GetModelRef());
        m_iUnk414 = oModel->Unk7F05C1C0(TString8("ch_locator_gun"));
    }
    {
        TRef<AModelInstance> oModel(pChar->m_pAnimD0->GetModelRef());
        m_iUnk410 = oModel->Unk7F05C1C0(TString8("c_r_foot"));
    }
    m_oUnk300.Set(1, TFALSE);
    m_oUnk300.Set(2, TFALSE);
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(pChar, 0.85f);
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

// Makes the bomb follow one of its owner's bones. Not an inline member of
// AProjectileFleabotBomb: that unit would then emit a copy of it.
static inline void FollowBone(AProjectileFleabotBomb *a_pBomb, TINT a_iBone)
{
    a_pBomb->m_iUnk50 = 1;
    a_pBomb->m_iUnk54 = a_iBone;
}

void AMiniFleabot::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk400 != 0 && m_oUnk420.m_iUnk3C != 0)
        Unk7F0FB6CC(a_fDeltaTime);

    if (IsFlagSet(m_oUnk3D4.m_Values[0], 8) && m_iUnk400 != 0) {
        Unk7F084810(0x63, -1.0f);
        m_oUnk420.m_iUnk3C = 0;
    }

    TVector4 vTarget;
    if (m_pUnk478 != TNULL && m_oComponents.GetBehaviour()->Unk7F1B9338() != TNULL) {
        m_oComponents.GetBehaviour()->Unk7F1B7F84(&vTarget);
        vTarget.Substract(GetTranslation());
        vTarget.NormaliseXZ();
        TVector4 vForward;
        vForward = Unk7F084050();
        vForward.NormaliseXZ();
        if (!(vForward.GetAngleBetweenVector(vTarget) <= lbl_801984C8 * 0.2f)) {
            Unk7F0FBA10();
            ((ANTWorldEntity *)this)->FindComponent<AMiniFleabotSchedule>()->Unk7F1C1548(0x64);
        }
    }

    if (Unk7F084624() == 0x60) {
        m_oComponents.m_pMotor->Unk17(vTarget);
        if (!(vTarget.y <= 0.0f))
            Unk7F084810(0x62, -1.0f);
    } else if (Unk7F084624() == 0x62) {
        Unk7F0BFDC4();
    } else if (Unk7F084624() == 0x63) {
        m_oComponents.m_pMotor->Unk18(TVector4::VEC_ZERO);
    }

    vTarget.Set(0.0f, a_fDeltaTime * 10.0f, 0.0f, 1.0f);
    if (m_pUnk478 != TNULL) {
        m_fUnk470 += a_fDeltaTime;
        if (!(m_fUnk470 <= 5.0f))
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
    TFLOAT fDistance = TVector4::Distance(GetTranslation(), vTarget) + GetUnk80();
    TVector4 vStart = Unk7F0847A8() - Unk7F084050() * 0.3f;

    TUnk7F063540Hits oHits;

    TUnk7F068444 *pHit1 = TUnk801958E8::GetSingleton()->Unk7F063540(Unk7F0847A8(), vDirection, fDistance, &oHits,
                                                                   GetUnk20(), TNULL, TNULL, -0x93, 4);
    fDistance = TVector4::Distance(GetTranslation(), vTarget) + GetUnk80();
    TUnk7F068444 *pHit2 = TUnk801958E8::GetSingleton()->Unk7F063540(vStart, vDirection, fDistance, &oHits,
                                                                   GetUnk20(), TNULL, TNULL, -0x93, 4);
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
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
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
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    pChar->m_oComponents.Unk7F074AB4(pSchedule);
}

void AMiniFleabot::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if ((TUINT32)(a_iUnk - 6) > 1 && (m_iUnk400 == 0 || a_iUnk == 0x11))
        AEnemy::Unk7F084650(a_pUnk, a_iUnk, a_pOut);
}

void AMiniFleabot::Unk7F07BE88(TINT a_iUnk, TVector4 &a_rOut)
{
    // A plain four-float aggregate: its brace initialiser has a non-constant
    // member, so the guarded initialiser clears it with memset first.
    struct Values {
        TFLOAT x, y, z, w;
    };
    static Values s_oValues = { lbl_801984C8, 0.5f, 3.5f, 9.0f };
    a_rOut = reinterpret_cast<TVector4 &>(s_oValues);
}

void AMiniFleabot::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    if (pFrame->GetClass() == pClass && pFrame->m_strName.GetPtr() == lbl_80197220 && m_pUnk478 != TNULL) {
        TVector4 vVelocity;
        ANTCharEntity *pChar = this;
        ANTWorldEntity *pTarget = (ANTWorldEntity *)m_oComponents.GetBehaviour()->Unk7F1B9338();
        if (pTarget != TNULL) {
            TMatrix44 oMatrix;
            // FRAMEGAP: the original's frame has a 16-byte slot here
            // (0x58), before vGun, that no instruction touches. An unused
            // local here matches but is not written (no padding locals);
            // see docs/prodg_notes.md "Frame gaps".
            TVector4 vGun;
            {
                TRef<AModelInstance> oModel(GetModelRef(this));
                oModel->Unk7F05C25C(m_iUnk414, oMatrix);
            }
            oMatrix.GetTranslation(vGun);
            vVelocity = (pTarget->GetTranslation() + pTarget->Unk7F082C48()) / 2.0f - vGun;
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
    if (pFrame->m_strName.GetPtr() == lbl_80197244)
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
            FollowBone(m_pUnk478, m_iUnk414);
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
    TVector4 vTarget;
    if (m_iUnk404 == 1) {
        Unk7F0BFD58(&vTarget);
        m_iUnk404 = 0;
    } else {
        TFLOAT fDistance = 1.0f;
        ANTCharEntity *pChar = this;
        TVector4 vDirection;
        TVector4 vSearch;
        vDirection = pChar->Unk7F084050();
        AAINode *pBest = TNULL;
        if (m_oComponents.GetBehaviour()->Unk7F1B9338() != TNULL) {
            m_oComponents.GetBehaviour()->Unk7F1B7F84(&vDirection);
            vDirection.Substract(m_vTranslation);
            fDistance = vDirection.MagnitudeXZ();
            vDirection.NormaliseXZ();
        }

        TFLOAT fSide;
        if (m_iUnk408 != 0)
            fSide = -1.0f;
        else
            fSide = 1.0f;

        if (fDistance < g_pUnk80195B58->m_pUnk4->m_fUnk4) {
            vSearch = m_vTranslation -
                      vDirection * (g_pUnk80195B58->m_pUnk4->m_fUnk8 * 0.5f - fDistance) * fSide;
        } else if (fDistance < g_pUnk80195B58->m_pUnk0->m_fUnk4) {
            vSearch = m_vTranslation + vDirection * fDistance * fSide;
        } else {
            vSearch = m_vTranslation + vDirection * g_pUnk80195B58->m_pUnk0->m_fUnk4 * fSide;
        }

        AAINetwork::ClosestNodes::Iterator it;
        AAINetwork::ClosestNodes::Iterator itEnd;
        AAINetwork::ClosestNodes &rNodes = AAINetwork::GetSingleton()->GetClosestNodes2(
            vSearch, lbl_80195B08, g_pUnk80195B58->m_pUnk0->m_fUnk4, 0xFF);
        itEnd = rNodes.End();
        it = rNodes.Begin();
        for (; it != itEnd; ++it) {
            // FRAMEGAP: the original keeps 0x50 and 0x60 busy through this
            // body without touching them (two 16-byte locals no instruction
            // uses), so its vStart reuses 0x70 and the vStart sum's
            // temporaries get new slots after oHits (0x1488, 0x1498); here
            // vStart takes 0x50 and every later slot is 0x20 lower.
            // The hash search loop below is also rotated differently: here
            // GCC's loop-end rotation (stmt.c, 30 insns) takes the break
            // with the test, so the loop is not strength-reduced; the
            // original's body is at least two RTL insns longer before the
            // break (an inline accessor for the result's entity plus
            // TObject::IsA gives the original's loop).
            AAINode *pNode = it.Value().pNode;
            TUINT32 uiCount;
            AEntityHashResult *apFound = AEntityHash::ms_pSingleton->Unk7F075B94(&pNode->m_vPosition, &uiCount, 0.5f,
                                                                                 TNULL, 0, 500, 0);
            TBOOL bOccupied = TFALSE;
            TBOOL bGround = TFALSE;
            for (TUINT32 i = 0; i < uiCount; i++) {
                if (apFound[i].m_pEntity->GetClass()->IsA(&ANTCharEntity::ms_oClass)) {
                    bOccupied = TTRUE;
                    break;
                }
            }

            TFLOAT fLength = 0.1f;
            TUnk7F063540Hits oHits;
            TVector4 vStart = pNode->m_vPosition + TVector4::VEC_NEGY * 0.05f;
            if (TUnk801958E8::ms_pSingleton->Unk7F063540(vStart, TVector4::VEC_POSY, fLength, &oHits, TNULL, TNULL,
                                                         1, 0x40, 0x27) != TNULL)
                bGround = TTRUE;

            if (bOccupied || !bGround)
                continue;
            if (TVector4::DistanceXZ(pNode->m_vPosition, m_vTranslation) >=
                g_pUnk80195B58->m_pUnk0->m_fUnk4 * 1.5f)
                continue;

            TVector4 vNode = pNode->m_vPosition;
            m_iUnk40C = 1;
            TVector4 vGravity(0.0f, g_pUnk80195B58->m_pUnk0->m_fUnk8, 0.0f, 1.0f);
            TFLOAT fHeight =
                TVector4::DistanceXZ(vNode, m_vTranslation) / g_pUnk80195B58->m_pUnk0->m_fUnk4 + 2.0f;
            m_oUnk420.SetTimeScale(0.7f);
            m_oUnk420.Unk7F1ACD90(vGravity, m_vTranslation, vNode,
                                  TMath::Min(m_vTranslation.y, vNode.y) - fHeight);
            m_oUnk420.Unk7F1ACF3C(vStart, 0.0f);
            for (TFLOAT fTime = 0.1f; fTime <= m_oUnk420.GetTotalTime() - 0.1f; fTime += 0.1f) {
                TVector4 vNext;
                m_oUnk420.Unk7F1ACF3C(vNext, fTime);
                fLength = TVector4::Distance(vStart, vNext) + pChar->m_fUnk80;
                TUnk7F063540Hits oPathHits;
                TVector4 vStep = vNext - vStart;
                TUnk7F068444 *pHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
                    vStart, vStep, fLength, &oPathHits, TNULL, TNULL, 0x28, -0x93, 0x27);
                if (pHit != TNULL && pHit->m_pUnk34 != static_cast<TObject *>(this)) {
                    m_iUnk40C = 0;
                    break;
                }
                vStart = vNext;
            }
            if (m_iUnk40C != 0)
                pBest = pNode;
        }

        if (rNodes.Size() <= 0 || pBest == TNULL) {
            vTarget = m_vTranslation;
            if (m_iUnk408 == 0)
                m_iUnk408 = 1;
            else
                m_iUnk408 = 0;
        } else {
            vTarget = pBest->m_vPosition;
            m_iUnk408 = 0;
        }
    }

    TVector4 vGravity(0.0f, g_pUnk80195B58->m_pUnk0->m_fUnk8, 0.0f, 1.0f);
    TFLOAT fHeight = TVector4::DistanceXZ(vTarget, m_vTranslation) / g_pUnk80195B58->m_pUnk0->m_fUnk4 + 2.0f;
    m_oUnk420.SetTimeScale(0.7f);
    const TFLOAT &rLowest = TMath::Min(m_vTranslation.y, vTarget.y);
    TFLOAT fApex = (GetTranslation().y + vTarget.y) * 0.5f - fHeight;
    if (fApex >= rLowest)
        fApex = rLowest - 0.1f;
    m_oUnk420.Unk7F1ACD90(vGravity, m_vTranslation, vTarget, fApex);
    if (m_iUnk408 == 1)
        Unk7F0FC574();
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
    if (m_oModelRefs[0].Get() == TNULL)
        m_oModelRefs[0] = lbl_801958A0->Unk7F05F25C(TString8("fx_flearobotshockwave"));
    if (m_oModelRefs[1].Get() == TNULL)
        m_oModelRefs[1] = lbl_801958A0->Unk7F05F25C(TString8("fx_flearobotvolumelight"));

    if (m_oModelRefs[0].Get() != TNULL && m_oModelRefs[1].Get() != TNULL) {
        m_oModelRefs[0]->Unk7F05C010(1);
        m_oModelRefs[0]->Unk7F05CBEC();
        m_oModelRefs[0]->Unk7F05C5A0(0.0f);
        m_oModelRefs[1]->Unk7F05C010(1);
        m_oModelRefs[1]->Unk7F05C808();
        m_oModelRefs[1]->Unk7F05C5A0(0.0f);
        m_oModelRefs[1]->Unk7F05CD80(0);
        m_oModelRefs[1]->Unk7F05CEC8(0, 0);

        TVector4 vHit;
        TVector4 vNormal;
        TFLOAT fDistance = 5.0f;
        void *pFilter = m_pUnk20;
        TUnk801958E8 *pCollision = TUnk801958E8::ms_pSingleton;
        TVector4 vStart = GetTranslation() + TVector4::VEC_NEGY;
        if (pCollision->Unk7F063950(fDistance, pFilter, &vStart, &vHit, &vNormal) == TTRUE) {
            if (!(TMath::Abs(vNormal.Unk7F299154(TVector4::VEC_POSZ)) >= 0.9f)) {
                TMatrix44 oMatrix = TMatrix44::IDENTITY;
                oMatrix.Unk7F2933F8(vNormal, TVector4::VEC_POSZ);

                TVector4 vPosition = vHit;
                vPosition.y += TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk08;
                oMatrix.SetTranslation(vPosition);
                m_oUnk4B0.Unk7F1E6E70(oMatrix);

                vHit.y += -0.02f;
                oMatrix.SetTranslation(vHit);
                m_oModelRefs[1]->Unk7F05BBDC(oMatrix);

                TVector4 vUp;
                TVector4 vForward;
                oMatrix.GetBasisVector4(BASISVECTOR_FORWARD, vForward);
                vForward.Negate3(vForward);
                oMatrix.GetBasisVector4(BASISVECTOR_UP, vUp);
                oMatrix.SetBasisVector4(BASISVECTOR_UP, vForward);
                oMatrix.SetBasisVector4(BASISVECTOR_FORWARD, vUp);
                m_oModelRefs[0]->Unk7F05BBDC(oMatrix);
            } else {
                m_oModelRefs[0]->Unk7F05C010(0);
                m_oModelRefs[1]->Unk7F05C010(0);
            }
        } else {
            m_oModelRefs[0]->Unk7F05C010(0);
            m_oModelRefs[1]->Unk7F05C010(0);
        }
    }

    m_fUnk484 = 0.0f;
    m_fUnk488 = 2.5f;
    m_fUnk48C = 0.1f;
}

void AMiniFleabot::Unk7F0FD650(TFLOAT a_fDeltaTime)
{
    if (m_oModelRefs[0].Get() == TNULL || m_oModelRefs[1].Get() == TNULL)
        return;

    m_oUnk4B0.Unk7F1E7084(a_fDeltaTime);
    m_fUnk488 += a_fDeltaTime * -2.5f;
    m_fUnk484 += a_fDeltaTime;
    m_oUnk490.Unk7F1F6ED4(a_fDeltaTime);
    m_oModelRefs[1]->Unk7F05CFAC(m_oUnk490.m_fUnk0, 0, m_oUnk490.GetUnk4(), 0);
    if (!(m_fUnk484 <= 0.6f)) {
        Unk7F0FDB98();
        return;
    }

    TFLOAT fAlpha;
    if (!(m_fUnk484 >= 0.05f))
        fAlpha = m_fUnk484 * 20.0f;
    else
        fAlpha = 1.0f - (m_fUnk484 - 0.05f) * 1.8181818f;
    m_oModelRefs[0]->Unk7F05C5A0(fAlpha);
    m_oModelRefs[1]->Unk7F05C5A0(fAlpha);

    m_fUnk48C += m_fUnk488 * a_fDeltaTime;
    TVector4 vScale = TVector4::VEC_ZERO;
    vScale.x = m_fUnk48C;
    vScale.z = m_fUnk48C;
    vScale.y = 0.8f;
    m_oModelRefs[0]->m_vUnk20.Set(m_fUnk48C, m_fUnk48C, m_fUnk48C, 1.0f);
    m_oModelRefs[1]->m_vUnk20 = vScale;

    TFLOAT fRadius = m_fUnk48C * 0.44f;
    TVector4 vSphere = m_vTranslation;
    vSphere.w = fRadius;
    TUINT32 uiCount;
    AEntityHashResult *apFound =
        AEntityHash::ms_pSingleton->Unk7F075B94(&vSphere, &uiCount, fRadius, TNULL, 0, 500, 0);
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (apFound[i].m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
            ANTCharEntity *pChar = static_cast<ANTCharEntity *>(apFound[i].m_pEntity);
            if (pChar->Unk7F0803B8() == m_pUnk224) {
                AMotorComponent *pMotor = (AMotorComponent *)pChar->m_oComponents.m_pMotor;
                if (pMotor->IsA(&AGndMotorComponent::ms_oClass) && pMotor->Unk15())
                    pChar->Unk7F084650(static_cast<TObject *>(this), 0x55, &m_vTranslation);
            }
        } else if (apFound[i].m_pEntity->IsA(&AShield::ms_oClass)) {
            AShield *pShield = static_cast<AShield *>(apFound[i].m_pEntity);
            if ((void *)pShield->Unk7F1ED4D4() == m_pUnk224) {
                TVector4 vDirection = pShield->m_vTranslation;
                vDirection.x -= m_vTranslation.x;
                vDirection.y -= GetTranslation().y;
                vDirection.z -= GetTranslation().z;
                vDirection.w = 0.0f;
                vDirection.Normalise();
                TVector4 vHit = m_vTranslation + vDirection * fRadius;
                pShield->Unk7F084650(static_cast<TObject *>(this), 0x55, &vHit);
            }
        } else if (apFound[i].m_pEntity->IsA(&APropInteractable::ms_oClass)) {
            apFound[i].m_pEntity->Unk7F084650(static_cast<TObject *>(this), 0x55, &m_vTranslation);
        } else if (apFound[i].m_pEntity->GetClass()->IsA(&AIceCube::ms_oClass)) {
            apFound[i].m_pEntity->Unk7F084650(static_cast<TObject *>(this), 0x55, &m_vTranslation);
        }
    }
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

