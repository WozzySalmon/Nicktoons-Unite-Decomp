#include <new>
#include "toshi/TTextureFactory.h"
#include "game/ASoakSlamShockwave.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AEnemy.h"
#include "game/APlayerEntity.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "game/ARandom.h"
#include "game/AVibrationManager.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"

ASoakSlamShockwave::ASoakSlamShockwave(APlayerEntity *a_pOwner)
{
    m_pOwner = a_pOwner;
    m_pSplashEmitter = TNULL;
    m_pRingEmitter = TNULL;
    m_fTime = -1.0f;

    m_aModels[0].SetModel(TString8("fx_soakslamwave", TNULL));
    m_aModels[0].SetTimes(0.0f, 0.1f, 0.5f, 0.66f);
    m_aModels[0].SetScales(0.2f, 2.2f, 2.8f);

    m_aModels[1].SetModel(TString8("fx_soakslamwave", TNULL));
    m_aModels[1].SetTimes(0.125f, 0.25f, 0.66f, 1.166f);
    m_aModels[1].SetScales(0.15f, 2.2f, 3.1f);

    m_aModels[2].SetModel(TString8("fx_soakslamring", TNULL));
    m_aModels[2].SetTimes(0.0f, 0.166f, 0.5f, 1.0f);
    m_aModels[2].SetScales(0.16f, 1.1f, 1.8f);

    m_aModels[3].SetModel(TString8("fx_soakslamring", TNULL));
    m_aModels[3].SetTimes(0.166f, 0.5f, 0.83f, 1.5f);
    m_aModels[3].SetScales(0.18f, 0.9f, 1.5f);
    m_aModels[3].SetAlpha(0.75f);

    m_pMatrices = new TMatrix44[25];
}

ASoakSlamShockwave::~ASoakSlamShockwave()
{
    if (m_pRingEmitter) {
        TNodeList<AParticle> *pList = &m_pRingEmitter->m_oParticleList;
        TNodeList<AParticle>::Iterator it;
        for (it = pList->Begin(); it != pList->End(); it++)
            it->m_iUnk6C = 0;
    }
    if (m_pMatrices) {
        delete[] m_pMatrices;
        m_pMatrices = TNULL;
    }
}

void ASoakSlamShockwave::Start(const TVector4 &a_rPosition, TFLOAT a_fScale)
{
    m_fRadius = a_fScale * 1.3f;
    m_fTime = 0.0f;
    m_fSpawnTime = -0.5f;
    m_iSplashesLeft = 5;
    TVector4 vPosition = a_rPosition;
    vPosition.y += -0.02f;
    m_vPosition = vPosition;
    for (TINT i = 0; i < 4; i++)
        m_aModels[i].Start(a_rPosition, a_fScale);

    AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(g_strSoakSlamRipples, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
    if (pSystem)
        m_pSplashEmitter = pSystem->GetEmitter(g_strSoakSlamRipples);
    pSystem = AParticleManager::ms_pSingleton->StartEffect(g_strSoakSlamImpact, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
    if (pSystem) {
        m_pRingEmitter = pSystem->GetEmitter(g_strSoakSlamImpact);
        m_pRingEmitter->m_pData->m_pSystem->m_vPosition = a_rPosition;
    }

    a_fScale = TMath::Min(a_fScale, 2.0f);
    for (TUINT i = 0; i < 25; i++) {
        if (m_pRingEmitter) {
            AParticle *pParticle = m_pRingEmitter->EmitOne();
            if (pParticle) {
                TVector4 vVelocity = pParticle->m_vVelocity;
                vVelocity.Multiply(a_fScale);
                pParticle->SetVelocity(vVelocity);
            }
        }
    }
    if (m_pRingEmitter) {
        TNodeList<AParticle> *pList = &m_pRingEmitter->m_oParticleList;
        TNodeList<AParticle>::Iterator it;
        TINT iOffset = 0;
        for (it = pList->Begin(); it != pList->End(); it++, iOffset += 0x40)
            it->m_iUnk6C = iOffset + (TINT)m_pMatrices;
        m_pRingEmitter->FaceCamera();
    }
    AVibrationManager::ms_pSingleton->PlayByStrength(m_pOwner->m_iPlayerIndex, 0, 2, 2, 0);
}

void ASoakSlamShockwave::Update(TFLOAT a_fDeltaTime)
{
    if (m_fTime < 0.0f)
        return;
    m_fTime += a_fDeltaTime;
    if (m_fTime >= 1.5f) {
        m_fTime = -1.0f;
        for (TINT i = 0; i < 4; i++)
            m_aModels[i].Hide();
        return;
    }
    for (TINT i = 0; i < 4; i++)
        m_aModels[i].Update(m_fTime);

    if (m_iSplashesLeft > 0) {
        m_fSpawnTime += a_fDeltaTime;
        if (m_fSpawnTime >= 0.166f) {
            do {
                m_fSpawnTime -= 0.166f;
                m_iSplashesLeft--;
                if (m_pSplashEmitter) {
                    AParticle *pParticle = m_pSplashEmitter->EmitOne();
                    if (pParticle) {
                        TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
                        TVector4 vDirection(pRandom->GetFloatMinMax(-1.0f, 1.0f), 0.0f, pRandom->GetFloatMinMax(-1.0f, 1.0f), 1.0f);
                        vDirection.Normalise();
                        pParticle->SetPosition(m_vPosition + vDirection * pRandom->GetFloatRange(0.0f, 0.75f));
                    }
                }
                if (m_iSplashesLeft == 0 && m_pSplashEmitter) {
                    m_pSplashEmitter->m_pData->m_pSystem->StopEmitting(0, 1);
                    m_pSplashEmitter = TNULL;
                }
            } while (m_fSpawnTime >= 0.166f);
        }
    }

    if (m_fTime < 1.0f) {
        TVector4 vSphere = m_vPosition;
        vSphere.w = m_fTime * m_fRadius;
        TFLOAT fDistance = 0.0f;
        TUINT8 aUnk[0x10];
        ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideSphere(&vSphere, &fDistance, aUnk, m_pOwner->m_pCollision, TNULL, 0, -0xB1, 0x27);
        if (pHit && pHit->m_pOwner->IsA(&AEnemy::ms_oClass)) {
            TObject &oObject = *pHit->m_pOwner;
            static_cast<ANTWorldEntity &>(oObject).HandleMessage(static_cast<TObject *>(m_pOwner), 0x23, &m_vPosition);
        }
    }

    if (m_pRingEmitter) {
        AParticleSystemGeneric *pSystem = m_pRingEmitter->m_pData->m_pSystem;
        if (!pSystem->m_pEmitter->GetNumParticles()) {
            TNodeList<AParticle> *pList = &m_pRingEmitter->m_oParticleList;
            TNodeList<AParticle>::Iterator it;
            for (it = pList->Begin(); it != pList->End(); it++)
                it->m_iUnk6C = 0;
            pSystem->Kill();
            m_pRingEmitter = TNULL;
        } else {
            TNodeList<AParticle> *pList = &m_pRingEmitter->m_oParticleList;
            TNodeList<AParticle>::Iterator it;
            TINT i = 0;
            for (it = pList->Begin(); it != pList->End(); it++, i++)
                it->SetMatrix(m_pMatrices[i]);
            m_pRingEmitter->FaceCamera();
        }
    }
}

// A guess at the stripped function whose constants close the .rodata.
void ASoakSlamShockwave::Stop()
{
    m_fTime = -1.0f;
    m_fSpawnTime = 0.0f;
}
