// Unit 0x7F1EF3F8-0x7F1F0074: AShieldTimmy (include/game/AShieldTimmy.h),
// Timmy's shield. Its three impact effects are the class constructed by
// ATimmyShieldGlow::ATimmyShieldGlow in the unit before this one.

#include <new>
#include "toshi/TTextureFactory.h" // its inline functions write this unit's first strings
#include "game/AParticleManager.h"
#include "game/ARandom.h"
#include "game/AShieldTimmy.h"

TDEFINE_CLASS_NORUNTIME(AShieldTimmy, AShield, 0x10000, 1);

ATimmySparkList g_oShieldTimmyFreeList;

AShieldTimmy::AShieldTimmy(void *a_pOwner)
    : AShield(g_strFxTtshield, TString8("fx_ttshieldglow"), a_pOwner, 1.0f),
      m_pGlowEmitter(TNULL)
{
    AShieldEffect **pp = m_apEffects;
    TINT i = 3;
    do {
        *pp = new ATimmyShieldGlow;
        ++pp;
    } while (--i);
    m_iHumCue = 0x66;
}

AShieldTimmy::~AShieldTimmy()
{
    AShieldEffect **pp = m_apEffects;
    TINT i = 3;
    do {
        AShieldEffect *p = *pp++;
        if (p)
            delete p;
    } while (--i);
    ClearBolts();
}

void AShieldTimmy::Raise()
{
    AShield::Raise();
    TFLOAT fMin = 0.25f;
    TFLOAT fMax = 0.45f;
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    m_fImpactTime = fMin + (fMax - fMin) * pRandom->GetFloat();
    void *pEffect = AParticleManager::ms_pSingleton->StartEffect(
        g_strStarsShield, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
    if (pEffect != TNULL)
        m_pGlowEmitter = ((AParticleSystemGeneric *)pEffect)->GetEmitter(g_strStarsShield);
}

void AShieldTimmy::ClearBolts()
{
    while (!m_oList.IsEmpty()) {
        ATimmySparkList::Iterator it = m_oList.Begin();
        T2GenericDList::Node *pNode = it.m_pNode;
        ATimmySparkList::Iterator itCopy(pNode);
        ATimmySparkList::Iterator itNext = m_oList.Erase(itCopy);
        g_oShieldTimmyFreeList.PushBack((ATimmyImpactSpark *)pNode);
    }
}

void AShieldTimmy::Lower()
{
    if (m_iShieldUp != 0) {
        AShield::Lower();
        ClearBolts();
        if (m_pGlowEmitter != TNULL) {
            m_pGlowEmitter->m_pData->m_pSystem->StopEmitting(0, 1);
            m_pGlowEmitter = TNULL;
        }
    }
}

void AShieldTimmy::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iShieldUp != 0) {
        AShield::Tick(a_fDeltaTime);
        m_fImpactTime -= a_fDeltaTime;
        if (m_fImpactTime <= 0.0f) {
            TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
            TFLOAT fMin = 0.25f;
            TFLOAT fMax = 0.45f;
            m_fImpactTime = fMin + (fMax - fMin) * pRandom->GetFloat();
            if (g_oShieldTimmyFreeList.IsEmpty() == 0 && m_pGlowEmitter != TNULL) {
                AParticle *pParticle = m_pGlowEmitter->EmitOne();
                if (pParticle != TNULL) {
                    TFLOAT fMinusX = -1.0f;
                    TFLOAT fX = 2.0f * pRandom->GetFloat() + fMinusX;
                    TFLOAT fMinusY = -1.0f;
                    TFLOAT fY = 2.0f * pRandom->GetFloat() + fMinusY;
                    TFLOAT fMinusZ = -1.0f;
                    TFLOAT fZ = 2.0f * pRandom->GetFloat() + fMinusZ;
                    TVector4 vDirection(fX, fY, fZ, 1.0f);
                    vDirection.Normalise();

                    TVector4 vPosition = GetTranslation();
                    vPosition.y += APropShieldGenerator::ms_fShieldHeight;
                    TVector4 vOffset = vDirection * g_fShieldForwardOffset;
                    pParticle->SetPosition(vPosition + vOffset);

                    ATimmyImpactSpark *pEntry = g_oShieldTimmyFreeList.PopBack();
                    pEntry->m_pParticle = pParticle;
                    pEntry->m_vOffset = vOffset;
                    m_oList.PushBack(pEntry);
                }
            }
        }
    }
}

void AShieldTimmy::SetPosition(const TVector4 &a_rcPosition)
{
    AShield::SetPosition(a_rcPosition);

    TVector4 vPosition = a_rcPosition;
    vPosition.y += APropShieldGenerator::ms_fShieldHeight;
    ATimmySparkList::Iterator it = m_oList.Begin();
    while (it != m_oList.End()) {
        AParticle *pParticle = it->m_pParticle;
        TINT iExpired = pParticle->m_fLifeTime != -1.0f
            ? (TINT)(pParticle->m_fAge >= pParticle->m_fLifeTime) : 0;
        if (iExpired != 0 || pParticle->m_pEmitter != m_pGlowEmitter) {
            T2GenericDList::Node *pNode = it.m_pNode;
            ATimmySparkList::Iterator itCopy(pNode);
            it = m_oList.Erase(itCopy);
            g_oShieldTimmyFreeList.PushBack((ATimmyImpactSpark *)pNode);
        } else {
            pParticle->SetPosition(vPosition + it->m_vOffset);
            ++it;
        }
    }
}

void AShieldTimmy::OnShieldBroken(const TVector4 &a_rPosition, const TVector4 &a_rDirection)
{
    AShield::OnShieldBroken(a_rPosition, a_rDirection);
    void *pEffect = AParticleManager::ms_pSingleton->StartEffect(
        g_strShieldBreakTimmy, a_rPosition, a_rDirection, 1);
    AParticleEmitter *pObj = ((AParticleSystemGeneric *)pEffect)->GetEmitter(g_strShieldBreakTimmy);
    pObj->EmitCount(pObj->m_pData->m_pType->m_iNumToPreEmit);
}

void ATimmySparkList::CreatePool()
{
    for (TINT i = 4; i != 0; i--) {
        ATimmyImpactSpark *p = new ATimmyImpactSpark;
        g_oShieldTimmyFreeList.PushBack(p);
    }
}

void ATimmySparkList::DestroyPool()
{
    g_oShieldTimmyFreeList.DeleteAll();
}
