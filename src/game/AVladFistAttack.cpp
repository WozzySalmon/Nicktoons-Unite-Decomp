// Unit 0x7F1E939C-0x7F1EA950: Vlad's fast fist attack, AVladFistAttack
// (include/game/AVladFistAttack.h).

#include <new>
// The original's .rodata has TRenderName.h's message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRandom.h"
#include "game/AVladFistAttack.h"
#include "game/AModelInstance.h"
#include "game/AModelManager.h"
#include "game/ABossData.h"
#include "game/ANTCharEntity.h"
#include "game/AAnimatableObject.h"
#include "game/AVlad.h"
#include "game/ACalamitous.h"
#include "game/ARandom.h"
#include "game/APlayerBehaviour.h"
#include "game/AMotorComponent.h"
#include "game/AEntityComponentList.h"
#include "game/ACameraController.h"
#include "game/AProjectileManager.h"
#include "game/AProjectileVladFastAttackMissile.h"
#include "game/ASoundManager.h"

// The model manager (AApplication+0x40).

AVladFistAttack::AVladFistAttack(ANTCharEntity *a_pOwner)
    : m_pOwner(a_pOwner)
    , m_iRunning(0)
    , m_fStopDelay(-1.0f)
{
    {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        TString8 oName("fx_vladfattack", 0);
        m_aFists[0] = pManager->CreateInstance(oName);
    }
    {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        TString8 oName("fx_vladfattackadd", 0);
        m_aFists[1] = pManager->CreateInstance(oName);
    }
    for (TINT i = 0; i < 2; i++) {
        m_aFists[i]->SetMatrix(TMatrix44::IDENTITY);
        m_aFists[i]->SetBlendModeByClass();
        m_aFists[i]->SetFXMaterialFlag(1);
        m_aFists[i]->SetUVWrap(0, 0);
        m_aScales[i].Set(ABossData::ms_pSingleton->m_pEffects->m_afFistScaleSpeeds[i], 0.0f);
    }
    {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        TString8 oName("fx_vladfattackglow", 0);
        m_oGlow = pManager->CreateInstance(oName);
    }
    m_oGlow->SetMatrix(TMatrix44::IDENTITY);
    m_oGlow->SetBlendModeAlpha();
    m_oGlow->SetFXMaterialFlag(1);
    m_oGlow->m_iFlags |= 0x10;
    {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        TString8 oName("fx_vladfattackglowadd", 0);
        m_oGlowAdd = pManager->CreateInstance(oName);
    }
    m_oGlowAdd->SetMatrix(TMatrix44::IDENTITY);
    m_oGlowAdd->SetBlendModeAlpha();
    m_oGlowAdd->SetFXMaterialFlag(1);
    m_oGlowAdd->m_iFlags |= 0x10;
    m_oGlowAdd->SetBillboardUp(TVector4::VEC_NEGY);
    ShowModels(0);

    if (m_pOwner->IsA(&AVlad::ms_oClass)) {
        TRef<AModelInstance> oModel(static_cast<ANTWorldEntityAnimated *>(a_pOwner)->m_pAnimatable->GetModelRef());
        m_iRightHand = oModel->GetBone(TString8("c_r_hand", TNULL));
        m_iLeftHand = oModel->GetBone(TString8("c_l_hand", TNULL));
    }
}

AVladFistAttack::~AVladFistAttack()
{
    {
        AModelInstance *pModel = m_oGlowAdd;
        if (pModel) {
            m_oGlowAdd = (AModelInstance *)TNULL;
            AModelManager::ms_pSingleton->DestroyInstance(pModel);
        }
    }
    {
        AModelInstance *pModel = m_oGlow;
        if (pModel) {
            m_oGlow = (AModelInstance *)TNULL;
            AModelManager::ms_pSingleton->DestroyInstance(pModel);
        }
    }
    for (TINT i = 0; i < 2; i++) {
        AModelInstance *pModel = m_aFists[i];
        if (pModel) {
            m_aFists[i] = (AModelInstance *)TNULL;
            AModelManager::ms_pSingleton->DestroyInstance(pModel);
        }
    }
}

void AVladFistAttack::Start()
{
    m_iRunning = 1;
    TVector4 vPosition;
    if (m_pOwner->IsA(&AVlad::ms_oClass)) {
        TMatrix44 oHand;
        TRef<AModelInstance> oModel(static_cast<ANTWorldEntityAnimated *>(m_pOwner)->m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_iRightHand, oHand);
        vPosition = oHand.GetTranslation();
        oModel->GetBoneMatrix(m_iLeftHand, oHand);
        vPosition.Add(oHand.GetTranslation());
        vPosition.Multiply(0.5f);
    } else if (m_pOwner->IsA(&ACalamitous::ms_oClass)) {
        ANTCharEntity &rOwner = *m_pOwner;
        TMatrix44 oMatrix = static_cast<ACalamitous &>(rOwner).GetGunMatrix();
        vPosition = oMatrix.GetTranslation();
    } else {
        m_pOwner->GetPosition(vPosition);
    }
    SetModelsPosition(vPosition);
    ShowModels(1);
    TFLOAT fScale = ABossData::ms_pSingleton->m_pEffects->m_fFistGlowLow;
    m_oGlow->m_vScale.Set(fScale, fScale, fScale, 1.0f);
    m_fGlowTime = 0.0f;
    m_fMissileTime = ABossData::ms_pSingleton->m_pEffects->m_fFirstMissileDelay;
}

void AVladFistAttack::Cancel()
{
    Stop();
    m_fStopDelay = -1.0f;
}

void AVladFistAttack::Stop()
{
    if (m_iRunning == 1) {
        m_iRunning = 0;
        m_fStopDelay = ABossData::ms_pSingleton->m_pTuning->m_fDelayAfterFist;
        ShowModels(0);
    }
}

void AVladFistAttack::Update(TFLOAT a_fDeltaTime)
{
    if (m_iRunning == 0 && m_fStopDelay == -1.0f)
        return;

    m_fStopDelay = (m_fStopDelay > 0.0f) ? m_fStopDelay - a_fDeltaTime : -1.0f;

    for (TINT i = 0; i < 2; i++) {
        m_aScales[i].Update(a_fDeltaTime);
        m_aFists[i]->SetFXMeshValues((m_aScales + i)->m_fValue1, 0, 0.0f, 0);
    }
    // The glow grows and shrinks once per period.
    m_fGlowTime += a_fDeltaTime;
    TFLOAT fPeriod = ABossData::ms_pSingleton->m_pEffects->m_fFistPulseTime;
    if (fPeriod <= m_fGlowTime) {
        do
            m_fGlowTime -= fPeriod;
        while (fPeriod <= m_fGlowTime);
    }
    TFLOAT fHalf = fPeriod * 0.5f;
    TFLOAT fLow = ABossData::ms_pSingleton->m_pEffects->m_fFistGlowLow;
    TFLOAT fHigh = ABossData::ms_pSingleton->m_pEffects->m_fFistGlowHigh;
    TFLOAT fScale;
    if (fHalf >= m_fGlowTime)
        fScale = (fHigh - fLow) * (m_fGlowTime / fHalf) + fLow;
    else
        fScale = (fHigh - fLow) * (1.0f - (m_fGlowTime / fHalf - 1.0f)) + fLow;
    m_oGlow->m_vScale.Set(fScale, fScale, fScale, 1.0f);

    m_fMissileTime -= a_fDeltaTime;
    if (m_fMissileTime > 0.0f)
        return;

    TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
    m_fMissileTime = pRandom->GetFloatMinMax(ABossData::ms_pSingleton->m_pEffects->m_fMinMissileDelay,
                                             ABossData::ms_pSingleton->m_pEffects->m_fMaxMissileDelay);

    TVector4 vPosition = m_pOwner->m_vTranslation;
    ANTCharEntity *pTarget = TNULL;
    if (m_pOwner->IsA(&AVlad::ms_oClass)) {
        ANTCharEntity &rOwner = *m_pOwner;
        pTarget = static_cast<AVlad &>(rOwner).GetCurrentTarget();
    } else if (m_pOwner->m_oComponents.m_pBehaviour->GetSelectedEnemy() &&
               static_cast<ANTWorldEntity *>(m_pOwner->m_oComponents.m_pBehaviour->GetSelectedEnemy())
                   ->IsA(&ANTCharEntity::ms_oClass)) {
        pTarget = static_cast<ANTCharEntity *>(m_pOwner->m_oComponents.m_pBehaviour->GetSelectedEnemy());
    }

    // Each branch's vectors are block-scoped: the original reuses their
    // stack slot (0x18) for the camera point and the velocity.
    if (pTarget) {
        // Around the target, ahead of it.
        TVector4 vOffset;
        TFLOAT fX = pRandom->GetFloatMinMax(-2.0f, 2.0f);
        ABossEffectTuning *pValues = ABossData::ms_pSingleton->m_pEffects;
        TFLOAT fZ = pRandom->GetFloatMinMax(-2.0f, 2.0f);
        vOffset.Set(fX, pValues->m_fMissileHeight, fZ, 1.0f);
        vPosition = vOffset;
        vPosition.Add(pTarget->m_vTranslation);
        pTarget->m_oComponents.m_pMotor->GetVelocity(vOffset);
        vPosition.Add(vOffset);
    } else if (m_pOwner->IsA(&ACalamitous::ms_oClass)) {
        // Around the camera's point.
        {
            TVector4 vOffset;
            TFLOAT fX = pRandom->GetFloatMinMax(-2.0f, 2.0f);
            ABossEffectTuning *pValues = ABossData::ms_pSingleton->m_pEffects;
            TFLOAT fZ = pRandom->GetFloatMinMax(-2.0f, 2.0f);
            vOffset.Set(fX, pValues->m_fMissileHeight, fZ, 1.0f);
            vPosition = vOffset;
        }
        TVector4 vCamera = ACameraController::ms_pSingleton->m_vLookAt;
        vPosition.Add(vCamera);
    } else {
        // In front of the owner.
        TFLOAT fRangeX = ABossData::ms_pSingleton->m_pEffects->m_fMissileRangeX;
        TVector4 vOffset;
        TFLOAT fX = pRandom->GetFloatMinMax(-fRangeX, fRangeX);
        ABossEffectTuning *pValues = ABossData::ms_pSingleton->m_pEffects;
        TFLOAT fRangeZ = pValues->m_fMissileRangeZ;
        TFLOAT fZ = pRandom->GetFloatMinMax(-fRangeZ, fRangeZ) + ABossData::ms_pSingleton->m_pEffects->m_fMissileOffsetZ;
        vOffset.Set(fX, pValues->m_fMissileHeight, fZ, 1.0f);
        vPosition = vOffset;
        TMatrix44::TransformVector(vPosition, m_pOwner->GetTransform(), vPosition);
    }

    TVector4 vVelocity = TVector4::VEC_POSY * ABossData::ms_pSingleton->m_pEffects->m_fFistMissileSpeed;
    AProjectileVladFastAttackMissile *pMissile =
        (AProjectileVladFastAttackMissile *)AProjectileManager::ms_pSingleton->Fire(0x14, vPosition, vVelocity);
    if (pMissile) {
        pMissile->SetUp((TINT)m_pOwner, 0x26F);
        // A reference cast: AsVector3() keeps &vPosition in a saved register.
        ASoundManager::ms_pSingleton->PlayCue3D(0x251, (const TVector3 &)vPosition, -1.0f);
    }
}

void AVladFistAttack::UpdateBillboards()
{
    if (m_oGlow->m_iFlags & 1) {
        m_oGlow->UpdateBillboard();
        m_oGlowAdd->UpdateBillboard();
    }
}

void AVladFistAttack::SetModelsPosition(const TVector4 &a_rcPosition)
{
    for (TINT i = 0; i < 2; i++)
        m_aFists[i]->SetPosition(a_rcPosition);
    m_oGlow->SetPosition(a_rcPosition);
    m_oGlowAdd->SetPosition(a_rcPosition);
}

void AVladFistAttack::ShowModels(TINT a_iVisible)
{
    for (TINT i = 0; i < 2; i++)
        m_aFists[i]->SetVisible(a_iVisible);
    m_oGlow->SetVisible(a_iVisible);
    m_oGlowAdd->SetVisible(a_iVisible);
}

// The original's last constant, -1.0f before the vtable, is read by no code:
// a constant of a function the linker removed (TSTRIPPED,
// include/toshi/Defines.h). This stand-in gives it; what the function was is
// unknown.
static TSTRIPPED TFLOAT AVladFistAttack_StrippedConstant()
{
    return -1.0f;
}
