// Unit 0x7F170D7C-0x7F1720E8 (was game/Unk7F170D7C.cpp):
// AProjectileCrockerToyBlast (include/game/AProjectileCrockerToyBlast.h).

#include <new>
// Nothing here calls TTextureFactory, but the original's .rodata has its
// strings between "bad_alloc" and this unit's floats.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileCrockerToyBlast.h"
#include "game/ANTCharEntity.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AGndMotorComponent.h"
#include "game/TUnk801958E8.h"
#include "game/AEntityHash.h"

// The same label AProjectileCrockerSeekerMissile uses for its trace argument.
extern TINT lbl_80198068 __asm__("lbl_80198068");

TDEFINE_CLASS(AProjectileCrockerToyBlast, AProjectile, 0x10000, 16);

AProjectileCrockerToyBlast::AProjectileCrockerToyBlast()
    : AProjectile(0x1C)
{
    m_iUnk40 = 0;
    m_pUnk44 = TNULL;
    m_fUnkA4 = 0.01f;
    m_fUnkA8 = 0.75f;
}

AProjectileCrockerToyBlast::~AProjectileCrockerToyBlast()
{
}

void AProjectileCrockerToyBlast::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();

    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_crockerbluegrenadewave", TNULL);
        m_pUnkA0 = pManager->Unk7F05F25C(oName);
    }
    m_pUnkA0->Unk7F05C010(0);
    m_pUnkA0->Unk7F05C808();
    m_pUnkA0->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_pUnkA0->m_vUnk20.x = m_fUnkA4 = 0.01f;
    m_fUnkA8 = 0.75f;
    {
        AModelInstance *pModel = m_pUnkA0;
        pModel->m_vUnk20.y = 1.0f;
        pModel->m_vUnk20.z = 1.0f;
        pModel->m_vUnk20.w = 1.0f;
    }
    m_pUnkA0->Unk7F05C5A0(0.0f);

    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_crockerbluegrenade", TNULL);
        m_pUnk90 = pManager->Unk7F05F25C(oName);
    }
    m_pUnk90->Unk7F05C010(1);
    m_pUnk90->Unk7F05CBEC();
    m_pUnk90->Unk7F05BEC0(a_rUnk10);
    m_pUnk90->Unk7F05BBDC(TMatrix44::IDENTITY);

    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_crockerbluegrenadeglow", TNULL);
        m_pUnk94 = pManager->Unk7F05F25C(oName);
    }
    m_pUnk94->Unk7F05C010(1);
    m_pUnk94->Unk7F05CBEC();
    m_pUnk94->Unk7F05BEC0(a_rUnk10);
    m_pUnk94->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_pUnk94->m_uiUnk14 |= 0x10;

    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_crockerbluegrenadeexplosion", TNULL);
        m_pUnk98 = pManager->Unk7F05F25C(oName);
    }
    m_pUnk98->Unk7F05C010(0);
    m_pUnk98->Unk7F05C808();
    m_pUnk98->Unk7F05BBDC(TMatrix44::IDENTITY);

    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_crockerbluegrenadeexplosionglow", TNULL);
        m_pUnk9C = pManager->Unk7F05F25C(oName);
    }
    m_pUnk9C->Unk7F05C010(0);
    m_pUnk9C->Unk7F05C808();
    m_pUnk9C->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_pUnk9C->m_uiUnk14 |= 0x10;

    m_iUnk40 = 1;
    m_apHit[0] = TNULL;
    m_apHit[1] = TNULL;
}

void AProjectileCrockerToyBlast::Unk03(TFLOAT a_fDeltaTime)
{
    switch (m_iUnk40) {
    case 1: {
        TUnk7F1ACC00 *pHelper = &m_oUnk50;
        pHelper->Unk7F1ACF14(0.0f);
        TVector4 oTarget;
        pHelper->Unk7F1ACF3C(oTarget, 0.0f);
        TVector4 oDirection = oTarget - m_vUnk10;
        oDirection.Normalise();
        TFLOAT fDistance = TVector4::Distance(oTarget, m_vUnk10);

        TUnk7F063540Hits oHits;
        oHits.m_iCount = 0;
        TUnk7F0649Hit *pHit = oHits.m_aHits;
        for (TINT i = 0; i < 0x100; i++) {
            pHit->m_iUnk0 = 0;
            pHit->m_iUnk4 = -1;
            pHit->m_iUnk8 = -1;
            pHit->m_fUnkC = -1.0f;
            pHit->m_iUnk10 = 0;
            pHit++;
        }
        TUnk7F068444 *pRayHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
            m_vUnk10, oDirection, fDistance, &oHits.m_iCount, (void *)m_pUnk44->m_iUnk30, TNULL, 0,
            -0x93, lbl_80198068);
        if ((pHelper->m_fUnk30 > pHelper->m_fUnk34) || (pRayHit != 0)) {
            m_pUnk90->Unk7F05C010(0);
            m_pUnk94->Unk7F05C010(0);

            TFLOAT fGroundDistance = 3.0f;
            oHits.m_iCount = 0;
            TUnk7F068444 *pGroundHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
                m_vUnk10, TVector4::VEC_POSY, fGroundDistance, &oHits.m_iCount,
                (void *)m_pUnk44->m_iUnk30, TNULL, 1, -0xB1, 0x27);
            const TVector4 *pDirection;
            TFLOAT fScale;
            if (pGroundHit == 0) {
                fScale = fGroundDistance;
                pDirection = &TVector4::VEC_POSY;
            } else {
                fScale = fDistance;
                pDirection = &oDirection;
            }
            TVector4 oOffset;
            oOffset.Multiply(*pDirection, fScale);
            TVector4 oImpact(oOffset.x, oOffset.y, oOffset.z, oOffset.w);
            oImpact.Add(m_vUnk10);
            oImpact.w = oOffset.w;
            TVector4 oPosition(oImpact.x, oImpact.y, oImpact.z, oImpact.w);
            oPosition.y += -0.01f;

            m_pUnk98->Unk7F05BEC0(oPosition);
            m_pUnk9C->Unk7F05BEC0(oPosition);
            TFLOAT fSize = m_fUnkA4 * 0.05f;
            m_pUnk98->m_vUnk20 = TVector4(fSize, fSize, fSize, 1.0f);
            m_pUnk9C->m_vUnk20 = TVector4(fSize, fSize, fSize, 1.0f);
            m_pUnk98->Unk7F05C010(1);
            m_pUnk9C->Unk7F05C010(1);
            m_pUnkA0->Unk7F05BEC0(oPosition);
            m_pUnkA0->Unk7F05C010(1);
            m_iUnk40 = 2;
            return;
        }
        m_pUnk90->Unk7F05BEC0(m_vUnk10);
        m_pUnk94->Unk7F05BEC0(m_vUnk10);
        m_vUnk10 = oTarget;
        return;
    }
    case 2:
        Unk7F171DA8(a_fDeltaTime);
        Unk7F171E5C();
        {
            TFLOAT fSize = m_fUnkA4 * 0.05f;
            m_pUnk98->m_vUnk20 = TVector4(fSize, fSize, fSize, 1.0f);
            m_pUnk9C->m_vUnk20 = TVector4(fSize, fSize, fSize, 1.0f);
        }
        m_pUnk98->Unk7F05C5A0(m_pUnkA0->Unk7F05C5B8());
        m_pUnk9C->Unk7F05C5A0(m_pUnkA0->Unk7F05C5B8());
        if (m_fUnkA8 == 0.0f)
            Unk06();
        return;
    }
}

void AProjectileCrockerToyBlast::Unk04()
{
    if (m_pUnk94)
        m_pUnk94->Unk7F05D8B4();
    if (m_pUnk9C)
        m_pUnk9C->Unk7F05D8B4();
}

void AProjectileCrockerToyBlast::Unk06()
{
    if (m_pUnkA0) {
        AModelInstance *pModel = m_pUnkA0.Get();
        m_pUnkA0 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_pUnk90) {
        AModelInstance *pModel = m_pUnk90.Get();
        m_pUnk90 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_pUnk94) {
        AModelInstance *pModel = m_pUnk94.Get();
        m_pUnk94 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_pUnk98) {
        AModelInstance *pModel = m_pUnk98.Get();
        m_pUnk98 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_pUnk9C) {
        AModelInstance *pModel = m_pUnk9C.Get();
        m_pUnk9C = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    m_iUnk40 = 0;
    AProjectile::Unk06();
}

void AProjectileCrockerToyBlast::Unk07()
{
    Unk06();
}

void AProjectileCrockerToyBlast::Unk7F171D3C(const TVector4 &a_rTarget)
{
    TVector4 oDirection(0.0f, 9.8f, 0.0f, 1.0f);
    m_oUnk50.Unk7F1ACD90(oDirection, m_vUnk10, a_rTarget,
                                            m_vUnk10.y - 2.0f);
}

void AProjectileCrockerToyBlast::Unk7F171DA8(TFLOAT a_fDeltaTime)
{
    m_fUnkA4 += a_fDeltaTime * 8.0f;
    {
        AModelInstance *pModel = m_pUnkA0;
        pModel->m_vUnk20.x = m_fUnkA4;
        pModel->m_vUnk20.y = 1.0f;
        pModel->m_vUnk20.z = 1.0f;
        pModel->m_vUnk20.w = 1.0f;
    }
    m_fUnkA8 -= a_fDeltaTime;
    if (!(m_fUnkA8 >= 0.0f))
        m_fUnkA8 = 0.0f;
    TFLOAT fScale = m_fUnkA8 * (4.0f / 3.0f);
    if (!(fScale <= 0.5f))
        m_pUnkA0->Unk7F05C5A0(1.0f);
    else
        m_pUnkA0->Unk7F05C5A0(fScale + fScale);
}

void AProjectileCrockerToyBlast::Unk7F171E5C()
{
    TUINT32 uiCount;
    TUINT32 i = 0;
    TUINT32 iNext;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(
        &m_vUnk10, &uiCount, TNULL, 0, 0x1F4, 0, m_fUnkA4 * 0.5f);
    for (; i < uiCount; i = iNext) {
        iNext = i + 1;
        ANTWorldEntity *pEntity = pResults[i].m_pEntity;
        TClass *pClass = pEntity->GetClass();
        if (pClass->IsA(&ANTCharEntity::ms_oClass)) {
            TUnk7F074AB4 *pMotor = pEntity->m_oComponents.m_pMotor;
            TClass *pMotorObjectClass = pMotor->GetClass();
            if (pMotorObjectClass->IsA(&AGndMotorComponent::ms_oClass)) {
                if (pMotor->Unk16()) {
                    TBOOL bFound = TFALSE;
                    TINT iSlot = 0;
                    if (m_apHit[0] != TNULL) {
                        for (TINT j = 0; j < 12; j++) {
                            if (m_apHit[j] == pEntity)
                                bFound = TTRUE;
                            if (m_apHit[j + 1] == TNULL)
                                break;
                            iSlot++;
                        }
                    }
                    if (!bFound) {
                        m_apHit[iSlot] = pEntity;
                        m_apHit[iSlot + 1] = TNULL;
                        pEntity->Unk7F084650((TObject *)this, 0x5D, &m_vUnk10);
                    }
                }
            }
        }
    }
}
