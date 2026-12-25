// Unit 0x7F196DB0-0x7F1974E8: AWeaponPhaseShift (include/game/AWeaponPhaseShift.h).
#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/ADefaultCollisionFlags.h"
#include "toshi/TString8.h"
#include "toshi/T2RedBlackTree.h"
#include "game/AWeaponPhaseShift.h"
#include "game/AWeaponSlot.h"
#include "game/AWeaponManager.h"
#include "game/APlayerEntity.h"
#include "game/ASoundManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AGameplayData.h"
#include "game/AApplication.h"
#include "game/ADanny.h"
#include "game/APlayerCollisionMaskView.h"
#include "game/AWeaponWaterSpray.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AEntityParams.h"
#include "toshi/TModel.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS(AWeaponPhaseShift, AWeapon, 0x10000, 4);

AWeaponPhaseShift::AWeaponPhaseShift()
{
    m_iMode = 0;
    m_iSecondMode = 0;
    m_fSecondModeTime = m_fSecondDrainTime = m_fDrainTime = m_fModeTime = 0.0f;
    m_fPhaseDelay = 0.0f;
}

AWeaponPhaseShift::~AWeaponPhaseShift()
{
}

void AWeaponPhaseShift::Update(TFLOAT a_fDeltaTime)
{
    if (m_fModeTime > 0.0f) {
        m_fModeTime -= a_fDeltaTime;
        if (m_fModeTime <= 0.0f)
            ((APlayerEntity *)m_pEntity)->ShowPhased(m_iMode);
    }

    if (m_iMode != 1 || ((APlayerEntity *)m_pEntity)->m_pPossessedCharacter != TNULL)
        return;

    if (m_fPhaseDelay > 0.0f) {
        m_fPhaseDelay -= a_fDeltaTime;
    } else {
        AWeaponManager *pManager = AWeaponManager::ms_pSingleton;
        m_fDrainTime += a_fDeltaTime;
        TFLOAT fAmount = m_fDrainTime * (TFLOAT)pManager->GetEnergyCost(GetWeaponType(), 1);
        if (fAmount >= 1.0f) {
            ((APlayerEntity *)m_pEntity)->AddEnergy(-(TINT)fAmount);
            m_fDrainTime = 0.0f;
        }
        if (((APlayerEntity *)m_pEntity)->IsEmpty() == TTRUE) {
            m_fDrainTime = 0.0f;
            AWeaponManager::ms_pSingleton->SelectFirst(((APlayerEntity *)m_pEntity)->m_iPlayerIndex);
            ((APlayerEntity *)m_pEntity)->SetWeapon(0);
            ((APlayerEntity *)m_pEntity)->ResetHeldPropLook();
            ANickToonsWorldState::ms_pSingleton->StartPlayerHudFades(5);
            ANickToonsWorldState::ms_pSingleton->ShowHUD();
        }
    }
    if (m_iSecondMode == 1) {
        m_fSecondModeTime += a_fDeltaTime;
        if (m_fSecondModeTime > AGameplayData::ms_pSingleton->m_pWeapons->m_fPhaseMaxTime)
            SetHovering(0);
        m_fSecondDrainTime += a_fDeltaTime;
        TFLOAT fAmount = m_fSecondDrainTime * -(TFLOAT)AGameplayData::ms_pSingleton->m_pWeapons->m_iPhaseEnergyRate;
        if (fAmount < -1.0f) {
            ((APlayerEntity *)m_pEntity)->AddEnergy((TINT)fAmount);
            m_fSecondDrainTime = 0.0f;
        }
    }
}

TINT AWeaponPhaseShift::SetPhased(TINT a_iMode)
{
    if (a_iMode == 0 && ((APlayerEntity *)m_pEntity)->IsInsideObstacle() == 1)
        return 0;

    m_iMode = a_iMode;
    m_fModeTime = 0.25f;
    if (a_iMode == 1) {
        SetPhasedCollision(1);
        SetPhasedFist(1);
        m_fDrainTime = 0.0f;
        m_fPhaseDelay = AGameplayData::ms_pSingleton->m_pWeapons->m_fPhaseDelay;
        ASoundManager::ms_pSingleton->PlayCue3D(0x74, ((APlayerEntity *)m_pEntity)->m_vTranslation.AsVector3(), -1.0f);
    } else {
        SetPhasedCollision(0);
        SetPhasedFist(0);
        SetHovering(0);
        m_fDrainTime = 0.0f;
        if (((APlayerEntity *)m_pEntity)->PlaysPhaseSound() == 1)
            ASoundManager::ms_pSingleton->PlayCue3D(0x7B, ((APlayerEntity *)m_pEntity)->m_vTranslation.AsVector3(), -1.0f);
    }
    return 1;
}

void AWeaponPhaseShift::SetPhasedCollision(TINT a_iMode)
{
    if (a_iMode == 1) {
        ((ANTWorldEntity *)m_pEntity)->m_pCollision->m_iFlags = 0x10;
        ((ANTWorldEntity *)m_pEntity)->m_iCollisionFlags = 0x50;
        return;
    }
    ((ANTWorldEntity *)m_pEntity)->m_pCollision->m_iFlags = g_uiSolidCollisionFlags & ~0x10;
    ((ANTWorldEntity *)m_pEntity)->m_iCollisionFlags = ADefaultCollisionFlags::ms_iFlags | 0x188;
}

void AWeaponPhaseShift::SetPhasedFist(TINT a_iMode)
{
    if (((ANTWorldEntity *)m_pEntity)->IsA(&ADanny::ms_oClass) == 1)
        ((ADanny *)m_pEntity)->m_pGhostFist->SetCollisionMask(a_iMode);
}

void AWeaponPhaseShift::SetHovering(TINT a_iMode)
{
    m_iSecondMode = a_iMode;
    if (a_iMode == 1) {
        ((ANTWorldEntity *)m_pEntity)->m_oComponents.m_pMotor->SetGravityScale(AGameplayData::ms_pSingleton->m_pWeapons->m_fPhaseGravityScale);
    } else {
        ((ANTWorldEntity *)m_pEntity)->m_oComponents.m_pMotor->SetGravityScale(1.0f);
        m_fSecondDrainTime = 0.0f;
    }
}

TBOOL AWeaponPhaseShift::HasHoveredLongEnough()
{
    return m_fSecondModeTime > AGameplayData::ms_pSingleton->m_pWeapons->m_fPhaseMaxTime;
}

void AWeaponPhaseShift::ResetHoverTime()
{
    m_fSecondModeTime = 0.0f;
}

TFLOAT AWeaponPhaseShift::UnkStripped2()
{
    return -1.0f;
}
