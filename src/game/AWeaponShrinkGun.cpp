// Unit 0x7F19A674-0x7F19B2BC (was game/AWeaponShrinkGun.cpp): AWeaponShrinkGun
// (include/game/AWeaponShrinkGun.h).

#pragma implementation "AEnemyInRangeCallback.h"
#include <new>
// The original's .rodata has TRenderName's message between "bad_alloc" and
// this unit's strings, so the file includes its header.
#include "toshi/TRenderName.h"
#include "toshi/TRef.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AWeaponShrinkGun.h"
#include "game/AEnemyInRangeCallback.h"
#include "game/AJimmy.h"

TDEFINE_CLASS(AWeaponShrinkGun, AWeapon, 0x10000, 16);

AWeaponShrinkGun::AWeaponShrinkGun()
{
    m_iCurrentTarget = -1;

    for (TINT i = 0; i < 5; i++) {
        TString8 oRay("fx_shrinkray", 0);
        TString8 oAdd("fx_shrinkrayadd", 0);
        m_aRays[i].Create(oRay, oAdd, g_strLaserFlash, 1.0f, 2.5f, 0.5f);
    }

    m_pWeaponModel = AModelManager::ms_pSingleton->CreateInstance(TString8("jimmy_shrinker", 0));
    m_pWeaponModel->SetVisible(0);
    m_pWeaponModel->DisableMultiTexture();
    m_iNozzleBone = m_pWeaponModel->GetBone(TString8("nozzle", 0));
    for (TINT k = 0; k < 5; k++)
        m_aTargets[k] = TNULL;
}

AWeaponShrinkGun::~AWeaponShrinkGun()
{
    AModelInstance *pModel = m_pWeaponModel.Get();
    m_pWeaponModel = TNULL;
    AModelManager::ms_pSingleton->DestroyInstance(pModel);
}

void AWeaponShrinkGun::Update(TFLOAT a_fDeltaTime)
{
    TMatrix44 oMatrix;
    m_pWeaponModel->GetBoneMatrix(m_iNozzleBone, oMatrix);
    TVector4 oPos(oMatrix.GetTranslation());
    TBOOL bWasAiming = m_aRays[0].IsAiming();
    m_aRays[0].Update(oPos, a_fDeltaTime);

    // Beam i + 1 runs from target i to target i + 1 once there is one.
    ANTWorldEntity **ppTargets = m_aTargets;
    AShrinkAimEffect *pEffect = &m_aRays[1];
    ANTWorldEntity **ppTarget = &ppTargets[1];
    for (TINT i = 0; i < 4; i++) {
        TVector4 oFrom;
        if (*ppTarget != TNULL) {
            ANTWorldEntity *pTarget = ppTarget[-1];
            oFrom = pTarget->m_vTranslation;
            oFrom.y -= pTarget->GetHalfSize()->y;
        }
        else {
            oFrom = oPos;
        }
        pEffect->Update(oFrom, a_fDeltaTime);
        pEffect++;
        ppTarget++;
    }

    if (bWasAiming && !m_aRays[0].IsAiming() && m_pEntity != TNULL)
        ((AJimmy *)m_pEntity)->EndShrinkGun();

    if (m_iCurrentTarget > -1) {
        AShrinkAimEffect &rEffect = m_aRays[m_iCurrentTarget];
        TUINT uiState = (TUINT)(rEffect.m_iPhase - 2);
        if (uiState <= 1 && m_iCurrentTarget <= 3) {
            if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(9), 9) == 2) {
                ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(m_pEntity);
                ANTWorldEntity *pCurrent = ppTargets[m_iCurrentTarget];
                AEnemyInRangeCallback oFilter(pCurrent, pEntity->m_oComponents.m_pBehaviour);
                TUINT32 uiCount;
                AEntityHashResult *pFound = AEntityHash::ms_pSingleton->FindInRadius(&pCurrent->m_vTranslation, AGameplayData::ms_pSingleton->m_pWeapons->m_fShrinkJumpRadius,
                        &uiCount, &oFilter, 0, 0x1F4, 0);
                ANTWorldEntity *pBest = TNULL;
                TFLOAT fBest = g_fMaxFloat;
                TVector4 oBase = ppTargets[m_iCurrentTarget]->m_vTranslation;
                oBase.y -= ppTargets[m_iCurrentTarget]->GetHalfSize()->y;
                for (TUINT32 i = 0; i < uiCount; i++) {
                    ANTWorldEntity *pCandidate = pFound[i].m_pEntity;
                    TFLOAT fDistance = TVector4::DistanceXZ(oBase, pCandidate->m_vTranslation);
                    if (fDistance < fBest) {
                        fBest = fDistance;
                        pBest = pCandidate;
                    }
                }
                if (pBest != TNULL) {
                    m_iCurrentTarget++;
                    TVector4 oBestPos = pBest->m_vTranslation;
                    oBestPos.y -= pBest->GetHalfSize()->y;
                    TVector4 oDiff = oBestPos - oBase;
                    if (oDiff.Magnitude() > 0.0f) {
                        m_aRays[m_iCurrentTarget].Fire(oBase, pBest);
                        pBest->HandleMessage(pEntity ? &static_cast<TObject &>(*pEntity) : TNULL, 5, &oPos);
                        ppTargets[m_iCurrentTarget] = pBest;
                        return;
                    }
                }
                m_iCurrentTarget = -1;
            }
        }
    }
}

void AWeaponShrinkGun::Fire(const TVector4 &a_rVec, TBOOL a_bCharged)
{
    AShrinkAimEffect *pEffect = m_aRays;
    TINT iActive = pEffect->m_iPhase != 0;
    if (iActive == 0) {
        TMatrix44 oMatrix;
        m_pWeaponModel->GetBoneMatrix(m_iNozzleBone, oMatrix);
        TClass *pTargetClass = &AJellyFishHarvester::ms_oClass;
        TVector4 oPos = oMatrix.GetTranslation();
        ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(m_pEntity);
        TObject &rObject = *pEntity;
        ANTWorldEntity *pTarget = pEntity->m_pAttackTarget;
        if (!pTarget->GetClass()->IsA(pTargetClass) || !pTarget->IsResizing()) {
            TVector4 *pPos = &oPos;
            pEffect->Fire(*pPos, pTarget);
            m_iCurrentTarget = iActive;
            m_aTargets[0] = pTarget;
            pTarget->HandleMessage(pEntity ? &rObject : TNULL, 5, pPos);
            GetShotCost(a_bCharged, TTRUE);
        }
    }
}

void AWeaponShrinkGun::GetMaxTargets()
{
    AWeaponManager *pManager = AWeaponManager::ms_pSingleton;
    ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(m_pEntity);
    TINT iType = AWeaponManager::GetWeaponOwner(9);
    TBOOL bValue = pManager->GetLevel(iType, 9) == 0;
    TINT iValue = 5;
    if (bValue)
        iValue = 4;
    AWeaponTuning *pArg08 = (AWeaponTuning *)AGameplayData::ms_pSingleton->m_pWeapons;
    AShockwaveManager::ms_pSingleton->StartShockwave(pEntity, iValue, &(static_cast<ANTCharEntity *>(m_pEntity))->m_vTranslation,
                0, pArg08->m_fShrinkAimRange, 16.0f, -90.0f, 0.35f);
    GetShotCost(TTRUE, TTRUE);
}

void AWeaponShrinkGun::GetAimDirection(TVector4 &a_rVec)
{
    TVector4 oAverage = m_aRays[0].m_pTarget->m_vTranslation;
    TINT iCount = 1;
    for (TINT i = 1; i < 5; i++) {
        if (m_aRays[i].IsAiming()) {
            oAverage.Add(m_aRays[i].m_pTarget->m_vTranslation);
            iCount++;
        }
    }
    oAverage /= iCount;
    TVector4 oDelta = oAverage - (static_cast<ANTCharEntity *>(m_pEntity))->m_vTranslation;
    a_rVec = oDelta;
    a_rVec.y = 0.0f;
    a_rVec.Normalise();
}

void AWeaponShrinkGun::StopRays()
{
    for (TINT i = 0; i < 5; i++) {
        if (m_aRays[i].IsAiming())
            m_aRays[i].UpdateBillboards();
    }
}
