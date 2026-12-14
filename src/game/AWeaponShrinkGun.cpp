// Unit 0x7F19A674-0x7F19B2BC (was game/Unk7F19A674.cpp): AWeaponShrinkGun
// (include/game/AWeaponShrinkGun.h).

#pragma implementation "TUnk7F0A7CCC.h"
#include <new>
// The original's .rodata has TRenderName's message between "bad_alloc" and
// this unit's strings, so the file includes its header.
#include "toshi/TRenderName.h"
#include "toshi/TRef.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AWeaponShrinkGun.h"
#include "game/TUnk7F0A7CCC.h"

TDEFINE_CLASS(AWeaponShrinkGun, AWeapon, 0x10000, 16);

AWeaponShrinkGun::AWeaponShrinkGun()
{
    m_iUnk2E4 = -1;

    for (TINT i = 0; i < 5; i++) {
        TString8 oRay("fx_shrinkray", 0);
        TString8 oAdd("fx_shrinkrayadd", 0);
        m_aUnk10[i].Unk7F1DDB58(oRay, oAdd, lbl_8019711C, 1.0f, 2.5f, 0.5f);
    }

    m_pUnk04 = lbl_801958A0->Unk7F05F25C(TString8("jimmy_shrinker", 0));
    m_pUnk04->Unk7F05C010(0);
    m_pUnk04->Unk7F05D0AC();
    m_iUnk2E0 = m_pUnk04->Unk7F05C1C0(TString8("nozzle", 0));
    for (TINT k = 0; k < 5; k++)
        m_aUnk2E8[k] = TNULL;
}

AWeaponShrinkGun::~AWeaponShrinkGun()
{
    AModelInstance *pModel = m_pUnk04.Get();
    m_pUnk04 = TNULL;
    lbl_801958A0->Unk7F05F410(pModel);
}

void AWeaponShrinkGun::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
    TMatrix44 oMatrix;
    m_pUnk04->Unk7F05C25C(m_iUnk2E0, oMatrix);
    TVector4 oPos(oMatrix.GetTranslation());
    TBOOL bWasAiming = m_aUnk10[0].IsAiming();
    m_aUnk10[0].Unk7F1DE254(oPos, a_fDeltaTime);

    // Beam i + 1 runs from target i to target i + 1 once there is one.
    ANTWorldEntity **ppTargets = m_aUnk2E8;
    TUnk7F1DDAA8 *pEffect = &m_aUnk10[1];
    ANTWorldEntity **ppTarget = &ppTargets[1];
    for (TINT i = 0; i < 4; i++) {
        TVector4 oFrom;
        if (*ppTarget != TNULL) {
            ANTWorldEntity *pTarget = ppTarget[-1];
            oFrom = pTarget->m_vTranslation;
            oFrom.y -= pTarget->Unk7F084640()->y;
        }
        else {
            oFrom = oPos;
        }
        pEffect->Unk7F1DE254(oFrom, a_fDeltaTime);
        pEffect++;
        ppTarget++;
    }

    if (bWasAiming && !m_aUnk10[0].IsAiming() && m_pEntity != TNULL)
        (static_cast<ANTCharEntity *>(m_pEntity))->Unk7F099414();

    if (m_iUnk2E4 > -1) {
        TUnk7F1DDAA8 &rEffect = m_aUnk10[m_iUnk2E4];
        TUINT uiState = (TUINT)(rEffect.m_iUnk6C - 2);
        if (uiState <= 1 && m_iUnk2E4 <= 3) {
            if (TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(9), 9) == 2) {
                ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(m_pEntity);
                ANTWorldEntity *pCurrent = ppTargets[m_iUnk2E4];
                TUnk7F0A7CCC oFilter(pCurrent, pEntity->m_oComponents.m_pBehaviour);
                TUINT32 uiCount;
                AEntityHashResult *pFound = AEntityHash::ms_pSingleton->Unk7F075B94(&pCurrent->m_vTranslation,
                    &uiCount, &oFilter, 0, 0x1F4, 0,
                    TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnkA0);
                ANTWorldEntity *pBest = TNULL;
                TFLOAT fBest = lbl_801984EC;
                TVector4 oBase = ppTargets[m_iUnk2E4]->m_vTranslation;
                oBase.y -= ppTargets[m_iUnk2E4]->Unk7F084640()->y;
                for (TUINT32 i = 0; i < uiCount; i++) {
                    ANTWorldEntity *pCandidate = pFound[i].m_pEntity;
                    TFLOAT fDistance = TVector4::DistanceXZ(oBase, pCandidate->m_vTranslation);
                    if (!(fDistance >= fBest)) {
                        fBest = fDistance;
                        pBest = pCandidate;
                    }
                }
                if (pBest != TNULL) {
                    m_iUnk2E4++;
                    TVector4 oBestPos = pBest->m_vTranslation;
                    oBestPos.y -= pBest->Unk7F084640()->y;
                    TVector4 oDiff = oBestPos - oBase;
                    if (!(oDiff.Magnitude() <= 0.0f)) {
                        m_aUnk10[m_iUnk2E4].Unk7F1DDF50(oBase, pBest);
                        pBest->Unk7F084650(pEntity ? &static_cast<TObject &>(*pEntity) : TNULL, 5, &oPos);
                        ppTargets[m_iUnk2E4] = pBest;
                        return;
                    }
                }
                m_iUnk2E4 = -1;
            }
        }
    }
}

void AWeaponShrinkGun::Unk7F18BA10(const TVector4 &a_rVec, TBOOL a_bUnk)
{
    TUnk7F1DDAA8 *pEffect = m_aUnk10;
    TINT iActive = pEffect->m_iUnk6C != 0;
    if (iActive == 0) {
        TMatrix44 oMatrix;
        m_pUnk04->Unk7F05C25C(m_iUnk2E0, oMatrix);
        TClass *pTargetClass = &AJellyFishHarvester::ms_oClass;
        TVector4 oPos = oMatrix.GetTranslation();
        ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(m_pEntity);
        TObject &rObject = *pEntity;
        ANTWorldEntity *pTarget = pEntity->m_pUnk16C;
        if (!pTarget->GetClass()->IsA(pTargetClass) || !pTarget->Unk7F08466C()) {
            TVector4 *pPos = &oPos;
            pEffect->Unk7F1DDF50(*pPos, pTarget);
            m_iUnk2E4 = iActive;
            m_aUnk2E8[0] = pTarget;
            pTarget->Unk7F084650(pEntity ? &rObject : TNULL, 5, pPos);
            Unk7F18B524(a_bUnk, TTRUE);
        }
    }
}

void AWeaponShrinkGun::Unk7F19AF24()
{
    TUnk80195C40 *pManager = TUnk80195C40::ms_pSingleton;
    ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(m_pEntity);
    TINT iType = TUnk80195C40::Unk7F196500(9);
    TBOOL bValue = pManager->Unk7F196290(iType, 9) == 0;
    TINT iValue = 5;
    if (bValue)
        iValue = 4;
    TUnk8019599CEntry *pArg08 = (TUnk8019599CEntry *)TUnk8019599C::ms_pSingleton->m_pUnk08;
    TUnk80195D50::ms_pSingleton->Unk7F1E0B30(pEntity, iValue, &(static_cast<ANTCharEntity *>(m_pEntity))->m_vTranslation,
                0, pArg08->m_fUnk90, 16.0f, -90.0f, 0.35f);
    Unk7F18B524(TTRUE, TTRUE);
}

void AWeaponShrinkGun::Unk7F19AFD8(TVector4 &a_rVec)
{
    TVector4 oAverage = m_aUnk10[0].m_pTarget->m_vTranslation;
    TINT iCount = 1;
    for (TINT i = 1; i < 5; i++) {
        if (m_aUnk10[i].IsAiming()) {
            oAverage.Add(m_aUnk10[i].m_pTarget->m_vTranslation);
            iCount++;
        }
    }
    oAverage /= iCount;
    TVector4 oDelta = oAverage - (static_cast<ANTCharEntity *>(m_pEntity))->m_vTranslation;
    a_rVec = oDelta;
    a_rVec.y = 0.0f;
    a_rVec.Normalise();
}

void AWeaponShrinkGun::Unk7F19B168()
{
    for (TINT i = 0; i < 5; i++) {
        if (m_aUnk10[i].IsAiming())
            m_aUnk10[i].Unk7F1DE964();
    }
}

