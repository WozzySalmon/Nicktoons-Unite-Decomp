#ifndef GAME_AFLYTHROUGHSTATE_H
#define GAME_AFLYTHROUGHSTATE_H

#include "game/AApplication.h"
#include "game/AGoddardSaveState.h"
#include "game/ALetterBoxHudElement.h"
#include "game/APlayerEntity.h"
#include "game/ANTGameState.h"
#include "game/TUnk7F0154C0.h"
#include "game/AVibrationManager.h"
#include "game/TUnk80195960.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195670.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk80195AE0.h"
#include "game/TUnk80195C50.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195D30.h"
#include "toshi/TPString8.h"

class APropFlyThroughTrigger;

// The state's 0x58..0x64 fields. Its inline constructor writes the float
// and assigns the pooled string after the ANTGameState constructor and the
// vtable pointer are written, before the HUD element is constructed.
class AFlyStringStorage {
public:
    AFlyStringStorage(TFLOAT a_fTime, const TPString8 &a_rString)
        : m_fUnk5C(a_fTime)
    {
        m_String = a_rString;
    }

    TFLOAT m_fUnk58; // 0x58
    TFLOAT m_fUnk5C; // 0x5C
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
    virtual TBOOL OnDeviceRemoved(void *a_pUnk);
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT CheckForControllerRemoval();

    void SetVibrationAllowed(TINT a_iValue);

    AFlyStringStorage m_Unk58;  // 0x58
    ALetterBoxHudElement m_Hud; // 0x64
    APropFlyThroughTrigger *m_pTrigger; // 0xBC: told when the state ends
    TINT m_iUnkC0;              // 0xC0
    TINT m_iUnkC4;              // 0xC4
};

inline TINT AFlyThroughState::CheckForControllerRemoval() { return 1; }

#endif
