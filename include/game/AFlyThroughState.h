#ifndef GAME_AFLYTHROUGHSTATE_H
#define GAME_AFLYTHROUGHSTATE_H

#include "game/AApplication.h"
#include "game/AGoddardSaveState.h"
#include "game/ALetterBoxHudElement.h"
#include "game/APlayerEntity.h"
#include "game/ANTGameState.h"
#include "game/AHudElementManager.h"
#include "game/AVibrationManager.h"
#include "game/ACameraController.h"
#include "game/AProjectileManager.h"
#include "game/AFreeCamera.h"
#include "game/ANTEntityManager.h"
#include "game/AEnemyManager.h"
#include "game/ALevelPieceManager.h"
#include "game/APlayerManager.h"
#include "game/AEffectManagers.h"
#include "toshi/TPString8.h"

class APropFlyThroughTrigger;

// The state's 0x58..0x64 fields. Its inline constructor writes the float
// and assigns the pooled string after the ANTGameState constructor and the
// vtable pointer are written, before the HUD element is constructed.
class AFlyStringStorage {
public:
    AFlyStringStorage(TFLOAT a_fTime, const TPString8 &a_rString)
        : m_fTimeLeft(a_fTime)
    {
        m_String = a_rString;
    }

    TFLOAT m_fInputDelay; // 0x58
    TFLOAT m_fTimeLeft; // 0x5C
    TPString8 m_String; // 0x60
};

// The fly-through camera state (0xC8 bytes). It follows a path for a time
// and fades the screen in and out, using the state's colour index. The code
// is in src/game/AFlyThroughState.cpp.
class AFlyThroughState : public ANTGameState {
    TDECLARE_CLASS();

public:
    // APropFlyThroughTrigger starts it with its "CameraAnim" and "Duration".
    AFlyThroughState(APropFlyThroughTrigger *a_pTrigger, const TPString8 &a_rCameraAnim, TFLOAT a_fDuration);
    virtual ~AFlyThroughState();

    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual TBOOL OnDeviceRemoved(void *a_pDevice);
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT CheckForControllerRemoval();

    void SetVibrationAllowed(TINT a_iValue);

    AFlyStringStorage m_oFlyThrough;  // 0x58
    ALetterBoxHudElement m_Hud; // 0x64
    APropFlyThroughTrigger *m_pTrigger; // 0xBC: told when the state ends
    TINT m_iFailed;              // 0xC0
    TINT m_iSavedHudFlags;              // 0xC4
};

inline TINT AFlyThroughState::CheckForControllerRemoval() { return 1; }

#endif
