#include <new>
#include "toshi/TTextureFactory.h"
#include "game/TUnk7F1F53C4.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AEnemy.h"
#include "game/APlayerEntity.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "game/ARandom.h"
#include "game/TUnk801956B8.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F068444.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"

TUnk7F1F53C4::TUnk7F1F53C4(APlayerEntity *a_pOwner)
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

TUnk7F1F53C4::~TUnk7F1F53C4()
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

void TUnk7F1F53C4::Start(const TVector4 &a_rPosition, TFLOAT a_fScale)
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

    AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197238, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
    if (pSystem)
        m_pSplashEmitter = pSystem->GetEmitter(lbl_80197238);
    pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197234, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
    if (pSystem) {
        m_pRingEmitter = pSystem->GetEmitter(lbl_80197234);
        m_pRingEmitter->m_pUnkC->m_pUnk0->m_vPosition = a_rPosition;
    }

    a_fScale = TMath::Min(a_fScale, 2.0f);
    for (TUINT i = 0; i < 25; i++) {
        if (m_pRingEmitter) {
            AParticle *pParticle = m_pRingEmitter->Unk7F233D80();
            if (pParticle) {
                TVector4 vVelocity = pParticle->m_vUnk20;
                vVelocity.Multiply(a_fScale);
                pParticle->m_vUnk20 = vVelocity;
            }
        }
    }
    if (m_pRingEmitter) {
        TNodeList<AParticle> *pList = &m_pRingEmitter->m_oParticleList;
        TNodeList<AParticle>::Iterator it;
        TINT iOffset = 0;
        for (it = pList->Begin(); it != pList->End(); it++, iOffset += 0x40)
            it->m_iUnk6C = iOffset + (TINT)m_pMatrices;
        m_pRingEmitter->Unk7F233FCC();
    }
    TUnk801956B8::ms_pSingleton->Unk7F02F6F4(m_pOwner->m_pUnk318, 0, 2, 2, 0);
}

void TUnk7F1F53C4::Update(TFLOAT a_fDeltaTime)
{
    if (m_fTime < 0.0f)
        return;
    m_fTime += a_fDeltaTime;
    if (!(m_fTime < 1.5f)) {
        m_fTime = -1.0f;
        for (TINT i = 0; i < 4; i++)
            m_aModels[i].Hide();
        return;
    }
    for (TINT i = 0; i < 4; i++)
        m_aModels[i].Update(m_fTime);

    if (m_iSplashesLeft > 0) {
        m_fSpawnTime += a_fDeltaTime;
        if (!(m_fSpawnTime < 0.166f)) {
            do {
                m_fSpawnTime -= 0.166f;
                m_iSplashesLeft--;
                if (m_pSplashEmitter) {
                    AParticle *pParticle = m_pSplashEmitter->Unk7F233D80();
                    if (pParticle) {
                        TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
                        TVector4 vDirection(pRandom->GetFloatMinMax(-1.0f, 1.0f), 0.0f, pRandom->GetFloatMinMax(-1.0f, 1.0f), 1.0f);
                        vDirection.Normalise();
                        pParticle->m_vUnk10 = m_vPosition + vDirection * pRandom->GetFloatRange(0.0f, 0.75f);
                    }
                }
                if (m_iSplashesLeft == 0 && m_pSplashEmitter) {
                    m_pSplashEmitter->m_pUnkC->m_pUnk0->Unk7F22CF48(0, 1);
                    m_pSplashEmitter = TNULL;
                }
            } while (m_fSpawnTime >= 0.166f);
        }
    }

    if (!(m_fTime >= 1.0f)) {
        TVector4 vSphere = m_vPosition;
        vSphere.w = m_fTime * m_fRadius;
        TFLOAT fDistance = 0.0f;
        TUINT8 aUnk[0x10];
        TUnk7F068444 *pHit = TUnk801958E8::ms_pSingleton->Unk7F064424(&vSphere, &fDistance, aUnk, m_pOwner->m_pUnk20, TNULL, 0, -0xB1, 0x27);
        if (pHit && pHit->m_pUnk34->GetClass()->IsA(&AEnemy::ms_oClass)) {
            TObject &oObject = *pHit->m_pUnk34;
            ANTWorldEntity *pTarget = &static_cast<ANTWorldEntity &>(oObject);
            pTarget->Unk7F084650(static_cast<TObject *>(m_pOwner), 0x23, &m_vPosition);
        }
    }

    if (m_pRingEmitter) {
        AParticleSystemGeneric *pSystem = m_pRingEmitter->m_pUnkC->m_pUnk0;
        if (!pSystem->m_pEmitter->Unk7F233E20()) {
            TNodeList<AParticle> *pList = &m_pRingEmitter->m_oParticleList;
            TNodeList<AParticle>::Iterator it;
            for (it = pList->Begin(); it != pList->End(); it++)
                it->m_iUnk6C = 0;
            pSystem->Unk7F22CF78();
            m_pRingEmitter = TNULL;
        } else {
            TNodeList<AParticle> *pList = &m_pRingEmitter->m_oParticleList;
            TNodeList<AParticle>::Iterator it;
            TINT i = 0;
            for (it = pList->Begin(); it != pList->End(); it++) {
                it->m_pUnk6C = &m_pMatrices[i];
                i++;
            }
            m_pRingEmitter->Unk7F233FCC();
        }
    }
}

// A guess at the stripped function whose constants close the .rodata.
void TUnk7F1F53C4::Stop()
{
    m_fTime = -1.0f;
    m_fSpawnTime = 0.0f;
}
