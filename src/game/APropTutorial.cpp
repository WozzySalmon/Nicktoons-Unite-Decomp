// Unit 0x7F13A40C-0x7F13AFD4 (was game/APropTutorial.cpp): APropTutorial
// (include/game/APropTutorial.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's and
// TTextureFactory's strings after "bad_alloc", so the file includes it or a
// header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Pool.h"
#include "toshi/TStringManager.h"
#include "toshi/TRef.h"
#include "toshi/TPString8.h"
#include "game/APropTutorial.h"
#include "game/AAnimatableObject.h"
#include "game/APlayerEntity.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ANickToonsWorldState.h"
#include "game/ALocaleEnumMap.h"
#include "toshi/T2Locale.h"
#include "game/AHudData.h"
#include "game/AWorldStateView.h"
#include "game/AEntityParams.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AParticle.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

// The pooled name of the effect and of the text used for the question mark.
extern TPString8 g_strDropglowMegahealth __asm__("g_strDropglowMegahealth");

TDEFINE_CLASS(APropTutorial, AWorldPropAnimated, 0x10000, 16);

APropTutorial::APropTutorial()
    : AWorldPropAnimated(TPString8::Create(TStringPools::GetTPString8Pool(), "QuestionMark")),
      m_oBob(0.1f, 0.016f, 30.0f)
{
    m_fHintTime = 0.0f;
    m_pMarkedEntity = 0;
    m_pFollowParticle = 0;

    m_pAnimatable->GetModelRef()->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.25f, 0.75f));

    SetVisible(1);

    m_oGroundParticle.Init(1.0f, 0.0f, TVector4(0.3137f, 0.53725f, 0.996078f, 0.75f));
    m_oGroundParticle.SetAlpha(0.75f);
}

APropTutorial::~APropTutorial()
{
    ms_pArrowEmitter = TNULL;
    ms_iUnkBBC = 0;
}

void APropTutorial::OnVisibilityChanged(TBOOL a_bOn)
{
    if (IsVisible()) {
        ANTWorldEntity::OnVisibilityChanged(a_bOn);

        if (a_bOn != 0) {
            m_pFollowParticle = AFollowerEffectManager::ms_pSingleton->AddFollower(this, 1.75f);
            if (m_pFollowParticle)
                m_pFollowParticle->SetAlpha(0.15f);

            if (!ms_pArrowEmitter) {
                AParticleSystemGeneric *pEffect = AParticleManager::ms_pSingleton->StartEffect(
                    g_strDropglowMegahealth, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pEffect)
                    ms_pArrowEmitter = pEffect->GetEmitter(g_strDropglowMegahealth);
            }
            if (ms_pArrowEmitter) {
                ms_iUnkBBC++;

                AParticle *pParticle = ms_pArrowEmitter->EmitOne();
                if (pParticle) {
                    pParticle->m_fSize = 1.2f;
                    m_oGroundParticle.SetParticle(pParticle);
                    m_oGroundParticle.UpdateAt(m_vTranslation, 0.0f);
                }
            }
        } else {
            AFollowerEffectManager::ms_pSingleton->RemoveFollower(this);
            m_pFollowParticle = (AEntityFollowParticle *)a_bOn;

            if (ms_pArrowEmitter) {
                AGroundParticle *pObj = &m_oGroundParticle;
                TBOOL bUnk = (pObj->m_pParticle != 0) ? TTRUE : TFALSE;
                if (bUnk)
                    pObj->ReleaseParticle();

                ms_iUnkBBC--;
                if (ms_iUnkBBC == 0) {
                    ms_pArrowEmitter->m_pData->m_pSystem->Kill();
                    ms_pArrowEmitter = TNULL;
                }
            }
        }
    }
}

void APropTutorial::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    AGroundParticle *pObj = &m_oGroundParticle;
    TBOOL bUnk = (pObj->m_pParticle != 0) ? TTRUE : TFALSE;
    if (bUnk) {
        AOscillatingValue *pGlow = &m_oBob;
        pGlow->Update(a_fDeltaTime);

        TVector4 v = m_vBasePosition;
        v.y += pGlow->m_fValue;

        TMatrix44 m = GetTransform();
        m.RotateY2(a_fDeltaTime);
        m.GetTranslation() = v;
        SetMatrix(m);

        m_oGroundParticle.UpdateAt(m_vTranslation, a_fDeltaTime);
        if (m_pFollowParticle)
            m_pFollowParticle->SetSize(pGlow->m_fValue + 1.75f);
    }

    if (m_pMarkedEntity && TVector4::DistanceSq(m_pMarkedEntity->m_vTranslation, m_vTranslation) >= 25.0f) {
        m_pMarkedEntity = TNULL;
        AWorldStateView::ms_pSingleton->HideMessage();
        m_fHintTime = 0.0f;
    }

    UpdateGlow();
}

// Squared distance on the XZ plane.
static inline TFLOAT DistanceSqXZ(const TVector4 &a_rcA, const TVector4 &a_rcB)
{
    TFLOAT fDX = a_rcA.x - a_rcB.x;
    TFLOAT fDZ = a_rcA.z - a_rcB.z;
    return fDX * fDX + fDZ * fDZ;
}

void APropTutorial::UpdateGlow()
{
    TFLOAT fMinDistSq = 25.0f;

    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
        if (pPlayer && pPlayer->IsPlayerControlled() == TTRUE) {
            TFLOAT fDistSq = DistanceSqXZ(m_vTranslation, pPlayer->m_vTranslation);
            if (fMinDistSq >= fDistSq)
                fMinDistSq = fDistSq;
        }
    }

    if (fMinDistSq < 25.0f) {
        TFLOAT fGlow = 1.0f - fMinDistSq * 0.04f;
        if (m_pFollowParticle)
            m_pFollowParticle->SetAlpha(fGlow * 0.15f);
        m_pAnimatable->GetModelRef()->SetOpacity(fGlow * 0.8f + 0.2f);
    } else {
        if (m_pFollowParticle)
            m_pFollowParticle->SetAlpha(0.0f);
        m_pAnimatable->GetModelRef()->SetOpacity(0.2f);
    }
}

void APropTutorial::SetPosition(const TVector4 &a_rcPosition)
{
    m_vBasePosition = a_rcPosition;
    m_vBasePosition.y += -0.35f;

    TVector4 v = m_vBasePosition;
    v.y += m_oBob.m_fValue;
    AWorldPropAnimated::SetPosition(v);
}

void APropTutorial::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (a_iUnk == 0x73) {
        TObject *pObject = static_cast<TObject *>(a_pUnk);
        TClass *pEntityClass = &ANTWorldEntity::ms_oClass;
        TClass *pClass = pObject->GetClass();
        if (pClass->IsA(pEntityClass)) {
            ShowHint();
            m_pMarkedEntity = AsWorldEntity(*pObject);
        }
    }
}

void APropTutorial::ShowHint()
{
    AWorldStateView::ms_pSingleton->ShowMessage(
        T2Locale::ms_pSingleton->GetString(m_iText),
        AHudData::ms_pSingleton->m_pMessageBox->m_fTutorialTime, 0);

    ASoundManagerView::ms_pSingleton->PlayCue(5);
    m_fHintTime = AHudData::ms_pSingleton->m_pMessageBox->m_fTutorialTime;
}

void APropTutorial::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropAnimated::ProcessParams(a_pProperties);

    const char *szLocale;
    a_pProperties->GetString(szLocale, "Locale");
    m_iText = ALocaleEnumMap::ms_pSingleton->FindName(szLocale);

    m_pCollision->m_iFlags = 0;

    m_pAnimatable->GetModelRef()->SetBlendModeByClass();
}

inline TBOOL APropTutorial::CanInteract()
{
    return TTRUE;
}

TSTRIPPED TFLOAT APropTutorial::UnkStripped()
{
    return -1.0f;
}

AParticleEmitter *APropTutorial::ms_pArrowEmitter = TNULL;
TINT APropTutorial::ms_iUnkBBC = 0;
