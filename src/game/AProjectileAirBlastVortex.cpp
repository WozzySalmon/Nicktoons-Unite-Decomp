// Unit 0x7F17985C-0x7F17A2F4: AProjectileAirBlastVortex
// (include/game/AProjectileAirBlastVortex.h).

#include <new>
// The original's .rodata has TRenderName.h's "[ERROR]" string and the two
// TTextureFactory HAL strings after "bad_alloc", before this unit's floats.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileAirBlastVortex.h"
#include "game/ASoundManager.h"
#include "game/AGameplayData.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"

// Pooled names, filled in by another unit's TPString8Initialiser table.
extern TPString8 g_strAirVortex __asm__("g_strAirVortex");
extern AModelManager *g_pModelManager __asm__("g_pModelManager");

TDEFINE_CLASS(AProjectileAirBlastVortex, AProjectile, 0x10000, 16);

AProjectileAirBlastVortex::AProjectileAirBlastVortex()
    : AProjectile(0xA)
    , m_oFade(0.0f)
    , m_oColourKeys(1.0f, 1.0f)
    , m_oWander(0.5f, 2.0f, 0.25f, 30.0f)
{
    m_iSound = -1;
    m_pEffect = TNULL;

    {
        AModelManager *pManager = g_pModelManager;
        TString8 oName("fx_vortexblowerpart01");
        m_aModels[0] = pManager->CreateInstance(oName);
    }
    {
        AModelManager *pManager = g_pModelManager;
        TString8 oName("fx_vortexblowerpart02");
        m_aModels[1] = pManager->CreateInstance(oName);
    }

    for (TINT i = 0; i < 2; i++) {
        m_aModels[i]->SetVisible(0);
        m_aModels[i]->SetMatrix(TMatrix44::IDENTITY);
        m_aModels[i]->SetBlendModeAlpha();
    }

    TFLOAT fMinimum = AGameplayData::ms_pSingleton->m_pEffects->m_fVortexGrowTime;
    m_oFade.AddKey(1.0f / fMinimum, 1.0f);
    m_oFade.AddKey(-1.0f / (AGameplayData::ms_pSingleton->m_pEffects->m_fVortexTime - fMinimum), 0.0f);
    m_oColourKeys.AddKey(-0.5f, 2.0f);
}

AProjectileAirBlastVortex::~AProjectileAirBlastVortex()
{
    for (TINT i = 0; i < 2; i++) {
        if (m_aModels[i]) {
            AModelInstance *pModel = m_aModels[i].Get();
            m_aModels[i] = TNULL;
            g_pModelManager->DestroyInstance(pModel);
        }
    }
}

void AProjectileAirBlastVortex::StartAt(const TMatrix44 &a_rcTransform)
{
    m_vPosition = a_rcTransform.GetTranslation();
    m_matStartTransform = a_rcTransform;

    for (TINT i = 0; i < 2; i++) {
        m_aModels[i]->SetOpacity(0.0f);
        m_aModels[i]->SetMatrix(a_rcTransform);
        m_aModels[i]->SetVisible(1);
    }

    m_oFade.Reset();
    m_oColourKeys.Reset();
    m_iStage = 0;
    m_oWander.Reset();

    AParticleSystemGeneric *pEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strAirVortex, m_vPosition, a_rcTransform.AsBasisVector4(BASISVECTOR_RIGHT), 1);
    m_pEffect = pEffect ? pEffect->GetEmitter(g_strAirVortex) : TNULL;

    if (m_iSound == -1)
        m_iSound = ASoundManager::ms_pSingleton->PlayCue3D(
            0x7A, *(const TVector3 *)&m_vPosition, -1.0f);
}

void AProjectileAirBlastVortex::Finish()
{
    if (m_iSound != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iSound);
        m_iSound = -1;
    }
    AProjectile::Finish();
    m_aModels[0]->SetVisible(0);
    m_aModels[1]->SetVisible(0);
    if (m_pEffect) {
        m_pEffect->m_pData->m_pSystem->StopEmitting(0, 1);
        m_pEffect = TNULL;
    }
}

void AProjectileAirBlastVortex::OnLifeTimeEnd()
{
    Finish();
}

void AProjectileAirBlastVortex::Update(TFLOAT a_fDeltaTime)
{
    AKeyframedValue *pFade = &m_oFade;
    pFade->Update(a_fDeltaTime);
    TFLOAT fValue = pFade->m_fValue;
    if (fValue <= 0.0f) {
        Finish();
        return;
    }
    if (fValue >= 1.0f)
        m_iStage = 1;
    TMath::Clip(fValue, 0.0f, 1.0f);
    AKeyframedSpeed *pColour = &m_oColourKeys;
    if (m_iStage)
        pColour->Update(a_fDeltaTime);

    TVector4 oColour(pColour->m_fValue, pColour->m_fValue, 1.0f, 1.0f);
    m_oWander.Update(a_fDeltaTime);

    TVector4 oPosition(m_oWander.m_vOffset);
    oPosition.y = 0.0f;
    TMatrix44 oMatrix;
    m_matStartTransform.RotateVector(oPosition);
    oPosition.Add(m_vPosition);

    for (TINT i = 0; i < 2; i++) {
        m_aModels[i]->SetOpacity(fValue);
        m_aModels[i]->m_vScale = oColour;
        m_aModels[i]->GetMatrix(oMatrix);
        oMatrix.RotateY2(AGameplayData::ms_pSingleton->m_pEffects->m_afVortexSpins[i] * a_fDeltaTime);
        oMatrix.SetTranslation(oPosition);
        m_aModels[i]->SetMatrix(oMatrix);
    }

    if (m_pEffect) {
        m_pEffect->m_pData->m_vVelocity = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
        oPosition.y -= AGameplayData::ms_pSingleton->m_pEffects->m_fVortexDrop;
        m_pEffect->m_pData->m_pSystem->SetPosition(oPosition);
    }
}

void GetVortexPosition(AProjectileAirBlastVortex *a_pObject, TVector4 &a_rOut)
{
    a_pObject->m_aModels[0]->GetModelPosition(a_rOut);
}
