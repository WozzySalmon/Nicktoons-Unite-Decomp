#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/APickupUnlimitedPower.h"
#include "game/APickupPower.h"
#include "game/APickupHealth.h"
#include "game/APickupNickToken.h"
#include "game/APickupNickTokenSilver.h"
#include "game/APickupNickTokenGold.h"
#include "game/APickupSubquestToken.h"
#include "game/ARewardPickups.h"
#include "game/ANTEntityManager.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

extern TPString8 g_str801971D0 __asm__("g_strPowerupunlimitedorbits");
extern TPString8 g_str8019716C __asm__("g_strPickupUnlimitedPower");
extern TPString8 g_str80197170 __asm__("g_strPickupUnlimitedPowerDown");
extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

void ClearTargets(T2GenericSList *a_pList) __asm__("ClearTargets__12ATriggerUtil");

// The pickup entity of kind a_iIndex. The caller passes a second, unused
// argument (0 in r4).
static ANTWorldEntity *CreateRewardPickup(TINT a_iIndex, TINT)
{
    switch (a_iIndex) {
    case 0: return ANTEntityManager::ms_pSingleton->CreateEntity(&APickupPower::ms_oClass);
    case 1: return ANTEntityManager::ms_pSingleton->CreateEntity(&APickupHealth::ms_oClass);
    case 2: return ANTEntityManager::ms_pSingleton->CreateEntity(&APickupNickToken::ms_oClass);
    case 3: return ANTEntityManager::ms_pSingleton->CreateEntity(&APickupNickTokenSilver::ms_oClass);
    case 4: return ANTEntityManager::ms_pSingleton->CreateEntity(&APickupNickTokenGold::ms_oClass);
    case 5: return ANTEntityManager::ms_pSingleton->CreateEntity(&APickupSubquestToken::ms_oClass);
    default: return TNULL;
    }
}

ARewardPickups::ARewardPickups()
{
    m_apPickups = TNULL;
    m_iCount = 0;
}

ARewardPickups::~ARewardPickups()
{
}

void ARewardPickups::CreatePickups()
{
    m_iCount = 0;
    for (TINT i = 0; i < 9; i++)
        m_iCount += g_aiPickupPoolSizes[i];
    m_apPickups = (ANTWorldEntity **)TMalloc(m_iCount * 4);
    TINT iIndex = 0;
    for (TINT i = 0; i < 9; i++) {
        for (TINT j = 0; j < g_aiPickupPoolSizes[i]; j++) {
            m_apPickups[iIndex] = CreateRewardPickup(i, 0);
            if (m_apPickups[iIndex] != TNULL) {
                ((APickup2 *)m_apPickups[iIndex])->Deactivate();
                m_apPickups[iIndex]->SetInHash(TFALSE);
                m_apPickups[iIndex]->SetVisible(0);
            }
            iIndex++;
        }
    }
}

void ARewardPickups::DestroyPickups()
{
    if (this->m_apPickups != TNULL)
        TFree(this->m_apPickups);
    this->m_apPickups = TNULL;
}

ANTWorldEntity *ARewardPickups::TakePickup(TINT a_iIndex)
{
    if (a_iIndex == 10)
        return TNULL;
    TINT iStart = 0;
    for (TINT i = 0; a_iIndex > i; i++)
        iStart += g_aiPickupPoolSizes[i];
    TINT iEnd = iStart + g_aiPickupPoolSizes[a_iIndex];
    for (TINT i = iStart; i < iEnd; i++) {
        if (m_apPickups[i] != TNULL && ((APickup2 *)m_apPickups[i])->m_iPickupState == 1) {
            m_apPickups[i]->SetInHash(TTRUE);
            ((APickup2 *)m_apPickups[i])->SetVisible(1);
            ((APickup2 *)m_apPickups[i])->Activate();
            ClearTargets(&static_cast<AWorldPropStatic *>(m_apPickups[i])->m_oList);
            return m_apPickups[i];
        }
    }
    return TNULL;
}

TDEFINE_CLASS(APickupUnlimitedPower, APickupMega, 0x10000, 16);

APickupUnlimitedPower::APickupUnlimitedPower()
    : APickupMega(0x7F, TString8("powerupmega"), TString8("powerupmegaglow"),
                  TVector4(0.965f, 0.369f, 1.0f, 1.0f), &g_str801971D0,
                  TString8("powerupmegarays"), 1.5f, 0.2f, 0.01f)
{
    m_apEffects[0] = TNULL;
    m_apEffects[1] = TNULL;
    for (TINT i = 0; i < 3; i++) {
        TString8 strName;
        strName.Format("dummyp0%d", i + 1);
        m_aiBones[i] = m_pAnimatable->GetModelRef()->GetBone(strName.m_pBuffer);
        m_aHelpers[i].Create(TString8("powerupsmallrays"), TString8("powerupsmallrays"),
                                  g_fTwoPi * 0.1f, g_fTwoPi * -0.12f);
    }
    m_uiCue = 8;
}

void APickupUnlimitedPower::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iFrozen == 0 && ((m_ucEntityBits & 0x10) != 0 || m_iPickupState == 2 || m_iPickupState == 4)) {
        APickupMega::Tick(a_fDeltaTime);
        for (TINT i = 0; i < 3; i++) {
            TMatrix44 oMatrix;
            m_pAnimatable->GetModelRef()->GetBoneMatrix(m_aiBones[i], oMatrix);
            TMatrix44 oMatrixCopy = oMatrix;
            m_aHelpers[i].Update(oMatrixCopy, a_fDeltaTime);
        }
        if (m_apEffects[0] != TNULL)
            m_apEffects[0]->m_vPosition = m_vTranslation;
        if (m_apEffects[1] != TNULL)
            m_apEffects[1]->m_vPosition = m_vTranslation;
    }
}

void APickupUnlimitedPower::OnCollected()
{
    APickupMega::OnCollected();
}

void APickupUnlimitedPower::SetPosition(const TVector4 &a_rcPosition)
{
    APickupMega::SetPosition(a_rcPosition);
    for (TINT i = 0; i < 3; i++) {
        TMatrix44 oMatrix;
        m_pAnimatable->GetModelRef()->GetBoneMatrix(m_aiBones[i], oMatrix);
        TMatrix44 oMatrixCopy = oMatrix;
        m_aHelpers[i].PlaceModels(oMatrixCopy);
    }
    if (m_apEffects[0] != TNULL)
        m_apEffects[0]->m_vPosition = m_vTranslation;
    if (m_apEffects[1] != TNULL)
        m_apEffects[1]->m_vPosition = m_vTranslation;
}

void APickupUnlimitedPower::PreRenderUpdate()
{
    APickupMega::PreRenderUpdate();
    if (m_ucEntityBits & 0x10) {
        for (TINT i = 0; i < 3; i++)
            m_aHelpers[i].UpdateBillboards();
    }
}

void APickupUnlimitedPower::OnVisibilityChanged(TBOOL a_bOn)
{
    if (IsVisible() != 0) {
        APickupMega::OnVisibilityChanged(a_bOn);
        if (a_bOn) {
            for (TINT i = 0; i < 2; i++) {
                TPString8 aNames[2] = { g_str8019716C, g_str80197170 };
                m_apEffects[i] = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
                    aNames[i], m_vTranslation, i == 0 ? TVector4::VEC_NEGY : TVector4::VEC_POSY, 1);
            }
        } else {
            for (TINT i = 0; i < 2; i++) {
                if (m_apEffects[i] != TNULL) {
                    m_apEffects[i]->StopEmitting(0, 1);
                    m_apEffects[i] = TNULL;
                }
            }
        }
    }
}

void APickupUnlimitedPower::SetPickupFrozen(TINT a_iUnk)
{
    APickupMega::SetPickupFrozen(a_iUnk);
    TBOOL bActive = TFALSE;
    if (m_iPickupState != 4 && m_iPickupState != 1)
        bActive = TTRUE;
    if (bActive) {
        for (TINT i = 0; i < 3; i++)
            m_aHelpers[i].SetVisible(a_iUnk ^ 1);
        if (a_iUnk != 0) {
            if (m_ucEntityBits & 0x10) {
                for (TINT i = 0; i < 2; i++) {
                    if (m_apEffects[i] != TNULL) {
                        m_apEffects[i]->StopEmitting(0, 1);
                        m_apEffects[i] = TNULL;
                    }
                }
            }
        } else if (m_ucEntityBits & 0x10) {
            for (TINT i = 0; i < 2; i++) {
                if (m_apEffects[i] == TNULL) {
                    TPString8 aNames[2] = { g_str8019716C, g_str80197170 };
                    m_apEffects[i] = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
                        aNames[i], m_vTranslation, i == 0 ? TVector4::VEC_NEGY : TVector4::VEC_POSY, 1);
                }
            }
        }
    }
}

void APickupUnlimitedPower::Activate()
{
    APickupMega::Activate();
    for (TINT i = 0; i < 3; i++)
        m_aHelpers[i].SetVisible(1);
    if (m_ucEntityBits & 0x10) {
        for (TINT i = 0; i < 2; i++) {
            TPString8 aNames[2] = { g_str8019716C, g_str80197170 };
            m_apEffects[i] = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
                aNames[i], m_vTranslation, i == 0 ? TVector4::VEC_NEGY : TVector4::VEC_POSY, 1);
        }
    }
}

void APickupUnlimitedPower::Deactivate()
{
    APickupMega::Deactivate();
    for (TINT i = 0; i < 3; i++)
        m_aHelpers[i].SetVisible(0);
    if (m_iFrozen == 0) {
        for (TINT i = 0; i < 2; i++) {
            AParticleSystemGeneric *pEffect = m_apEffects[i];
            if (pEffect != TNULL) {
                pEffect->StopEmitting(0, 1);
                m_apEffects[i] = TNULL;
            }
        }
    }
}
