// Unit 0x7F19A674-0x7F19B2BC (was game/Unk7F19A674.cpp): AWeaponShrinkGun
// (include/game/AWeaponShrinkGun.h).

#include <new>
// The original's .rodata has TRenderName's message between "bad_alloc" and
// this unit's strings, so the file includes its header.
#include "toshi/TRenderName.h"
#include "toshi/TRef.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AWeaponShrinkGun.h"

AWeaponShrinkGun::AWeaponShrinkGun()
{
    m_iUnk2E4 = -1;

    AModelInstance **ppModel = &m_pUnk04;
    ANTWorldEntity **ppTargets = m_aUnk2E8;
    TUnk7F1DDAA8 *pEffect = m_aUnk10;
    for (TINT j = 5; j != 0; j--) {
        TString8 oRay("fx_shrinkray", 0);
        TString8 oAdd("fx_shrinkrayadd", 0);
        pEffect->Unk7F1DDB58(oRay, oAdd, &lbl_8019711C, 1.0f, 2.5f, 0.5f);
        pEffect++;
    }

    {
        TString8 oModelName("jimmy_shrinker", 0);
        TRef<AModelInstance> *pModelRef = (TRef<AModelInstance> *)ppModel;
        *pModelRef = lbl_801958A0->Unk7F05F25C(oModelName);
    }
    m_pUnk04->Unk7F05C010(0);
    m_pUnk04->Unk7F05D0AC();
    {
        TString8 oBoneName("nozzle", 0);
        m_iUnk2E0 = m_pUnk04->Unk7F05C1C0(oBoneName);
    }
    for (TINT k = 4; k >= 0; k--)
        ppTargets[k] = TNULL;
}

AWeaponShrinkGun::~AWeaponShrinkGun()
{
    AModelInstance *pModel = m_pUnk04;
    ((TRef<AModelInstance> *)&m_pUnk04)->~TRef();
    lbl_801958A0->Unk7F05F410(pModel);
    TUnk7F1DDAA8 *pEnd = &m_aUnk10[5];
    while (pEnd != m_aUnk10) {
        --pEnd;
        pEnd->Unk7F1DDD34(0);
    }
}

void AWeaponShrinkGun::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
    TMatrix44 oMatrix;
    m_pUnk04->Unk7F05C25C(m_iUnk2E0, oMatrix);
    TVector4 oPos = *(const TVector4 *)&oMatrix.m_f41;
    TUnk7F1DDAA8 *pEffects = m_aUnk10;
    TBOOL bActive = pEffects[0].m_iUnk6C != 0;
    pEffects[0].Unk7F1DE254(oPos, a_fDeltaTime);

    TUnk7F1DDAA8 *pEffect = &pEffects[1];
    ANTWorldEntity **ppTarget = &m_aUnk2E8[1];
    TVector4 oAdjusted;
    for (TINT i = 5; i != 0; i--) {
        ANTWorldEntity *pTarget = ppTarget[-1];
        if (pTarget != TNULL) {
            oAdjusted = pTarget->m_vTranslation;
            TVector4 *pRadius = pTarget->Unk7F084640();
            oAdjusted.y -= pRadius->y;
        }
        else {
            oAdjusted = oPos;
        }
        pEffect->Unk7F1DE254(oAdjusted, a_fDeltaTime);
        ppTarget++;
        pEffect++;
    }

    if (!bActive && pEffects[0].m_iUnk7C == 0 && m_pEntity != TNULL)
        (static_cast<ANTCharEntity *>(m_pEntity))->Unk7F099414();

    TINT iIndex = m_iUnk2E4;
    if (iIndex > -1) {
        TUINT uiState = (TUINT)(pEffects[iIndex].m_iUnk7C - 2);
        if (uiState <= 1 && iIndex <= 3) {
            if (TUnk80195C40::ms_pSingleton->Unk7F196290(Unk7F196500(9), 9) == 2) {
                ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(m_pEntity);
                ANTWorldEntity *pCurrent = m_aUnk2E8[iIndex];
                TVector4 oBase = pCurrent->m_vTranslation;
                TVector4 *pRadius = pCurrent->Unk7F084640();
                oBase.y -= pRadius->y;
                TUINT32 uiCount;
                TUnk7F075B94Result *pFound = TUnk801959A0::ms_pSingleton->Unk7F075B94(&pCurrent->m_vTranslation,
                    &uiCount, (TUnk801959A0Callback *)&oBase, 0, 0x1F4, 0);
                TFLOAT fBest = lbl_801984EC;
                ANTWorldEntity *pBest = TNULL;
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
                    pRadius = pBest->Unk7F084640();
                    oBestPos.y -= pRadius->y;
                    TVector4 oDiff = oBestPos - oBase;
                    if (!(oDiff.Magnitude() <= 0.0f)) {
                        pEffects[m_iUnk2E4].Unk7F1DDF50(oBase, pBest);
                        void *pArg = TNULL;
                        if (pEntity)
                            pArg = &static_cast<TObject &>(*pEntity);
                        pBest->Unk7F084650(pArg, 5, &oPos);
                        m_aUnk2E8[m_iUnk2E4] = pBest;
                    }
                    else {
                        m_iUnk2E4 = -1;
                    }
                }
                else {
                    m_iUnk2E4 = -1;
                }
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
        TVector4 oPos = *(const TVector4 *)&oMatrix.m_f41;
        ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(m_pEntity);
        ANTWorldEntity *pTarget = pEntity->m_pUnk16C;
        if (!pTarget->GetClass()->IsA(pTargetClass) || !pTarget->Unk7F08466C()) {
            TVector4 *pPos = &oPos;
            pEffect->Unk7F1DDF50(*pPos, pTarget);
            m_iUnk2E4 = iActive;
            m_aUnk2E8[0] = pTarget;
            void *pArg = TNULL;
            if (pEntity)
                pArg = &static_cast<TObject &>(*pEntity);
            pTarget->Unk7F084650(pArg, 5, pPos);
            Unk7F18B490(a_bUnk);
        }
    }
}

void AWeaponShrinkGun::Unk7F19AF24()
{
    TUnk80195C40 *pManager = TUnk80195C40::ms_pSingleton;
    ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(m_pEntity);
    TINT iType = Unk7F196500(9);
    TBOOL bValue = pManager->Unk7F196290(iType, 9) == 0;
    TINT iValue = 5;
    if (bValue)
        iValue = 4;
    TUnk8019599CEntry *pArg08 = (TUnk8019599CEntry *)TUnk8019599C::ms_pSingleton->m_pUnk08;
    TUnk8019599C *pArg = TUnk8019599C::ms_pSingleton;
    lbl_80195D50->Unk7F1E0B30(pEntity, iValue, &(static_cast<ANTCharEntity *>(m_pEntity))->m_vTranslation,
                0, pArg08->m_fUnk90, pArg08, (TUnk8019599CEntry *)pArg, 16.0f, -90.0f, 0.35f);
    Unk7F18B490(1);
}

void AWeaponShrinkGun::Unk7F19AFD8(TVector4 &a_rVec)
{
    TUnk7F1DDAA8 *pEffects = m_aUnk10;
    TVector4 oAverage = pEffects[0].m_pUnk40->m_vTranslation;
    TINT iCount = 1;
    TUnk7F1DDAA8 *pEffect = &pEffects[1];
    for (TINT i = 4; i != 0; i--) {
        TBOOL bActive = pEffect->m_iUnk6C != 0;
        if (bActive) {
            oAverage.Add(pEffect->m_pUnk40->m_vTranslation);
            iCount++;
        }
        pEffect++;
    }
    oAverage.Divide(iCount);
    TVector4 oDelta = oAverage - (static_cast<ANTCharEntity *>(m_pEntity))->m_vTranslation;
    a_rVec = oDelta;
    a_rVec.y = 0.0f;
    a_rVec.Normalise();
}

void AWeaponShrinkGun::Unk7F19B168()
{
    TUnk7F1DDAA8 *pEffect = m_aUnk10;
    for (TINT i = 5; i != 0; i--) {
        TUnk7F1DDAA8 *pCur = &pEffect[5 - i];
        TBOOL bActive = pCur->m_iUnk6C != 0;
        if (bActive)
            pCur->Unk7F1DE964();
    }
}

TDEFINE_CLASS(AWeaponShrinkGun, AWeapon, 0x10000, 16);
