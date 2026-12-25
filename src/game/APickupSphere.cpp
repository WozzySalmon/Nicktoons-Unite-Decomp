// Unit 0x7F1483B4-0x7F14934C: APickupSphere (include/game/APickupSphere.h).
// The parent of the small and mega pickups: it follows a moving translation,
// spins and scales two named models and runs a shared particle effect.

#include <new>
// Nothing here uses them, but the original's .rodata has these strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/APickupSphere.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AParticleManager.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AParticle.h"

TDEFINE_CLASS_NORUNTIME(APickupSphere, APickup2, 0x10000, 1);

// The effect and its users are shared by all the spheres in the game.
extern AParticleEmitter *g_pPickupGlowEmitter;
extern TINT g_iNumPickupGlows;
extern TPString8 g_strDropglowMegahealth;

// A free helper in game/ADoomsdayTrooper.cpp: the word at a_pUnk differs from
// a_iUnk. The pickup passes the address of each model pointer.

APickupSphere::APickupSphere(TINT a_iMessage, const TString8 &a_rName, const TString8 &a_rName2,
                             const TString8 &a_rName3, const TVector4 &a_rVector,
                             TFLOAT a_fParticleScale, TFLOAT a_fUnk2, TFLOAT a_fUnk3, TFLOAT a_fHeightOffset,
                             TFLOAT a_fSpin1, TFLOAT a_fSpin2, TFLOAT a_fTurnSpeed1, TFLOAT a_fTurnSpeed2)
    : APickup2(a_iMessage, a_rName, 1, a_fHeightOffset)
    , m_oHover(a_fUnk2, a_fUnk3, 30.0f)
    , m_oGroundParticle()
    , m_fParticleScale(a_fParticleScale)
    , m_fSpin1(a_fSpin1)
    , m_fSpin2(a_fSpin2)
    , m_fTurnSpeed1(a_fTurnSpeed1)
    , m_fTurnSpeed2(a_fTurnSpeed2)
    , m_iEffectRunning(1)
{
    m_aModels[0] = AModelManager::ms_pSingleton->CreateInstance(a_rName2);
    if (a_rName3.Length() == 0)
        m_aModels[1] = TNULL;
    else
        m_aModels[1] = AModelManager::ms_pSingleton->CreateInstance(a_rName3);

    for (TINT i = 0; i < 2; i++) {
        if (RefDiffers(0, &m_aModels[i])) {
            m_aModels[i]->SetMatrix(TMatrix44::IDENTITY);
            m_aModels[i]->m_iFlags |= 0x10;
            m_aModels[i]->SetVisible(1);
            m_aModels[i]->SetBlendModeAlpha();
            m_aModels[i]->SetFXMaterialFlag(1);
        }
    }
    m_oGroundParticle.Init(1.4f, 0.67f, a_rVector);
    m_oGroundParticle.SetAlpha(1.0f);
}

APickupSphere::~APickupSphere()
{
    g_pPickupGlowEmitter = TNULL;
    g_iNumPickupGlows = 0;
    for (TINT i = 0; i < 2; i++) {
        if (m_aModels[i]) {
            AModelInstance *pModel = m_aModels[i].Get();
            m_aModels[i] = TNULL;
            AModelManager::ms_pSingleton->DestroyInstance(pModel);
        }
    }
}

void APickupSphere::Activate()
{
    if (m_iEffectRunning != 0)
        return;

    m_iEffectRunning = 1;
    APickup2::Activate();
    m_aModels[0]->SetVisible(1);
    if (RefDiffers(0, &m_aModels[1]))
        m_aModels[1]->SetVisible(1);
    m_oHover.StartAtMaximum();

    if ((m_ucEntityBits & 0x10) != 0) {
        TBOOL bUnk = (m_oGroundParticle.m_pParticle != TNULL) ? TTRUE : TFALSE;
        if (bUnk == 0) {
            if (g_pPickupGlowEmitter == TNULL) {
                AParticleSystemGeneric *pEffect = AParticleManager::ms_pSingleton->StartEffect(
                    g_strDropglowMegahealth, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pEffect == TNULL) {
                    m_iEffectRunning = 0;
                    return;
                }
                g_pPickupGlowEmitter = pEffect->GetEmitter(g_strDropglowMegahealth);
            }
            g_iNumPickupGlows++;
            AParticle *pParticle = g_pPickupGlowEmitter->EmitOne();
            if (pParticle != TNULL) {
                pParticle->m_fSize = m_fParticleScale;
                m_oGroundParticle.SetParticle(pParticle);
            }
        }
        UpdateSpherePosition(0.0f);
    }
}

void APickupSphere::Deactivate()
{
    if (m_iEffectRunning == 0)
        return;

    m_iEffectRunning = 0;
    APickup2::Deactivate();
    m_aModels[0]->SetVisible(0);
    m_aModels[0]->SetPosition(m_vStartPosition);
    if (RefDiffers(0, &m_aModels[1])) {
        m_aModels[1]->SetVisible(0);
        m_aModels[1]->SetPosition(m_vStartPosition);
    }
    AGroundParticle *pObj = &m_oGroundParticle;
    TBOOL bUnk = (pObj->m_pParticle != TNULL) ? TTRUE : TFALSE;
    if (bUnk != 0)
        pObj->ReleaseParticle();

    if (g_pPickupGlowEmitter != TNULL && (m_ucEntityBits & 0x10) != 0 && m_iFrozen == 0) {
        g_iNumPickupGlows--;
        if (g_iNumPickupGlows == 0) {
            g_pPickupGlowEmitter->m_pData->m_pSystem->Kill();
            g_pPickupGlowEmitter = TNULL;
        }
    }
}

void APickupSphere::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iFrozen != 0)
        return;

    if ((m_ucEntityBits & 0x10) == 0 && m_iPickupState != 2 && m_iPickupState != 4)
        return;

    TVector4 vOld = GetTranslation();
    APickup2::Tick(a_fDeltaTime);
    if (m_iPickupState == 4)
        return;

    TVector4 vNow = GetTranslation();
    m_vBasePosition += vNow - vOld;
    m_oHover.Update(a_fDeltaTime);

    TVector4 vPos = m_vBasePosition;
    vPos.y += m_oHover.GetValue();
    APickup2::SetPosition(vPos);
    UpdateSpherePosition(a_fDeltaTime);

    TMatrix44 mTransform = GetTransform();
    TMatrix44 *pTransform = &mTransform;
    pTransform->RotateX2(m_fSpin1 * a_fDeltaTime);
    pTransform->RotateY2(m_fSpin2 * a_fDeltaTime);
    SetMatrix(*pTransform);
    m_aModels[0]->AddTurn(m_fTurnSpeed1 * a_fDeltaTime);
    if (RefDiffers(0, &m_aModels[1]))
        m_aModels[1]->AddTurn(m_fTurnSpeed2 * a_fDeltaTime);
}

void APickupSphere::UpdateSpherePosition(TFLOAT a_fUnk)
{
    TVector4 vPos = m_vTranslation;
    AGroundParticle *pObj = &m_oGroundParticle;
    TBOOL bUnk = (pObj->m_pParticle != TNULL) ? TTRUE : TFALSE;
    if (bUnk)
        pObj->UpdateAt(vPos, a_fUnk);
    m_aModels[0]->SetPosition(vPos);
    if (RefDiffers(0, &m_aModels[1]))
        m_aModels[1]->SetPosition(vPos);
}

void APickupSphere::SetPosition(const TVector4 &a_rcPosition)
{
    m_vBasePosition = a_rcPosition;
    m_vBasePosition.y -= m_fHeightOffset;
    TVector4 vPos = m_vBasePosition;
    vPos.y += m_oHover.m_fValue;
    APickup2::SetPosition(vPos);
    UpdateSpherePosition(0.0f);
}

void APickupSphere::PostCreate()
{
    m_vStartPosition = m_vBasePosition;
    m_vStartPosition.y += m_fHeightOffset;
}

void APickupSphere::OnCollected()
{
    APickup2::OnCollected();
}

void APickupSphere::OnVisibilityChanged(TBOOL a_bOn)
{
    if (IsVisible() == 0 || m_iEffectRunning == 0)
        return;

    ANTWorldEntity::OnVisibilityChanged(a_bOn);
    if (a_bOn != 0) {
        AGroundParticle *pObj = &m_oGroundParticle;
        TBOOL bUnk = (pObj->m_pParticle != TNULL) ? TTRUE : TFALSE;
        if (bUnk == 0) {
            if (g_pPickupGlowEmitter == TNULL) {
                AParticleSystemGeneric *pEffect = AParticleManager::ms_pSingleton->StartEffect(
                    g_strDropglowMegahealth, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pEffect == TNULL)
                    return;
                g_pPickupGlowEmitter = pEffect->GetEmitter(g_strDropglowMegahealth);
            }
            g_iNumPickupGlows++;
            AParticle *pParticle = g_pPickupGlowEmitter->EmitOne();
            if (pParticle != TNULL) {
                pParticle->m_fSize = m_fParticleScale;
                pObj->SetParticle(pParticle);
            }
        }
        UpdateSpherePosition(0.0f);
        return;
    }

    if (g_pPickupGlowEmitter != TNULL) {
        AGroundParticle *pObj = &m_oGroundParticle;
        TBOOL bUnk2 = (pObj->m_pParticle != TNULL) ? TTRUE : TFALSE;
        if (bUnk2 != 0)
            pObj->ReleaseParticle();
        g_iNumPickupGlows--;
        if (g_iNumPickupGlows == 0) {
            g_pPickupGlowEmitter->m_pData->m_pSystem->Kill();
            g_pPickupGlowEmitter = TNULL;
        }
    }
}

void APickupSphere::SetPickupFrozen(TINT a_iFrozen)
{
    APickup2::SetPickupFrozen(a_iFrozen);
    TINT iState = m_iPickupState;
    TBOOL bValid = (iState == 4 || iState == 1) ? TFALSE : TTRUE;
    if (bValid == 0)
        return;

    if (a_iFrozen != 0) {
        if ((m_ucEntityBits & 0x10) != 0 && g_pPickupGlowEmitter != TNULL) {
            AGroundParticle *pObj = &m_oGroundParticle;
            TBOOL bUnk = (pObj->m_pParticle != 0) ? TTRUE : TFALSE;
            if (bUnk != 0) {
                pObj->ReleaseParticle();
                g_iNumPickupGlows--;
                if (g_iNumPickupGlows == 0) {
                    g_pPickupGlowEmitter->m_pData->m_pSystem->Kill();
                    g_pPickupGlowEmitter = TNULL;
                }
            }
        }
        for (TINT i = 0; i < 2; i++) {
            if (RefDiffers(0, &m_aModels[i]))
                m_aModels[i]->SetVisible(0);
        }
        return;
    }

    if ((m_ucEntityBits & 0x10) != 0) {
        AGroundParticle *pObj = &m_oGroundParticle;
        TBOOL bUnk2 = (pObj->m_pParticle != 0) ? TTRUE : TFALSE;
        if (bUnk2 == 0) {
            if (g_pPickupGlowEmitter == TNULL) {
                AParticleSystemGeneric *pEffect = AParticleManager::ms_pSingleton->StartEffect(
                    g_strDropglowMegahealth, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pEffect == TNULL)
                    return;
                g_pPickupGlowEmitter = pEffect->GetEmitter(g_strDropglowMegahealth);
            }
            g_iNumPickupGlows++;
            AParticle *pParticle = g_pPickupGlowEmitter->EmitOne();
            if (pParticle != TNULL) {
                pParticle->m_fSize = m_fParticleScale;
                pObj->SetParticle(pParticle);
            }
        }
        UpdateSpherePosition(0.0f);
    }
    for (TINT i = 0; i < 2; i++) {
        if (RefDiffers(0, &m_aModels[i]))
            m_aModels[i]->SetVisible(1);
    }
}

void APickupSphere::PreRenderUpdate()
{
    ANTWorldEntityStaticMesh::PreRenderUpdate();
    if ((m_ucEntityBits & 0x10) != 0) {
        for (TINT i = 0; i < 2; i++) {
            if (RefDiffers(0, &m_aModels[i]))
                m_aModels[i]->UpdateBillboard();
        }
    }
}

void APickupSphere::SetFade(TFLOAT a_fOpacity)
{
    m_oStaticMesh.m_fOpacity = a_fOpacity;
    for (TINT i = 0; i < 2; i++) {
        if (RefDiffers(0, &m_aModels[i]))
            m_aModels[i]->SetOpacity(a_fOpacity);
    }
    m_oGroundParticle.SetAlpha(a_fOpacity);
}

void APickupSphere::SetRippleFade(TFLOAT a_fAlpha)
{
    m_oGroundParticle.SetAlpha(a_fAlpha);
}

void APickupSphere::SetMeshFade(TFLOAT a_fUnk)
{
    m_oStaticMesh.m_fOpacity = a_fUnk;
}
