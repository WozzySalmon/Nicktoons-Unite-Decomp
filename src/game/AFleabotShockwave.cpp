// Unit 0x7F1E3E68-0x7F1E4F50: AFleabotShockwave (include/game/AFleabotShockwave.h), the
// fleabot boss's shockwave ring, and the static animated value it shares.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AFleabotShockwave.h"
#include "game/AShield.h"
#include "game/APlayerEntity.h"
#include "game/AMotorComponent.h"
#include "game/AModelManager.h"
#include "game/ACollisionManager2.h"
#include "game/ABossData.h"
#include "game/APlayerManager.h"
#include "game/AGameplayData.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"

extern const TFLOAT g_fShieldForwardOffset;

static ALinearPair s_oScrollCurve(0.0f, -0.5f);

AFleabotShockwave::AFleabotShockwave()
    : m_fAge(0.0f)
    , m_fGrowth(0.0f)
    , m_fRadius(0.0f)
    , m_oScroll(0.25f, 0.0f)
{
    m_iKind = 0;
}

AFleabotShockwave::~AFleabotShockwave()
{
    DestroyModels();
}

void AFleabotShockwave::Start(const TVector4 &a_rPosition, ACollisionObject *a_pIgnored, TINT a_iMode, void *a_pOwner)
{
    m_iKind = a_iMode;
    m_vPosition = a_rPosition;
    m_pOwner = a_pOwner;

    if (!m_aModels[0]) {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        TString8 oName("fx_flearobotshockwave", 0);
        m_aModels[0] = pManager->CreateInstance(oName);
    }
    if (!m_aModels[1]) {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        TString8 oName("fx_fleabossvolumelight", 0);
        m_aModels[1] = pManager->CreateInstance(oName);
    }
    if (!m_aModels[2]) {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        TString8 oName("fx_fleabossshockwave", 0);
        m_aModels[2] = pManager->CreateInstance(oName);
    }
    if (!m_aModels[3]) {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        TString8 oName("fx_fleabossshockwaveadd", 0);
        m_aModels[3] = pManager->CreateInstance(oName);
    }

    if (m_aModels[0] && m_aModels[1] && m_aModels[2] && m_aModels[3]) {
        m_aModels[0]->SetVisible(0);
        m_aModels[0]->SetBlendModeByClass();
        m_aModels[0]->SetOpacity(0.0f);
        m_aModels[0]->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, 10.0f));

        switch (m_iKind) {
        case 0:
            m_aModels[1]->SetVisible(1);
            break;
        case 1:
            m_aModels[1]->SetVisible(0);
            break;
        }

        m_aModels[1]->SetBlendModeAlpha();
        m_aModels[1]->SetOpacity(0.0f);
        m_aModels[1]->SetFXMaterialFlag(0);
        m_aModels[1]->SetUVWrap(0, 0);
        m_aModels[1]->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, 10.0f));

        m_aModels[2]->SetVisible(1);
        m_aModels[2]->SetBlendModeByClass();
        m_aModels[2]->SetOpacity(0.0f);
        m_aModels[2]->SetUVWrap(0, 0);
        m_aModels[2]->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, 10.0f));

        m_aModels[3]->SetVisible(1);
        m_aModels[3]->SetBlendModeByClass();
        m_aModels[3]->SetOpacity(0.0f);
        m_aModels[3]->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, 10.0f));

        TVector4 vHit;
        TVector4 vNormal;
        TFLOAT fDistance = 5.0f;
        ACollisionManager2 *pCollision = ACollisionManager2::ms_pSingleton;
        TVector4 vStart = a_rPosition + TVector4::VEC_NEGY;
        if (pCollision->CollideRayUp(fDistance, a_pIgnored, &vStart, &vHit, &vNormal) == 1) {
            if (TMath::Abs(vNormal.DotProduct3(TVector4::VEC_POSZ)) < 0.9f) {
                TMatrix44 oMatrix = TMatrix44::IDENTITY;
                oMatrix.LookAtDirection(vNormal, TVector4::VEC_POSZ);

                TVector4 vPosition = vHit;
                vPosition.y += AGameplayData::ms_pSingleton->m_pEffects->m_fShockwaveHeight;
                oMatrix.SetTranslation(vPosition);
                vHit.y += -0.02f;
                oMatrix.GetTranslation() = vHit;
                m_aModels[1]->SetMatrix(oMatrix);

                TVector4 vForward;
                TVector4 vUp;
                oMatrix.GetBasisVector4(BASISVECTOR_FORWARD, vUp);
                vUp.Negate3(vUp);
                oMatrix.GetBasisVector4(BASISVECTOR_UP, vForward);
                oMatrix.SetBasisVector4(BASISVECTOR_UP, vUp);
                oMatrix.SetBasisVector4(BASISVECTOR_FORWARD, vForward);

                m_aModels[0]->SetMatrix(oMatrix);
                m_aModels[2]->SetMatrix(oMatrix);
                m_aModels[3]->SetMatrix(oMatrix);
            } else {
                m_aModels[0]->SetVisible(0);
                m_aModels[1]->SetVisible(0);
                m_aModels[2]->SetVisible(0);
                m_aModels[3]->SetVisible(0);
            }
        } else {
            m_aModels[0]->SetVisible(0);
            m_aModels[1]->SetVisible(0);
            m_aModels[2]->SetVisible(0);
            m_aModels[3]->SetVisible(0);
        }
    }

    m_fAge = 0.0f;
    switch (m_iKind) {
    case 0:
        m_fGrowth = ABossData::ms_pSingleton->m_pEffects->m_fFleabotShockwaveSpeed;
        break;
    case 1:
        m_fGrowth = 3.0f;
        break;
    }
    m_fRadius = 0.1f;
    m_oScroll.Set(0.25f, 0.0f);
}

void AFleabotShockwave::Update(TFLOAT a_fDeltaTime)
{
    if (!HasModels())
        return;

    TBOOL bStart = (m_fRadius == 0.1f);
    m_fAge += a_fDeltaTime;
    switch (m_iKind) {
    case 0:
        m_fGrowth += a_fDeltaTime * ABossData::ms_pSingleton->m_pEffects->m_fFleabotShockwaveSpeedUp;
        break;
    case 1:
        m_fGrowth += a_fDeltaTime * -1.5f;
        break;
    }

    if (m_fAge > 2.0f) {
        DestroyModels();
        return;
    }

    TFLOAT fAlpha = 0.0f;
    if (m_fAge < 0.5f)
        fAlpha = m_fAge + m_fAge;
    else
        fAlpha = 1.0f - (m_fAge - 0.5f) * 0.6666667f;
    if (m_iKind == 1)
        fAlpha *= 0.25f;

    m_aModels[0]->SetOpacity(fAlpha);
    m_aModels[1]->SetOpacity(fAlpha);
    m_aModels[2]->SetOpacity(fAlpha);
    m_aModels[3]->SetOpacity(fAlpha);

    m_fRadius = m_fGrowth * a_fDeltaTime + m_fRadius;
    SetModelScale(m_aModels[0], m_fRadius);
    m_aModels[2]->m_vScale.Set(m_fRadius, m_fRadius, m_fRadius, 1.0f);
    m_aModels[3]->m_vScale.Set(m_fRadius, m_fRadius, m_fRadius, 1.0f);
    TVector4 vScale = TVector4::VEC_ZERO;
    vScale.z = vScale.x = m_fRadius * 1.65f;
    vScale.y = 1.5f;
    m_aModels[1]->m_vScale = vScale;

    if (m_iKind != 1) {
        TFLOAT fValue = m_oScroll.GetSpeed1() + a_fDeltaTime * -0.125f;
        if (fValue < 0.0f)
            fValue = 0.0f;
        m_oScroll.Set(fValue, 0.0f);
        m_oScroll.Update(a_fDeltaTime);
        m_aModels[1]->SetFXMeshValues(m_oScroll.GetValue1(), 0, m_oScroll.GetValue2(), 0);
    }
    m_aModels[2]->SetFXMeshValues(s_oScrollCurve.m_fValue1, 0, s_oScrollCurve.m_fValue2, 0);

    TFLOAT fRadius = ABossData::ms_pSingleton->m_pEffects->m_fFleabotShockwaveSize * 1.65f;
        TFLOAT fMax = m_fRadius * fRadius;
    TFLOAT fMin;
    if (bStart)
        fMin = 0.0f;
    else
        fMin = TMath::Max(fMax - ABossData::ms_pSingleton->m_pEffects->m_fShockwaveWidth, 0.0f);

    for (TINT i = 0; i <= 3; i++) {
        APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
        if (!pPlayer->m_oComponents.m_pMotor->IsOnGround())
            continue;

        TFLOAT fDist = TVector4::DistanceXZ(pPlayer->m_vTranslation, m_vPosition);
        if (fMax < fDist || fMin > fDist)
            continue;

        AShield *pShield = pPlayer->GetShield();
        if (pShield->IsUp()) {
            if (pShield->GetPhase() == 0) {
                TVector4 vShield = pShield->m_vTranslation;
                TVector4 vDirection = m_vPosition;
                vDirection -= vShield;
                vDirection.w = 0.0f;
                vDirection.Normalise();
                TVector4 vTarget = vShield + vDirection * g_fShieldForwardOffset;
                pShield->HandleMessage(static_cast<TObject *>(static_cast<ANTWorldEntity *>(m_pOwner)), 0x57, &vTarget);
            }
        } else if (!pPlayer->GetPhasedOut()) {
            pPlayer->HandleMessage(static_cast<TObject *>(static_cast<ANTWorldEntity *>(m_pOwner)), 0x57, &m_vPosition);
        }
    }
}

void AFleabotShockwave::DestroyModels()
{
    for (TINT i = 0; i <= 3; i++) {
        AModelInstance *pModel = m_aModels[i];
        if (pModel) {
            m_aModels[i] = TNULL;
            AModelManager::ms_pSingleton->DestroyInstance(pModel);
        }
    }
}

TBOOL AFleabotShockwave::HasModels()
{
    return m_aModels[0] && m_aModels[1] && m_aModels[2] && m_aModels[3];
}

void AFleabotShockwave::UpdateScrollCurve(TFLOAT a_fDeltaTime)
{
    s_oScrollCurve.Update(a_fDeltaTime);
}

// Stand-in for the constant of a function stripped from the retail build.
static TSTRIPPED TFLOAT AFleabotShockwave_StrippedMinusOne() { return -1.0f; }
