// Unit 0x7F147AEC-0x7F1483B4: APickupSolid (include/game/APickupSolid.h).
// A solid pickup that counts down a short-lived ribbon-particle effect on its
// owner; its slot-11 update starts and stops the effect.

#include <new>
// Nothing here uses them, but the original's .rodata has these strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/APickupSolid.h"
#include "game/ACollisionManager2.h"
#include "game/AInterpRibbonParticles.h"


#include "game/AParticleManager.h"
#include "game/AGameplayData.h"
#include "game/AShadowManager.h"

// Left out by the original linker: only their strings are in the file's
// .rodata, before its floats.
static TSTRIPPED const TCHAR *APickupSolid_StrippedString1() { return "ribbon_particles"; }
static TSTRIPPED const TCHAR *APickupSolid_StrippedString2() { return "interp_ribbon_particles"; }

TDEFINE_CLASS(APickupSolid, APickup2, 0x10000, 16);

APickupSolid::APickupSolid(TINT a_iMessage, const TString8 &a_rName, TFLOAT a_fHeightOffset)
    : APickup2(a_iMessage, a_rName, 0, a_fHeightOffset)
    , m_pRibbon(TNULL)
    , m_iBlinking(0)
    , m_iBlinkVisible(1)
    , m_fBlinkTime(3.0f)
    , m_fBlinkTimeLeft(0.0f)
    , m_fBlinkDelay(0.0f)
    , m_iBlinksLeft(5)
{
    AShadowManager::ms_pSingleton->AddShadow(this, 0.5f);
}

void APickupSolid::Activate()
{
    m_pRibbon = TNULL;
    m_iBlinking = 0;
    m_iBlinkVisible = 1;
    m_fBlinkTime = 3.0f;
    m_fBlinkTimeLeft = 0.0f;
    m_fBlinkDelay = 0.0f;
    m_iBlinksLeft = 5;
    if (m_oStaticMesh.HasModelInstance())
        m_oStaticMesh.m_fOpacity = 1.0f;
    APickup2::Activate();
}

void APickupSolid::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iFrozen != 0)
        return;

    ANTWorldEntity::Tick(a_fDeltaTime);
    if ((m_ucEntityBits & 0x10) != 0 || m_iPickupState == 2) {
        TMatrix44 oTransform = GetTransform();
        oTransform.RotateY2(a_fDeltaTime);
        SetMatrix(oTransform);
        APickup2::Tick(a_fDeltaTime);
    }
    if (m_iBlinking == 1) {
        m_fBlinkTimeLeft -= a_fDeltaTime;
        if (m_fBlinkTimeLeft <= 0.0f) {
            switch (m_iPickupState) {
            case 0:
                m_iPickupState = 3;
                break;
            case 3:
                UpdateBlink(a_fDeltaTime);
                break;
            }
        }
    }
    UpdateTrail();
}

void APickupSolid::Throw(ANTWorldEntity *a_pThrower, const TVector4 &a_rOffset)
{
    APickup2::Throw(a_pThrower, a_rOffset);
    CreateTrail();
}

void APickupSolid::OnCollected()
{
    APickup2::OnCollected();
    DestroyTrail();
}

void APickupSolid::EndTrail()
{
    DestroyTrail();
}

void APickupSolid::StartBlink()
{
    APickupTuning *pUnk2C = AGameplayData::ms_pSingleton->m_pPickups;
    TINT iUnk184 = 1;
    m_iBlinking = iUnk184;
    TFLOAT fUnk08 = pUnk2C->m_fBlinkTime;
    m_fBlinkTime = fUnk08;
    m_fBlinkTimeLeft = fUnk08;
    m_iBlinksLeft = pUnk2C->m_iNumBlinks;
    m_fBlinkDelay = 0.1f;
}

void APickupSolid::UpdateBlink(TFLOAT a_fDeltaTime)
{
    if (m_iBlinksLeft > 0) {
        m_fBlinkDelay -= a_fDeltaTime;
        if (m_iBlinkVisible != 0) {
            if (m_oStaticMesh.HasModelInstance())
                m_oStaticMesh.m_fOpacity = 1.0f;
            if (m_fBlinkDelay <= 0.0f) {
                m_iBlinkVisible = 0;
                m_fBlinkDelay = 0.1f;
            }
        } else {
            if (m_oStaticMesh.HasModelInstance())
                m_oStaticMesh.m_fOpacity = 0.1f;
            if (m_fBlinkDelay <= 0.0f) {
                m_iBlinkVisible = 1;
                m_fBlinkDelay = 0.1f;
                m_iBlinksLeft--;
            }
        }
    } else {
        SetVisible(0);
        SetInHash(TFALSE);
        Deactivate();
    }
}

void APickupSolid::UpdateTrail()
{
    if (m_pRibbon == TNULL)
        return;

    TFLOAT fScale = m_vVelocity.Magnitude() * 0.1f;
    m_pRibbon->SetAlphaScale(TMath::Min(fScale, 1.0f));

    TVector4 vPos = GetCentre();
    m_pRibbon->m_vEmitPosition = vPos;
    TMatrix44 oTransform = GetTransform();
    m_pRibbon->m_vDirection = oTransform.AsBasisVector4(BASISVECTOR_RIGHT);
}

void APickupSolid::CreateTrail()
{
    AInterpRibbonParticles *pEffect = (AInterpRibbonParticles *)AParticleManager::ms_pSingleton->TakeEffect("interp_ribbon_particles", TFALSE);
    if (pEffect == TNULL)
        return;

    pEffect->SetMaterial(AParticleManager::ms_pSingleton->FindMaterial("ghost_guard_batton"));
    pEffect->SetCount(0x64);
    pEffect->SetFlag(1, TTRUE);
    AGameplayData *pSingleton = AGameplayData::ms_pSingleton;
    pEffect->m_fAgeRate = 1.0f / pSingleton->m_pEffects->m_fPickupRibbonTime;
    UpdateRadius();
    TFLOAT fRadius = m_fEntityRadius * 1.6f;
        pEffect->m_fWidth = fRadius * 0.5f;
    pEffect->SetInterval(1.0f / 60.0f);
    pEffect->m_usTailFadePoints = 7;
    pEffect->m_usHeadFadePoints = 5;
    pEffect->m_uiColour = 0xF4E92BFF;
    m_pRibbon = pEffect;
    UpdateTrail();
}

void APickupSolid::DestroyTrail()
{
    if (m_pRibbon != TNULL) {
        m_pRibbon->Finish();
        m_pRibbon = TNULL;
    }
}
