// Unit 0x7F1EB0BC-0x7F1EC14C: AWalkerShockwave
// (include/game/AWalkerShockwave.h, was game/AWalkerShockwave.cpp).
#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names between "bad_alloc" and this unit's first string.
#include "toshi/TTextureFactory.h"
#include "game/AWalkerShockwave.h"
#include "game/AAnimatableObject.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AShield.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/ABossData.h"
#include "game/APlayerManager.h"
#include "game/APlayerEntity.h"
#include "game/AMotorComponent.h"
#include "toshi/T2Allocator.h"
#include "toshi/TModel.h"
#include "toshi/TString8.h"
#include "toshi/TRef.h"
#include "toshi/TMath.h"

extern TPString8 g_strFxWalkershockwave __asm__("g_strFxWalkershockwave");

extern TPString8 g_strAnimMain __asm__("g_strAnimMain");

extern const TFLOAT g_fShieldForwardOffset;

TDEFINE_CLASS_NORUNTIME(AWalkerShockwave, ANTWorldEntityAnimated, 0x10000, 1);

// The effect's model and the named animation it plays.
AWalkerShockwave::AWalkerShockwave()
    : ANTWorldEntityAnimated(g_strFxWalkershockwave), m_fTime(-1.0f)
{
    {
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        oModel->SetBlendModeByClass();
    }

    CreateAnimations();

    m_pModel = g_pModelManager->CreateInstance(TString8("fx_walkershockwaveadd", TNULL));

    m_pModel->SetBlendModeByClass();
    SetMatrix(TMatrix44::IDENTITY);
    SetVisible(0);
}

AWalkerShockwave::~AWalkerShockwave()
{
    AModelInstance *pOldModel = m_pModel.Get();
    if (pOldModel) {
        m_pModel = TNULL;
        g_pModelManager->DestroyInstance(pOldModel);
    }

    {
        TRef<ANamedAnimationSet> oSet(m_pAnimatable->m_oAnimations.m_pNamedAnimationSet);
        oSet->RemoveAnimation(m_pAnim);
    }

    delete m_pAnim;
}

void AWalkerShockwave::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();

    m_pAnim = new ANamedAnimation(&g_oGlobalAllocator);

    ANamedAnimationSettings oVec;
    oVec.m_oVec.x = 0.0f;
    oVec.m_oVec.y = 0.0f;

    m_pAnim->Create(&g_strAnimMain, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pAnim);
}

void AWalkerShockwave::StartWave(ANTWorldEntity *a_pOwner, const TVector4 &a_rVec, TINT a_iUnk)
{
    m_pOwner154 = a_pOwner;
    m_fTime = 0.0f;
    m_iPhase = a_iUnk;
    SetPosition(a_rVec);

    {
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        oModel->SetScale(TVector4(1.0f, 1.0f, 1.0f, 1.0f));
    }

    {
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        oModel->SetOpacity(1.0f);
    }

    m_pModel->SetOpacity(0.0f);

    SetVisible(1);
    m_pAnimatable->PlayAnimation(g_strAnimMain)->SetSpeed(1.5f);
}

void AWalkerShockwave::Tick(TFLOAT a_fDeltaTime)
{
    TFLOAT fOld = m_fTime;
    if (fOld == -1.0f)
        return;

    TFLOAT fTime = fOld + a_fDeltaTime;
    bool bWasZero = (fOld == 0.0f);
    m_fTime = fTime;
    TFLOAT fScale = -1.0f;

    if (fTime >= 2.0f) {
        m_fTime = -1.0f;
        SetVisible(0);
        m_pAnimatable->KillAllAnimations();
        return;
    }

    if (fTime >= 1.3300000429153442f) {
        {
            TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
            oModel->SetOpacity(0.0f);
        }
    } else {
        if (fTime < 1.0f)
            fScale = fTime * 11.0f + 1.0f;
        else
            fScale = (fTime - 1.0f) * 3.0303025245666504f * 2.0f + 12.0f;

        {
            TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
            oModel->SetScale(TVector4(fScale, fScale, 1.0f, 1.0f));
        }

        TFLOAT fAlpha;
        if (m_fTime < 0.5f)
            fAlpha = 1.0f;
        else
            fAlpha = 1.0f - (m_fTime - 0.5f) * 1.2048192024230957f;

        {
            TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
            oModel->SetOpacity(fAlpha);
        }
    }

    ANTWorldEntityAnimated::Tick(a_fDeltaTime);

    if (m_fTime >= 0.16500000655651093f) {
        TFLOAT fAnim;
        if (m_fTime < 1.1649999618530273f)
            fAnim = (m_fTime - 0.16500000655651093f) * 8.500000953674316f + 1.0f;
        else
            fAnim = (m_fTime - 1.1649999618530273f) * 4.191616535186768f + 9.5f;

        m_pModel->SetScale(TVector4(fAnim, fAnim, 1.0f, 1.0f));

        TFLOAT fAlpha2;
        if (m_fTime < 1.0f)
            fAlpha2 = 0.8500000238418579f;
        else
            fAlpha2 = (1.0f - (m_fTime - 1.0f)) * 0.8500000238418579f;

        m_pModel->SetOpacity(fAlpha2);
    }

    if (fScale <= 0.0f)
        return;

    TVector4 vOwner = m_pOwner154->m_vTranslation;

    TFLOAT fRadius = fScale * 0.5f;
    TFLOAT fMin;
    if (bWasZero)
        fMin = 0.0f;
    else
        fMin = TMath::Max(fRadius - g_pBossData->m_pEffects->m_fWalkerShockwaveWidth, 0.0f);

    for (TINT i = 0; i <= 3; i++) {
        APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
        if (!pPlayer->m_oComponents.m_pMotor->IsOnGround())
            continue;

        TFLOAT fDist = TVector4::DistanceXZ(pPlayer->m_vTranslation, vOwner);
        TFLOAT fHeight = pPlayer->GetTranslation().y - vOwner.y;
        if (fRadius < fDist || fMin > fDist)
            continue;
        if (TMath::Abs(fHeight) >= 0.10000000149011612f)
            continue;

        // A raised shield of the right type turns the wave back at the point
        // in front of it; otherwise the wave hits the player.
        AShield *pShield = pPlayer->GetShield();
        if (pShield->IsUp()) {
            if (pShield->GetPhase() == m_iPhase) {
                TVector4 vShield = pShield->m_vTranslation;
                TVector4 vDir = vOwner;
                vDir.Substract(vShield);
                vDir.w = 0.0f;
                vDir.Normalise();
                TVector4 vTarget = vShield + vDir * g_fShieldForwardOffset;
                pShield->HandleMessage(static_cast<TObject *>(m_pOwner154), 0x49, &vTarget);
            }
        } else if ((TINT)pPlayer->GetPhasedOut() == m_iPhase) {
            pPlayer->HandleMessage(static_cast<TObject *>(m_pOwner154), 0x49, &vOwner);
        }
    }
}

void AWalkerShockwave::SetVisible(TINT a_iUnk)
{
    ANTWorldEntityAnimated::SetVisible(a_iUnk);
    m_pModel->SetVisible(a_iUnk);
}

void AWalkerShockwave::SetMatrix(const TMatrix44 &a_rcTransform)
{
    ANTWorldEntityAnimated::SetMatrix(a_rcTransform);
    m_pModel->SetMatrix(a_rcTransform);
}

void AWalkerShockwave::SetPosition(const TVector4 &a_rcPosition)
{
    ANTWorldEntityAnimated::SetPosition(a_rcPosition);
    m_pModel->SetPosition(a_rcPosition);
}
