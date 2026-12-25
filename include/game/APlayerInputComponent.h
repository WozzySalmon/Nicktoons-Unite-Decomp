#ifndef GAME_APLAYERINPUTCOMPONENT_H
#define GAME_APLAYERINPUTCOMPONENT_H

#include "game/ANTEntityComponent.h"
#include "toshi/TInputInterface.h"
#include "toshi/TVector2.h"
#include "toshi/TVector3.h"

// An entity component that turns the player's controller events into movement
// of its entity (0xA0 bytes). Its unit registers the class in game/
// Unk7F0BB4EC.cpp. The virtual functions keep the names of the slots they
// override in ANTEntityComponent; the rest keep their addresses' names.
class APlayerInputComponent : public ANTEntityComponent {
    TDECLARE_CLASS();

public:
    APlayerInputComponent();
    virtual ~APlayerInputComponent();

    virtual void Unk6();
    virtual void OnVisibilityChanged(TBOOL a_bVisible);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void SetOwner(void *a_pUnk);

    void ResetAxes();
    void ClearShoulderHeld();
    TINT HandleDoodad(TINT a_iDoodad, TInputInterface::InputEvent *a_pEvent);
    void ReleaseAllButtons();

    class AMotorComponent *m_pMotor; // 0x18
    TVector2 m_vMovement;               // 0x1C: movement, in the entity's ground plane
    TINT m_iJumpPressed;                   // 0x24
    TINT m_iJumpHeld;                   // 0x28
    TINT m_iJumpReleased;                   // 0x2C
    TINT m_iNumMovements;                   // 0x30: input counter
    TINT m_iCommandPressed;                   // 0x34
    TINT m_iCommandReleased;                   // 0x38
    TINT m_iCommandHeld;                   // 0x3C
    TINT m_iNextWeaponHeld;                   // 0x40: camera-left timer
    TINT m_iPreviousWeaponHeld;                   // 0x44: camera-right timer
    TINT m_iShieldHeld;                   // 0x48
    TINT m_iActionHeld;                   // 0x4C: shoulder-right held flag
    TINT m_iAttackHeld;                   // 0x50
    TINT m_iAttackPressed;                   // 0x54
    TINT m_iAttackReleased;                   // 0x58
    TINT m_iActionPressed;                   // 0x5C
    TINT m_iActionReleased;                   // 0x60
    TINT m_iGrabbed;                   // 0x64
    TINT m_iUseCamera;                   // 0x68: use the camera's stick directions
    TUINT8 m_aUnk6C[4];              // 0x6C
    TVector3 m_vCameraForward;               // 0x70: camera's forward direction
    TUINT8 m_aUnk7C[4];              // 0x7C
    TVector3 m_vCameraRight;               // 0x80: camera's right direction
    TUINT8 m_aUnk8C[4];              // 0x8C
    TFLOAT m_fNextWeaponTime;                 // 0x90: remaining camera-left time
    TFLOAT m_fPreviousWeaponTime;                 // 0x94: remaining camera-right time
    TFLOAT m_fMovementTime;                 // 0x98: remaining movement time
    TUINT8 m_aUnk9C[4];              // 0x9C..0x9F

    // Inlined (APlayerManager::AssignDevice clears it through it).
    TSTRIPPED void SetUnk64(TINT a_iValue);
};

inline void APlayerInputComponent::SetUnk64(TINT a_iValue)
{
    m_iGrabbed = a_iValue;
}

// A free function in this unit (it has no `this` argument).
TVector2 GetStickAxes(TInputInterface::InputEvent *a_pEvent, TINT a_iDoodad);

#endif
