// Unit 0x7F12378C-0x7F1240DC (was game/Unk7F12378C.cpp): AParticleEffectTrigger
// (include/game/AParticleEffectTrigger.h).

#include <new>
// The original's unused strings after "bad_alloc" are TTextureFactory.h's.
#include "toshi/TTextureFactory.h"
#include "game/AParticleEffectTrigger.h"
#include "game/ARandom.h"
#include "game/TUnk7F069E78.h"

TDEFINE_CLASS(AParticleEffectTrigger, ANTWorldEntity, 0x10000, 16);

AParticleEffectTrigger::AParticleEffectTrigger()
    : m_pUnkD0(TNULL)
    , m_fUnkD4(-1.0f)
    , m_fMinTime(-1.0f)
    , m_fMaxTime(-1.0f)
    , m_strType()
    , m_bStartOn(1)
    , m_bTriggerOnce(TFALSE)
    , m_bUnkEC(1)
{
}

AParticleEffectTrigger::~AParticleEffectTrigger()
{
}

void AParticleEffectTrigger::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);

    a_pProperties->Unk7F069CC4(m_bTriggerOnce, "TriggerOnce");
    a_pProperties->Unk7F069E78(m_fMinTime, "MinTime");
    a_pProperties->Unk7F069E78(m_fMaxTime, "MaxTime");
    if (m_fMinTime != -1.0f || m_fMaxTime != -1.0f) {
        TFLOAT fMin = m_fMinTime;
        TFLOAT fMax = m_fMaxTime;
        m_fUnkD4 = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
    }
    a_pProperties->Unk7F06A0D4(m_strType, "Type");
    TVector4 vAABB(6.0f, 6.0f, 6.0f);
    a_pProperties->Unk7F069D88(vAABB, "AABBDimensions");
    Unk7F082B04(vAABB);
    a_pProperties->Unk7F069CC4(m_bStartOn, "StartOn");
}

void AParticleEffectTrigger::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    TMatrix44 mTransform = a_rcTransform;

    mTransform.GetTranslation().y += Unk7F084640()->y;
    ANTWorldEntity::Unk7F083FF4(mTransform);
}

void AParticleEffectTrigger::Unk7F084118(const TVector4 &a_rcPosition)
{
    TVector4 vPosition = a_rcPosition;

    vPosition.y += Unk7F084640()->y;
    ANTWorldEntity::Unk7F084118(vPosition);
}

void AParticleEffectTrigger::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);

    if (m_bTriggerOnce) {
        if (m_bStartOn && !m_bUnkEC) {
            m_fUnkD4 -= a_fDeltaTime;
            if (!(m_fUnkD4 > 0.0f)) {
                m_bUnkEC = 1;
                TFLOAT fMin = m_fMinTime;
                TFLOAT fMax = m_fMaxTime;
                m_fUnkD4 = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
                Unk7F123DF8();
            }
        }
    } else if (m_bStartOn) {
        if (m_fUnkD4 != -1.0f && (m_ucUnkB8 & 0x10)) {
            m_fUnkD4 -= a_fDeltaTime;
            if (!(m_fUnkD4 > 0.0f)) {
                TFLOAT fMin = m_fMinTime;
                TFLOAT fMax = m_fMaxTime;
                m_fUnkD4 = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
                Unk7F123DF8();
            }
        }
    }
}

void *AParticleEffectTrigger::Unk7F123DF8()
{
    TVector4 vPosition = m_vTranslation;
    TPString8 *pType = &m_strType;

    vPosition.y -= Unk7F084640()->y;
    TUnk7F21D4E8 *pManager = TUnk7F21D4E8::ms_pSingleton;
    TVector4 vDirection = Unk7F084050();
    return pManager->Unk7F21D4E8(*pType, vPosition, vDirection, 1);
}

void AParticleEffectTrigger::Unk7F123EA0()
{
    if (m_pUnkD0) {
        m_pUnkD0->Unk7F22CF48(0, 1);
        m_pUnkD0 = TNULL;
    }
}

void AParticleEffectTrigger::Unk7F082814(TBOOL a_bOn)
{
    ANTWorldEntity::Unk7F082814(a_bOn);

    if (m_bStartOn && m_fUnkD4 == -1.0f) {
        if (a_bOn) {
            m_pUnkD0 = (AParticleSystemGeneric *)Unk7F123DF8();
        } else {
            Unk7F123EA0();
        }
    }
}

void AParticleEffectTrigger::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    TBOOL bStartOn = m_bStartOn ^ 1;

    m_bStartOn = bStartOn;
    if (m_fUnkD4 == -1.0f && (m_ucUnkB8 & 0x10)) {
        if (bStartOn) {
            m_pUnkD0 = (AParticleSystemGeneric *)Unk7F123DF8();
        } else {
            Unk7F123EA0();
        }
        return;
    }
    if (m_bStartOn && m_bTriggerOnce) {
        m_bUnkEC = 0;
    }
}
