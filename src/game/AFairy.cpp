// Unit 0x7F1A2F4C-0x7F1A3D20 (was game/Unk7F1A2F4C.cpp): AFairy
// (include/game/AFairy.h).

#include <new>
// Nothing here uses these, but the original's .rodata has their strings
// after "bad_alloc" (TRenderName.h's message and the two HAL names).
#include "toshi/TTextureFactory.h"
#include "game/AFairy.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AParticle.h"
#include "game/ARandom.h"
#include "game/ANickToonsWorldState.h"
#include "game/ASoundManager.h"
#include "game/AModelManager.h"
#include "game/AEntityParams.h"
#include "toshi/TPString8Static.h"
#include "toshi/TString8.h"

extern TPString8 g_strExplosionFairy __asm__("g_strExplosionFairy");
extern TPString8 g_strPooferStarExplosion __asm__("g_strPooferStarExplosion");
extern TPString8 g_strStarsShield __asm__("g_strStarsShield");
extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

TFLOAT sinf(TFLOAT a_fValue) __asm__("sinf");

TDEFINE_CLASS(AFairy, AWorldPropAnimated, 0x10000, 16);

static TPString8Static s_strAnimDestAFairy = "anim_dest";

AFairy::AFairy()
    : m_iCanInteract(1), m_pAnim174(TNULL), m_pGlowModel(TNULL), m_iSpineBone(-1),
      m_fAnimationTime(0.0f), m_fGlowTime(0.0f), m_pGlowEffect(TNULL)
{
    SetVisible(1);
}

AFairy::~AFairy()
{
    if (m_pAnim174) {
        m_pAnimatable->m_oAnimations.GetNamedAnimationSet()->RemoveAnimation(m_pAnim174);
        if (m_pAnim174)
            delete m_pAnim174;
    }

    if (m_pGlowModel) {
        AModelInstance *pModel = m_pGlowModel;
        m_pGlowModel = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }

    if (m_pGlowEffect) {
        m_pGlowEffect->m_pData->m_pSystem->StopEmitting(0, 1);
        m_pGlowEffect = TNULL;
    }
}

void AFairy::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropAnimated::ProcessParams(a_pProperties);

    m_iSpineBone = m_pAnimatable->GetModelRef()->GetBone(TString8("c_spine"));

    if (!m_pGlowModel) {
        m_pGlowModel = g_pModelManager->CreateInstance(TString8("fx_fairyglow"));
        m_pGlowModel->SetVisible(0);
        m_pGlowModel->SetMatrix(TMatrix44::IDENTITY);
        m_pGlowModel->SetBlendModeByClass();
        m_pGlowModel->m_iFlags |= 0x10;
    }

    m_pAnim174 = CreateNamedAnimation(s_strAnimDestAFairy.m_oString, 1.0f, 0);
}

// A lerp written out with constant ends: (b - a) folds at compile time, so
// 0.8 to 1.0 leaves 0.19999998f and 1.0 to 1.2 leaves 0.20000005f in .rodata
// (an inline function would subtract at run time).
#define LERP(a, b, t) ((a) + ((b) - (a)) * (t))

// Takes the vector by value: the sum is built straight into the argument
// slot, and the copy into the particle then needs no reloads.
static inline void SetPosition(AParticle *a_pParticle, TVector4 a_vPosition)
{
    a_pParticle->m_vPosition = a_vPosition;
}

void AFairy::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    m_fAnimationTime += a_fDeltaTime;
    if (m_pGlowModel) {
        TFLOAT fAngle = g_fTwoPi * 0.5f;
        TFLOAT fValue = (sinf(m_fAnimationTime * fAngle) + 1.0f) * 0.5f;
        m_pGlowModel->SetOpacity(LERP(0.8f, 1.0f, 1.0f - fValue));
        TFLOAT fScale = LERP(1.0f, 1.2f, fValue);
        m_pGlowModel->m_vScale.Set(fScale, fScale, fScale, 1.0f);
    }

    TMatrix44 oMatrix;
    m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iSpineBone, oMatrix);

    if (m_iCanInteract == 0 && HasArrived(a_fDeltaTime)) {
        if (m_pGlowModel)
            m_pGlowModel->SetVisible(0);
        SetVisible(0);
        ATriggerUtil::TriggerAllTargets(this);
        SetInHash(TFALSE);

        AParticleManager::ms_pSingleton->StartEffect(g_strExplosionFairy, oMatrix.GetTranslation(), TVector4::VEC_NEGY, 1);
        AParticleManager::ms_pSingleton->StartEffect(g_strPooferStarExplosion, oMatrix.GetTranslation(), TVector4::VEC_NEGY, 1);
        ASoundManager::ms_pSingleton->PlayCue3D(0xA8, oMatrix.GetTranslation().AsVector3(), -1.0f);

        if (m_pGlowEffect) {
            m_pGlowEffect->m_pData->m_pSystem->StopEmitting(0, 1);
            m_pGlowEffect = TNULL;
        }
    }

    if (m_pGlowEffect) {
        m_fGlowTime += a_fDeltaTime;
        if (m_fGlowTime > 0.2f) {
            TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
            AParticle *pParticle = m_pGlowEffect->EmitOne();
            if (pParticle) {
                TVector4 oDirection(pRandom->GetFloatMinMax(-1.0f, 1.0f),
                                    pRandom->GetFloatMinMax(-1.0f, 1.0f),
                                    pRandom->GetFloatMinMax(-1.0f, 1.0f), 1.0f);
                oDirection.Normalise();
                TVector4 vOffset = oDirection * 0.5f;
                ::SetPosition(pParticle, oMatrix.GetTranslation() + vOffset);
            }
            m_fGlowTime = 0.0f;
        }
    }
}

void AFairy::PreRenderUpdate()
{
    AWorldPropAnimated::PreRenderUpdate();

    if (m_pGlowModel) {
        TMatrix44 oMatrix;
        m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iSpineBone, oMatrix);
        m_pGlowModel->SetPosition(oMatrix.GetTranslation());
        m_pGlowModel->SetVisible(1);
        m_pGlowModel->UpdateBillboard();
    }
}

void AFairy::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_iCanInteract == 1 && a_iUnk == 0x8E) {
        m_iCanInteract = 0;
        m_pAnimatable->KillAllAnimations();
        m_pAnimatable->PlayAnimation(s_strAnimDestAFairy.m_oString);
    }
}

void AFairy::OnVisibilityChanged(TBOOL a_bOn)
{
    ANTWorldEntity::OnVisibilityChanged(a_bOn);

    if (a_bOn == 1) {
        if (!m_pGlowEffect) {
            void *pEffect = AParticleManager::ms_pSingleton->StartEffect(
                g_strStarsShield, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
            if (pEffect) {
                m_pGlowEffect = ((AParticleSystemGeneric *)pEffect)->GetEmitter(g_strStarsShield);
            }
        }
    } else {
        if (m_pGlowEffect) {
            m_pGlowEffect->m_pData->m_pSystem->StopEmitting(0, 1);
            m_pGlowEffect = TNULL;
        }
    }
}

TBOOL AFairy::CanInteract()
{
    return m_iCanInteract;
}

TBOOL AFairy::HasArrived(TFLOAT a_fDeltaTime)
{
    if (m_pAnimatable->IsPlayingAnimation(s_strAnimDestAFairy.m_oString)) {
        TFLOAT fStart = m_pAnimatable->GetAnimationTime(s_strAnimDestAFairy.m_oString);
        TFLOAT fEnd = m_pAnimatable->GetAnimationDuration(s_strAnimDestAFairy.m_oString);
        return (fStart + a_fDeltaTime) >= fEnd;
    }
    return TFALSE;
}
