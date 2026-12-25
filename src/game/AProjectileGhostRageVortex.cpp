// Unit 0x7F184DDC-0x7F1856EC (was game/AProjectileGhostRageVortex.cpp):
// AProjectileGhostRageVortex (include/game/AProjectileGhostRageVortex.h).

#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AProjectileGhostRageVortex.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AModelManager.h"
#include "game/ASoundManager.h"

extern TPString8 g_strAirVortex __asm__("g_strAirVortex");

TDEFINE_CLASS(AProjectileGhostRageVortex, AProjectile, 0x10000, 16);

AProjectileGhostRageVortex::AProjectileGhostRageVortex()
    : AProjectile(0x17)
{
    m_pEffect = TNULL;
    m_fStageTime = 0.0f;
    m_iStage = -1;
    m_iSound = -1;
    m_apBlowers[0] = ((AModelManager *)AModelManagerView::ms_pSingleton)->CreateInstance(TString8("fx_vortexblowerpart01", 0));
    m_apBlowers[1] = ((AModelManager *)AModelManagerView::ms_pSingleton)->CreateInstance(TString8("fx_vortexblowerpart02", 0));

    for (TINT i = 0; i < 2; i++) {
        m_apBlowers[i]->SetVisible(0);
        m_apBlowers[i]->SetMatrix(TMatrix44::IDENTITY);
        m_apBlowers[i]->SetBlendModeAlpha();
    }

    TFLOAT *pf = m_afStageDurations;
    for (TINT j = 3; j > 0; j--)
        pf[j - 1] = 0.0f;
}

AProjectileGhostRageVortex::~AProjectileGhostRageVortex()
{
    for (TINT i = 0; i < 2; i++) {
        if (m_apBlowers[i]) {
            AModelInstance *pModel = m_apBlowers[i].Get();
            m_apBlowers[i] = TNULL;
            ((AModelManager *)AModelManagerView::ms_pSingleton)->DestroyInstance(pModel);
        }
    }
}

void AProjectileGhostRageVortex::StartRage(ANTWorldEntity *a_pEntity, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3)
{
    m_pFollowed = a_pEntity;
    m_afStageDurations[0] = a_f1;
    m_afStageDurations[1] = a_f2;
    m_afStageDurations[2] = a_f3;
    SetStage(0);

    for (TINT i = 0; i < 2; i++) {
        m_apBlowers[i]->SetOpacity(0.0f);
        m_apBlowers[i]->SetVisible(1);
        m_apBlowers[i]->SetPosition(m_pFollowed->m_vTranslation);
    }

    void *pEffect = AParticleManager::ms_pSingleton->StartEffect(
        g_strAirVortex, m_vPosition, TVector4::VEC_POSX, 1);
    if (pEffect)
        m_pEffect = ((AParticleSystemGeneric *)pEffect)->GetEmitter(g_strAirVortex);
}
void AProjectileGhostRageVortex::Finish()
{
    AProjectile::Finish();
    m_pFollowed = TNULL;
    m_apBlowers[0]->SetVisible(0);
    m_apBlowers[1]->SetVisible(0);
    if (m_pEffect) {
        m_pEffect->m_pData->m_pSystem->StopEmitting(0, 1);
        m_pEffect = TNULL;
    }
}

void AProjectileGhostRageVortex::OnLifeTimeEnd()
{
    Finish();
}

void AProjectileGhostRageVortex::SetStage(TINT a_iState)
{
    m_iStage = a_iState;
    switch (a_iState) {
    case 0:
    if (m_iSound == -1)
        m_iSound = ASoundManager::ms_pSingleton->PlayCue3D(0x7A, *(const TVector3 *)&m_vPosition, -1.0f);
    m_fStageTime = m_afStageDurations[m_iStage];
        return;
    case 1:
    case 2:
    m_fStageTime = m_afStageDurations[m_iStage];
        return;
    default:
    if (m_iSound != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iSound);
        m_iSound = -1;
    }
    m_iStage = -1;
    Finish();
    }
}
void AProjectileGhostRageVortex::Update(TFLOAT a_fDeltaTime)
{
    m_fStageTime -= a_fDeltaTime;
    if (m_fStageTime <= 0.0f)
        SetStage(m_iStage + 1);

    TFLOAT fScale;
    switch (m_iStage) {
    case 0:
        fScale = 1.0f - m_fStageTime / m_afStageDurations[0];
        break;
    case 1:
        fScale = 1.0f;
        break;
    case 2:
        fScale = m_fStageTime / m_afStageDurations[0];
        break;
    default:
        return;
    }

    TMatrix44 oMatrix;
    TVector4 oPosition = m_pFollowed->m_vTranslation;
    for (TINT i = 0; i < 2; i++) {
        m_apBlowers[i]->SetOpacity(fScale * 0.7f);
        m_apBlowers[i]->m_vScale.Set(fScale * 1.7f, fScale * 1.7f, fScale * 1.7f, 1.0f);
        m_apBlowers[i]->GetMatrix(oMatrix);
        TFLOAT fTurn = a_fDeltaTime * 20.0f;
            oMatrix.RotateY2(fScale * fTurn);
        m_apBlowers[i]->SetMatrix(oMatrix);
        m_apBlowers[i]->SetPosition(oPosition);
    }
    if (m_pEffect) {
        m_pEffect->m_pData->m_vVelocity = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
        m_pEffect->m_pData->m_pSystem->SetPosition(oPosition);
    }
}
