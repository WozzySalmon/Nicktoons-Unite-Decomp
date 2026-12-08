// Unit 0x7F17985C-0x7F17A2F4: AProjectileAirBlastVortex
// (include/game/AProjectileAirBlastVortex.h).

#include <new>
// The original's .rodata has TRenderName.h's "[ERROR]" string and the two
// TTextureFactory HAL strings after "bad_alloc", before this unit's floats.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileAirBlastVortex.h"
#include "game/ASoundManager.h"
#include "game/TUnk8019599C.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"

// Pooled names, filled in by another unit's TPString8Initialiser table.
extern TPString8 lbl_80196E40 __asm__("lbl_80196E40");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

TDEFINE_CLASS(AProjectileAirBlastVortex, AProjectile, 0x10000, 16);

AProjectileAirBlastVortex::AProjectileAirBlastVortex()
    : AProjectile(0xA)
    , m_oUnk48(0.0f)
    , m_oUnk8C(1.0f, 1.0f)
    , m_oUnkD0(0.5f, 2.0f, 0.25f, 30.0f)
{
    m_iUnk164 = -1;
    m_pUnk160 = TNULL;

    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_vortexblowerpart01");
        m_aModels[0] = pManager->Unk7F05F25C(oName);
    }
    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_vortexblowerpart02");
        m_aModels[1] = pManager->Unk7F05F25C(oName);
    }

    for (TINT i = 0; i < 2; i++) {
        m_aModels[i]->Unk7F05C010(0);
        m_aModels[i]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_aModels[i]->Unk7F05C808();
    }

    TFLOAT fMinimum = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk5C;
    m_oUnk48.Unk7F1E4F90(1.0f / fMinimum, 1.0f);
    m_oUnk48.Unk7F1E4F90(-1.0f / (TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk60 - fMinimum), 0.0f);
    m_oUnk8C.Unk7F1E5128(-0.5f, 2.0f);
}

AProjectileAirBlastVortex::~AProjectileAirBlastVortex()
{
    for (TINT i = 0; i < 2; i++) {
        if (m_aModels[i]) {
            AModelInstance *pModel = m_aModels[i].Get();
            m_aModels[i] = TNULL;
            lbl_801958A0->Unk7F05F410(pModel);
        }
    }
}

void AProjectileAirBlastVortex::Unk11(const TMatrix44 &a_rcTransform)
{
    m_vUnk10 = a_rcTransform.GetTranslation();
    m_matUnk120 = a_rcTransform;

    for (TINT i = 0; i < 2; i++) {
        m_aModels[i]->Unk7F05C5A0(0.0f);
        m_aModels[i]->Unk7F05BBDC(a_rcTransform);
        m_aModels[i]->Unk7F05C010(1);
    }

    m_oUnk48.Unk7F1E5038();
    m_oUnk8C.Unk7F1E51A8();
    m_iUnkC0 = 0;
    m_oUnkD0.Unk7F1E2310();

    AParticleSystemGeneric *pEffect = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196E40, m_vUnk10, a_rcTransform.AsBasisVector4(BASISVECTOR_RIGHT), 1);
    m_pUnk160 = pEffect ? pEffect->GetEmitter(lbl_80196E40) : TNULL;

    if (m_iUnk164 == -1)
        m_iUnk164 = ASoundManager::ms_pSingleton->Unk7F03CE84(
            0x7A, *(const TVector3 *)&m_vUnk10, -1.0f);
}

void AProjectileAirBlastVortex::Unk06()
{
    if (m_iUnk164 != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iUnk164);
        m_iUnk164 = -1;
    }
    AProjectile::Unk06();
    m_aModels[0]->Unk7F05C010(0);
    m_aModels[1]->Unk7F05C010(0);
    if (m_pUnk160) {
        m_pUnk160->m_pUnkC->m_pUnk0->Unk7F22CF48(0, 1);
        m_pUnk160 = TNULL;
    }
}

void AProjectileAirBlastVortex::Unk07()
{
    Unk06();
}

void AProjectileAirBlastVortex::Unk03(TFLOAT a_fDeltaTime)
{
    TUnk7F1E4F50 *pFade = &m_oUnk48;
    pFade->Unk7F1E504C(a_fDeltaTime);
    TFLOAT fValue = pFade->m_fUnk38;
    if (!(fValue > 0.0f)) {
        Unk06();
        return;
    }
    if (!(fValue < 1.0f))
        m_iUnkC0 = 1;
    TMath::Clip(fValue, 0.0f, 1.0f);
    TUnk7F1E50DC *pColour = &m_oUnk8C;
    if (m_iUnkC0)
        pColour->Unk7F1E51C4(a_fDeltaTime);

    TVector4 oColour(pColour->m_fUnk24, pColour->m_fUnk24, 1.0f, 1.0f);
    m_oUnkD0.Unk7F1E2370(a_fDeltaTime);

    TVector4 oPosition(m_oUnkD0.m_vUnk20);
    oPosition.y = 0.0f;
    TMatrix44 oMatrix;
    m_matUnk120.RotateVector(oPosition);
    oPosition.Add(m_vUnk10);

    for (TINT i = 0; i < 2; i++) {
        m_aModels[i]->Unk7F05C5A0(fValue);
        m_aModels[i]->m_vUnk20 = oColour;
        m_aModels[i]->Unk7F05BDBC(oMatrix);
        oMatrix.Unk7F2932B8(TUnk8019599C::ms_pSingleton->m_pUnk34->m_afUnk54[i] * a_fDeltaTime);
        oMatrix.SetTranslation(oPosition);
        m_aModels[i]->Unk7F05BBDC(oMatrix);
    }

    if (m_pUnk160) {
        m_pUnk160->m_pUnkC->m_vUnk90 = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
        oPosition.y -= TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk64;
        m_pUnk160->m_pUnkC->m_pUnk0->SetPosition(oPosition);
    }
}

void Unk7F17A1E0(AProjectileAirBlastVortex *a_pObject, TVector4 &a_rOut)
{
    a_pObject->m_aModels[0]->Unk7F05BF24Out(a_rOut);
}
