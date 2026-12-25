// Unit 0x7F1EE95C-0x7F1EF3F8: the glow effect Timmy's shield makes three of
// (ATimmyShieldGlow), and the pool of spark entries it takes from.

#include <new>
#include "toshi/TTextureFactory.h" // its inline functions write this unit's first strings
#include "game/AAnimationBreakpointParticles.h"
#include "game/ARandom.h"
#include "game/AShieldTimmy.h"

extern TPString8 g_strStarsShieldImpact __asm__("g_strStarsShieldImpact");
extern void GetModelPosition(AModelInstance *a_pModel, TVector4 &a_rOut) __asm__("GetModelPosition__FP14AModelInstanceR8TVector4");
extern AParticleManager *g_pParticleManager __asm__("g_pParticleManager");
extern const TFLOAT g_fShieldForwardOffset __asm__("g_fShieldForwardOffset");

// The entries the sparks use (g_oShieldTimmySparkPool): all sixteen made at the level's start.
T2DList<ATimmyShieldSpark> g_oShieldTimmySparkPool;

ATimmyShieldGlow::ATimmyShieldGlow()
    : AShieldEffect(TString8("fx_ttshieldimpact", TNULL), 1.0f), m_fTimeLeft(0.0f), m_pSparkEmitter(TNULL)
{
    m_iHitSound = 0x3E;
}

ATimmyShieldGlow::~ATimmyShieldGlow()
{
    ClearSparks();
}

void ATimmyShieldGlow::Start(const TVector4 &a_rcPosition, TVector4 *a_pUnk, void *a_pUnk2)
{
    AShieldEffect::Start(a_rcPosition, a_pUnk, a_pUnk2);
    m_fTimeLeft = 3.0f;
    m_vSparkDirection = *a_pUnk - a_rcPosition;
    m_vSparkDirection.Normalise();
    m_vSparkDirection.w = 1.0f;
    m_fSparkTime = 0.0f;
    void *pEffect = g_pParticleManager->StartEffect(g_strStarsShieldImpact, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (pEffect)
        m_pSparkEmitter = ((AParticleSystemGeneric *)pEffect)->GetEmitter(g_strStarsShieldImpact);
}

void ATimmyShieldGlow::Stop()
{
    AShieldEffect::Stop();
    m_fTimeLeft = 0.0f;
    ClearSparks();
}

void ATimmyShieldGlow::ClearSparks()
{
    if (m_pSparkEmitter) {
        m_pSparkEmitter->m_pData->m_pSystem->StopEmitting(0, 1);
        m_pSparkEmitter = TNULL;
    }
    while (!m_oSparks.IsEmpty()) {
        T2DList<ATimmyShieldSpark>::Iterator it = m_oSparks.Begin();
        T2GenericDList::Node *pNode = it.m_pNode;
        T2DList<ATimmyShieldSpark>::Iterator itCopy(pNode);
        T2DList<ATimmyShieldSpark>::Iterator itNext = m_oSparks.Erase(itCopy);
        g_oShieldTimmySparkPool.PushBack((ATimmyShieldSpark *)pNode);
    }
}

void ATimmyShieldGlow::Update(TFLOAT a_fDeltaTime)
{
    if (m_iRunning == 0)
        return;
    AShieldEffect::Update(a_fDeltaTime);
    m_fTimeLeft -= a_fDeltaTime;
    m_iRunning = m_fTimeLeft > 0.0f;
    if (m_iRunning == 0) {
        m_fTimeLeft = 0.0f;
        ClearSparks();
        return;
    }
    TFLOAT fInterval = 1.0f / (m_fTimeLeft * 3.3333335f);
    m_fSparkTime += a_fDeltaTime;
    if (fInterval > m_fSparkTime)
        return;
    do {
        m_fSparkTime -= fInterval;
        if (g_oShieldTimmySparkPool.IsEmpty() == 0 && m_pSparkEmitter) {
            AParticle *pParticle = m_pSparkEmitter->EmitOne();
            if (pParticle) {
                TVector4 vBase;
                GetModelPosition(m_refModel0, vBase);
                TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
                TFLOAT fMinusX = -0.5f;
                TFLOAT fX = fMinusX + pRandom->GetFloat();
                TFLOAT fMinusY = -0.5f;
                TFLOAT fY = fMinusY + pRandom->GetFloat();
                TFLOAT fMinusZ = -0.5f;
                TFLOAT fZ = fMinusZ + pRandom->GetFloat();
                TVector4 vDirection(fX, fY, fZ, 1.0f);
                vDirection.Add(m_vSparkDirection);
                vDirection.Normalise();
                TVector4 vOffset = vDirection * g_fShieldForwardOffset;
                pParticle->SetPosition(vBase + vOffset);
                ATimmyShieldSpark *pEntry = g_oShieldTimmySparkPool.PopBack();
                pEntry->m_pParticle = pParticle;
                pEntry->m_vOffset = vOffset;
                m_oSparks.PushBack(pEntry);
            }
        }
    } while (fInterval <= m_fSparkTime);
}

void ATimmyShieldGlow::SetPosition(const TVector4 &a_rcPosition)
{
    AShieldEffect::SetPosition(a_rcPosition);
    TVector4 vBase;
    GetModelPosition(m_refModel0, vBase);
    T2DList<ATimmyShieldSpark>::Iterator it = m_oSparks.Begin();
    while (it != m_oSparks.End()) {
        AParticle *pParticle = it->m_pParticle;
        TINT iExpired = pParticle->m_fLifeTime != -1.0f
            ? (TINT)(pParticle->m_fAge >= pParticle->m_fLifeTime) : 0;
        if (iExpired != 0 || pParticle->m_pEmitter != m_pSparkEmitter) {
            T2GenericDList::Node *pNode = it.m_pNode;
            T2DList<ATimmyShieldSpark>::Iterator itCopy(pNode);
            it = m_oSparks.Erase(itCopy);
            g_oShieldTimmySparkPool.PushBack((ATimmyShieldSpark *)pNode);
        } else {
            pParticle->SetPosition(vBase + it->m_vOffset);
            ++it;
        }
    }
}

// Makes the sixteen entries.
void CreateSparkPool()
{
    for (TINT i = 16; i != 0; i--) {
        ATimmyShieldSpark *p = new ATimmyShieldSpark;
        g_oShieldTimmySparkPool.PushBack(p);
    }
}

void DestroySparkPool()
{
    g_oShieldTimmySparkPool.DeleteAll();
}
