#include <new>
#include "toshi/TRenderName.h"
#include "game/APickupUnlimitedPower.h"
#include "game/APickupPower.h"
#include "game/APickupHealth.h"
#include "game/APickupNickToken.h"
#include "game/APickupNickTokenSilver.h"
#include "game/APickupNickTokenGold.h"
#include "game/APickupSubquestToken.h"
#include "game/TUnk7F14A874.h"
#include "game/ANTEntityManager.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

extern TPString8 g_str801971D0 __asm__("lbl_801971D0");
extern TPString8 g_str8019716C __asm__("lbl_8019716C");
extern TPString8 g_str80197170 __asm__("lbl_80197170");
extern const TFLOAT g_fTwoPi __asm__("lbl_801984D0");

void Unk7F13F060(T2GenericSList *a_pList) __asm__("Unk7F13F060__12TUnk7F13ED24");

static ANTWorldEntity *Unk7F14A7A4(TINT a_iIndex)
{
    switch (a_iIndex) {
    case 0: return ANTEntityManager::ms_pSingleton->Unk7F080774(&APickupPower::ms_oClass);
    case 1: return ANTEntityManager::ms_pSingleton->Unk7F080774(&APickupHealth::ms_oClass);
    case 2: return ANTEntityManager::ms_pSingleton->Unk7F080774(&APickupNickToken::ms_oClass);
    case 3: return ANTEntityManager::ms_pSingleton->Unk7F080774(&APickupNickTokenSilver::ms_oClass);
    case 4: return ANTEntityManager::ms_pSingleton->Unk7F080774(&APickupNickTokenGold::ms_oClass);
    case 5: return ANTEntityManager::ms_pSingleton->Unk7F080774(&APickupSubquestToken::ms_oClass);
    default: return TNULL;
    }
}

TUnk7F14A874::TUnk7F14A874()
{
    TUnk7F14A874 *p = this;
    ms_pSingleton = p;
    p->m_apPickups = TNULL;
    p->m_iCount = 0;
}

void TUnk7F14A874::Unk7F14A88C(TINT a_iUnk)
{
    TUnk7F14A874::ms_pSingleton = TNULL;
    if (a_iUnk & 1)
        TFree(this);
}

void TUnk7F14A874::Unk7F14A8BC()
{
    this->m_iCount = 0;
    for (TINT i = 0; i < 9; i++)
        this->m_iCount += lbl_8007FB74[i];
    this->m_apPickups = (ANTWorldEntity **)TMalloc(this->m_iCount * 4);
    ANTWorldEntity **ppCur = this->m_apPickups;
    TINT i, j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < lbl_8007FB74[i]; j++) {
            ANTWorldEntity *pPickup = Unk7F14A7A4(i);
            *ppCur = pPickup;
            ppCur++;
            if (pPickup != TNULL) {
                ((APickup2 *)pPickup)->Unk7F1423E4();
                pPickup->Unk7F0823C4(TFALSE);
                ((APickup2 *)pPickup)->Unk7F08461C(0);
            }
        }
    }
}

void TUnk7F14A874::Unk7F14A9E8()
{
    if (this->m_apPickups != TNULL)
        TFree(this->m_apPickups);
    this->m_apPickups = TNULL;
}

ANTWorldEntity *TUnk7F14A874::Unk7F14AA28(TINT a_iIndex)
{
    if (a_iIndex == 10)
        return TNULL;
    TINT iStart = 0;
    for (TINT i = 0; i < a_iIndex; i++)
        iStart += lbl_8007FB74[i];
    TINT iEnd = iStart + lbl_8007FB74[a_iIndex];
    for (TINT i = iStart; i < iEnd; i++) {
        ANTWorldEntity *pPickup = this->m_apPickups[i];
        if (pPickup != TNULL && ((APickup2 *)pPickup)->m_iUnk130 == 1) {
            pPickup->Unk7F0823C4(TTRUE);
            ((APickup2 *)pPickup)->Unk7F08461C(1);
            ((APickup2 *)pPickup)->Unk7F142384();
            Unk7F13F060(&static_cast<AWorldPropStatic *>(pPickup)->m_oList);
            return pPickup;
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
    m_apEffects[1] = TNULL;
    m_apEffects[0] = TNULL;
    for (TINT i = 0; i < 3; i++) {
        TString8 strName;
        strName.Format("dummyp0%d", i + 1);
        TRef<AModelInstance> oModel(m_pUnk240->GetModelRef());
        m_aiBones[i] = oModel->Unk7F05C1C0(TString8(strName));
        TString8 strRays1("powerupsmallrays");
        TString8 strRays2("powerupsmallrays");
        m_aHelpers[i].Unk7F1496F0(strRays1, strRays2, g_fTwoPi * 0.1f, g_fTwoPi * -0.12f);
    }
    m_uiUnk15C = 8;
}

void APickupUnlimitedPower::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk158 == 0 && ((m_ucUnkB8 & 0x10) != 0 || m_iUnk130 == 2 || m_iUnk130 == 4)) {
        APickupMega::Unk7F082B5C(a_fDeltaTime);
        for (TINT i = 0; i < 3; i++) {
            TMatrix44 oMatrix;
            {
                TRef<AModelInstance> oModel(m_pUnk240->GetModelRef());
                oModel->Unk7F05C25C(m_aiBones[i], oMatrix);
            }
            TMatrix44 oMatrixCopy = oMatrix;
            m_aHelpers[i].Unk7F149954(oMatrixCopy, a_fDeltaTime);
        }
        for (TINT i = 0; i < 2; i++) {
            AParticleSystemGeneric *pEffect = m_apEffects[i];
            if (pEffect != TNULL) {
                pEffect->m_vPosition = m_vTranslation;
            }
        }
    }
}

void APickupUnlimitedPower::Unk7F084118(const TVector4 &a_rcPosition)
{
    APickupMega::Unk7F084118(a_rcPosition);
    for (TINT i = 0; i < 3; i++) {
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(m_pUnk240->GetModelRef());
            oModel->Unk7F05C25C(m_aiBones[i], oMatrix);
        }
        TMatrix44 oMatrixCopy = oMatrix;
        m_aHelpers[i].Unk7F149A38(oMatrixCopy);
    }
    for (TINT i = 0; i < 2; i++) {
        AParticleSystemGeneric *pEffect = m_apEffects[i];
        if (pEffect != TNULL) {
            pEffect->m_vPosition = m_vTranslation;
        }
    }
}

void APickupUnlimitedPower::Unk7F082814(TBOOL a_bOn)
{
    if (Unk7F084614() != 0) {
        APickupMega::Unk7F082814(a_bOn);
        if (a_bOn) {
            TPString8 aNames[2] = { g_str8019716C, g_str80197170 };
            for (TINT i = 0; i < 2; i++) {
                const TVector4 *pDirection = &TVector4::VEC_NEGY;
                if (i != 0)
                    pDirection = &TVector4::VEC_POSY;
                void *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(aNames[i], m_vTranslation, *pDirection, 1);
                m_apEffects[i] = (AParticleSystemGeneric *)pEffect;
            }
        } else {
            for (TINT i = 0; i < 2; i++) {
                AParticleSystemGeneric *pEffect = m_apEffects[i];
                if (pEffect != TNULL) {
                    pEffect->Unk7F22CF48(0, 1);
                    m_apEffects[i] = TNULL;
                }
            }
        }
    }
}

void APickupUnlimitedPower::Unk7F083C50()
{
    APickupMega::Unk7F083C50();
    if (m_ucUnkB8 & 0x10) {
        for (TINT i = 0; i < 3; i++)
            m_aHelpers[i].Unk7F149A98();
    }
}

void APickupUnlimitedPower::Unk7F1428AC()
{
    APickupMega::Unk7F1428AC();
}

void APickupUnlimitedPower::Unk7F142384()
{
    APickupMega::Unk7F142384();
    for (TINT i = 0; i < 3; i++)
        m_aHelpers[i].Unk7F1498F4(1);
    if (m_ucUnkB8 & 0x10) {
        for (TINT i = 0; i < 2; i++) {
            TPString8 aNames[2] = { g_str8019716C, g_str80197170 };
            const TVector4 *pDirection = &TVector4::VEC_NEGY;
                if (i != 0)
                    pDirection = &TVector4::VEC_POSY;
            void *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(aNames[i], m_vTranslation, *pDirection, 1);
            m_apEffects[i] = (AParticleSystemGeneric *)pEffect;
        }
    }
}

void APickupUnlimitedPower::Unk7F1423E4()
{
    APickupMega::Unk7F1423E4();
    for (TINT i = 0; i < 3; i++)
        m_aHelpers[i].Unk7F1498F4(0);
    if (m_iUnk158 == 0) {
        for (TINT i = 0; i < 2; i++) {
            AParticleSystemGeneric *pEffect = m_apEffects[i];
            if (pEffect != TNULL) {
                pEffect->Unk7F22CF48(0, 1);
                m_apEffects[i] = TNULL;
            }
        }
    }
}

void APickupUnlimitedPower::Unk7F142E48(TINT a_iUnk)
{
    APickupMega::Unk7F142E48(a_iUnk);
    TBOOL a_bOn = a_iUnk;
    if (m_iUnk130 != 4 && m_iUnk130 != 1) {
        TBOOL bOff = a_bOn ^ 1;
        for (TINT i = 0; i < 3; i++)
            m_aHelpers[i].Unk7F1498F4(bOff);
        if (a_bOn == 0) {
            if (m_ucUnkB8 & 0x10) {
                TPString8 aNames[2] = { g_str8019716C, g_str80197170 };
                for (TINT i = 0; i < 2; i++) {
                    const TVector4 *pDirection = &TVector4::VEC_NEGY;
                if (i != 0)
                    pDirection = &TVector4::VEC_POSY;
                    void *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(aNames[i], m_vTranslation, *pDirection, 1);
                    m_apEffects[i] = (AParticleSystemGeneric *)pEffect;
                }
            }
        } else if (m_ucUnkB8 & 0x10) {
            for (TINT i = 0; i < 2; i++) {
                AParticleSystemGeneric *pEffect = m_apEffects[i];
                if (pEffect != TNULL) {
                    pEffect->Unk7F22CF48(0, 1);
                    m_apEffects[i] = TNULL;
                }
            }
        }
    }
}
