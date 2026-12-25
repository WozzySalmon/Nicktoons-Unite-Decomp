// Unit 0x7F12C2EC-0x7F12F818 (was game/APropGeneratorMain.cpp): APropGeneratorMain
// (include/game/APropGeneratorMain.h).
#include <new>
// The original's .rodata has TRenderName's "[ERROR]" message and the two
// TTextureFactory HAL names before this unit's strings.
#include "toshi/TTextureFactory.h"
#include "game/APropGeneratorMain.h"
#include "game/AAnimatableObject.h"
#include "game/ADamageBarrier.h"
#include "game/AIceCube.h"
#include "game/ANTCharEntity.h"
#include "game/APropInteractable.h"
#include "game/APlayerEntity.h"
#include "game/ASoundManager.h"
#include "game/AModelManager.h"
#include "game/AEntityParams.h"
#include "game/ALinearPair.h"
#include "game/ACameraController.h"
#include "game/AGameplayData.h"
#include "game/AGameplayData.h"
#include "game/AExplosionManager.h"
#include "game/APlayerManager.h"
#include "game/ARandom.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TMatrix44.h"
#include "toshi/TPString8.h"
#include "toshi/TRandom.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"

// Free function in AWeaponGhostFist's unit (game/AWeaponGhostFist.h).
TFLOAT cosf(TFLOAT a_fValue) __asm__("cosf");

extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

extern TPString8 g_strDdtrooperExplodeDark __asm__("g_strDdtrooperExplodeDark");

extern TPString8 g_strDdtrooperExplodeLight __asm__("g_strDdtrooperExplodeLight");

extern const TVector4 g_vPropPulseColour __asm__("g_vPropPulseColour");

extern TPString8 g_strGeneratorSparks __asm__("g_strGeneratorSparks");

TDEFINE_CLASS(APropGeneratorMain, AWorldPropAnimated, 0x10000, 16);

APropGeneratorMain::APropGeneratorMain()
    : AWorldPropAnimated(TPString8::Create(TStringPools::GetTPString8Pool(), "dw_gen_main"))
    , m_iState1E0(2)
    , m_fTimer1E4(0.0f)
    , m_fTimer1E8(0.0f)
    , m_fTimer1EC(0.0f)
    , m_fTimer1F0(0.0f)
    , m_fTimer1F4(0.0f)
    , m_iIndex1F8(0)
    , m_oValue1FC(-0.5f, 0.0f)
    , m_oValue210(-1.0f, 0.0f)
    , m_oValue224(0.0f, 1.5f)
    , m_fChargeAngle(0.0f)
    , m_fMaxChargeTime(3.0f)
    , m_fMaxUnChargeTime(0.0f)
    , m_fMaxUnChargeTimeSingle(3.0f)
    , m_iSaved258(0)
{
    TUtil::MemClear(m_apTargets170.GetArray(), 0x10);
    TUtil::MemClear(m_apszTargets180.GetArray(), 0x10);
    TUtil::MemClear(m_apBarriers190.GetArray(), 0x10);
    TUtil::MemClear(m_apszBarriers1A0.GetArray(), 0x10);
    m_pEffect1D8 = TNULL;
    m_pEffect1DC = TNULL;
    SetVisible(1);
}

APropGeneratorMain::~APropGeneratorMain()
{
    for (TINT i = 0; i < 4; i++) {
        TFree(m_apszTargets180[i]);
        TFree(m_apszBarriers1A0[i]);
    }
    if (m_pEffect1D8) {
        m_pEffect1D8->Kill();
        m_pEffect1D8 = TNULL;
    }
    if (m_pEffect1DC) {
        m_pEffect1DC->Kill();
        m_pEffect1DC = TNULL;
    }
    if (m_pModel1B0) {
        AModelInstance *pModel = m_pModel1B0.Get();
        m_pModel1B0 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pModel1B4) {
        AModelInstance *pModel = m_pModel1B4.Get();
        m_pModel1B4 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pModel1B8) {
        AModelInstance *pModel = m_pModel1B8.Get();
        m_pModel1B8 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pModel1BC) {
        AModelInstance *pModel = m_pModel1BC.Get();
        m_pModel1BC = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pModel1C0) {
        AModelInstance *pModel = m_pModel1C0.Get();
        m_pModel1C0 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pModel1C4) {
        AModelInstance *pModel = m_pModel1C4.Get();
        m_pModel1C4 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pModel1C8) {
        AModelInstance *pModel = m_pModel1C8.Get();
        m_pModel1C8 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pModel1CC) {
        AModelInstance *pModel = m_pModel1CC.Get();
        m_pModel1CC = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pModel1D0) {
        AModelInstance *pModel = m_pModel1D0.Get();
        m_pModel1D0 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pModel1D4) {
        AModelInstance *pModel = m_pModel1D4.Get();
        m_pModel1D4 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
}

void APropGeneratorMain::ProcessParams(AEntityParams *a_pProperties)
{
    TINT iLen;
    AWorldPropAnimated::ProcessParams(a_pProperties);
    CreateBeamModels();

    m_fMaxChargeTime = 3.0f;
    a_pProperties->GetFloat(m_fMaxChargeTime, "MaxChargeTime");
    m_fMaxUnChargeTime = 0.0f;
    a_pProperties->GetFloat(m_fMaxUnChargeTime, "MaxUnChargeTime");
    m_fMaxUnChargeTimeSingle = 3.0f;
    a_pProperties->GetFloat(m_fMaxUnChargeTimeSingle, "MaxUnChargeTimeSingle");

    AEntityParam *pProperty = a_pProperties->FindParam("GenMiniTargets");
    if (pProperty) {
        if (pProperty->m_iType == 7) {
            const TCHAR **ppNames = pProperty->m_pNames;
            for (TINT i = 0; i < pProperty->m_iCount && i + 1 <= 0x20; i++) {
                iLen = TStringManager::String8Length(ppNames[i]);
                m_apszTargets180[i] = (TCHAR *)TMalloc(iLen + 1, TNULL, TNULL, -1);
                TStringManager::String8Copy(m_apszTargets180[i], ppNames[i], iLen);
                m_apszTargets180[i][iLen] = 0;
            }
        } else {
            iLen = TStringManager::String8Length((const TCHAR *)pProperty->m_pNames);
            m_apszTargets180[0] = (TCHAR *)TMalloc(iLen + 1, TNULL, TNULL, -1);
            TStringManager::String8Copy(m_apszTargets180[0], (const TCHAR *)pProperty->m_pNames, iLen);
            m_apszTargets180[0][iLen] = 0;
        }
    }
    pProperty = a_pProperties->FindParam("DamageBarriers");
    if (pProperty) {
        if (pProperty->m_iType == 7) {
            const TCHAR **ppNames = pProperty->m_pNames;
            for (TINT i = 0; i < pProperty->m_iCount && i + 1 <= 0x20; i++) {
                iLen = TStringManager::String8Length(ppNames[i]);
                m_apszBarriers1A0[i] = (TCHAR *)TMalloc(iLen + 1, TNULL, TNULL, -1);
                TStringManager::String8Copy(m_apszBarriers1A0[i], ppNames[i], iLen);
                m_apszBarriers1A0[i][iLen] = 0;
            }
        } else {
            iLen = TStringManager::String8Length((const TCHAR *)pProperty->m_pNames);
            m_apszBarriers1A0[0] = (TCHAR *)TMalloc(iLen + 1, TNULL, TNULL, -1);
            TStringManager::String8Copy(m_apszBarriers1A0[0], (const TCHAR *)pProperty->m_pNames, iLen);
            m_apszBarriers1A0[0][iLen] = 0;
        }
    }
}

void APropGeneratorMain::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    StopBeam(0);
    m_pAnimatable->KillAllAnimations();
    m_iState1E0 = 0;
    TriggerGeneratorTargets();
    SetVisible(0);
    SetInHash(TFALSE);
    m_pIceCube->Explode();

    AExplosionManager *pMgr = AExplosionManager::ms_pSingleton;
    TVector4 oPos = GetCentre();
    {
        TString8 str1("fx_ddaytrooperexplosion");
        TString8 str2("fx_ddaytrooperexplosionadd");
        TVector4 oVec(0.992157f, 0.55686f, 0.298039f, 1.0f);
        pMgr->StartExplosion(oPos, g_strDdtrooperExplodeLight, g_strDdtrooperExplodeDark, str1, str2, 0, oVec, 1, 1.0f);
    }
    ACameraController::ms_pSingleton->AddShake(2, 0.05f, 2.0f);
}

void APropGeneratorMain::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iLOD == 2)
        return;
    AWorldPropAnimated::Tick(a_fDeltaTime);
    if (CanBeFrozen() && m_iState1E0 != 3) {
        TBOOL bNear = TFALSE;
        for (TINT i = 0; i < 4; i++) {
            APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
            if (pPlayer && pPlayer->IsPlayerControlled() == 1) {
                TFLOAT fDx = m_vTranslation.x - pPlayer->m_vTranslation.x;
                TFLOAT fDz = GetTranslation().z - pPlayer->m_vTranslation.z;
                if (AGameplayData::ms_pSingleton->m_pGeneral->m_fPlayerNearDistanceSq >= fDx * fDx + fDz * fDz) {
                    bNear = TTRUE;
                    break;
                }
            }
        }
        if (bNear == TTRUE) {
            m_fChargeAngle += a_fDeltaTime;
            TFLOAT fScale = (1.0f - cosf(m_fChargeAngle * g_fTwoPi)) * 0.5f;
            TVector4 vScale = g_vPropPulseColour * fScale;
            m_pAnimatable->GetModelRef()->SetUnk50(vScale);
        } else if (m_fChargeAngle != 0.0f) {
            m_fChargeAngle += a_fDeltaTime;
            TFLOAT fScale = (1.0f - cosf(m_fChargeAngle * g_fTwoPi)) * 0.5f;
            if (fScale <= 0.1f) {
                m_fChargeAngle = 0.0f;
            } else {
                TVector4 vScale = g_vPropPulseColour * fScale;
                m_pAnimatable->GetModelRef()->SetUnk50(vScale);
            }
        } else {
            m_pAnimatable->GetModelRef()->SetUnk50(TVector4::VEC_ZERO);
        }
    } else {
        m_pAnimatable->GetModelRef()->SetUnk50(TVector4::VEC_ZERO);
        m_fChargeAngle = 0.0f;
    }
    if (m_iState1E0 == 0)
        return;
    if (m_iState1E0 == 3) {
        if (m_pIceCube && m_pIceCube->m_iPhase == 2 && m_pIceCube->m_oCubeGrow.m_fValue < 0.7f)
            m_pIceCube->Explode();
        return;
    }
    m_oValue224.Update(a_fDeltaTime);
    if (m_pModel1C4)
        m_pModel1C4->SetFXMeshValues(m_oValue224.m_fValue1, 0, m_oValue224.GetValue2(), 0);
    if (m_fTimer1F4 > 0.0f) {
        m_fTimer1F4 -= a_fDeltaTime;
        if (m_fTimer1F4 <= 0.0f) {
            if (m_pModel1CC)
                m_pModel1CC->SetVisible(0);
            m_fTimer1F4 = 0.0f;
        } else if (m_pModel1CC) {
            m_pModel1CC->SetOpacity(2.0f * m_fTimer1F4);
        }
    }
    if (m_iState1E0 == 1) {
        m_fTimer1E4 += a_fDeltaTime;
        UpdateBeam(a_fDeltaTime);
        if (m_fTimer1E4 > m_fMaxChargeTime) {
            m_iState1E0 = 2;
            m_fTimer1E8 = 0.0f;
            StopBeam(1);
            if (m_iSaved258 == 1 && m_iIndex1F8 == 0)
                SetFastCycle(0);
        }
    }
    if (m_iState1E0 == 2) {
        TINT iCount = GetNumVisibleTargets();
        m_fTimer1E8 += a_fDeltaTime;
        if ((iCount > 1 && m_fTimer1E8 > m_fMaxUnChargeTime) || (iCount == 1 && m_fTimer1E8 > m_fMaxUnChargeTimeSingle)) {
            m_iState1E0 = 1;
            m_fTimer1E4 = 0.0f;
            m_iIndex1F8++;
            if (m_iIndex1F8 >= iCount)
                m_iIndex1F8 = 0;
            AimBeam();
            ASoundManager::ms_pSingleton->PlayCue3D(0x7F, m_vTranslation.AsVector3(), -1.0f);
        }
    }
}

void APropGeneratorMain::OnFrozen(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        m_iState1E0 = 3;
        StopBeam(0);
        m_pAnimatable->KillAllAnimations();
        m_apTargets170[m_iIndex1F8]->SetHurtsOnTouch(TUnk7F16810C_0);
        SetTargetsShielded(0);
        if (m_apBarriers190[m_iIndex1F8])
            m_apBarriers190[m_iIndex1F8]->SetEnabled(0);
    } else {
        SetTargetsShielded(1);
        if (m_iState1E0 != 0) {
            m_iState1E0 = 2;
            m_pAnimatable->PlayAnimation(m_strDefaultAnimation);
            SetFastCycle(1);
        }
    }
}

void APropGeneratorMain::SetTargetsShielded(TINT a_iUnk)
{
    for (TINT i = 0; i < 4; i++) {
        if (m_apTargets170[i])
            m_apTargets170[i]->SetShielded((TUnk7F16810C)a_iUnk);
    }
}

void APropGeneratorMain::SetFastCycle(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        m_iSaved258 = a_iUnk;
        m_iSaved254 = m_iIndex1F8;
        m_fSaved248 = m_fMaxChargeTime;
        m_fSaved24C = m_fMaxUnChargeTime;
        m_fSaved250 = m_fMaxUnChargeTimeSingle;
        m_iIndex1F8 = 0;
        m_fMaxChargeTime = 0.1f;
        m_fMaxUnChargeTime = 0.0f;
        m_fMaxUnChargeTimeSingle = 0.0f;
    } else {
        m_iSaved258 = 0;
        m_iIndex1F8 = 0;
        m_fMaxChargeTime = m_fSaved248;
        m_fMaxUnChargeTime = m_fSaved24C;
        m_fMaxUnChargeTimeSingle = m_fSaved250;
    }
}

void APropGeneratorMain::PreRenderUpdate()
{
    if (m_pModel1B8)
        m_pModel1B8->UpdateBillboard();
}

void APropGeneratorMain::PostCreate()
{
    ANTWorldEntityAnimated::PostCreate();
    TString8 strTarget;
    TString8 strBarrier;
    for (TINT i = 0; i < 4; i++) {
        strTarget = GetTargetNameAt(i);
        strBarrier = GetBarrierNameAt(i);
        if (strTarget.Length() == 0)
            break;
        APropInteractable *pTarget = static_cast<APropInteractable *>(ANTWorldEntity::FindEntity(
            TPString8::Create(TStringPools::GetTPString8Pool(), strTarget)));
        ANTWorldEntity *pBarrier = ANTWorldEntity::FindEntity(
            TPString8::Create(TStringPools::GetTPString8Pool(), strBarrier));
        if (pTarget) {
            pTarget->SetShielded(TUnk7F16810C_1);
            SetTargetAt(pTarget, i);
            if (pBarrier)
                SetBarrierAt(pBarrier, i);
        }
    }
}

void APropGeneratorMain::CreateBeamModels()
{
    if (!m_pModel1B0) {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        {
            TString8 str("fx_generatordischarge");
            m_pModel1B0 = pManager->CreateInstance(str);
        }
        m_pModel1B0->SetVisible(0);
        m_pModel1B0->SetBlendModeAlpha();
        m_pModel1B0->SetMatrix(TMatrix44::IDENTITY);
        m_pModel1B0->SetUVWrap(0, 0);
        m_pModel1B0->SetFXMaterialFlag(0);
    }
    if (!m_pModel1B4) {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        {
            TString8 str("fx_generatordischargeadd");
            m_pModel1B4 = pManager->CreateInstance(str);
        }
        m_pModel1B4->SetVisible(0);
        m_pModel1B4->SetBlendModeAlpha();
        m_pModel1B4->SetMatrix(TMatrix44::IDENTITY);
        m_pModel1B4->SetUVWrap(0, 0);
        m_pModel1B0->SetFXMaterialFlag(0);
    }
    if (!m_pModel1B8) {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        {
            TString8 str("fx_generatorglow");
            m_pModel1B8 = pManager->CreateInstance(str);
        }
        m_pModel1B8->SetVisible(0);
        m_pModel1B8->SetBlendModeAlpha();
        m_pModel1B8->SetMatrix(TMatrix44::IDENTITY);
        m_pModel1B8->m_iFlags |= 0x10;
    }
    if (!m_pModel1BC) {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        {
            TString8 str("fx_generatorlightspot");
            m_pModel1BC = pManager->CreateInstance(str);
        }
        m_pModel1BC->SetVisible(0);
        m_pModel1BC->SetBlendModeAlpha();
        m_pModel1BC->SetMatrix(TMatrix44::IDENTITY);
        AModelInstance *pModel = m_pModel1BC;
        TVector4 oVec(0.0f, 0.0f, 0.0f, 5.0f);
        pModel->SetBoundingSphere(oVec);
    }
    if (!m_pModel1C0) {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        {
            TString8 str("fx_generatorlightspotsmall");
            m_pModel1C0 = pManager->CreateInstance(str);
        }
        m_pModel1C0->SetVisible(0);
        m_pModel1C0->SetBlendModeAlpha();
        m_pModel1C0->SetMatrix(TMatrix44::IDENTITY);
        TVector4 oVec(0.0f, 0.0f, 0.0f, 5.0f);
        m_pModel1C0->SetBoundingSphere(oVec);
    }
    if (!m_pModel1C4) {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        {
            TString8 str("fx_generatorpillarcharge");
            m_pModel1C4 = pManager->CreateInstance(str);
        }
        m_pModel1C4->SetVisible(0);
        m_pModel1C4->SetBlendModeAlpha();
        m_pModel1C4->SetMatrix(TMatrix44::IDENTITY);
        m_pModel1C4->SetUVWrap(0, 0);
    }
    if (!m_pModel1C8) {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        {
            TString8 str("fx_generatorspherecharge");
            m_pModel1C8 = pManager->CreateInstance(str);
        }
        m_pModel1C8->SetVisible(0);
        m_pModel1C8->SetBlendModeAlpha();
        m_pModel1C8->SetMatrix(TMatrix44::IDENTITY);
        m_pModel1C8->SetUVWrap(0, 0);
    }
    if (!m_pModel1CC) {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        {
            TString8 str("fx_generatorspherecharge");
            m_pModel1CC = pManager->CreateInstance(str);
        }
        m_pModel1CC->SetVisible(0);
        m_pModel1CC->SetBlendModeAlpha();
        m_pModel1CC->SetMatrix(TMatrix44::IDENTITY);
        m_pModel1CC->SetUVWrap(0, 0);
    }
    if (!m_pModel1D0) {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        {
            TString8 str("fx_generatorimpact");
            m_pModel1D0 = pManager->CreateInstance(str);
        }
        m_pModel1D0->SetVisible(0);
        m_pModel1D0->SetBlendModeAlpha();
        m_pModel1D0->SetMatrix(TMatrix44::IDENTITY);
    }
    if (!m_pModel1D4) {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        {
            TString8 str("fx_generatorimpactsmall");
            m_pModel1D4 = pManager->CreateInstance(str);
        }
        m_pModel1D4->SetVisible(0);
        m_pModel1D4->SetBlendModeAlpha();
        m_pModel1D4->SetMatrix(TMatrix44::IDENTITY);
    }
}

void APropGeneratorMain::TriggerGeneratorTargets() { TriggerAllTargets(this); }

TString8 APropGeneratorMain::GetTargetNameAt(TINT a_iIndex) const
{
    if (!m_apszTargets180[a_iIndex])
        return TString8();
    return TString8(m_apszTargets180[a_iIndex]);
}

TString8 APropGeneratorMain::GetBarrierNameAt(TINT a_iIndex) const
{
    if (!m_apszBarriers1A0[a_iIndex])
        return TString8();
    return TString8(m_apszBarriers1A0[a_iIndex]);
}

void APropGeneratorMain::SetTargetAt(ANTWorldEntity *a_pEntity, TINT a_iIndex)
{
    m_apTargets170[a_iIndex] = (APropInteractable *)a_pEntity;
}

void APropGeneratorMain::SetBarrierAt(ANTWorldEntity *a_pEntity, TINT a_iIndex)
{
    m_apBarriers190[a_iIndex] = (ADamageBarrier *)a_pEntity;
}

TINT APropGeneratorMain::GetCurrentTarget()
{
    TINT iCount = 0;
    for (TINT i = 0; i < 4; i++) {
        if (m_apTargets170[i] && m_apTargets170[i]->IsVisible()) {
            if (iCount == m_iIndex1F8)
                return i;
            iCount++;
        }
    }
    return 0;
}

// Aims the generator's beam at a new target: picks it, switches the damage
// barriers, then places the beam models along a frame that looks from the
// generator to the target (its up and forward rows swapped) at the bones
// locator_02 (generator), locator_01 (target) and dummy01 (beam ends), and
// starts the two beam effects.
void APropGeneratorMain::AimBeam()
{
    for (TINT i = 0; i < 4; i++) {
        if (m_apBarriers190[i])
            m_apBarriers190[i]->SetEnabled(0);
    }
    TINT iIndex = GetCurrentTarget();
    APropInteractable *pTarget = m_apTargets170[iIndex];
    pTarget->SetHurtsOnTouch(TUnk7F16810C_1);
    if (m_apBarriers190[iIndex])
        m_apBarriers190[iIndex]->SetEnabled(1);

    if (pTarget == TNULL) {
        if (m_pEffect1D8) {
            m_pEffect1D8->StopEmitting(0, 1);
            m_pEffect1D8 = TNULL;
        }
        if (m_pEffect1DC) {
            m_pEffect1DC->StopEmitting(0, 1);
            m_pEffect1DC = TNULL;
        }
        return;
    }

    if (m_pModel1C4) {
        m_pModel1C4->SetPosition(m_vTranslation);
        m_pModel1C4->SetVisible(1);
    }
    if (m_pModel1BC) {
        m_pModel1BC->SetPosition(m_vTranslation);
        m_pModel1BC->SetVisible(1);
    }
    TVector4 vDir = pTarget->m_vTranslation - m_vTranslation;
    vDir.Normalise();
    TMatrix44 mFrame = TMatrix44::IDENTITY;
    mFrame.LookAtDirection(TVector4::VEC_POSY, vDir);
    TVector4 vRow = mFrame.AsBasisVector4(BASISVECTOR_UP);
    vRow.Negate3(vRow);
    mFrame.AsBasisVector4(BASISVECTOR_UP) = mFrame.AsBasisVector4(BASISVECTOR_FORWARD);
    mFrame.SetBasisVector4(BASISVECTOR_FORWARD, vRow);
    mFrame.GetTranslation() = m_vTranslation;
    if (m_pModel1B0) {
        m_pModel1B0->SetMatrix(mFrame);
        m_pModel1B0->SetVisible(1);
    }
    if (m_pModel1B4) {
        m_pModel1B4->SetMatrix(mFrame);
        m_pModel1B4->SetVisible(1);
    }

    TINT iBone = m_pAnimatable->GetModelRef()->GetBone(TString8("locator_02"));
    TMatrix44 mBone = TMatrix44::IDENTITY;
    m_pAnimatable->GetModelRef()->GetBoneMatrix(iBone, mBone);
    mFrame.GetTranslation() = mBone.GetTranslation();
    if (m_pModel1B8) {
        m_pModel1B8->SetPosition(mFrame.GetTranslation());
        m_pModel1B8->SetVisible(1);
    }
    if (m_pModel1D0) {
        m_pModel1D0->SetMatrix(mFrame);
        m_pModel1D0->SetVisible(1);
        TINT iEnd = m_pModel1D0->GetBone(TString8("dummy01"));
        TMatrix44 mEnd = TMatrix44::IDENTITY;
        m_pModel1D0->GetBoneMatrix(iEnd, mEnd);
        TVector4 vPos = mEnd.GetTranslation();
        vPos.w = 1.0f;
        TVector4 vForward = mFrame.AsBasisVector4(BASISVECTOR_FORWARD);
        vForward.w = 1.0f;
        m_pEffect1D8 = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(g_strGeneratorSparks, vPos, vForward, 1);
    }

    mFrame.GetBasisVector4(BASISVECTOR_RIGHT, vRow);
    vRow.Negate3(vRow);
    mFrame.SetBasisVector4(BASISVECTOR_RIGHT, vRow);
    mFrame.GetBasisVector4(BASISVECTOR_FORWARD, vRow);
    vRow.Negate3(vRow);
    mFrame.SetBasisVector4(BASISVECTOR_FORWARD, vRow);
    mFrame.GetTranslation() = pTarget->m_vTranslation;
    if (m_pModel1C0) {
        m_pModel1C0->SetMatrix(mFrame);
        m_pModel1C0->SetVisible(1);
    }
    iBone = pTarget->m_pAnimatable->GetModelRef()->GetBone(TString8("locator_01"));
    pTarget->m_pAnimatable->GetModelRef()->GetBoneMatrix(iBone, mBone);
    mFrame.GetTranslation() = mBone.GetTranslation();
    if (m_pModel1C8) {
        m_pModel1C8->SetMatrix(mFrame);
        m_pModel1C8->SetVisible(1);
    }
    if (m_pModel1D4) {
        m_pModel1D4->SetMatrix(mFrame);
        m_pModel1D4->SetVisible(1);
        TINT iEnd = m_pModel1D4->GetBone(TString8("dummy01"));
        TMatrix44 mEnd = TMatrix44::IDENTITY;
        m_pModel1D4->GetBoneMatrix(iEnd, mEnd);
        TVector4 vPos = mEnd.GetTranslation();
        vPos.w = 1.0f;
        TVector4 vForward = mFrame.AsBasisVector4(BASISVECTOR_FORWARD);
        vForward.w = 1.0f;
        m_pEffect1DC = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(g_strGeneratorSparks, vPos, vForward, 1);
    }
    m_fTimer1EC = 0.0f;
    m_fTimer1F0 = 0.0f;
}

void APropGeneratorMain::UpdateBeam(TFLOAT a_fDeltaTime)
{
    m_oValue1FC.Update(a_fDeltaTime);
    m_oValue210.Update(a_fDeltaTime);
    if (m_pModel1B0)
        m_pModel1B0->SetFXMeshValues(m_oValue1FC.GetValue1(), 0, m_oValue1FC.GetValue2(), 0);
    if (m_pModel1B4)
        m_pModel1B4->SetFXMeshValues(m_oValue210.GetValue1(), 0, m_oValue210.GetValue2(), 0);
    TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
    if (m_pModel1BC && m_pModel1C0) {
        m_fTimer1EC += a_fDeltaTime;
        if (m_fTimer1EC > 0.05f) {
            TFLOAT fRand = pRandom->GetFloatRange(0.0f, 1.0f);
            TFLOAT f1 = fRand * 0.25f + 0.75f;
            TFLOAT f2 = (1.05f - 1.0f) * fRand + 1.0f;
            m_pModel1BC->SetOpacity(f1);
            m_pModel1BC->m_vScale.Set(f2, f2, f2, 1.0f);
            m_pModel1C0->SetOpacity(f1);
            m_pModel1C0->m_vScale.Set(f2, f2, f2, 1.0f);
            m_fTimer1EC = 0.0f;
        }
    }
    if (m_pModel1D0 && m_pModel1D4) {
        m_fTimer1F0 += a_fDeltaTime;
        if (m_fTimer1F0 > 0.05f) {
            TFLOAT f = pRandom->GetFloatMinMax(0.8f, 1.0f);
            m_pModel1D0->SetOpacity(f);
            m_pModel1D4->SetOpacity(f);
            m_fTimer1F0 = 0.0f;
        }
    }
}

void APropGeneratorMain::StopBeam(TINT a_iUnk)
{
    TINT iIndex = GetCurrentTarget();
    m_apTargets170[iIndex]->SetHurtsOnTouch(TUnk7F16810C_0);
    if (m_apBarriers190[iIndex])
        m_apBarriers190[iIndex]->SetEnabled(0);
    if (m_pModel1C4) m_pModel1C4->SetVisible(0);
    if (m_pModel1BC) m_pModel1BC->SetVisible(0);
    if (m_pModel1B0) m_pModel1B0->SetVisible(0);
    if (m_pModel1B4) m_pModel1B4->SetVisible(0);
    if (m_pModel1B8) m_pModel1B8->SetVisible(0);
    if (m_pModel1D0) m_pModel1D0->SetVisible(0);
    if (m_pModel1C0) m_pModel1C0->SetVisible(0);
    if (m_pModel1D4) m_pModel1D4->SetVisible(0);
    if (m_pEffect1D8) {
        m_pEffect1D8->StopEmitting(0, 1);
        m_pEffect1D8 = TNULL;
    }
    if (m_pEffect1DC) {
        m_pEffect1DC->StopEmitting(0, 1);
        m_pEffect1DC = TNULL;
    }
    if (m_pModel1C8 != TNULL) {
        TMatrix44 mat = TMatrix44::IDENTITY;
        m_pModel1C8->GetMatrix(mat);
        m_pModel1CC->SetMatrix(mat);
        m_pModel1C8->SetVisible(0);
        if (a_iUnk == 1) {
            m_pModel1CC->SetVisible(1);
            m_fTimer1F4 = 0.5f;
        } else {
            m_pModel1CC->SetVisible(0);
            m_fTimer1F4 = 0.0f;
        }
    }
}

TINT APropGeneratorMain::GetNumVisibleTargets()
{
    TINT iCount = 0;
    for (TINT i = 0; i < 4; i++) {
        if (m_apTargets170[i] && m_apTargets170[i]->IsVisible())
            iCount++;
    }
    return iCount;
}

void APropGeneratorMain::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_iState1E0 == 3 && m_pIceCube) {
        m_pIceCube->Explode();
        m_pIceCube = TNULL;
    }
}

void APropGeneratorMain::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (m_iState1E0 != 0)
        ANTWorldEntity::OnTouched(a_rObject, a_pUnk, a_pUnk2, TNULL);
}

