// Unit 0x7F184DDC-0x7F1856EC (was game/Unk7F184DDC.cpp):
// AProjectileGhostRageVortex (include/game/AProjectileGhostRageVortex.h).

#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AProjectileGhostRageVortex.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AModelManager.h"
#include "game/ASoundManager.h"

extern TPString8 lbl_80196E40 __asm__("lbl_80196E40");

TDEFINE_CLASS(AProjectileGhostRageVortex, AProjectile, 0x10000, 16);

AProjectileGhostRageVortex::AProjectileGhostRageVortex()
    : AProjectile(0x17)
{
    m_pUnk48 = TNULL;
    m_fUnk60 = 0.0f;
    m_iUnk5C = -1;
    m_iUnk64 = -1;
    m_aRefUnk40[0] = ((AModelManager *)AModelManagerView::ms_pSingleton)->CreateInstance(TString8("fx_vortexblowerpart01", 0));
    m_aRefUnk40[1] = ((AModelManager *)AModelManagerView::ms_pSingleton)->CreateInstance(TString8("fx_vortexblowerpart02", 0));

    for (TINT i = 0; i < 2; i++) {
        m_aRefUnk40[i]->SetVisible(0);
        m_aRefUnk40[i]->SetMatrix(TMatrix44::IDENTITY);
        m_aRefUnk40[i]->SetBlendModeAlpha();
    }

    TFLOAT *pf = m_afUnk50;
    for (TINT j = 3; j > 0; j--)
        pf[j - 1] = 0.0f;
}

AProjectileGhostRageVortex::~AProjectileGhostRageVortex()
{
    for (TINT i = 0; i < 2; i++) {
        if (m_aRefUnk40[i]) {
            AModelInstance *pModel = m_aRefUnk40[i].Get();
            m_aRefUnk40[i] = TNULL;
            ((AModelManager *)AModelManagerView::ms_pSingleton)->DestroyInstance(pModel);
        }
    }
}

void AProjectileGhostRageVortex::StartRage(ANTWorldEntity *a_pEntity, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3)
{
    m_pUnk4C = a_pEntity;
    m_afUnk50[0] = a_f1;
    m_afUnk50[1] = a_f2;
    m_afUnk50[2] = a_f3;
    SetStage(0);

    for (TINT i = 0; i < 2; i++) {
        m_aRefUnk40[i]->SetOpacity(0.0f);
        m_aRefUnk40[i]->SetVisible(1);
        m_aRefUnk40[i]->SetPosition(m_pUnk4C->m_vTranslation);
    }

    void *pEffect = AParticleManager::ms_pSingleton->StartEffect(
        lbl_80196E40, m_vUnk10, TVector4::VEC_POSX, 1);
    if (pEffect)
        m_pUnk48 = ((AParticleSystemGeneric *)pEffect)->GetEmitter(lbl_80196E40);
}
void AProjectileGhostRageVortex::Finish()
{
    AProjectile::Finish();
    m_pUnk4C = TNULL;
    m_aRefUnk40[0]->SetVisible(0);
    m_aRefUnk40[1]->SetVisible(0);
    if (m_pUnk48) {
        m_pUnk48->m_pUnkC->m_pSystem->StopEmitting(0, 1);
        m_pUnk48 = TNULL;
    }
}

void AProjectileGhostRageVortex::OnLifeTimeEnd()
{
    Finish();
}

void AProjectileGhostRageVortex::SetStage(TINT a_iState)
{
    m_iUnk5C = a_iState;
    switch (a_iState) {
    case 0:
    if (m_iUnk64 == -1)
        m_iUnk64 = ASoundManager::ms_pSingleton->PlayCue3D(0x7A, *(const TVector3 *)&m_vUnk10, -1.0f);
    m_fUnk60 = m_afUnk50[m_iUnk5C];
        return;
    case 1:
    case 2:
    m_fUnk60 = m_afUnk50[m_iUnk5C];
        return;
    default:
    if (m_iUnk64 != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iUnk64);
        m_iUnk64 = -1;
    }
    m_iUnk5C = -1;
    Finish();
    }
}
void AProjectileGhostRageVortex::Update(TFLOAT a_fDeltaTime)
{
    m_fUnk60 -= a_fDeltaTime;
    if (m_fUnk60 <= 0.0f)
        SetStage(m_iUnk5C + 1);

    TFLOAT fScale;
    switch (m_iUnk5C) {
    case 0:
        fScale = 1.0f - m_fUnk60 / m_afUnk50[0];
        break;
    case 1:
        fScale = 1.0f;
        break;
    case 2:
        fScale = m_fUnk60 / m_afUnk50[0];
        break;
    default:
        return;
    }

    TMatrix44 oMatrix;
    TVector4 oPosition = m_pUnk4C->m_vTranslation;
    for (TINT i = 0; i < 2; i++) {
        m_aRefUnk40[i]->SetOpacity(fScale * 0.7f);
        m_aRefUnk40[i]->m_vScale.Set(fScale * 1.7f, fScale * 1.7f, fScale * 1.7f, 1.0f);
        m_aRefUnk40[i]->GetMatrix(oMatrix);
        TFLOAT fTurn = a_fDeltaTime * 20.0f;
            oMatrix.RotateY2(fScale * fTurn);
        m_aRefUnk40[i]->SetMatrix(oMatrix);
        m_aRefUnk40[i]->SetPosition(oPosition);
    }
    if (m_pUnk48) {
        m_pUnk48->m_pUnkC->m_vVelocity = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
        m_pUnk48->m_pUnkC->m_pSystem->SetPosition(oPosition);
    }
}
