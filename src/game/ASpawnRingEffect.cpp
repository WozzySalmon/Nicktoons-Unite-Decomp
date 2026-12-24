// Unit 0x7F1FD720-0x7F1FE320: the spawn ring effect
// (include/game/ASpawnRingEffect.h).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TMatrix44.h"
#include "toshi/TPString8Static.h"
#include "game/ASpawnRingEffect.h"
#include "game/AModelManager.h"
#include "game/ANTWorldEntity.h"
#include "game/AParticleSystemGeneric.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ASoundManager.h"

// The particle effect's name ("enemy_spawn", in game/APooledStrings.cpp).
extern TPString8 g_strEnemySpawn;

// AModelInstance's translation getter (it writes the translation row into r4).
void GetModelPosition(AModelInstance *a_pModel, TVector4 &a_rOut) __asm__("GetModelPosition__FP14AModelInstanceR8TVector4");

TPString8Static s_strUnk8012D46C("anim_up");

ASpawnRingEffect::ASpawnRingEffect() : m_pTarget(TNULL), m_iInUse(0)
{
    m_iKind = 0;
    for (TINT i = 0; i < 7; i++)
        m_aModels[i] = AModelManager::ms_pSingleton->CreateInstance(TString8("fx_spawnring", TNULL));
    m_aModels[7] = AModelManager::ms_pSingleton->CreateInstance(TString8("fx_pickupvolumelightpower", TNULL));
    for (TINT j = 4; j >= 0; j--)
        m_apEffects[j] = TNULL;
}

ASpawnRingEffect::~ASpawnRingEffect()
{
    Stop(TTRUE);
}

void ASpawnRingEffect::Start(ANTWorldEntity *a_pTarget, TINT a_iType)
{
    m_pTarget = a_pTarget;
    TINT iEffects = 0;
    m_iKind = a_iType;
    switch (a_iType) {
        case 0:
            break;
        case 1:
            iEffects = 2;
            break;
        case 2:
            iEffects = 5;
            break;
    }

    TVector4 vPos = a_pTarget->GetTranslation() + TVector4::VEC_NEGY * 0.1f;
    for (TINT i = 0; i < iEffects; i++)
        m_apEffects[i] = AParticleManager::ms_pSingleton->StartEffect(g_strEnemySpawn, vPos, TVector4::VEC_NEGY, TTRUE);

    for (TINT j = 0; j < 7; j++) {
        m_aModels[j]->SetVisible(1);
        m_aModels[j]->SetBlendModeAlpha();
        m_aModels[j]->SetMatrix(TMatrix44::IDENTITY);
        m_aModels[j]->SetPosition(vPos);
        m_afLife[j] = 1.5f;
        m_afSpeed[j] = 3.0f;
    }
    m_aModels[7]->SetVisible(1);
    m_aModels[7]->SetBlendModeAlpha();
    m_aModels[7]->SetPosition(vPos);

    m_afScale[0] = 1.0f;
    m_afLife[5] = 1.5f;
    m_aModels[5]->m_vScale.Set(1.0f, 1.0f, 1.0f, 1.0f);
    m_afScale[1] = 1.0f;
    m_afLife[6] = 1.5f;
    m_aModels[6]->m_vScale.Set(1.0f, 1.0f, 1.0f, 1.0f);

    m_iInUse = 1;
    m_fTime = 0.0f;
    Update(0.0f);
    ASoundManager::ms_pSingleton->PlayCue3D(0x73, a_pTarget->GetTranslation().AsVector3(), -1.0f);
}

void ASpawnRingEffect::Update(TFLOAT a_fDeltaTime)
{
    if (m_afLife[0] == 0.0f && m_afLife[1] == 0.0f && m_afLife[2] == 0.0f && m_afLife[3] == 0.0f &&
        m_afLife[4] == 0.0f) {
        Stop(TFALSE);
        return;
    }

    if (m_aModels[7]) {
        TFLOAT fAlpha;
        TFLOAT fHeight;
        if (m_fTime <= 0.25f) {
            fAlpha = 1.0f;
            fHeight = m_fTime * 7.5757575f;
        } else if (m_fTime <= 0.33f) {
            fAlpha = 1.0f - (m_fTime - 0.25f) * 0.92592592f;
            fHeight = m_fTime * 7.5757575f;
        } else {
            fAlpha = 1.0f - (m_fTime - 0.25f) * 0.92592592f;
            fHeight = 2.5f - (m_fTime - 0.33f);
        }
        if (fHeight > 0.0f) {
            TVector4 vScale(2.0f, fHeight, 2.0f, 1.0f);
            m_aModels[7]->m_vScale = vScale;
        } else {
            fAlpha = 0.0f;
        }
        m_aModels[7]->SetOpacity(fAlpha);
    }

    if (m_fTime > 0.0f)
        RaiseRing(a_fDeltaTime, 0);
    if (m_fTime > 0.25f) {
        RaiseRing(a_fDeltaTime, 1);
        GrowRing(a_fDeltaTime, 5);
    }
    if (m_fTime > 0.5f)
        RaiseRing(a_fDeltaTime, 2);
    if (m_fTime > 0.75f) {
        RaiseRing(a_fDeltaTime, 3);
        GrowRing(a_fDeltaTime, 6);
    }
    if (m_fTime > 1.0f)
        RaiseRing(a_fDeltaTime, 4);
    m_fTime += a_fDeltaTime;
}

void ASpawnRingEffect::Stop(TINT a_bRelease)
{
    if (a_bRelease) {
        for (TINT i = 0; i < 8; i++) {
            if (m_aModels[i] != TNULL) {
                AModelInstance *pModel = m_aModels[i];
                m_aModels[i] = TNULL;
                AModelManager::ms_pSingleton->DestroyInstance(pModel);
            }
        }
    }
    for (TINT j = 0; j < 5; j++) {
        if (m_apEffects[j]) {
            m_apEffects[j]->StopEmitting(0, 1);
            m_apEffects[j] = TNULL;
        }
    }
    m_iInUse = 0;
}

void ASpawnRingEffect::RaiseRing(TFLOAT a_fDeltaTime, TINT a_iRing)
{
    TVector4 vPos;
    GetModelPosition(m_aModels[a_iRing], vPos);
    m_afSpeed[a_iRing] += a_fDeltaTime * -2.0f;
    if (m_afSpeed[a_iRing] < 0.0f)
        m_afSpeed[a_iRing] = 0.0f;
    vPos.Add(TVector4::VEC_NEGY * m_afSpeed[a_iRing] * a_fDeltaTime);
    m_aModels[a_iRing]->SetPosition(vPos);
    if (m_apEffects[a_iRing])
        m_apEffects[a_iRing]->m_vPosition = vPos;

    m_afLife[a_iRing] -= a_fDeltaTime;
    if (m_afLife[a_iRing] < 0.0f) {
        m_afLife[a_iRing] = 0.0f;
        if (m_apEffects[a_iRing]) {
            m_apEffects[a_iRing]->StopEmitting(0, 1);
            m_apEffects[a_iRing] = TNULL;
        }
    }
    TFLOAT fFade = m_afLife[a_iRing] * 0.6666667f;
    if (fFade > 0.5f)
        m_aModels[a_iRing]->SetOpacity(1.0f);
    else
        m_aModels[a_iRing]->SetOpacity(fFade + fFade);
}

void ASpawnRingEffect::GrowRing(TFLOAT a_fDeltaTime, TINT a_iRing)
{
    m_afScale[a_iRing - 5] += a_fDeltaTime * 1.5f;
    TFLOAT fScale = m_afScale[a_iRing - 5];
    SetModelUnk20(m_aModels[a_iRing], fScale);
    m_afLife[a_iRing] -= a_fDeltaTime;
    if (m_afLife[a_iRing] < 0.0f)
        m_afLife[a_iRing] = 0.0f;
    TFLOAT fFade = m_afLife[a_iRing] * 0.6666667f;
    if (fFade > 0.66f)
        m_aModels[a_iRing]->SetOpacity(1.0f);
    else
        m_aModels[a_iRing]->SetOpacity(fFade * 1.5151515f);
}

