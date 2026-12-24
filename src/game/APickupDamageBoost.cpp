// Unit 0x7F142FB4-0x7F143A68 (game/Unk7F142FB4.cpp): APickupDamageBoost.

#include <new>
#include "toshi/TTextureFactory.h" // its inline HAL names and TRenderName's "[ERROR] ..." string
#include "toshi/TString8.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/APickupDamageBoost.h"

TDEFINE_CLASS(APickupDamageBoost, APickupSmall, 0x10000, 16);

extern TPString8 g_strPickupDamage __asm__("g_strPickupDamage");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

APickupDamageBoost::APickupDamageBoost()
    : APickupSmall(0x81, TString8("damageboost"), TString8("damageboostrays"),
                   TString8("damageboostrays"), TVector4(0.996f, 0.367f, 0.039f, 0.0f),
                   1.0f, 0.15f, 0.02f)
{
    m_mSpin = TMatrix44::IDENTITY;
    m_pEffect = TNULL;

    for (TINT i = 0; i <= 2; i++) {
        TString8 oName("damageboostrays");
        TString8 oName2("damageboostrays");
        m_aEffects[i].Create(
            oName, oName2, lbl_801984D0 * 0.1f, lbl_801984D0 * -0.12f,
            (TFLOAT)i * (1.0f / 3.0f));
    }

    m_uiCue = 9;
}

void APickupDamageBoost::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iUnk158 != 0)
        return;
    if (!(m_ucEntityBits & 0x10) && m_iPickupState != 2 && m_iPickupState != 4)
        return;

    APickupSmall::Tick(a_fDeltaTime);
    m_mSpin.RotateY2(a_fDeltaTime * 3.0f);
    m_mSpin.GetTranslation() = m_vTranslation;
    for (TINT i = 0; i <= 2; i++) {
        TMatrix44 oMatrix = m_mSpin;
        m_aEffects[i].Update(oMatrix, a_fDeltaTime);
    }
    if (m_pEffect)
        m_pEffect->m_vPosition = m_vTranslation;
}

void APickupDamageBoost::OnCollected()
{
    APickupSphere::OnCollected();
}

void APickupDamageBoost::Activate()
{
    APickupSphere::Activate();
    for (TINT i = 0; i < 3; i++)
        m_aEffects[i].SetVisible(1);
    if (m_ucEntityBits & 0x10) {
        m_pEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
            g_strPickupDamage, m_vTranslation, TVector4::VEC_NEGY, 1);
    }
}

void APickupDamageBoost::Deactivate()
{
    APickupSphere::Deactivate();
    TINT i;
    for (i = 0; i < 3; i++)
        m_aEffects[i].SetVisible(0);
    if (m_pEffect) {
        m_pEffect->StopEmitting(0, 1);
        m_pEffect = TNULL;
    }
}

void APickupDamageBoost::SetPosition(const TVector4 &a_rcPosition)
{
    APickupSphere::SetPosition(a_rcPosition);
    m_mSpin.GetTranslation() = m_vTranslation;
    for (TINT i = 0; i <= 2; i++) {
        TMatrix44 oMatrix = m_mSpin;
        m_aEffects[i].PlaceModels(oMatrix);
    }
    if (m_pEffect)
        m_pEffect->m_vPosition = m_vTranslation;
}

void APickupDamageBoost::PreRenderUpdate()
{
    APickupSphere::PreRenderUpdate();
    if (m_ucEntityBits & 0x10) {
        for (TINT i = 0; i < 3; i++)
            m_aEffects[i].UpdateBillboards();
    }
}

void APickupDamageBoost::OnVisibilityChanged(TBOOL a_bOn)
{
    if (IsVisible()) {
        APickupSphere::OnVisibilityChanged(a_bOn);
        if (a_bOn) {
            m_pEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
                g_strPickupDamage, m_vTranslation, TVector4::VEC_NEGY, 1);
        } else if (m_pEffect) {
            m_pEffect->StopEmitting(0, 1);
            m_pEffect = TNULL;
        }
    }
}

void APickupDamageBoost::SetPickupFrozen(TINT a_iUnk)
{
    APickupSphere::SetPickupFrozen(a_iUnk);
    TBOOL bUnk = (m_iPickupState != 4 && m_iPickupState != 1);
    if (bUnk) {
        for (TINT i = 0; i < 3; i++)
            m_aEffects[i].SetVisible(a_iUnk ^ 1);
        if (a_iUnk != 0) {
            if (m_ucEntityBits & 0x10) {
                for (TINT i = 0; i < 3; i++)
                    m_aEffects[i].SetVisible(0);
                if (m_pEffect) {
                    m_pEffect->StopEmitting(0, 1);
                    m_pEffect = TNULL;
                }
            }
        } else if (m_ucEntityBits & 0x10) {
            for (TINT i = 0; i < 3; i++)
                m_aEffects[i].SetVisible(1);
            if (!m_pEffect) {
                m_pEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
                    g_strPickupDamage, m_vTranslation, TVector4::VEC_NEGY, 1);
            }
        }
    }
}

inline TINT APickupDamageBoost::GetAmount()
{
    return -1;
}
