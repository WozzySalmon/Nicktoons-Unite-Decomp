// Unit 0x7F1483B4-0x7F14934C: APickupSphere (include/game/APickupSphere.h).
// The parent of the small and mega pickups: it follows a moving translation,
// spins and scales two named models and runs a shared particle effect.

#include <new>
// Nothing here uses them, but the original's .rodata has these strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/APickupSphere.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AParticle.h"

TDEFINE_CLASS_NORUNTIME(APickupSphere, APickup2, 0x10000, 1);

// The effect and its users are shared by all the spheres in the game.
extern AParticleEmitter *lbl_80195BC8 __asm__("lbl_80195BC8");
extern TINT lbl_80195BCC __asm__("lbl_80195BCC");
extern TPString8 lbl_80196F40 __asm__("lbl_80196F40");

// A free helper in game/Unk7F0CDF68.cpp: the word at a_pUnk differs from
// a_iUnk. The pickup passes the address of each model pointer.

APickupSphere::APickupSphere(TINT a_iUnk160, const TString8 &a_rName, const TString8 &a_rName2,
                             const TString8 &a_rName3, const TVector4 &a_rVector,
                             TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3, TFLOAT a_fUnk4,
                             TFLOAT a_fUnk5, TFLOAT a_fUnk6, TFLOAT a_fUnk7, TFLOAT a_fUnk8)
    : APickup2(a_iUnk160, a_rName, 1, a_fUnk4)
    , m_oUnk188(a_fUnk2, a_fUnk3, 30.0f)
    , m_oUnk1A0()
    , m_fUnk220(a_fUnk1)
    , m_fUnk224(a_fUnk5)
    , m_fUnk228(a_fUnk6)
    , m_fUnk22C(a_fUnk7)
    , m_fUnk230(a_fUnk8)
    , m_iUnk234(1)
{
    m_aUnk180[0] = lbl_801958A0->CreateInstance(a_rName2);
    if (a_rName3.Length() == 0)
        m_aUnk180[1] = TNULL;
    else
        m_aUnk180[1] = lbl_801958A0->CreateInstance(a_rName3);

    for (TINT i = 0; i < 2; i++) {
        if (RefDiffers(0, &m_aUnk180[i])) {
            m_aUnk180[i]->SetMatrix(TMatrix44::IDENTITY);
            m_aUnk180[i]->m_uiUnk14 |= 0x10;
            m_aUnk180[i]->SetVisible(1);
            m_aUnk180[i]->SetBlendModeAlpha();
            m_aUnk180[i]->SetFXMaterialFlag(1);
        }
    }
    m_oUnk1A0.Init(1.4f, 0.67f, a_rVector);
    m_oUnk1A0.SetAlpha(1.0f);
}

APickupSphere::~APickupSphere()
{
    lbl_80195BC8 = TNULL;
    lbl_80195BCC = 0;
    for (TINT i = 0; i < 2; i++) {
        if (m_aUnk180[i]) {
            AModelInstance *pModel = m_aUnk180[i].Get();
            m_aUnk180[i] = TNULL;
            lbl_801958A0->DestroyInstance(pModel);
        }
    }
}

void APickupSphere::Activate()
{
    if (m_iUnk234 != 0)
        return;

    m_iUnk234 = 1;
    APickup2::Activate();
    m_aUnk180[0]->SetVisible(1);
    if (RefDiffers(0, &m_aUnk180[1]))
        m_aUnk180[1]->SetVisible(1);
    m_oUnk188.StartAtMaximum();

    if ((m_ucUnkB8 & 0x10) != 0) {
        TBOOL bUnk = (m_oUnk1A0.m_pParticle != TNULL) ? TTRUE : TFALSE;
        if (bUnk == 0) {
            if (lbl_80195BC8 == TNULL) {
                AParticleSystemGeneric *pEffect = AParticleManager::ms_pSingleton->StartEffect(
                    lbl_80196F40, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pEffect == TNULL) {
                    m_iUnk234 = 0;
                    return;
                }
                lbl_80195BC8 = pEffect->GetEmitter(lbl_80196F40);
            }
            lbl_80195BCC++;
            AParticle *pParticle = lbl_80195BC8->EmitOne();
            if (pParticle != TNULL) {
                pParticle->m_fUnk5C = m_fUnk220;
                m_oUnk1A0.SetParticle(pParticle);
            }
        }
        UpdateSpherePosition(0.0f);
    }
}

void APickupSphere::Deactivate()
{
    if (m_iUnk234 == 0)
        return;

    m_iUnk234 = 0;
    APickup2::Deactivate();
    m_aUnk180[0]->SetVisible(0);
    m_aUnk180[0]->SetPosition(m_vUnk140);
    if (RefDiffers(0, &m_aUnk180[1])) {
        m_aUnk180[1]->SetVisible(0);
        m_aUnk180[1]->SetPosition(m_vUnk140);
    }
    AGroundParticle *pObj = &m_oUnk1A0;
    TBOOL bUnk = (pObj->m_pParticle != TNULL) ? TTRUE : TFALSE;
    if (bUnk != 0)
        pObj->ReleaseParticle();

    if (lbl_80195BC8 != TNULL && (m_ucUnkB8 & 0x10) != 0 && m_iUnk158 == 0) {
        lbl_80195BCC--;
        if (lbl_80195BCC == 0) {
            lbl_80195BC8->m_pUnkC->m_pUnk0->Kill();
            lbl_80195BC8 = TNULL;
        }
    }
}

void APickupSphere::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iUnk158 != 0)
        return;

    if ((m_ucUnkB8 & 0x10) == 0 && m_iUnk130 != 2 && m_iUnk130 != 4)
        return;

    TVector4 vOld = GetTranslation();
    APickup2::Tick(a_fDeltaTime);
    if (m_iUnk130 == 4)
        return;

    TVector4 vNow = GetTranslation();
    m_vUnk210 += vNow - vOld;
    m_oUnk188.Update(a_fDeltaTime);

    TVector4 vPos = m_vUnk210;
    vPos.y += m_oUnk188.GetValue();
    APickup2::SetPosition(vPos);
    UpdateSpherePosition(a_fDeltaTime);

    TMatrix44 mTransform = GetTransform();
    TMatrix44 *pTransform = &mTransform;
    pTransform->RotateX2(m_fUnk224 * a_fDeltaTime);
    pTransform->RotateY2(m_fUnk228 * a_fDeltaTime);
    SetMatrix(*pTransform);
    m_aUnk180[0]->AddTurn(m_fUnk22C * a_fDeltaTime);
    if (RefDiffers(0, &m_aUnk180[1]))
        m_aUnk180[1]->AddTurn(m_fUnk230 * a_fDeltaTime);
}

void APickupSphere::UpdateSpherePosition(TFLOAT a_fUnk)
{
    TVector4 vPos = m_vTranslation;
    AGroundParticle *pObj = &m_oUnk1A0;
    TBOOL bUnk = (pObj->m_pParticle != TNULL) ? TTRUE : TFALSE;
    if (bUnk)
        pObj->UpdateAt(vPos, a_fUnk);
    m_aUnk180[0]->SetPosition(vPos);
    if (RefDiffers(0, &m_aUnk180[1]))
        m_aUnk180[1]->SetPosition(vPos);
}

void APickupSphere::SetPosition(const TVector4 &a_rcPosition)
{
    m_vUnk210 = a_rcPosition;
    m_vUnk210.y -= m_fUnk110;
    TVector4 vPos = m_vUnk210;
    vPos.y += m_oUnk188.m_fUnk8;
    APickup2::SetPosition(vPos);
    UpdateSpherePosition(0.0f);
}

void APickupSphere::PostCreate()
{
    m_vUnk140 = m_vUnk210;
    m_vUnk140.y += m_fUnk110;
}

void APickupSphere::OnCollected()
{
    APickup2::OnCollected();
}

void APickupSphere::OnVisibilityChanged(TBOOL a_bOn)
{
    if (IsVisible() == 0 || m_iUnk234 == 0)
        return;

    ANTWorldEntity::OnVisibilityChanged(a_bOn);
    if (a_bOn != 0) {
        AGroundParticle *pObj = &m_oUnk1A0;
        TBOOL bUnk = (pObj->m_pParticle != TNULL) ? TTRUE : TFALSE;
        if (bUnk == 0) {
            if (lbl_80195BC8 == TNULL) {
                AParticleSystemGeneric *pEffect = AParticleManager::ms_pSingleton->StartEffect(
                    lbl_80196F40, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pEffect == TNULL)
                    return;
                lbl_80195BC8 = pEffect->GetEmitter(lbl_80196F40);
            }
            lbl_80195BCC++;
            AParticle *pParticle = lbl_80195BC8->EmitOne();
            if (pParticle != TNULL) {
                pParticle->m_fUnk5C = m_fUnk220;
                pObj->SetParticle(pParticle);
            }
        }
        UpdateSpherePosition(0.0f);
        return;
    }

    if (lbl_80195BC8 != TNULL) {
        AGroundParticle *pObj = &m_oUnk1A0;
        TBOOL bUnk2 = (pObj->m_pParticle != TNULL) ? TTRUE : TFALSE;
        if (bUnk2 != 0)
            pObj->ReleaseParticle();
        lbl_80195BCC--;
        if (lbl_80195BCC == 0) {
            lbl_80195BC8->m_pUnkC->m_pUnk0->Kill();
            lbl_80195BC8 = TNULL;
        }
    }
}

void APickupSphere::SetPickupFrozen(TINT a_iUnk)
{
    APickup2::SetPickupFrozen(a_iUnk);
    TINT iState = m_iUnk130;
    TBOOL bValid = (iState == 4 || iState == 1) ? TFALSE : TTRUE;
    if (bValid == 0)
        return;

    if (a_iUnk != 0) {
        if ((m_ucUnkB8 & 0x10) != 0 && lbl_80195BC8 != TNULL) {
            AGroundParticle *pObj = &m_oUnk1A0;
            TBOOL bUnk = (pObj->m_pParticle != 0) ? TTRUE : TFALSE;
            if (bUnk != 0) {
                pObj->ReleaseParticle();
                lbl_80195BCC--;
                if (lbl_80195BCC == 0) {
                    lbl_80195BC8->m_pUnkC->m_pUnk0->Kill();
                    lbl_80195BC8 = TNULL;
                }
            }
        }
        for (TINT i = 0; i < 2; i++) {
            if (RefDiffers(0, &m_aUnk180[i]))
                m_aUnk180[i]->SetVisible(0);
        }
        return;
    }

    if ((m_ucUnkB8 & 0x10) != 0) {
        AGroundParticle *pObj = &m_oUnk1A0;
        TBOOL bUnk2 = (pObj->m_pParticle != 0) ? TTRUE : TFALSE;
        if (bUnk2 == 0) {
            if (lbl_80195BC8 == TNULL) {
                AParticleSystemGeneric *pEffect = AParticleManager::ms_pSingleton->StartEffect(
                    lbl_80196F40, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pEffect == TNULL)
                    return;
                lbl_80195BC8 = pEffect->GetEmitter(lbl_80196F40);
            }
            lbl_80195BCC++;
            AParticle *pParticle = lbl_80195BC8->EmitOne();
            if (pParticle != TNULL) {
                pParticle->m_fUnk5C = m_fUnk220;
                pObj->SetParticle(pParticle);
            }
        }
        UpdateSpherePosition(0.0f);
    }
    for (TINT i = 0; i < 2; i++) {
        if (RefDiffers(0, &m_aUnk180[i]))
            m_aUnk180[i]->SetVisible(1);
    }
}

void APickupSphere::PreRenderUpdate()
{
    ANTWorldEntityStaticMesh::PreRenderUpdate();
    if ((m_ucUnkB8 & 0x10) != 0) {
        for (TINT i = 0; i < 2; i++) {
            if (RefDiffers(0, &m_aUnk180[i]))
                m_aUnk180[i]->UpdateBillboard();
        }
    }
}

void APickupSphere::SetFade(TFLOAT a_fUnk)
{
    m_oUnkD0.m_fUnk28 = a_fUnk;
    for (TINT i = 0; i < 2; i++) {
        if (RefDiffers(0, &m_aUnk180[i]))
            m_aUnk180[i]->SetOpacity(a_fUnk);
    }
    m_oUnk1A0.SetAlpha(a_fUnk);
}

void APickupSphere::SetRippleFade(TFLOAT a_fUnk)
{
    m_oUnk1A0.SetAlpha(a_fUnk);
}

void APickupSphere::SetMeshFade(TFLOAT a_fUnk)
{
    m_oUnkD0.m_fUnk28 = a_fUnk;
}
