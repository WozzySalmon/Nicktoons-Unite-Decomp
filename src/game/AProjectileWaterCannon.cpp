// Unit 0x7F1896A4-0x7F18A464 (was game/Unk7F1896A4.cpp): AProjectileWaterCannon.

#include <new>
#include "toshi/TTextureFactory.h"
// Nothing here uses them, but the original's .rodata has these strings after
// "bad_alloc", before this unit's floats and vtable.
#include "game/AProjectileWaterCannon.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/ACalamitous.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/APlayerEntity.h"
#include "game/TUnk801958E8.h"
#include "game/AEntityHash.h"
#include "game/TUnk80195B1C.h"
#include "toshi/TPString8.h"
#include "toshi/TMatrix44.h"


TDEFINE_CLASS(AProjectileWaterCannon, AProjectile, 0x10000, 16);

AProjectileWaterCannon::AProjectileWaterCannon()
    : AProjectile(0x15), m_iUnk40(0), m_pUnk44(TNULL), m_pUnk48(TNULL), m_fUnk4C(0.0f),
      m_fUnk50(0.0f), m_iUnk54(0)
{
}

AProjectileWaterCannon::~AProjectileWaterCannon()
{
    if (m_pUnk48) {
        if (m_pUnk48) {
            AModelInstance *pModel = m_pUnk48.Get();
            m_pUnk48 = TNULL;
            lbl_801958A0->Unk7F05F410(pModel);
        }
    }
}

void AProjectileWaterCannon::Unk07()
{
    Unk7F189BE0(m_vUnk10);
    m_pUnk48->Unk7F05C010(0);
    Unk06();
}

void AProjectileWaterCannon::Unk03(TFLOAT a_fDeltaTime)
{
    switch (m_iUnk54) {
    case 1: {
        TVector4 vStart(m_vUnk10);
        TVector4 vDirection(m_vUnk20);
        vDirection.Normalise();
        AProjectile::Unk03(a_fDeltaTime);

        if (m_pUnk44) {
            m_pUnk44->m_vPosition = vStart;
            m_pUnk44->m_vDirection = vDirection;
        }

        TFLOAT fDistance = TVector4::Distance(vStart, m_vUnk10);
        TUnk7F0649HitArray oHits;
        oHits.m_pUnk0 = TNULL;
        for (TINT i = 0; i < 256; ++i) {
            oHits.m_aNodes[i].m_iUnk0 = 0;
            oHits.m_aNodes[i].m_oHit.m_iUnk4 = -1;
            oHits.m_aNodes[i].m_oHit.m_iUnk8 = -1;
            oHits.m_aNodes[i].m_oHit.m_fUnkC = -1.0f;
            oHits.m_aNodes[i].m_oHit.m_iUnk10 = 0;
        }
        TUnk7F068444 *pResult = TUnk801958E8::ms_pSingleton->Unk7F063540(
            vStart, vDirection, fDistance, &oHits, 0, 0, 0, 0x16C, 0x27);
        if (pResult) {
            TObject *pTarget = pResult->m_pUnk34;
            if (!pTarget->GetClass()->IsA(&AJellyFishHarvester::ms_oClass)) {
                if (!pTarget->GetClass()->IsA(&ACalamitous::ms_oClass)) {
                    TVector4 vScaled;
                    vScaled.Multiply(vDirection, fDistance);
                    TVector4 vHit = vStart + vScaled;
                    m_vUnk20.x = 0.0f;
                    m_vUnk20.y = 0.0f;
                    m_vUnk20.z = 0.0f;
                    m_vUnk20.w = 1.0f;
                    Unk7F189BE0(vHit);
                }
            }
        }
        break;
    }
    case 2:
        Unk7F18A24C(a_fDeltaTime);
        break;
    }
}

void AProjectileWaterCannon::Unk7F189BE0(const TVector4 &a_rPosition)
{
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->Unk7F075B94(
        &m_vUnk10, &uiCount, TNULL, 0, 0x1F4, 0, g_pUnk80195B1C->m_pUnkC->m_fUnk30);

    for (TUINT32 i = 0; i < uiCount; ++i) {
        ANTWorldEntity *pEntity = apFound[i].m_pEntity;
        if (pEntity->GetClass()->IsA(&APlayerEntity::ms_oClass)) {
            APlayerEntity *pPlayer = static_cast<APlayerEntity *>(pEntity);
            if (pPlayer->Unk7F084688() == 0)
                pPlayer->Unk7F084650((void *)&m_vUnk10, 0x53, const_cast<TVector4 *>(&a_rPosition));
        }
    }

    if (m_pUnk44) {
        m_pUnk44->Unk7F22CF48(0, 1);
        m_pUnk44 = TNULL;
    }

    TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197078, m_vUnk10, TVector4::VEC_NEGY, TTRUE);

    TVector4 vStart(m_vUnk10);
    vStart.Add(TVector4::VEC_NEGY);
    TVector4 vPosition(vStart);
    TFLOAT fDistance = 3.0f;
    TVector4 vHit;
    TVector4 vNormal;
    if (TUnk801958E8::ms_pSingleton->Unk7F063950(fDistance, TNULL, &vPosition, &vHit, &vNormal) == 1) {
        if (!(__builtin_fabsf(vNormal.Unk7F299154(TVector4::VEC_POSZ)) >= 0.9f)) {
            vNormal = TVector4(-vNormal.x, -vNormal.y, -vNormal.z, vNormal.w);
            TMatrix44 mtx(TMatrix44::IDENTITY);
            mtx.Unk7F2933F8(vNormal, TVector4::VEC_POSZ);

            TVector4 vOld = mtx.AsBasisVector4(BASISVECTOR_UP);
            mtx.AsBasisVector4(BASISVECTOR_UP) = mtx.AsBasisVector4(BASISVECTOR_FORWARD);
            TVector4 vBack(-vOld.x, -vOld.y, -vOld.z, vOld.w);
            mtx.AsBasisVector4(BASISVECTOR_FORWARD) = vBack;
            vHit.y += -0.02f;
            mtx.GetTranslation() = vHit;

            m_pUnk48->Unk7F05BBDC(mtx);
            m_pUnk48->Unk7F05C5A0(0.0f);
            m_pUnk48->Unk7F05C010(1);
            m_fUnk4C = 1.0f - fDistance * 0.33333334f;
        }
        else {
            m_pUnk48->Unk7F05C010(0);
        }
    }
    else {
        m_pUnk48->Unk7F05C010(0);
    }
    m_iUnk54 = 2;
    m_fUnk50 = 0.0f;
}

void AProjectileWaterCannon::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    TVector4 vDirection(a_rUnk20);
    vDirection.Normalise();
    m_pUnk44 = static_cast<AParticleSystemGeneric *>(
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197080, m_vUnk10, vDirection, TTRUE));

    AModelInstance *pModel;
    TUnk7F05EF50 *pManager = lbl_801958A0;
    {
        TString8 oName("fx_bubblebombwave", 0);
        pModel = pManager->Unk7F05F25C(oName);
        m_pUnk48 = pModel;
    }
    m_pUnk48->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_pUnk48->Unk7F05C010(0);
    m_pUnk48->Unk7F05C808();
    m_iUnk54 = 1;
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();
}

void AProjectileWaterCannon::Unk06()
{
    if (m_iUnk30 == 0)
        return;

    if (m_pUnk44) {
        m_pUnk44->Unk7F22CF48(0, 1);
        m_pUnk44 = TNULL;
    }
    if (m_pUnk48) {
        AModelInstance *pModel = m_pUnk48.Get();
        m_pUnk48 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    AProjectile::Unk06();
    m_iUnk54 = 0;
    m_iUnk40 = 0;
}

void AProjectileWaterCannon::Unk7F18A24C(TFLOAT a_fDeltaTime)
{
    TFLOAT fMin = -0.5f;
    TFLOAT fMid = -0.15f;
    TFLOAT fTimeLeft = m_fUnk50 - a_fDeltaTime;
    m_fUnk50 = fTimeLeft;
    if (!(fTimeLeft <= fMin)) {
        TFLOAT fValue = fTimeLeft - fMin;
        if (!(fTimeLeft >= fMid))
            m_pUnk48->Unk7F05C5A0((fValue / (fMid - fMin)) * m_fUnk4C);
        else
            m_pUnk48->Unk7F05C5A0(1.0f);

        TFLOAT fScale = (1.0f - fValue / -fMin) * 2.9f + 0.1f;
        TVector4 vScale;
        vScale.Set(fScale, fScale, fScale, 1.0f);
        m_pUnk48->m_vUnk20 = vScale;
    }
    else {
        m_pUnk48->Unk7F05C010(0);
        Unk06();
    }
}

// Stand-in for a stripped function: its -1.0f sits after Unk7F18A24C's
// constants, before the vtable.
static TSTRIPPED void AProjectileWaterCannon_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = -1.0f; }
