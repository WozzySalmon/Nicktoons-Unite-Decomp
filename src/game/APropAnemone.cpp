// Unit 0x7F159C30-0x7F15A8FC: APropAnemone (include/game/APropAnemone.cpp).
#include <new>
// Nothing here uses it, but the original's .rodata has its strings right
// after "bad_alloc", so the original includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/APropAnemone.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/AModelInstance.h"
#include "game/ATimmyWeapon.h"
#include "game/AProjectileWaterSpray.h"
#include "game/AEntityParams.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"

extern TPString8 g_strAwaken;
extern TPString8 g_strAnimBounce;
extern TPString8 g_strPooledIdle;
TDEFINE_CLASS(APropAnemone, APropTramp, 0x10000, 16);

// Read as a 16-aligned TVector4. A class static is written where it is
// defined (first in the unit's .rodata, as in the original); a file static
// would go to the end.
const TFLOAT APropAnemone::ms_afDown[4] __attribute__((aligned(16))) = { 0.0f, -1.0f, 0.0f, 1.0f };

APropAnemone::APropAnemone()
{
    m_pAnimation1 = TNULL;
    m_pAnimation2 = TNULL;
    m_pFound = TNULL;
    m_iAlive = 0;
    m_fBounceSpeed = 2.0f;
}

APropAnemone::~APropAnemone()
{
    if (m_pAnimatable) {
        if (m_pAnimation1) {
            m_pAnimatable->m_oAnimations.GetNamedAnimationSet()->RemoveAnimation(m_pAnimation1);
            delete m_pAnimation1;
        }
        if (m_pAnimation2) {
            m_pAnimatable->m_oAnimations.GetNamedAnimationSet()->RemoveAnimation(m_pAnimation2);
            delete m_pAnimation2;
        }
    }
}

void APropAnemone::Tick(TFLOAT a_fDeltaTime)
{
    APropTramp::Tick(a_fDeltaTime);

    if (m_iAlive != 1)
        return;
    if (!m_pAnimatable->IsAnimationDone(g_strAwaken))
        return;
    if (!m_pAnimatable->IsAnimationDone(g_strAnimBounce))
        return;
    if (m_iBouncing != 0)
        return;
    if (!m_pAnimatable->HasAnimation(g_strPooledIdle))
        return;
    m_pAnimatable->PlayAnimation(g_strPooledIdle);
}

void APropAnemone::RemoveNetworkNodes()
{
    m_pFound = TNULL;
}

void APropAnemone::UpdateNetworkEdit(TFLOAT a_fDeltaTime)
{
}

void APropAnemone::AddNetworkNodes()
{
    APropAnemone::FindNodeBelow();
    SetLinksOpen(m_iAlive);
}

void APropAnemone::OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup)
{
    if (m_iAlive == 1)
        APropTramp::OnTouched(a_rObject, a_pPosition, a_pNormal, a_pGroup);
}

void APropAnemone::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
{
    if (a_iMessage == 0x22 && m_iAlive == 0) {
        const TClass *pWaterSprayClass = &AProjectileWaterSpray::ms_oClass;
        const TClass *pClass = ((const TObject *)a_pSender)->GetClass();
        if (pClass->IsA(pWaterSprayClass)) {
            SetLinksOpen(1);
            m_iAlive = 1;

            AToshiAnimationRef *pAnimation = m_pAnimatable->PlayAnimation(g_strAwaken);
            if (pAnimation)
                pAnimation->SetSpeed(0.5f);

            TFLOAT fLength = m_pAnimatable->GetAnimationDuration(g_strAwaken);
            m_pAnimatable->GetModelRef()->BlendToState(0, fLength);
        }
    }
}

void APropAnemone::ProcessParams(AEntityParams *a_pProperties)
{
    a_pProperties->GetIntAsBool(m_iAlive, "Alive");
    APropTramp::ProcessParams(a_pProperties);
    APropAnemone::FindNodeBelow();

    if (m_iAlive != 0)
        m_pAnimatable->GetModelRef()->BlendToState(0, 0.0f);
    else
        m_pAnimatable->GetModelRef()->BlendToState(1, 0.0f);
    m_pAnimatable->GetModelRef()->SetUVMode1();
}

void APropAnemone::FindNodeBelow()
{
    m_pFound = AAINetwork::GetSingleton()->GetClosestNode(GetTranslation() + *(const TVector4 *)ms_afDown, 0.2f, TNULL, 0);
    SetLinksOpen(m_iAlive);
}

void APropAnemone::SetLinksOpen(TINT a_iState)
{
    AAINode *pFound = m_pFound;
    if (pFound == TNULL)
        return;

    T2DynamicVector<AAILink *> *pVector = &pFound->m_oLinks;
    T2DynamicVector<AAILink *>::Iterator oBegin = pVector->Begin();
    T2DynamicVector<AAILink *>::Iterator oEnd = pVector->End();

    while (oBegin != oEnd) {
        AAILink *pElement = oBegin.Value();
        if (a_iState != 1)
            pElement->SetFlag(0x10);
        else
            pElement->ClearFlag(0x10);
        ++oBegin;
    }

    AAINode *pNode = m_pFound;
    if (m_iAlive != 0)
        pNode->SetFlag(8);
    else
        pNode->ClearFlag(8);
}


// Inline: the original emits these after the static initialiser, in this
// order (slot 48, then slot 47, then slot 85).

void APropAnemone::CreateAnimations()
{
    APropTramp::CreateAnimations();

    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();
    m_pAnimation1 = new ANamedAnimation(&g_oGlobalAllocator);
    m_pAnimation2 = new ANamedAnimation(&g_oGlobalAllocator);
    ANamedAnimationSettings oVec;

    if (m_pAnimation1->Create(&g_strAwaken, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec)) {
        pSet->AddAnimation(m_pAnimation1);
    } else {
        delete m_pAnimation1;
        m_pAnimation1 = TNULL;
    }

    if (m_pAnimation2->Create(&g_strPooledIdle, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec)) {
        pSet->AddAnimation(m_pAnimation2);
    } else {
        delete m_pAnimation2;
        m_pAnimation2 = TNULL;
    }

    if (m_iAlive == 0) {
        AToshiAnimationRef *pAnimation = m_pAnimatable->PlayAnimation(g_strAwaken);
        if (pAnimation)
            pAnimation->SetSpeed(0.0f);
    } else {
        AToshiAnimationRef *pAnimation = m_pAnimatable->PlayAnimation(g_strAnimBounce);
        if (pAnimation)
            pAnimation->SetSpeed(0.0f);
    }
}

TFLOAT APropAnemone::UnkStrippedMinusOne()
{
    return -1.0f;
}

inline TBOOL APropAnemone::CanInteract() { return 0; }
inline TBOOL APropAnemone::IsAttackableProp() { return 1; }
inline TINT APropAnemone::IsAlive() { return m_iAlive; }
