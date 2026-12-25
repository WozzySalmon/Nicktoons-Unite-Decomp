// Unit 0x7F12378C-0x7F1240DC (was game/AParticleEffectTrigger.cpp): AParticleEffectTrigger
// (include/game/AParticleEffectTrigger.h).

#include <new>
// The original's unused strings after "bad_alloc" are TTextureFactory.h's.
#include "toshi/TTextureFactory.h"
#include "game/AParticleEffectTrigger.h"
#include "game/ARandom.h"
#include "game/AEntityParams.h"

TDEFINE_CLASS(AParticleEffectTrigger, ANTWorldEntity, 0x10000, 16);

AParticleEffectTrigger::AParticleEffectTrigger()
    : m_pEffect(TNULL)
    , m_fCountdown(-1.0f)
    , m_fMinTime(-1.0f)
    , m_fMaxTime(-1.0f)
    , m_strType()
    , m_bStartOn(1)
    , m_bTriggerOnce(TFALSE)
    , m_bCounting(1)
{
}

AParticleEffectTrigger::~AParticleEffectTrigger()
{
}

void AParticleEffectTrigger::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);

    a_pProperties->GetIntAsBool(m_bTriggerOnce, "TriggerOnce");
    a_pProperties->GetValue(m_fMinTime, "MinTime");
    a_pProperties->GetValue(m_fMaxTime, "MaxTime");
    if (m_fMinTime == -1.0f && m_fMaxTime == -1.0f)
        m_fCountdown = -1.0f;
    else
        m_fCountdown = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(m_fMinTime, m_fMaxTime);
    a_pProperties->GetValue(m_strType, "Type");
    TVector4 vAABB(6.0f, 6.0f, 6.0f);
    a_pProperties->GetVector(vAABB, "AABBDimensions");
    SetHalfSize(vAABB);
    a_pProperties->GetIntAsBool(m_bStartOn, "StartOn");
}

void AParticleEffectTrigger::SetMatrix(const TMatrix44 &a_rcTransform)
{
    TMatrix44 mTransform = a_rcTransform;

    mTransform.GetTranslation().y += GetHalfSize()->y;
    ANTWorldEntity::SetMatrix(mTransform);
}

void AParticleEffectTrigger::SetPosition(const TVector4 &a_rcPosition)
{
    TVector4 vPosition = a_rcPosition;

    vPosition.y += GetHalfSize()->y;
    ANTWorldEntity::SetPosition(vPosition);
}

void AParticleEffectTrigger::Tick(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Tick(a_fDeltaTime);

    if (m_bTriggerOnce) {
        if (m_bStartOn && !m_bCounting) {
            m_fCountdown -= a_fDeltaTime;
            if (m_fCountdown <= 0.0f) {
                m_bCounting = 1;
                TFLOAT fMin = m_fMinTime;
                TFLOAT fMax = m_fMaxTime;
                m_fCountdown = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
                StartEffect();
            }
        }
    } else if (m_bStartOn) {
        if (m_fCountdown != -1.0f && (m_ucEntityBits & 0x10)) {
            m_fCountdown -= a_fDeltaTime;
            if (m_fCountdown <= 0.0f) {
                TFLOAT fMin = m_fMinTime;
                TFLOAT fMax = m_fMaxTime;
                m_fCountdown = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
                StartEffect();
            }
        }
    }
}

void *AParticleEffectTrigger::StartEffect()
{
    TVector4 vPosition = m_vTranslation;
    TPString8 *pType = &m_strType;

    vPosition.y -= GetHalfSize()->y;
    AParticleManager *pManager = AParticleManager::ms_pSingleton;
    TVector4 vDirection = GetFacing();
    return pManager->StartEffect(*pType, vPosition, vDirection, 1);
}

void AParticleEffectTrigger::StopEffect()
{
    if (m_pEffect) {
        m_pEffect->StopEmitting(0, 1);
        m_pEffect = TNULL;
    }
}

void AParticleEffectTrigger::OnVisibilityChanged(TBOOL a_bOn)
{
    ANTWorldEntity::OnVisibilityChanged(a_bOn);

    if (m_bStartOn && m_fCountdown == -1.0f) {
        if (a_bOn) {
            m_pEffect = (AParticleSystemGeneric *)StartEffect();
        } else {
            StopEffect();
        }
    }
}

void AParticleEffectTrigger::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    TBOOL bStartOn = m_bStartOn ^ 1;

    m_bStartOn = bStartOn;
    if (m_fCountdown == -1.0f && (m_ucEntityBits & 0x10)) {
        if (bStartOn) {
            m_pEffect = (AParticleSystemGeneric *)StartEffect();
        } else {
            StopEffect();
        }
        return;
    }
    if (m_bStartOn && m_bTriggerOnce) {
        m_bCounting = 0;
    }
}
