// Unit 0x7F0BB4EC-0x7F0BC670: APlayerInputComponent (was
// game/APlayerInputComponent.cpp), the player's controller-to-entity input component.

#include <new>
// This file's .rodata has TRenderName.h's "[ERROR] ..." string between
// "bad_alloc" and the constants (as in game/AFlyThroughState.cpp).
#include "toshi/TRenderName.h"
#include "game/APlayerInputComponent.h"
#include "game/ASBL1SandyEscortState.h"
#include "game/AMotorComponent.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/ANickToonsWorldState.h"
#include "game/ACameraController.h"
#include "game/AWeaponManager.h"
#include "game/APlayerManager.h"
#include "toshi/TInputDeviceController.h"
#include "toshi/TInputInterface.h"
#include "toshi/TVector2.h"
#include "toshi/TVector3.h"
#include "game/AAnimatableObject.h"
#include "game/ACamera.h"

// A pooled name used by the player's state check, and the input dead zone.
extern TPString8 g_strJumpEnd;
extern const TFLOAT g_fEpsilon;

TDEFINE_CLASS(APlayerInputComponent, ANTEntityComponent, 0x10000, 16);

APlayerInputComponent::APlayerInputComponent()
{
    m_pMotor = TNULL;
    m_vMovement = TVector2::VEC_ZERO;
    m_iJumpPressed = 0;
    m_iJumpHeld = 0;
    m_iJumpReleased = 0;
    m_iNumMovements = 0;
    m_iCommandPressed = 0;
    m_iCommandReleased = 0;
    m_iCommandHeld = 0;
    m_iNextWeaponHeld = 0;
    m_iPreviousWeaponHeld = 0;
    m_iShieldHeld = 0;
    m_iActionHeld = 0;
    m_iAttackHeld = 0;
    m_iAttackPressed = 0;
    m_iAttackReleased = 0;
    m_iActionPressed = 0;
    m_iActionReleased = 0;
    m_iGrabbed = 0;
    m_iUseCamera = 1;
    m_fNextWeaponTime = 0.0f;
    m_fPreviousWeaponTime = 0.0f;
    m_fMovementTime = 0.0f;
    m_fTickInterval = 0.0f;
}

APlayerInputComponent::~APlayerInputComponent()
{
}

void APlayerInputComponent::Unk6()
{
}

void APlayerInputComponent::OnVisibilityChanged(TBOOL a_bVisible)
{
}

void APlayerInputComponent::Tick(TFLOAT a_fDeltaTime)
{
    if (!((TInputDevice *)APlayerManager::ms_pSingleton
              ->m_aiControllers[(TINT)((APlayerEntity *)m_pOwner)->m_iPlayerIndex])
             ->IsEnabled())
        ReleaseAllButtons();

    if (m_fMovementTime > 0.0f)
        m_fMovementTime -= a_fDeltaTime;

    if (m_pMotor == TNULL)
        return;

    APlayerEntity *pPlayer = (APlayerEntity *)m_pOwner;
    if (pPlayer->IsDead() != 0 || pPlayer->IsKnockedBack()) {
        ResetAxes();
        return;
    }

    if (m_vMovement.MagnitudeSq() >= g_fEpsilon) {
        TFLOAT fScale = 40.0f;
        if (m_iNumMovements != 0)
            m_vMovement.Multiply(1.0f / (TFLOAT)m_iNumMovements);

        TINT iState = pPlayer->GetState();
        if (iState == 0x10)
            fScale = 10.0f;
        if (iState != 0xB && iState != 0x81) {
            ((AMotorComponent *)m_pMotor)->SetStick(m_vMovement * fScale, a_fDeltaTime);
        }

        if (iState == 2 || iState == 0 || iState == 1 || iState == 0xF ||
            (iState == 0x17 && ((APlayerEntity *)m_pOwner)->m_pAnimatable->IsPlayingAnimation(g_strJumpEnd) == 0)) {
            TFLOAT fLimit = (pPlayer->m_fSpeed * pPlayer->m_fSpeedBoost + pPlayer->m_fSpeed) /
                            (pPlayer->m_fMoveSpeed * pPlayer->m_fSpeedBoost + pPlayer->m_fMoveSpeed);
            if (((AMotorComponent *)m_pMotor)->IsMovementLocked() == 0) {
                if (m_vMovement.Magnitude() > fLimit)
                    pPlayer->SetState(1, -1.0f);
                else
                    pPlayer->SetState(0, -1.0f);
            }
        }
    } else {
        TINT iState = pPlayer->GetState();
        if (iState == 0 || iState == 1)
            pPlayer->SetState(2, -1.0f);
    }

    if (m_iJumpPressed != 0) {
        pPlayer->OnJumpPressed();
        m_iJumpPressed = 0;
    }
    if (m_iJumpHeld != 0)
        pPlayer->OnJumpButton(0);
    if (m_iJumpReleased != 0) {
        pPlayer->OnJumpButton(1);
        m_iJumpReleased = 0;
        m_iJumpHeld = 0;
    }
    if (m_iCommandPressed != 0) {
        pPlayer->OnCommandButton(0);
        m_iCommandPressed = 0;
    }
    if (m_iCommandReleased != 0) {
        pPlayer->OnCommandButton(1);
        m_iCommandReleased = 0;
    }
    if (m_iAttackPressed != 0) {
        pPlayer->UpdateAttackButton(0);
        m_iAttackPressed = 0;
    }
    if (m_iAttackReleased != 0) {
        pPlayer->UpdateAttackButton(1);
        m_iAttackReleased = 0;
    }
    if (m_iActionPressed != 0) {
        pPlayer->OnActionButton(0);
        m_iActionPressed = 0;
    }
    if (m_iActionReleased != 0) {
        pPlayer->OnActionButton(1);
        m_iActionReleased = 0;
    }
    if (m_iNextWeaponHeld != 0) {
        if (m_fNextWeaponTime > 0.0f) {
            m_fNextWeaponTime -= a_fDeltaTime;
        } else {
            m_fNextWeaponTime = 0.3f;
            if (pPlayer->CanSwitchWeapon()) {
                AWeaponManager::ms_pSingleton->SelectNext(pPlayer->m_iPlayerIndex);
                APlayerManager::ms_pSingleton->GetPlayer(pPlayer->m_iPlayerIndex)
                    ->SetWeapon(AWeaponManager::ms_pSingleton->GetCurrentSlot(pPlayer->m_iPlayerIndex));
            }
        }
    }
    if (m_iPreviousWeaponHeld != 0) {
        if (m_fPreviousWeaponTime > 0.0f) {
            m_fPreviousWeaponTime -= a_fDeltaTime;
        } else {
            m_fPreviousWeaponTime = 0.3f;
            if (pPlayer->CanSwitchWeapon()) {
                AWeaponManager::ms_pSingleton->SelectPrevious(pPlayer->m_iPlayerIndex);
                APlayerManager::ms_pSingleton->GetPlayer(pPlayer->m_iPlayerIndex)
                    ->SetWeapon(AWeaponManager::ms_pSingleton->GetCurrentSlot(pPlayer->m_iPlayerIndex));
            }
        }
    }
    ResetAxes();
}

void APlayerInputComponent::ResetAxes()
{
    m_vMovement = TVector2::VEC_ZERO;
    m_iNumMovements = 0;
}

void APlayerInputComponent::ClearShoulderHeld()
{
    m_iActionHeld = 0;
}

TVector2 GetStickAxes(TInputInterface::InputEvent *a_pEvent, TINT a_iDoodad)
{
    TVector2 oAxes;
    oAxes.x = a_pEvent->m_pSource->GetAxisFloat(a_iDoodad, 0);
    oAxes.y = -a_pEvent->m_pSource->GetAxisFloat(a_iDoodad, 1);
    return oAxes;
}


TINT APlayerInputComponent::HandleDoodad(TINT a_iDoodad, TInputInterface::InputEvent *a_pEvent)
{
    if (m_iEnabled == 0 || m_fMovementTime > 0.0f)
        return 0;

    if (m_iGrabbed != 0 && (TUINT)(a_iDoodad - 0x28) > 1U && a_iDoodad != 0x39) {
        if (a_iDoodad == 0x3A)
            m_iGrabbed = 0;
        return 0;
    }

    if (((APlayerEntity *)m_pOwner)->HasChains() && a_iDoodad != 0xF && a_iDoodad != 0x19 &&
        a_iDoodad != 0x39 && a_iDoodad != 0x29 && a_iDoodad != 0x28) {
        ((APlayerEntity *)m_pOwner)->StruggleAgainstChains();
        ResetAxes();
        return 0;
    }

    TVector2 oAxes = TVector2::VEC_ZERO;
    TINT iResult = 1;
    TBOOL bRepeat = TFALSE;
    TINT iPlayer = APlayerManager::ms_pSingleton->GetPlayerIndex(a_pEvent->m_pSource);

    switch (a_iDoodad) {
    case 0xF: {
        if (m_iUseCamera == 1) {
            m_vCameraForward = ACameraController::ms_pSingleton->m_pCamera->m_oMatrix.m_mMatrix.AsBasisVector3(BASISVECTOR_FORWARD);
            m_vCameraRight = ACameraController::ms_pSingleton->m_pCamera->m_oMatrix.m_mMatrix.AsBasisVector3(BASISVECTOR_RIGHT);
            m_vCameraForward.y = 0.0f;
            m_vCameraRight.y = 0.0f;
            m_vCameraForward.Normalize();
            m_vCameraRight.Normalize();
        }
        TVector2 oStick = GetStickAxes(a_pEvent, TInputDeviceController::STICK_LEFT);
        if (((APlayerEntity *)m_pOwner)->HasChains() && oStick.MagnitudeSq() > 0.0f) {
            m_iUseCamera = 1;
            ((APlayerEntity *)m_pOwner)->StruggleAgainstChains();
        }
        if (oStick.x != 0.0f) {
            oAxes.x += m_vCameraRight.x * oStick.x;
            oAxes.y += m_vCameraRight.z * oStick.x;
        }
        if (oStick.y != 0.0f) {
            oAxes.x += m_vCameraForward.x * oStick.y;
            oAxes.y += m_vCameraForward.z * oStick.y;
        }
        m_iNumMovements++;
        break;
    }

    case 0x19: {
        ACameraController *pCamera = ACameraController::ms_pSingleton;
        TVector2 oStick = GetStickAxes(a_pEvent, TInputDeviceController::STICK_RIGHT);
        pCamera->SetPan(oStick);
        break;
    }

    case 0x39:
        ANickToonsWorldState::ms_pSingleton->OpenPauseMenu(a_pEvent->m_pSource);
        ReleaseAllButtons();
        break;

    case 0x30:
        if (a_pEvent->m_eEventType == 0) {
            m_iJumpPressed = 1;
            m_iJumpHeld = 1;
        } else if (a_pEvent->m_eEventType == 1) {
            m_iJumpReleased = 1;
        }
        break;

    case 0x3C:
        if (a_pEvent->m_eEventType == 0) {
            AWeaponManager::ms_pSingleton->SelectNext(iPlayer);
            m_fNextWeaponTime = 0.3f;
            ACharacterHudElement *pHud = (ACharacterHudElement *)APlayerManager::ms_pSingleton->GetPlayer(iPlayer)->m_iHudElement;
            if (pHud != TNULL)
                pHud->ShowWeaponPictureHeld();
            ANickToonsWorldState::ms_pSingleton->StartPlayerHudFades(5);
        } else if (a_pEvent->m_eEventType == 1) {
            m_iNextWeaponHeld = 0;
            ACharacterHudElement *pHud = (ACharacterHudElement *)APlayerManager::ms_pSingleton->GetPlayer(iPlayer)->m_iHudElement;
            if (pHud != TNULL)
                pHud->ReleaseWeaponPicture();
            ANickToonsWorldState::ms_pSingleton->ShowHUD();
        }
        break;

    case 0x3D:
        if (a_pEvent->m_eEventType == 0) {
            AWeaponManager::ms_pSingleton->SelectPrevious(iPlayer);
            m_fPreviousWeaponTime = 0.3f;
            ACharacterHudElement *pHud = (ACharacterHudElement *)APlayerManager::ms_pSingleton->GetPlayer(iPlayer)->m_iHudElement;
            if (pHud != TNULL)
                pHud->ShowWeaponPictureHeld();
            ANickToonsWorldState::ms_pSingleton->StartPlayerHudFades(5);
        } else if (a_pEvent->m_eEventType == 1) {
            m_iPreviousWeaponHeld = 0;
            ACharacterHudElement *pHud = (ACharacterHudElement *)APlayerManager::ms_pSingleton->GetPlayer(iPlayer)->m_iHudElement;
            if (pHud != TNULL)
                pHud->ReleaseWeaponPicture();
            ANickToonsWorldState::ms_pSingleton->ShowHUD();
        }
        break;

    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
        if (a_pEvent->m_eEventType == 0) {
            if (m_iCommandHeld != 0) {
                switch (a_iDoodad) {
                case 0x10:
                    APlayerManager::ms_pSingleton->GetPlayer(iPlayer)->SwitchToPlayer(1);
                    break;
                case 0x12:
                    APlayerManager::ms_pSingleton->GetPlayer(iPlayer)->SwitchToPlayer(3);
                    break;
                case 0x11:
                    APlayerManager::ms_pSingleton->GetPlayer(iPlayer)->SwitchToPlayer(0);
                    break;
                case 0x13:
                    APlayerManager::ms_pSingleton->GetPlayer(iPlayer)->SwitchToPlayer(2);
                    break;
                }
            } else {
                if (((APlayerEntity *)m_pOwner)->CanSwapPlayer() != TTRUE)
                    return 0;
                switch (a_iDoodad) {
                case 0x10:
                    APlayerManager::ms_pSingleton->SwapPlayer(iPlayer, 1);
                    break;
                case 0x12:
                    APlayerManager::ms_pSingleton->SwapPlayer(iPlayer, 3);
                    break;
                case 0x11:
                    APlayerManager::ms_pSingleton->SwapPlayer(iPlayer, 0);
                    break;
                case 0x13:
                    APlayerManager::ms_pSingleton->SwapPlayer(iPlayer, 2);
                    break;
                }
                return 0;
            }
        } else if (a_pEvent->m_eEventType == 1) {
            APlayerManager::ms_pSingleton->GetPlayer(iPlayer)->SwitchToPlayer(5);
        }
        break;

    case 0x3B:
        if (a_pEvent->m_eEventType == 0) {
            ((APlayerEntity *)m_pOwner)->OnShieldButton(0, 1);
            m_iShieldHeld = 1;
        } else if (a_pEvent->m_eEventType == 1) {
            ((APlayerEntity *)m_pOwner)->OnShieldButton(1, 1);
            m_iShieldHeld = 0;
        }
        break;

    case 0x3E:
        if (a_pEvent->m_eEventType == 0) {
            m_iCommandPressed = 1;
            m_iCommandHeld = 1;
        } else if (a_pEvent->m_eEventType == 1) {
            m_iCommandReleased = 1;
            m_iCommandHeld = 0;
            APlayerManager::ms_pSingleton->GetPlayer(iPlayer)->SwitchToPlayer(5);
        }
        break;

    case 0x2E:
        if (a_pEvent->m_eEventType == 0) {
            m_iActionPressed = 1;
            m_iActionHeld = 1;
        } else if (a_pEvent->m_eEventType == 1) {
            m_iActionReleased = 1;
            m_iActionHeld = 0;
        }
        break;

    case 0x2F:
        if (a_pEvent->m_eEventType == 0) {
            m_iAttackPressed = 1;
            m_iAttackHeld = 1;
        } else if (a_pEvent->m_eEventType == 1) {
            m_iAttackReleased = 1;
            m_iAttackHeld = 0;
        }
        break;

    default:
        iResult = 0;
        break;
    }

    if (bRepeat)
        a_pEvent->StartRepeat();
    oAxes.ClampMagnitude(1.0f);
    m_vMovement += oAxes;
    return iResult;
}

// The original's .rodata has one more -1.0f after HandleDoodad's constants:
// the constant of a function the linker removed.
static TSTRIPPED TFLOAT APlayerInputComponent_StrippedNegOne() { return -1.0f; }

void APlayerInputComponent::SetOwner(void *a_pUnk)
{
}

void APlayerInputComponent::ReleaseAllButtons()
{
    if (m_iActionHeld == 1) {
        m_iActionReleased = 1;
        m_iActionHeld = 0;
    }
    if (m_iAttackHeld == 1) {
        m_iAttackReleased = 1;
        m_iAttackHeld = 0;
    }
    if (m_iShieldHeld == 1) {
        ((APlayerEntity *)m_pOwner)->OnShieldButton(1, 1);
        m_iShieldHeld = 0;
    }
    if (m_iCommandHeld == 1) {
        APlayerEntity *pPlayer = (APlayerEntity *)m_pOwner;
        m_iCommandHeld = 0;
        m_iCommandReleased = 1;
        if (pPlayer != TNULL)
            pPlayer->SwitchToPlayer(5);
    }
}
