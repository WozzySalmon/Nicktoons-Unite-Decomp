// Unit 0x7F1F0D68-0x7F1F1AF4: AShieldBob (include/game/AShieldBob.h). The
// shields' helper objects before it are their own units (AShieldGhostEffect.cpp,
// AShieldImpactEffect.cpp), each with its own "bad_alloc".
#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "toshi/TTextureFactory.h"
#include "game/AShieldGhostEffect.h"
#include "game/AShieldImpactEffect.h"
#include "toshi/TPString8.h"
#include "game/ABobShieldImpact.h"
#include "game/AShieldBob.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ARandom.h"
#include "game/AAnimatableObject.h"
#include "game/AParticle.h"
#include "game/AShieldDoomsday.h"

extern TFLOAT GetOpacity(AShieldEffect *a_pUnk) __asm__("GetOpacity__13AShieldEffect");
extern TPString8 g_strBubblesShield __asm__("g_strBubblesShield");
extern const TFLOAT g_fShieldHeight __asm__("_20APropShieldGenerator.ms_fShieldHeight");
extern const TFLOAT g_fShieldForwardOffset __asm__("g_fShieldForwardOffset");
extern const TFLOAT g_fShieldRaisedOpacity __asm__("g_fShieldRaisedOpacity");
extern TPString8 g_strShieldBreakBob __asm__("g_strShieldBreakBob");
extern TPString8 g_strFxSbshield __asm__("g_strFxSbshield");

TDEFINE_CLASS_NORUNTIME(AShieldBob, AShield, 0x10000, 1);

AShieldBob::AShieldBob(void *a_pUnk)
    : AShield(g_strFxSbshield, TString8("fx_sbshieldglow"), a_pUnk, 1.0f)
{
    m_pParticleEmitter = TNULL;
    for (TINT i = 0; i < 3; i++)
        m_apEffects[i] = new ABobShieldImpact();
    m_aModel[0] = g_pModelManager->CreateInstance(TString8("fx_sbshieldadd"));
    m_aModel[1] = g_pModelManager->CreateInstance(TString8("fx_sbshieldadd2"));
    for (TINT i = 0; i < 2; i++) {
        m_aModel[i]->SetMatrix(TMatrix44::IDENTITY);
        m_aModel[i]->SetVisible(0);
        m_aModel[i]->SetBlendModeAlpha();
        m_aModel[i]->SetFXMaterialFlag(1);
    }
    m_iHumCue = 0x4A;
}


AShieldBob::~AShieldBob()
{
    AShieldEffect **pp = m_apEffects;
    for (TINT i = 3; i != 0; i--) {
        AShieldEffect *p = *pp++;
        if (p != TNULL)
            delete p;
    }
    for (TINT i = 0; i < 2; i++) {
        if (m_aModel[i]) {
            AModelInstance *pModel = m_aModel[i].Get();
            m_aModel[i] = TNULL;
            g_pModelManager->DestroyInstance(pModel);
        }
    }
}

void AShieldBob::Raise()
{
    AShield::Raise();
    for (TINT i = 0; i < 2; i++) {
        m_aModel[i]->SetPosition(m_vTranslation);
        m_aModel[i]->SetVisible(1);
    }
    m_fGlowPhase = 0.0f;
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    m_fParticleTime = pRandom->GetFloatMinMax(0.45f, 0.65f);
    m_pAnimatable->GetModelRef()->SetOpacity(0.2f);
    void *pEffect = AParticleManager::ms_pSingleton->StartEffect(g_strBubblesShield, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
    if (pEffect != TNULL)
        m_pParticleEmitter = ((AParticleSystemGeneric *)pEffect)->GetEmitter(g_strBubblesShield);
}


void AShieldBob::Lower()
{
    if (m_iShieldUp != 0) {
        AShield::Lower();
        for (TINT i = 0; i < 2; i++)
            m_aModel[i]->SetVisible(0);
        if (m_pParticleEmitter != TNULL) {
            m_pParticleEmitter->m_pData->m_pSystem->StopEmitting(0, 1);
            m_pParticleEmitter = TNULL;
        }
    }
}

void AShieldBob::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iShieldUp == 0)
        return;
    SetPosition(((ANTWorldEntity *)m_pProtected)->m_vTranslation);
    ANTWorldEntityAnimated::Tick(a_fDeltaTime);
    m_fGlowPhase += a_fDeltaTime;
    if (m_fGlowPhase >= 6.0f)
        m_fGlowPhase -= 6.0f;
    TFLOAT fMax = GetOpacity(m_apEffects[0]);
    for (TINT i = 1; i < 3; i++) {
        TFLOAT f = GetOpacity(m_apEffects[i]);
        if (fMax < f)
            fMax = f;
    }
    if (g_fShieldRaisedOpacity == fMax)
        fMax = GetGlowOpacity();
    {
        TRef<AModelInstance> refModel = m_pAnimatable->GetModelRef();
        refModel->SetOpacity(fMax);
    }
    for (TINT i = 0; i < 3; i++)
        m_apEffects[i]->Update(a_fDeltaTime);
    m_fParticleTime -= a_fDeltaTime;
    if (m_fParticleTime <= 0.0f) {
        TRandom &rRandom = ARandom::ms_pSingleton->m_oRandom;
        m_fParticleTime = rRandom.GetFloatMinMax(0.45f, 0.65f);
        if (m_pParticleEmitter != TNULL) {
            AParticle *pParticle = m_pParticleEmitter->EmitOne();
            if (pParticle != TNULL) {
                TFLOAT fX = rRandom.GetFloatMinMax(-1.0f, 1.0f);
                TFLOAT fY = rRandom.GetFloatMinMax(-1.0f, 0.0f);
                TFLOAT fZ = rRandom.GetFloatMinMax(-1.0f, 1.0f);
                TVector4 vDir(fX, fY, fZ, 1.0f);
                vDir.Normalise();
                TVector4 vPos = GetTranslation();
                vPos.y += g_fShieldHeight;
                pParticle->SetPosition(vPos + vDir * g_fShieldForwardOffset);
            }
        }
    }
    UpdateHumSound();
}


TFLOAT AShieldBob::GetGlowOpacity()
{
    TFLOAT fResult;
    if (m_fGlowPhase <= 3.0f)
        fResult = m_fGlowPhase * (1.0f / 6.0f) + 0.2f;
    else
        fResult = ((1.0f - (m_fGlowPhase - 3.0f) * (1.0f / 3.0f)) * 0.5f) + 0.2f;
    return fResult;
}

void AShieldBob::SetPosition(const TVector4 &a_rcPosition)
{
    AShield::SetPosition(a_rcPosition);
    m_aModel[0]->SetPosition(a_rcPosition);
    m_aModel[1]->SetPosition(a_rcPosition);
}

void AShieldBob::OnShieldBroken(const TVector4 &a_rcPosition, const TVector4 &a_rcDirection)
{
    AShield::OnShieldBroken(a_rcPosition, a_rcDirection);
    void *pEffect = AParticleManager::ms_pSingleton->StartEffect(g_strShieldBreakBob, a_rcPosition, a_rcDirection, 1);
    if (pEffect != TNULL) {
        AParticleEmitter *pEmitter = ((AParticleSystemGeneric *)pEffect)->GetEmitter(g_strShieldBreakBob);
        pEmitter->EmitCount(pEmitter->m_pData->m_pType->m_iNumToPreEmit);
    }
}

