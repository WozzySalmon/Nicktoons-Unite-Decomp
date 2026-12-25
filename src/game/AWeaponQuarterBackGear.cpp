// Unit 0x7F1974E8-0x7F198E30 (was game/AWeaponQuarterBackGear.cpp):
// AWeaponQuarterBackGear (include/game/AWeaponQuarterBackGear.h).

#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"
#include "toshi/TTransformObject.h"
#include "game/AAnimatableObject.h"
#include "toshi/TModelSceneObject.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AWeaponQuarterBackGear.h"
#include "game/AJimmy.h"
#include "game/AGndMotorComponent.h"
#include "game/AParticleManager.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/ACameraController.h"
#include "game/AWeaponManager.h"

extern TPString8 g_strDustPuff;
extern TPString8 g_strQBackHair;

TDEFINE_CLASS(AWeaponQuarterBackGear, AWeapon, 0x10000, 4);

AWeaponQuarterBackGear::AWeaponQuarterBackGear()
    : m_fUnk10(0.0f), m_bRunning(TFALSE), m_fRunTime(0.0f), m_bDashing(TFALSE),
      m_fDashTime(0.0f), m_fDashEnergyTime(0.0f), m_pHelmet(TNULL), m_fDustTime(0.0f)
{
    AModelManager *pManager = AModelManager::ms_pSingleton;
    {
        TString8 oName("Jimmy_Helm", 0);
        m_pHelmet = pManager->CreateInstance(oName);
    }
    m_pHelmet->SetVisible(0);
    m_pHelmet->DisableMultiTexture();

    pManager = AModelManager::ms_pSingleton;
    {
        TString8 oName("Jimmy_Pads", 0);
        m_pWeaponModel = pManager->CreateInstance(oName);
    }
    m_pWeaponModel->SetVisible(0);
    m_pWeaponModel->DisableMultiTexture();
}

AWeaponQuarterBackGear::~AWeaponQuarterBackGear()
{
    AModelInstance *pModel = m_pWeaponModel;
    m_pWeaponModel = TNULL;
    AModelManager::ms_pSingleton->DestroyInstance(pModel);
    pModel = m_pHelmet;
    m_pHelmet = TNULL;
    AModelManager::ms_pSingleton->DestroyInstance(pModel);
}

void AWeaponQuarterBackGear::SetOwner(void *a_pEntity)
{
    APlayerEntity *pEntity = (APlayerEntity *)a_pEntity;
    m_iSpineBone = pEntity->m_pAnimatable->GetModelRef()->GetBone(TString8("c_spine1", 0));
    m_iHeadBone = pEntity->m_pAnimatable->GetModelRef()->GetBone(TString8("c_head", 0));
    m_fSavedSpeed = pEntity->m_fMoveSpeed;
    m_pEntity = a_pEntity;
}

void AWeaponQuarterBackGear::SetVisible(TBOOL a_bVisible)
{
    if (RefDiffers(0, &m_pWeaponModel))
        m_pWeaponModel->SetVisible(a_bVisible);
    if (RefDiffers(0, &m_pHelmet))
        m_pHelmet->SetVisible(a_bVisible);
}

void AWeaponQuarterBackGear::Update(TFLOAT a_fDeltaTime)
{
    if (m_iEquipped == 1) {
        if (m_bRunning == 1) {
            if (m_fRunTime > 0.0f) {
                m_fRunTime -= a_fDeltaTime;
                AGndMotorComponent *pMotor = ((ANTWorldEntity *)m_pEntity)->FindComponent<AGndMotorComponent>();
                if (pMotor->m_iHitWall != 0) {
                    ACameraController::ms_pSingleton->AddShake(2, 0.1f, 0.5f);
                    m_bRunning = TFALSE;
                    ((AJimmy *)m_pEntity)->EndGearCharge(1);

                    TVector4 vDirection = ((AJimmy *)m_pEntity)->GetFacing();
                    TVector4 vNormal = ((ANTWorldEntity *)m_pEntity)->FindComponent<AGndMotorComponent>()->m_vWallNormal;
                    TFLOAT fDot = TVector4::DotProduct3(vDirection, vNormal);
                    TVector4 vReflected = vNormal;
                    vReflected *= fDot + fDot;
                    vDirection -= vReflected;
                    vDirection.Multiply(AGameplayData::ms_pSingleton->m_pGeneral->m_fGearDashSpeed * 0.6f);
                    vDirection.y = -4.0f;
                    ((AJimmy *)m_pEntity)->m_oComponents.m_pMotor->Push(vDirection,
                        AGameplayData::ms_pSingleton->m_pGeneral->m_fGearAttackTime * 0.5f, -15.0f);
                    Rumble(1, 2, 2);
                }
                else if (m_fRunTime <= 0.0f) {
                    ((ANTWorldEntity *)m_pEntity)->SetState(0x88, -1.0f);
                    TVector4 vDirection = ((ANTWorldEntity *)m_pEntity)->GetFacing();
                    StartDash(vDirection, TTRUE);
                    m_fRunTime = AGameplayData::ms_pSingleton->m_pGeneral->m_fGearAttackTime;
                }
            }
        }

        if (m_bDashing == 1) {
            if (m_fDashTime > 0.0f) {
                m_fDashTime -= a_fDeltaTime;
                AGndMotorComponent *pMotor = ((ANTWorldEntity *)m_pEntity)->FindComponent<AGndMotorComponent>();
                if (pMotor->m_iHitWall != 0) {
                    ACameraController::ms_pSingleton->AddShake(2, 0.1f, 0.5f);
                    m_bDashing = TFALSE;
                    m_fDashTime = -1.0f;
                }
            }
            else {
                m_bDashing = TFALSE;
            }
        }
    }

    if (((APlayerEntity *)m_pEntity)->GetState() == 0x87 || ((APlayerEntity *)m_pEntity)->GetState() == 0x88) {
        if (m_fDashEnergyTime > 0.0f) {
            m_fDashEnergyTime = 0.0f;
        }
        else {
            TryDashAtTarget();
            m_fDashEnergyTime = 1.0f / AGameplayData::ms_pSingleton->m_pGeneral->m_fGearDashSpeed;
        }
        UpdateDashDust(a_fDeltaTime);
    }
}

void AWeaponQuarterBackGear::StartDash(const TVector4 &a_rDirection, TBOOL a_bUnk)
{
    m_bDashing = TTRUE;
    m_fDashTime = AGameplayData::ms_pSingleton->m_pGeneral->m_fGearAttackTime;
    TVector4 vDirection = a_rDirection;
    vDirection.Multiply(AGameplayData::ms_pSingleton->m_pGeneral->m_fGearDashSpeed);
    StopCharge();
    ((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor->Push(vDirection,
        AGameplayData::ms_pSingleton->m_pGeneral->m_fGearAttackTime, -15.0f);
    ((APlayerEntity *)m_pEntity)->m_fMoveSpeed = AGameplayData::ms_pSingleton->m_pGeneral->m_fGearDashSpeed;
    ((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor->SetMaxSpeed(AGameplayData::ms_pSingleton->m_pGeneral->m_fGearMaxSpeed);
    ((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor->SetGroundTraction(AGameplayData::ms_pSingleton->m_pGeneral->m_fGearTraction);

    if (a_bUnk == 1) {
        AGeneralTuning *pData = AGameplayData::ms_pSingleton->m_pGeneral;
        m_fEnergyOwed += pData->m_fGearAttackTime * (TFLOAT)AWeaponManager::ms_pSingleton->GetEnergyCost(GetWeaponType(), 1);
        if (m_fEnergyOwed >= 1.0f) {
            ((APlayerEntity *)m_pEntity)->AddEnergy(-(TINT)m_fEnergyOwed);
            m_fEnergyOwed = 0.0f;
        }
    }
    else {
        ((APlayerEntity *)m_pEntity)->AddEnergy(-AWeaponManager::ms_pSingleton->GetEnergyCost(GetWeaponType(), 0));
    }
    TryDashAtTarget();
}

void AWeaponQuarterBackGear::StartRun()
{
    m_bRunning = TTRUE;
    if (m_fRunTime == 0.0f)
        m_fRunTime = AGameplayData::ms_pSingleton->m_pGeneral->m_fGearAttackTime;
}

void AWeaponQuarterBackGear::ResetGear()
{
    m_fUnk10 = 0.0f;
    m_fRunTime = 0.0f;
    m_fEnergyOwed = 0.0f;
    StopRun();
    StopCharge();
    ((AGndMotorComponent *)((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor)->ClearPush();
}

void AWeaponQuarterBackGear::StopRun()
{
    ((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor->StopImmediate();
    ((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor->SetGroundTraction(AGameplayData::ms_pSingleton->m_pGround->m_fGroundTraction);
    ((APlayerEntity *)m_pEntity)->m_fMoveSpeed = m_fSavedSpeed;
    ((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor->SetFaceVelocity(1);
    m_bRunning = TFALSE;
    m_bDashing = TFALSE;
}

void AWeaponQuarterBackGear::TryDashAtTarget()
{
    ANTWorldEntity *pTarget = ((APlayerEntity *)m_pEntity)->FindTarget(1, 0);
    if (pTarget != TNULL) {
        TFLOAT fLimit = AGameplayData::ms_pSingleton->m_pGeneral->m_fGearTargetLimit;
        TVector4 vDirection = pTarget->m_vTranslation - ((APlayerEntity *)m_pEntity)->m_vTranslation;
        vDirection.NormaliseXZ();
        TVector4 vForward = ((APlayerEntity *)m_pEntity)->GetFacing();
        if (vForward.GetAngleBetweenVector(vDirection) <= fLimit) {
            TINT iType = AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0xB), 0xB);
            if (m_bRunning == 1) {
                switch (iType) {
                case 1:
                    pTarget->HandleMessage(m_pEntity ? static_cast<TObject *>((APlayerEntity *)m_pEntity) : TNULL,
                                         0xC, &((APlayerEntity *)m_pEntity)->m_vTranslation);
                    break;
                case 2:
                    pTarget->HandleMessage(m_pEntity ? static_cast<TObject *>((APlayerEntity *)m_pEntity) : TNULL,
                                         0xD, &((APlayerEntity *)m_pEntity)->m_vTranslation);
                    break;
                default:
                    pTarget->HandleMessage(m_pEntity ? static_cast<TObject *>((APlayerEntity *)m_pEntity) : TNULL,
                                         0xB, &((APlayerEntity *)m_pEntity)->m_vTranslation);
                    break;
                }
            }
            else {
                switch (iType) {
                case 1:
                    pTarget->HandleMessage(m_pEntity ? static_cast<TObject *>((APlayerEntity *)m_pEntity) : TNULL,
                                         9, &((APlayerEntity *)m_pEntity)->m_vTranslation);
                    break;
                case 2:
                    pTarget->HandleMessage(m_pEntity ? static_cast<TObject *>((APlayerEntity *)m_pEntity) : TNULL,
                                         0xA, &((APlayerEntity *)m_pEntity)->m_vTranslation);
                    break;
                default:
                    pTarget->HandleMessage(m_pEntity ? static_cast<TObject *>((APlayerEntity *)m_pEntity) : TNULL,
                                         8, &((APlayerEntity *)m_pEntity)->m_vTranslation);
                    break;
                }
            }
            Rumble(1, 2, 2);
        }
    }
}

void AWeaponQuarterBackGear::SetEquipped(TINT a_iEquipped)
{
    m_iEquipped = a_iEquipped;
    SetVisible(a_iEquipped);
    PlayWearAnimation(a_iEquipped);
    if (a_iEquipped == 0)
        ResetGear();
}

void AWeaponQuarterBackGear::PlayWearAnimation(TINT a_iUnk)
{
    AAnimatableObject *pAnim = ((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimatable;
    if (a_iUnk == 1) {
        pAnim->PlayAnimation(g_strQBackHair);
        return;
    }
    if (pAnim->IsPlayingAnimation(g_strQBackHair))
        pAnim->StopAnimation(g_strQBackHair);
}

void AWeaponQuarterBackGear::UpdateHelmet()
{
    TMatrix44 mBone, mLocal, mOut;

    {
        TRef<AModelInstance> ref = ((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimatable->GetModelRef();
        ref->GetBoneLocalMatrix(m_iHeadBone, mBone);
    }
    {
        TRef<AModelInstance> ref = ((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimatable->GetModelRef();
        ref->m_pSceneObject->m_TransformObject.GetLocalMatrixImp(mLocal);
    }
    mOut = mLocal * mBone;
    m_pHelmet->SetMatrix(mOut);

    {
        TRef<AModelInstance> ref = ((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimatable->GetModelRef();
        ref->GetBoneLocalMatrix(m_iSpineBone, mBone);
    }
    {
        TRef<AModelInstance> ref = ((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimatable->GetModelRef();
        ref->m_pSceneObject->m_TransformObject.GetLocalMatrixImp(mLocal);
    }
    mOut = mLocal * mBone;
    m_pWeaponModel->SetMatrix(mOut);
}

void AWeaponQuarterBackGear::UpdateDashDust(TFLOAT a_fDeltaTime)
{
    if (m_fDustTime >= 0.0f) {
        m_fDustTime -= a_fDeltaTime;
    } else {
        AParticleManager::ms_pSingleton->StartEffect(g_strDustPuff,
            ((ANTWorldEntity *)m_pEntity)->m_vTranslation, TVector4::VEC_NEGY, TTRUE);
        m_fDustTime = 0.1f;
    }
}

TBOOL AWeaponQuarterBackGear::HasEnergyLeft()
{
    if (m_pEntity != TNULL && ((APlayerEntity *)m_pEntity)->m_iWeapon == 2) {
        TBOOL bUnk = TFALSE;
        if (((APlayerEntity *)m_pEntity)->m_iInfiniteEnergy != 0 ||
            ((APlayerEntity *)m_pEntity)->m_iFreeEnergy != 0 || g_iInfinitePower != 0)
            bUnk = TTRUE;
        if (bUnk == TFALSE) {
            TBOOL bResult = ((APlayerEntity *)m_pEntity)->m_iEnergy + ((APlayerEntity *)m_pEntity)->m_iPendingEnergy <= 0;
            return !bResult;
        }
    }
    return TTRUE;
}

void AWeaponQuarterBackGear::LockMotor()
{
    ((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor->SetMovementLocked(1);
}

void AWeaponQuarterBackGear::StopCharge()
{
    ((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor->SetMovementLocked(0);
}
