// Unit 0x7F11BE1C-0x7F11C6BC (was game/ACalamitousTurret.cpp): ACalamitousTurret
// (include/game/ACalamitousTurret.h).

#include <new>
#include "game/ACalamitousTurret.h"
#include "game/AAnimatableObject.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ATimmyWeapon.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"
#include "toshi/TRef.h"
#include "toshi/TPString8.h"

extern T2GlobalAllocator g_oGlobalAllocator;
extern TPString8 g_strFlinch;
extern TPString8 g_strSpin;

TDEFINE_CLASS(ACalamitousTurret, ANTWorldEntityAnimated, 0x10000, 16);

ACalamitousTurret::ACalamitousTurret()
    : ANTWorldEntityAnimated()
{
    m_fHitTime = 0.0f;
}

ACalamitousTurret::ACalamitousTurret(const TPString8 &a_rName)
    : ANTWorldEntityAnimated(a_rName)
{
    m_iDestroyed = 0;
    m_fHitTime = 0.0f;
    CreateAnimations();
    TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
    oModel->Unk7F05D0AC();
}

ACalamitousTurret::~ACalamitousTurret()
{
    if (m_pCollision) {
        if (m_pCollision->m_pList)
            m_pCollision->m_pList->Destruct(3);
    }
    if (m_pCollision)
        delete m_pCollision;
}

// Copies through a by-value parameter (the original reads the words
// straight from the stack).
static inline void CopyVector(TVector4 &a_rOut, TVector4 a_vValue)
{
    a_rOut = a_vValue;
}

void ACalamitousTurret::PlayHitAnimation()
{
    if (m_iDestroyed == 0) {
        m_pAnimatable->PlayAnimation(g_strFlinch);
        CopyVector(m_pAnimatable->GetModelRef()->m_vHitColour, TVector4(1.0f, -1.0f, -1.0f, 1.0f));
        m_fHitTime = 0.2f;
    }
}

void ACalamitousTurret::PlayDestroyedAnimation()
{
    if (m_iDestroyed == 0) {
        m_pAnimatable->PlayAnimation(g_strSpin);
        m_iDestroyed = 1;
    }
}

void ACalamitousTurret::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();

    m_pFlinchAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 0;
    m_pFlinchAnimation->Create(&g_strFlinch, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pFlinchAnimation);

    ANamedAnimation *pSecond = new ANamedAnimation(&g_oGlobalAllocator);
    oVec.m_iUnk10 = 1;
    m_pDestroyedAnimation = pSecond;
    pSecond->Create(&g_strSpin, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pDestroyedAnimation);
}

void ACalamitousTurret::Tick(TFLOAT a_fDeltaTime)
{
    if (m_fHitTime > 0.0f) {
        m_fHitTime -= a_fDeltaTime;
        if (m_fHitTime < 0.0f) {
            m_fHitTime = 0.0f;
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            oModel->m_vHitColour = TVector4::VEC_ZERO;
        }
    }
    ANTWorldEntityAnimated::Tick(a_fDeltaTime);
}

TFLOAT ACalamitousTurret::StrippedNegOne() { return -1.0f; }
