// Unit 0x7F122540-0x7F122D24 (was game/Unk7F122540.cpp): ADripEmitter
// (include/game/ADripEmitter.h).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ADripEmitter.h"
#include "game/AProjectileDrip.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/ARandom.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F1E147C.h"

TDEFINE_CLASS(ADripEmitter, ANTWorldEntity, 0x10000, 16);

ADripEmitter::ADripEmitter()
    : m_fUnkD4(-1.0f)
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

void ADripEmitter::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    TVector4 oVec;

    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    a_pProperties->Unk7F069C10(m_fInitSpeed, "InitSpeed");
    a_pProperties->Unk7F069C10(m_fGravity, "Gravity");
    a_pProperties->Unk7F069C10(m_fFriction, "Friction");
    a_pProperties->Unk7F069E78(m_fMinDripTime, "MinDripTime");
    a_pProperties->Unk7F069E78(m_fMaxDripTime, "MaxDripTime");
    a_pProperties->Unk7F069E78(m_fMinSize, "MinSize");
    a_pProperties->Unk7F069E78(m_fMaxSize, "MaxSize");
    a_pProperties->Unk7F069CC4(m_bStartOn, "StartOn");
    a_pProperties->Unk7F06A0D4(m_strType, "Type");
    m_iType = Unk7F1E147C(m_strType.GetString8().m_pBuffer);
    a_pProperties->Unk7F069EB8(oVec, "AABBDimensions");
    Unk7F082B04(oVec);
}

void ADripEmitter::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    TMatrix44 oTransform(a_rcTransform);
    ANTWorldEntity::Unk7F083FF4(oTransform);
}

void ADripEmitter::Unk7F084118(const TVector4 &a_rcPosition)
{
    TVector4 oPosition(a_rcPosition);
    ANTWorldEntity::Unk7F084118(oPosition);
}

void ADripEmitter::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    m_bStartOn ^= 1;
}

void ADripEmitter::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);

    if ((m_ucUnkB8 & 0x10) != 0 && m_bStartOn) {
        TFLOAT fRemaining = m_fUnkD4 - a_fDeltaTime;
        m_fUnkD4 = fRemaining;
        if (!(fRemaining > 0.0f))
            Unk7F1229B4();
    } else if (m_pEffect) {
        ((AParticleEmitter *)m_pEffect)->m_pUnkC->m_pUnk0->Unk7F22CF48(0, 1);
        m_pEffect = TNULL;
    }
}

void ADripEmitter::Unk7F1229B4()
{
    TFLOAT fRandom;
    TUnk7F16D7CC *pProjectile;
    TUnk7F16D7CC *pObject;
    TFLOAT fMin = m_fMinDripTime;
    TFLOAT fMax = m_fMaxDripTime;

    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    fRandom = pRandom->GetFloat();

    m_fUnkD4 = fMin + (fMax - fMin) * fRandom;

    TVector4 oPosition;
    oPosition = m_vTranslation;
    oPosition.y -= 2.0f * ((TVector4 *)Unk7F084640())->y;
    pProjectile = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(3, oPosition,
        TVector4::VEC_POSY * m_fInitSpeed);
    if (!pProjectile)
        return;

    if (!m_pEffect) {
        void *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(m_strType,
            TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
        if (pEffect)
            m_pEffect = ((AParticleSystemGeneric *)pEffect)->Unk7F22CE88(m_strType);
        if (!m_pEffect)
            return;
    }

    pObject = (TUnk7F16D7CC *)((AParticleEmitter *)m_pEffect)->Unk7F233D80();
    if (pObject) {
        TFLOAT fMinSize = m_fMinSize;
        TFLOAT fMaxSize = m_fMaxSize;
        fRandom = ARandom::GetSingleton()->m_oRandom.GetFloat();
        pObject->m_fUnk5C = fMinSize + (fMaxSize - fMinSize) * fRandom;
        ((AProjectileDrip *)pProjectile)->Unk7F17F828(0, (AParticle *)pObject, m_fGravity, m_fFriction, m_iType);
    } else {
        TUnk80195C20::ms_pSingleton->Unk7F16D650((AProjectile *)pProjectile);
    }
}
