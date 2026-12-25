#ifndef GAME_ACONTROLLERREMOVEDSTATE_H
#define GAME_ACONTROLLERREMOVEDSTATE_H

#include "game/AGameState.h"
#include "game/T2GUIElement.h"
#include "game/APlayerManager.h"
#include "game/AVibratorManager.h"
#include "game/AInGameMainMenuStateView.h"
#include "game/AGUIMessagePrompt.h"
#include "game/AInGameMainMenuState.h"
#include "game/AWorldStateView.h"
#include "game/APlayerEntity.h"
#include "game/ANickToonsWorldState.h"
#include "game/ALoadingScreenState.h"
#include "game/TLoadingCallback.h"
#include "toshi/TInputDeviceController.h"
#include "toshi/TInputGCDeviceController.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"


// The object whose destructor is fn_7F013530; its vtable is in this unit.
class TUnk7F013530Base {
public:
    TUINT32 m_auiUnk00[5]; // 0x0..0x13
};

class TUnk7F013530 : public TUnk7F013530Base {
public:
    virtual ~TUnk7F013530();
};

// The device list node walked by fn_7F013228 (AInputDeviceManager's
// m_oActiveDevices at 0xC).
struct AInputDeviceNode {
    AInputDeviceNode *m_pNext; // 0x0
    void *m_pUnk04;            // 0x4
    void *m_pUnk08;            // 0x8
};


// The two-word controller records in the state's list at 0x2C8.
struct AControllerRecord {
    AControllerRecord(TInputDeviceController *a_pDevice, TINT a_iUnk) : m_pDevice(a_pDevice), m_iState(a_iUnk) {}

    TInputDeviceController *m_pDevice; // 0x0
    TINT m_iState;                     // 0x4
};

// The state's list of up to 10 record pointers at 0x2C8: the index of the
// last item (-1 when empty), then the pointers. Its three functions are at
// the end of the state's unit, after AddController. The items are untyped
// pointers: AddController's record goes through a temporary (a conversion
// to void *) before PushBack, and the list's address is taken before the
// `new` in PushBack's argument.
class AControllerRecordList {
public:
    TINT Size() const;
    void *&At(TINT a_iIndex);
    // Past the 10th item only the index moves.
    void PushBack(void *const &a_rpItem);

    TINT m_iLast;          // 0x0
    void *m_apItems[10];   // 0x4
};

// The state shown while a controller is missing (0x2F4 bytes). The
// two-argument constructor and AddController are called by
// game/AGameState.cpp; the other names come from AGameState's slots or
// from this unit's function addresses.
class AControllerRemovedState : public AGameState {
    TDECLARE_CLASS();

public:
    // Only the create functions use it (inlined; the linker dropped the
    // out-of-line copy).
    AControllerRemovedState() TSTRIPPED;
    AControllerRemovedState(TINT a_iUnk1, TINT a_iUnk2);
    virtual ~AControllerRemovedState();

    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pInputEvent);
    virtual void OnInputEvent(const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL ProcessInactiveDeviceInput(const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL UpdatesWhilePaused();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();

    void AddController(TInputDeviceController *a_pDevice);

    TINT Unk7F013E48(TInputDeviceController *a_pDevice);
    TINT Unk7F013E50(TInputDeviceController *a_pDevice);
    TINT Unk7F013E58(TINT a_iValue);
    void ClearMessage(TINT a_iValue);
    void ShowReinsertMessage(TINT a_iValue, TINT a_iIndex, TINT a_iUnk);
    void ShowContinueMessage();
    void OnControllersBack();
    TINT GetControllerPort(TInputDeviceController *a_pDevice);

    AGUIMessagePrompt *m_pPrompt;       // 0x58
    T2GUIRectangle *m_pBackground;       // 0x5C
    TINT m_iKind;                // 0x60
    TINT m_iWasInGame;                // 0x64
    TUINT16 m_uiUnk68;            // 0x68
    TUINT8 m_aUnk6A[0x256];       // 0x6A..0x2BF
    TINT m_iResumesOnReturn;               // 0x2C0
    TINT m_iSoundWasPaused;               // 0x2C4
    AControllerRecordList m_oRecords;  // 0x2C8
};

inline AControllerRemovedState::AControllerRemovedState() { m_oRecords.m_iLast = -1; }
inline TBOOL AControllerRemovedState::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent) { return TTRUE; }
inline void AControllerRemovedState::OnInputEvent(const TInputInterface::InputEvent *a_pInputEvent) {}
inline TBOOL AControllerRemovedState::ProcessInactiveDeviceInput(const TInputInterface::InputEvent *a_pInputEvent) { return TTRUE; }
inline TBOOL AControllerRemovedState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent) { return TTRUE; }
inline TBOOL AControllerRemovedState::UpdatesWhilePaused() { return TTRUE; }

// Helpers in this source file, named after their first address.
ADeviceCommand MakeNoDeviceCommand(void *a_pInputEvent);
TBOOL HasFreePlayer(TObject *a_pDevice);
TBOOL TryJoin(TObject *a_pDevice, AInGameMainMenuState *a_pState);
ADeviceCommand MakeCommand(TInputDevice *a_pDevice);
void RumbleAllDevices();
void RumblePlayer(TINT a_iController);
void RumbleDevice(TObject *a_pDevice);
void *Begin(void *a_pOut, void *a_pHead);
void End(AInputDeviceNode **a_pOut, AInputDeviceNode *a_pEnd);

#endif
