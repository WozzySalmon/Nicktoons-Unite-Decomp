// Unit 0x7F17F9E4-0x7F180A14: AProjectileFlare
// (include/game/AProjectileFlare.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtables.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "game/ANickToonsWorldState.h"
#include "game/ASoundManager.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk801959A0.h"
#include "game/APropIgnitableBreakable.h"
#include "game/APropInteractable.h"
#include "game/TUnk7F180558.h"
#include "game/AEnemy.h"
#include "game/TUnk80195C20.h"
#include "game/AProjectileFlare.h"
#include "game/TUnk7F1808E0.h"

extern TPString8 lbl_80196F94;
extern TPString8 lbl_80196FA0;
extern TPString8 lbl_80196FA4;
extern TINT lbl_80198068;
extern const TFLOAT lbl_801984CC;
extern const TFLOAT lbl_801984D0;

TDEFINE_CLASS(AProjectileFlare, AProjectile, 0x10000, 16);

AProjectileFlare::AProjectileFlare()
    : AProjectile(0xB), m_oUnk70(), m_oUnk88(this, 0xFFD3FCFF, 3.0f)
{
    m_pUnk40 = TNULL;
    m_pUnk44 = TNULL;
    m_pUnk48 = TNULL;
    m_pUnk4C = TNULL;
    m_pUnk50 = TNULL;
    m_fUnk54 = 0.0f;
    m_iUnk7C = 0;
    m_iUnk84 = 0;
    m_iUnkB0 = 0;
    m_iUnkB4 = 0;
    m_vUnkC0 = TVector4::VEC_ZERO;
}

AProjectileFlare::~AProjectileFlare() {}

void AProjectileFlare::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    TINT iActive = 1;
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = iActive;
    Unk7F16C540();

    m_iUnk7C = iActive;
    m_vUnk60 = a_rUnk10;
    m_vUnkA0 = a_rUnk20;
    m_fUnk80 = 0.5f;

    m_pUnk48 = (TUnk7F22CE90 *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196F94, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pUnk48) {
        m_pUnk44 = (AParticle *)((TUnk7F22CE88Obj *)m_pUnk48)->Unk7F22CE88Ex(lbl_80196F94)->Unk7F233D80();
        if (m_pUnk44) {
            m_pUnk44->m_vUnk10 = a_rUnk10;
            m_pUnk44->m_fUnk5C = 1.5625f;
        }
    }

    TVector4 vDirection(a_rUnk20);
    vDirection.Normalise();
    m_pUnk4C = (TUnk7F22CF48Obj *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196FA4, m_vUnk10, vDirection, TTRUE);
    m_pUnk50 = (TUnk7F22CF48Obj *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196FA0, m_vUnk10, TVector4::VEC_NEGY, TTRUE);
    m_oUnk88.Unk7F1E1740();
}

void AProjectileFlare::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;

    if (m_iUnk7C == 1) {
        m_fUnk80 -= a_fDeltaTime;
        if (m_fUnk80 >= 0.0f) {
            TVector4 vDirection(m_vUnk20);
            vDirection.Normalise();
            vDirection.Multiply(a_fDeltaTime * 25.0f);
            m_vUnk20.x += vDirection.x;
            m_vUnk20.y += vDirection.y;
            m_vUnk20.z += vDirection.z;
        }
        m_vUnk20.w += a_fDeltaTime * 9.8f;

        TVector4 vStart(m_vUnk60);
        AProjectile::Unk03(a_fDeltaTime);

        m_fUnk54 = 2.0f * m_vUnk20.Magnitude() * a_fDeltaTime + m_fUnk54;
        if (m_fUnk54 >= lbl_801984D0)
            m_fUnk54 -= lbl_801984D0;

        TFLOAT fSin, fCos;
        TMath::Unk7F28FE58(m_fUnk54, fSin, fCos);
        TVector4 vDirection(m_vUnk20.x, m_vUnk20.y, m_vUnk20.z, 0.0f);
        vDirection.z = 1.0f;
        vDirection.Normalise();
        TVector4 vNegY(TVector4::VEC_NEGY);
        if (TMath::Abs(vDirection.Unk7F299154(vNegY)) >= 0.9f)
            vNegY = TVector4::VEC_POSZ;

        TMatrix44 oMatrix;
        oMatrix.Unk7F2933F8(vDirection, vNegY);
        TVector4 vTransformed;
        TMatrix44::Unk7F293550(vTransformed, oMatrix, vDirection);
        TVector4 vScaled;
        vScaled.Multiply(vTransformed, 0.2f);
        m_vUnk60 = m_vUnk10 + vScaled;

        if (m_pUnk44) {
            m_pUnk44->m_vUnk10 = m_vUnk60;
        }
        if (m_pUnk4C) {
            m_pUnk4C->m_vUnk10 = m_vUnk60;
            m_pUnk4C->m_vUnk30 = vDirection;
        }
        if (m_pUnk50) {
            m_pUnk50->m_vUnk10 = m_vUnk60;
        }

        m_oUnk88.Unk7F1E18F0();
        if (m_vUnk20.w >= 1.0f || (m_iUnkB4 != 0 &&
            (m_vUnkC0.z - m_vUnk10.z) * (m_vUnkC0.z - m_vUnk10.z) +
            (m_vUnkC0.x - m_vUnk10.x) * (m_vUnkC0.x - m_vUnk10.x) <= 1.0f)) {
            Unk7F1802D0();
            return;
        }

        TVector4 vDelta = m_vUnk60 - vStart;
        TFLOAT fDistance = vDelta.Magnitude();
        vDelta.Multiply(1.0f / fDistance);

        TUnk7F0649HitArray oHits;
        oHits.m_pUnk0 = TNULL;
        for (TINT i = 0; i < 256; ++i) {
            oHits.m_aNodes[i].m_iUnk0 = 0;
            oHits.m_aNodes[i].m_oHit.m_iUnk4 = -1;
            oHits.m_aNodes[i].m_oHit.m_iUnk8 = -1;
            oHits.m_aNodes[i].m_oHit.m_fUnkC = -1.0f;
            oHits.m_aNodes[i].m_oHit.m_iUnk10 = 0;
        }

        TUnk7F1808E0 oCallback;
        oCallback.m_pOwner = this;
        if (TUnk801958E8::ms_pSingleton->Unk7F063540(
                vStart, vDelta, fDistance, &oHits, m_pUnk40->m_iUnk20,
                (TINT)&oCallback, 0x20, 0xC1, lbl_80198068) != 0) {
            Unk7F1802D0();
        }
        return;
    }

    m_oUnk70.Unk7F1F63F4(a_fDeltaTime);
    if (m_oUnk70.Unk7F1F6414() == 0) {
        Unk7F1804E8();
        Unk06();
        return;
    }
    m_oUnk88.Unk7F1E18F0();
}

void AProjectileFlare::Unk7F1802D0()
{
    if (m_iUnkB0 == 2 && m_iUnk84 != 0) {
        for (TINT i = 0; i < 3; ++i) {
        }

        TVector4 vDir0(m_vUnkA0);
        TVector4 vDir1(m_vUnkA0);
        TVector4 vDir2(m_vUnkA0);
        vDir1.RotateY(lbl_801984CC * 0.5f);
        vDir2.RotateY(lbl_801984CC * -0.5f);

        TINT iZero = 0;
        TUnk7F0649ListData *pList = m_pUnk40;
        TINT iState = m_iUnkB0;
        TVector4 *pDir = &vDir0;
        TVector4 *pEnd = &vDir2;
        TVector4 *pOwnerPos = &m_vUnk10;
        do {
            TUnk7F16D7CC *pProjectile = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(
                0xB, *pOwnerPos, *pDir);
            if (pProjectile) {
                pProjectile->m_pUnk40 = pList;
                pProjectile->m_pUnkB0 = (void *)iState;
                pProjectile->m_bUnkB4 = iZero;
                pProjectile->m_iUnk84 = iZero;
            }
            ++pDir;
        } while (pDir <= pEnd);
    }

    m_iUnk7C = 2;
    Unk7F180450();
    m_oUnk70.Unk7F1F638C(m_vUnk10);
    Unk7F180558(5.0f);
    if (TUnk80195730::IsSingletonCreated())
        ASoundManager::ms_pSingleton->Unk7F03CE84(0x70, m_vUnk10.AsVector3(), -1.0f);
}

void AProjectileFlare::Unk7F180450()
{
    if (m_pUnk44) {
        m_pUnk44->Reset();
        m_pUnk44 = TNULL;
    }
    if (m_pUnk48) {
        m_pUnk48->Unk7F22CF78();
        m_pUnk48 = TNULL;
    }
    if (m_pUnk4C) {
        m_pUnk4C->Unk7F22CF48Ex(0, 1);
        m_pUnk4C = TNULL;
    }
    if (m_pUnk50) {
        m_pUnk50->Unk7F22CF48Ex(0, 1);
        m_pUnk50 = TNULL;
    }
}

void AProjectileFlare::Unk7F1804E8()
{
    if ((m_iUnkB0 == 1 && m_iUnk84 != 0) || m_iUnkB0 == 2) {
        TUnk7F16D7CC *pProjectile = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(
            0xC, m_vUnk10, TVector4::VEC_ZERO);
        if (pProjectile)
            pProjectile->m_pUnk40 = m_pUnk40;
    }
}

void AProjectileFlare::Unk7F180558(TFLOAT a_fUnk)
{
    TVector4 vPosition(m_vUnk10);
    TUINT32 uiCount;
    TUINT32 i = 0;
    TUnk7F075B94Result *apFound = TUnk801959A0::ms_pSingleton->Unk7F075B94(
        &vPosition, &uiCount, TNULL, 0, 0x1F4, 0, a_fUnk);
    TClass *pIgnitableClass = &APropIgnitableBreakable::ms_oClass;
    TClass *pInteractableClass = &APropInteractable::ms_oClass;
    TClass *pEnemyClass = &AEnemy::ms_oClass;

    while (i < uiCount) {
        TUnk7F075B94Result *pCur = apFound + i;
        ANTWorldEntity *pEntity = pCur->m_pEntity;
        if (pEntity->GetClass()->IsA(pIgnitableClass) != 0 ||
            pEntity->GetClass()->IsA(pInteractableClass) != 0) {
            pEntity->Unk7F084650(static_cast<TObject *>(this), 6, &vPosition);
        } else if (pEntity->GetClass()->IsA(pEnemyClass) != 0) {
            // The search result points at the ANTCharEntity part of the
            // enemy; a reference cast reaches AEnemy without a null check.
            AEnemy *pEnemy = &static_cast<AEnemy &>(*pEntity);
            ANTCharEntity *pChar = static_cast<ANTCharEntity *>(pEntity);
            if (pEnemy->Unk7F0C0840() != 0 || pChar->Unk7F084674() != 0 ||
                pChar->Unk7F08466C() != 0 || pChar->Unk7F07FAA4() != 0) {
                pEntity->Unk7F084650(static_cast<TObject *>(this), 6, &vPosition);
            }
        }
        ++i;
    }
}

void AProjectileFlare::Unk06()
{
    AProjectile::Unk06();
    m_oUnk88.Unk7F1E187C();
    m_pUnk40 = TNULL;
    m_iUnk7C = 0;
}

void AProjectileFlare::Unk07()
{
    Unk7F180450();
    if (m_oUnk70.Unk7F1F6414() != 0)
        m_oUnk70.Unk7F1F63D4();
    Unk06();
}

TFLOAT AProjectileFlare::Unk08()
{
    if (m_iUnk7C == 2)
        return m_oUnk70.Unk7F1F66E8();
    return 1.5625f;
}

TBOOL TUnk7F1808E0::Unk5(ANTWorldEntity *a_pEntity)
{
    TClass *pTriggerClass = &APropTrigger::ms_oClass;
    TUnk7F180914 *pArg = (TUnk7F180914 *)a_pEntity;
    TObject *pObject = pArg->m_pObj34;
    ANTWorldEntity *pEntity = &static_cast<ANTWorldEntity &>(*pObject);
    if (pEntity->GetClass()->IsA(pTriggerClass) != 0) {
        pEntity->Unk7F0836B8(*pObject, TNULL, TNULL, TNULL);
    }
    return TFALSE;
}

TUnk7F1808E0::~TUnk7F1808E0() {}
