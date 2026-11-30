// Unit 0x7F18A464-0x7F18ADD0 (was game/Unk7F18A464.cpp): AProjectileWaterSpray
// (include/game/AProjectileWaterSpray.h).

#include <new>
// The original's .rodata has TTextureFactory's strings between "bad_alloc"
// and this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "toshi/TSingleton.h"
#include "game/AProjectileWaterSpray.h"
#include "game/TUnk8008C780.h"
#include "game/TUnk7F063540.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk80195D60.h"
#include "game/AAnimationBreakpointParticles.h"

extern TPString8 lbl_80196F78;
extern TINT lbl_80198068;

TDEFINE_CLASS(AProjectileWaterSpray, AProjectile, 0x10000, 16);

AProjectileWaterSpray::AProjectileWaterSpray()
    : AProjectile(2)
{
    m_pUnk40 = TNULL;
    m_pUnk60 = TNULL;
}

AProjectileWaterSpray::~AProjectileWaterSpray() {}

void AProjectileWaterSpray::Unk03(TFLOAT a_fDeltaTime)
{
    TVector4 vUnk10;
    TVector4 vUnk20;
    TVector4 vDirection;
    TVector4 vNormal;
    TUnk8008C780Obj oCallback;
    TUnk7F0649List oList;
    TUnk7F0649Hit aRecords[256];
    TFLOAT fDistance;
    TUnk7F063540WaterBombResult *pResult;

    m_vUnk20.w = a_fDeltaTime * 1.0f + m_vUnk20.w;
    vUnk10 = m_vUnk10;
    vUnk20 = m_vUnk20;
    vUnk20.Normalise();
    AProjectile::Unk03(a_fDeltaTime);

    m_pUnk60->m_vUnk10 = m_vUnk10;
    vNormal = m_vUnk20;
    vNormal.Normalise();
    vDirection = vNormal;
    vDirection.Add(m_vUnk50);
    vDirection.w = -1.0f;
    vDirection.Normalise();
    m_pUnk60->m_fUnk6C = vDirection.x;
    m_pUnk60->m_fUnk70 = vDirection.y;
    m_pUnk60->m_fUnk74 = vDirection.z;
    m_pUnk60->m_fUnk78 = vDirection.w;

    fDistance = TVector4::Distance(vUnk10, m_vUnk10);
    TUnk7F0649Hit *pRecord = aRecords;
    for (TINT i = 0; i < 256; i++) {
        pRecord->m_iUnk0 = 0;
        pRecord->m_iUnk4 = -1;
        pRecord->m_iUnk8 = -1;
        pRecord->m_fUnkC = 0.75f;
        pRecord->m_iUnk10 = 0;
        pRecord++;
    }
    oList.m_pUnk0 = TNULL;

    TObject *pIgnore = TNULL;
    if (m_pUnk40 != TNULL)
        pIgnore = m_pUnk40->m_pUnk20;

    pResult = (TUnk7F063540WaterBombResult *)TUnk801958E8::ms_pSingleton->Unk7F063540(
        vUnk10, vUnk20, fDistance, &oList, (TINT)pIgnore, (TINT)&oCallback, 0, 0x41, lbl_80198068);
    if (pResult != TNULL) {
        TVector4 oStep;
        TVector4 oHit;
        oStep.Multiply(vUnk20, fDistance);
        oHit = vUnk10 + oStep;

        if (m_iUnk64 != 0) {
            TUnk7F0649Iterator oPrevious;
            TUnk7F0649Iterator oIter;
            TVector4 oFound;
            TBOOL bFound = TFALSE;

            oPrevious.m_iUnk0 = 0;
            oPrevious.m_pUnk4 = TNULL;
            Unk7F0649E0(&oIter, &oList);
            if (oIter.m_iUnk0 != oPrevious.m_iUnk0 || oIter.m_pUnk4 != oPrevious.m_pUnk4)
                oPrevious = oIter;

            while (TTRUE) {
                Unk7F0649F4(&oIter, &oList);
                if (oIter.m_iUnk0 != oPrevious.m_iUnk0 || oIter.m_pUnk4 != oPrevious.m_pUnk4) {
                    if (aRecords[oIter.m_iUnk0 + 1].m_iUnk0 == 0) {
                        Unk7F067D3C(&oFound, &oList);
                        if (!(__builtin_fabsf(oFound.Unk7F299154(TVector4::VEC_NEGY)) >= 0.5f)) {
                            bFound = TTRUE;
                            break;
                        }
                    }
                    oIter.m_iUnk0++;
                    oPrevious = oIter;
                    oIter.m_iUnk0--;
                } else {
                    break;
                }
            }
            if (bFound) {
                TUnk80195D60::ms_pSingleton->Unk7F1E1590(oHit, oFound, 0, -1.0f);
            } else {
                TVector4 vNeg;
                vNeg.x = -vUnk20.x;
                vNeg.y = -vUnk20.y;
                vNeg.z = -vUnk20.z;
                vNeg.w = vUnk20.w;
                TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F78, oHit, vNeg, TTRUE);
            }
        }

        if ((TUINT32)(pResult->m_iUnk3C - 1) <= 1U) {
            ANTWorldEntity *pEntity = &static_cast<ANTWorldEntity &>(*pResult->m_pUnk34);
            pEntity->Unk7F084650(&static_cast<TObject &>(*this), 0x22, &oHit);
        }
        Unk06();
    }
}

void AProjectileWaterSpray::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();
}

void AProjectileWaterSpray::Unk06()
{
    if (m_iUnk30 == 0)
        return;

    AProjectile::Unk06();
    m_pUnk60->Reset();
    m_pUnk60 = TNULL;
    m_pUnk40 = TNULL;
}

void AProjectileWaterSpray::Unk07()
{
    Unk06();
}

void AProjectileWaterSpray::Unk7F18AB18(AParticle *a_pParticle, void *a_pEntity,
                                       TINT a_iType, TINT a_iUnk64, const TVector4 &a_rVec, TFLOAT a_fUnk44)
{
    m_pUnk40 = (TUnk7F063540Source *)a_pEntity;
    m_fUnk44 = a_fUnk44;
    m_pUnk60 = a_pParticle;
    m_vUnk50 = a_rVec;
    m_iUnk64 = a_iUnk64;
    a_pParticle->m_vUnk10 = m_vUnk10;
}


TBOOL TUnk8008C780Obj::Unk5(ANTWorldEntity *a_pEntity)
{
    TObject *pResultObject = a_pEntity->m_pUnk34;
    TClass *pClass;
    pClass = &APropTrigger::ms_oClass;
    if (pResultObject->GetClass()->IsA(pClass)) {
        ANTWorldEntity *pEntity = &static_cast<ANTWorldEntity &>(*pResultObject);
        TVector4 *pVec = m_pUnk04 ? &m_pUnk04->m_vec08 : TNULL;
        pEntity->Unk7F084834(*pVec, TNULL);
    } else {
        pClass = &APropWater::ms_oClass;
        if (pResultObject->GetClass()->IsA(pClass)) {
            ANTWorldEntity *pEntity = &static_cast<ANTWorldEntity &>(*pResultObject);
            TVector4 *pVec = m_pUnk04 ? &m_pUnk04->m_vec08 : TNULL;
            pEntity->Unk7F084834(*pVec, TNULL);
        }
    }
    return 0;
}
