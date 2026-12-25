// game/APlanktonShockwave.cpp (0x7F1E7DC8-0x7F1E8A5C): the plankton boss's
// shockwave (include/game/APlanktonShockwave.h).
#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names between "bad_alloc" and this unit's first float.
#include "toshi/TTextureFactory.h"
#include "game/APlanktonShockwave.h"
#include "game/ANTCharEntity.h"
#include "game/APlayerEntity.h"
#include "game/AShield.h"
#include "game/AMotorComponent.h"
#include "game/AModelManager.h"
#include "game/ACollisionManager2.h"
#include "game/ABossData.h"
#include "game/APlayerManager.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"

extern AModelManager *g_pModelManager __asm__("g_pModelManager");

extern const TFLOAT g_fShieldForwardOffset;

// The animated value every wave's update reads in one place (a static of
// this unit).
static ALinearPair s_oPlanktonScrollCurve(0.0f, -0.5f);

APlanktonShockwave::APlanktonShockwave()
    : m_fTime(0.0f), m_fGrowth(0.0f), m_fRadius(0.0f), m_oScroll(0.25f, 0.0f)
{
}

APlanktonShockwave::~APlanktonShockwave()
{
    Release();
}

void APlanktonShockwave::Start(const TVector4 &a_rPosition, void *a_pFilter, ANTCharEntity *a_pEntity)
{
    m_vOrigin = a_rPosition;
    m_pOwner = a_pEntity;
    if (!m_aoRefs[0]) {
        AModelManager *pManager = g_pModelManager;
        TString8 oName("fx_planktonbossshockwave", 0);
        m_aoRefs[0] = pManager->CreateInstance(oName);
    }
    if (!m_aoRefs[1]) {
        AModelManager *pManager = g_pModelManager;
        TString8 oName("fx_planktonbossshockwaveadd", 0);
        m_aoRefs[1] = pManager->CreateInstance(oName);
    }
    if (m_aoRefs[0] && m_aoRefs[1]) {
        m_aoRefs[0]->SetVisible(1);
        m_aoRefs[0]->SetBlendModeByClass();
        m_aoRefs[0]->SetOpacity(0.0f);
        m_aoRefs[0]->SetUVWrap(0, 0);
        m_aoRefs[0]->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, 10.0f));
        m_aoRefs[1]->SetVisible(1);
        m_aoRefs[1]->SetBlendModeByClass();
        m_aoRefs[1]->SetOpacity(0.0f);
        m_aoRefs[1]->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, 10.0f));

        TFLOAT fDistance = 5.0f;
        TVector4 vHit;
        TVector4 vNormal;
        ACollisionManager2 *pCollision = ACollisionManager2::ms_pSingleton;
        TVector4 vFrom(a_rPosition + TVector4::VEC_NEGY);
        if (pCollision->CollideRayUp(fDistance, a_pFilter, &vFrom, &vHit, &vNormal) == 1) {
            if (__builtin_fabsf(vNormal.DotProduct3(TVector4::VEC_POSZ)) < 0.9f) {
                TMatrix44 mtx(TMatrix44::IDENTITY);
                mtx.LookAtDirection(vNormal, TVector4::VEC_POSZ);
                vHit.y += -0.02f;
                mtx.GetTranslation() = vHit;
                TVector4 vOld;
                TVector4 vNeg;
                mtx.GetBasisVector4(BASISVECTOR_FORWARD, vNeg);
                vNeg.Negate3(vNeg);
                mtx.GetBasisVector4(BASISVECTOR_UP, vOld);
                mtx.SetBasisVector4(BASISVECTOR_UP, vNeg);
                mtx.SetBasisVector4(BASISVECTOR_FORWARD, vOld);
                m_aoRefs[0]->SetMatrix(mtx);
                m_aoRefs[1]->SetMatrix(mtx);
            } else {
                m_aoRefs[0]->SetVisible(0);
                m_aoRefs[1]->SetVisible(0);
            }
        } else {
            m_aoRefs[0]->SetVisible(0);
            m_aoRefs[1]->SetVisible(0);
        }
    }
    m_fTime = 0.0f;
    m_fGrowth = 5.0f;
    m_fRadius = 0.1f;
    m_oScroll.Set(0.25f, 0.0f);
}

void APlanktonShockwave::Update(TFLOAT a_fDeltaTime)
{
    if (!IsActive())
        return;
    TFLOAT fTime = m_fTime + a_fDeltaTime;
    TBOOL bUnk = m_fRadius == 0.1f;
    m_fGrowth = a_fDeltaTime * -2.5f + m_fGrowth;
    m_fTime = fTime;
    if (fTime > 2.0f) {
        Release();
        return;
    }
    TFLOAT fAlpha = 0.0f;
    if (fTime < 0.5f)
        fAlpha = fTime + fTime;
    else
        fAlpha = 1.0f - (fTime - 0.5f) * 0.6666667f;
    m_aoRefs[0]->SetOpacity(fAlpha);
    m_aoRefs[1]->SetOpacity(fAlpha);
    m_fRadius = m_fGrowth * a_fDeltaTime + m_fRadius;
    SetModelUnk20(m_aoRefs[0], m_fRadius);
    SetModelUnk20(m_aoRefs[1], m_fRadius);
    TFLOAT fValue = a_fDeltaTime * -0.125f + m_oScroll.GetSpeed1();
    if (fValue < 0.0f)
        fValue = 0.0f;
    m_oScroll.Set(fValue, 0.0f);
    m_oScroll.Update(a_fDeltaTime);
    m_aoRefs[0]->SetFXMeshValues(s_oPlanktonScrollCurve.m_fValue1, 0, s_oPlanktonScrollCurve.m_fValue2, 0);

    TFLOAT fRadius = m_fRadius * 2.4974401f;
    TFLOAT fMin;
    if (bUnk)
        fMin = 0.0f;
    else
        fMin = TMath::Max(fRadius - g_pBossData->m_pEffects->m_fShockwaveWidth, 0.0f);

    for (TINT i = 0; i <= 3; i++) {
        APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
        if (!pPlayer->m_oComponents.m_pMotor->IsOnGround())
            continue;
        TFLOAT fDist = TVector4::DistanceXZ(pPlayer->m_vTranslation, m_vOrigin);
        if (fRadius < fDist || fMin > fDist)
            continue;
        AShield *pShield = pPlayer->GetShield();
        if (pShield->IsUp()) {
            if (pShield->GetPhase() == 0) {
                TVector4 vShield = pShield->m_vTranslation;
                TVector4 vDir = m_vOrigin;
                vDir -= vShield;
                vDir.w = 0.0f;
                vDir.Normalise();
                TVector4 vTarget = vShield + vDir * g_fShieldForwardOffset;
                pShield->HandleMessage(static_cast<TObject *>(m_pOwner), 0x57, &vTarget);
            }
        } else if (pPlayer->GetPhasedOut() == TNULL) {
            pPlayer->HandleMessage(static_cast<TObject *>(m_pOwner), 0x57, &m_vOrigin);
        }
    }
}

void APlanktonShockwave::Release()
{
    for (TINT i = 0; i < 2; i++) {
        AModelInstance *pModel = m_aoRefs[i].Get();
        if (pModel) {
            m_aoRefs[i] = TNULL;
            g_pModelManager->DestroyInstance(pModel);
        }
    }
}

TBOOL APlanktonShockwave::IsActive()
{
    TBOOL bResult = TFALSE;
    if (m_aoRefs[0] && m_aoRefs[1])
        bResult = TTRUE;
    return bResult;
}

void UpdateWaveScroll(TFLOAT a_fDeltaTime)
{
    s_oPlanktonScrollCurve.Update(a_fDeltaTime);
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT APlanktonShockwave_StrippedConstant()
{
    return -1.0f;
}
