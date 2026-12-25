// Unit 0x7F150F1C-0x7F15186C: APropTrampPlatform
// (include/game/APropTrampPlatform.h).

#include <new>
// This header's "" and "[ERROR]" message are in this unit's .rodata after
// "bad_alloc", as in APropPausedPlatform's.
#include "toshi/TRenderName.h"
#include "game/APropTrampPlatform.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/AEntityParams.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TStringManager.h"
#include "toshi/TRef.h"

extern TPString8 g_strAnimBounce;
extern TPString8 g_strMat;
extern T2GlobalAllocator g_oGlobalAllocator;

TDEFINE_CLASS(APropTrampPlatform, APropLift, 0x10000, 16);

APropTrampPlatform::APropTrampPlatform() : m_pTramp(TNULL), m_pTrampAnimation(TNULL), m_fBounceSpeed(3.5f), m_iLiftPattern(1)
{
    SetVisible(0);
}

APropTrampPlatform::~APropTrampPlatform()
{
    if (m_pTramp != TNULL)
        delete m_pTramp;
    if (m_pAnimatable != TNULL) {
        TRef<ANamedAnimationSet> oSet;
        oSet = m_pAnimatable->m_oAnimations.m_pNamedAnimationSet;
        oSet->RemoveAnimation(m_pTrampAnimation);
    }
    if (m_pTrampAnimation != TNULL)
        delete m_pTrampAnimation;
}

void APropTrampPlatform::Tick(TFLOAT a_fDeltaTime)
{
    m_pTramp->Tick(a_fDeltaTime);

    if (m_iLiftPattern == 1) {
        APropLift::Tick(a_fDeltaTime);
        return;
    }
    APropPlatform::Tick(a_fDeltaTime);
}

void APropTrampPlatform::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TPString8 *pName = static_cast<TPString8 *>(a_pUnk3);
    if (g_strMat == *pName) {
        m_pTramp->OnTouched(a_rObject, a_pUnk, a_pUnk2, a_pUnk3);
        Bounce();
    }
}

void APropTrampPlatform::Bounce()
{
    m_pAnimatable->PlayAnimation(g_strAnimBounce);
    AToshiAnimationRef *pAnimation = m_pAnimatable->m_oAnimations.GetMainAnimation();
    if (pAnimation != TNULL)
        pAnimation->SetSpeed(m_fBounceSpeed);
}

void APropTrampPlatform::ProcessParams(AEntityParams *a_pProperties)
{
    APropLift::ProcessParams(a_pProperties);

    m_pTramp = new APropTramp(
        TPString8::Create(TStringPools::GetTPString8Pool(), *m_pAnimatable->GetModelRef()->GetModelName(), TNULL), this);

    CreateAnimations();

    a_pProperties->GetIntAsBool(m_iLiftPattern, "LiftPattern");
    a_pProperties->GetString(m_strStopper, "Stopper");
}

void APropTrampPlatform::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (a_pUnk != TNULL) {
        TINT iCompare;
        {
            const TString8 *pOur = &m_strStopper.GetString8();
            TPString8 oOther(a_pUnk->m_strEntityName);
            iCompare = pOur->CompareNoCase(oOther.GetString8().m_pBuffer, -1);
        }
        if (iCompare == 0) {
            m_iTriggered = 0;
            m_iMoveMode = 1;
            return;
        }
    }
    APropLift::OnTriggered(a_pUnk, a_pUnk2);
}

void APropTrampPlatform::SetMatrix(const TMatrix44 &a_rcTransform)
{
    AWorldPropAnimated::SetMatrix(a_rcTransform);

    m_pTramp->SetMatrix(a_rcTransform);
}

void APropTrampPlatform::SetPosition(const TVector4 &a_rcPosition)
{
    AWorldPropAnimated::SetPosition(a_rcPosition);

    m_pTramp->SetPosition(a_rcPosition);
}

void APropTrampPlatform::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();

    m_pTrampAnimation = new ANamedAnimation(&g_oGlobalAllocator);

    ANamedAnimationSettings oVec;
    if (m_pTrampAnimation->Create(&g_strAnimBounce, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec) == 1)
        pSet->AddAnimation(m_pTrampAnimation);
}
