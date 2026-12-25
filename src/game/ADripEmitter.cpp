// Unit 0x7F122540-0x7F122D24 (was game/ADripEmitter.cpp): ADripEmitter
// (include/game/ADripEmitter.h).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ADripEmitter.h"
#include "game/AProjectileDrip.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/ARandom.h"
#include "game/AProjectileManager.h"
#include "game/AEntityParams.h"
#include "game/ADripKinds.h"

TDEFINE_CLASS(ADripEmitter, ANTWorldEntity, 0x10000, 16);

ADripEmitter::ADripEmitter()
    : m_fNextDripTime(-1.0f)
    , m_fInitSpeed(0.0f)
    , m_fGravity(9.8f)
    , m_fFriction(1.0f)
    , m_fMinDripTime(-1.0f)
    , m_fMaxDripTime(-1.0f)
    , m_bStartOn(TTRUE)
    , m_pEffect(TNULL)
{
}

ADripEmitter::~ADripEmitter()
{
}

void ADripEmitter::ProcessParams(AEntityParams *a_pProperties)
{
    TVector4 oVec;

    ANTWorldEntity::ProcessParams(a_pProperties);
    a_pProperties->GetFloat(m_fInitSpeed, "InitSpeed");
    a_pProperties->GetFloat(m_fGravity, "Gravity");
    a_pProperties->GetFloat(m_fFriction, "Friction");
    a_pProperties->GetValue(m_fMinDripTime, "MinDripTime");
    a_pProperties->GetValue(m_fMaxDripTime, "MaxDripTime");
    a_pProperties->GetValue(m_fMinSize, "MinSize");
    a_pProperties->GetValue(m_fMaxSize, "MaxSize");
    a_pProperties->GetIntAsBool(m_bStartOn, "StartOn");
    a_pProperties->GetValue(m_strType, "Type");
    m_iType = GetDripKind(m_strType.GetString8().m_pBuffer);
    a_pProperties->GetValue(oVec, "AABBDimensions");
    SetHalfSize(oVec);
}

void ADripEmitter::SetMatrix(const TMatrix44 &a_rcTransform)
{
    TMatrix44 oTransform(a_rcTransform);
    ANTWorldEntity::SetMatrix(oTransform);
}

void ADripEmitter::SetPosition(const TVector4 &a_rcPosition)
{
    TVector4 oPosition(a_rcPosition);
    ANTWorldEntity::SetPosition(oPosition);
}

void ADripEmitter::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    m_bStartOn ^= 1;
}

void ADripEmitter::Tick(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Tick(a_fDeltaTime);

    if ((m_ucEntityBits & 0x10) != 0 && m_bStartOn) {
        TFLOAT fRemaining = m_fNextDripTime - a_fDeltaTime;
        m_fNextDripTime = fRemaining;
        if (fRemaining <= 0.0f)
            EmitDrip();
    } else if (m_pEffect) {
        ((AParticleEmitter *)m_pEffect)->m_pData->m_pSystem->StopEmitting(0, 1);
        m_pEffect = TNULL;
    }
}

void ADripEmitter::EmitDrip()
{
    TFLOAT fRandom;
    AProjectileShotView *pProjectile;
    AProjectileShotView *pObject;
    TFLOAT fMin = m_fMinDripTime;
    TFLOAT fMax = m_fMaxDripTime;

    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    fRandom = pRandom->GetFloat();

    m_fNextDripTime = fMin + (fMax - fMin) * fRandom;

    TVector4 oPosition;
    oPosition = m_vTranslation;
    oPosition.y -= 2.0f * ((TVector4 *)GetHalfSize())->y;
    pProjectile = AProjectileManager::ms_pSingleton->Fire(3, oPosition,
        TVector4::VEC_POSY * m_fInitSpeed);
    if (!pProjectile)
        return;

    if (!m_pEffect) {
        void *pEffect = AParticleManager::ms_pSingleton->StartEffect(m_strType,
            TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
        if (pEffect)
            m_pEffect = ((AParticleSystemGeneric *)pEffect)->GetEmitter(m_strType);
        if (!m_pEffect)
            return;
    }

    pObject = (AProjectileShotView *)((AParticleEmitter *)m_pEffect)->EmitOne();
    if (pObject) {
        TFLOAT fMinSize = m_fMinSize;
        TFLOAT fMaxSize = m_fMaxSize;
        fRandom = ARandom::GetSingleton()->m_oRandom.GetFloat();
        pObject->m_fDripScale = fMinSize + (fMaxSize - fMinSize) * fRandom;
        ((AProjectileDrip *)pProjectile)->SetUp(0, (AParticle *)pObject, m_fGravity, m_fFriction, m_iType);
    } else {
        AProjectileManager::ms_pSingleton->Finish((AProjectile *)pProjectile);
    }
}
