#ifndef GAME_ANICKTOONSWORLDSTATE_H
#define GAME_ANICKTOONSWORLDSTATE_H

#include "game/ANTWorldGameState.h"
#include "toshi/TSingleton.h"
#ifdef ANICKTOONSWORLDSTATE_SOURCE
#include "game/ALoadingScreenState.h"
#endif
#include "game/AHudElement.h"
#include "toshi/TInputDeviceController.h"
#include "game/APlayerManager.h"
#include "game/AInputDeviceManager.h"

// The object at ANickToonsWorldState+0x64 (named after one of its
// functions); its functions keep their addresses' names. Its 0x14-byte
// data base is followed by a vtable whose slot 11 the world state calls.
class ACameraControllerViewData {
public:
    TUINT8 m_aUnk00[0x14];
};

// The first eleven slots of lbl_80052D98 (the world object's vtable at
// ACameraControllerView+0x14), each named after the function in that slot. Only
// slot 11 is called here; the others are declared to keep the slot numbers.
class ACameraControllerViewVTable : public ACameraControllerViewData {
public:
    virtual ~ACameraControllerViewVTable(); // slot 1 (fn_7F070468): the world state deletes it
    virtual void Delete__7TObject() = 0; // slot 2
    virtual void SetActorName(const TCHAR *a_szName) = 0; // slot 3
    virtual void Unk7F0846D4() = 0;  // slot 4
    virtual void Unk7F0729AC() = 0;  // slot 5
    virtual void Unk7F07169C() = 0;  // slot 6
    virtual void Unk7F085E9C() = 0;  // slot 7
    virtual void Unk7F083348() = 0;  // slot 8
    virtual void Unk7F23A158() = 0;  // slot 9
    virtual void Unk7F08621C() = 0;  // slot 10
    virtual void Unk7F0705A8(TFLOAT a_fDeltaTime) = 0;  // slot 11: the world state passes its frame time
};

class ACameraControllerView : public ACameraControllerViewVTable {
public:
    void TurnCamera(TFLOAT a_fValue) __asm__("TurnCamera__17ACameraControllerf");
    void TiltCamera(TFLOAT a_fValue) __asm__("TiltCamera__17ACameraControllerf");
    void MoveForward(TFLOAT a_fValue) __asm__("MoveForward__17ACameraControllerf");
    void MoveRight(TFLOAT a_fValue) __asm__("MoveRight__17ACameraControllerf");
    void MoveBack(TFLOAT a_fValue) __asm__("MoveBack__17ACameraControllerf");
    void MoveLeft(TFLOAT a_fValue) __asm__("MoveLeft__17ACameraControllerf");

    TUINT8 m_aUnk18[0x148]; // 0x18
    TINT m_iUnk160;        // 0x160
    TUINT8 m_aUnk164[0x14]; // 0x164..0x177
    TINT m_iUnk178;        // 0x178
};

// A pair of values that fn_7F06F36C builds from an input event. The
// original copies the pair with word loads and stores, so the fields are
// unions and its copy constructor copies the words.
class AStickAxes {
public:
    AStickAxes() {}
    AStickAxes(const AStickAxes &a_rOther)
        : m_uiUnk0(a_rOther.m_uiUnk0), m_uiUnk4(a_rOther.m_uiUnk4) {}

    union {
        TFLOAT m_fX;  // 0x0
        TUINT32 m_uiUnk0;
    };
    union {
        TFLOAT m_fY;  // 0x4
        TUINT32 m_uiUnk4;
    };
};

// Singletons the world state's command handler uses, with only what it
// calls (AInputDeviceManager is in its own header).

class TPString8;
class ASoundBankView;

class ASoundManagerView {
public:
    // The vtable slots the front end calls. Declared pure so this unit's
    // users don't emit a second copy of the manager's vtable.
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;

    void PlayCue(TINT a_iValue) __asm__("PlayCue__13ASoundManageri");
    void PauseCategory(TPString8 *a_pName, TINT a_iUnk) __asm__("PauseCategory__13ASoundManagerRC9TPString8i");
    void PauseAllCues(TINT a_iUnk) __asm__("PauseAllCues__13ASoundManageri");
    TINT IsPaused() __asm__("IsPaused__13ASoundManager");
    // Used by AApplication.
    TBOOL Load(const TCHAR *a_szFile) __asm__("Load__13ASoundManagerPCc");
    void UpdateSampleFrequencies(ASoundBankView *a_pUnk) __asm__("UpdateSampleFrequencies__13ASoundManagerP10ASoundBank");

    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static ASoundManagerView *GetSingleton() { return ms_pSingleton; }
    static ASoundManagerView *ms_pSingleton __asm__("_t10TSingleton1Z13ASoundManager.ms_pSingleton");
};

// ANickToonsWorldState is 0x12C bytes; the fields the functions in
// game/ANickToonsWorldState.cpp use are declared. The virtual overrides are
// in the same order as the inherited slots (AGameState's, then
// ANTGameState's); GetClass and the destructor come from TDECLARE_CLASS and
// ANTWorldGameState.
class T2GUIRectangle;
class ANickToonsWorldState : public ANTWorldGameState, public TSingleton<ANickToonsWorldState> {
    TDECLARE_CLASS();

public:
    ANickToonsWorldState();
    virtual ~ANickToonsWorldState();

    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent); // fn_7F06F144, in game/ANTWorldGameState.cpp
    virtual TBOOL OnDeviceRemoved(void *a_pUnk);
    virtual TBOOL OnDeviceInserted(void *a_pUnk);
    virtual void HideMessage();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnResume(AGameState *a_pPreviousState);
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT CheckForControllerRemoval();
    virtual TINT PauseOnControllerReinserted();
    virtual TBOOL OnPlayerDeviceRemoved(TInputDevice *a_pDevice);

    // Non-virtual members, named after their addresses.
    TBOOL OpenPauseMenu(TInputDevice *a_pDevice) __asm__("OpenPauseMenu__15AWorldStateViewP12TInputDevice");
    void StartPlayerHudFades(TINT a_iValue) __asm__("StartPlayerHudFades__15AWorldStateViewi");
    void ShowHUD() __asm__("ShowHUD__15AWorldStateView");
    TBOOL HandleCameraSticks(const TInputInterface::InputEvent *a_pEvent);
    TBOOL HandleCameraCommand(TINT a_iCommand);
    void UpdateCamera(TFLOAT a_fDeltaTime);
    TBOOL OnAllPlayersDead(TInputDevice *a_pDevice);
    TBOOL OnEscortFailed(TInputDevice *a_pDevice);
    TBOOL OnOutOfLives(TInputDevice *a_pDevice);
    void FadeOutHUD();
    void UpdateFadeToBlack(TFLOAT a_fDeltaTime);
    void UpdateFadeFromBlack(TFLOAT a_fDeltaTime);
    // Uses only the singleton; AInputMap's combo passes 0 (unused).
    static TBOOL EndLevelCommand(TINT a_iUnused);
    void CreateLivesHUD();
    void CreateScrewHUD();
    void StartOpeningSequence();
    void TriggerEntitiesNamed(const TCHAR *a_szName);
    void TriggerRoomEntities();
    void AssignFirstDevice();
    static AStickAxes GetStickAxes(ANTWorldGameState *a_pState,
                                        const TInputInterface::InputEvent *a_pEvent,
                                        TINT a_iDoodad);

    // 0x5C: the empty TSingleton base still takes 4 bytes
    AHudElement *m_pCounterHud;  // 0x60
    ACameraControllerView *m_pViewport; // 0x64
    TINT m_iUnk68;          // 0x68
    TFLOAT m_fPlayTime;        // 0x6C
    TFLOAT m_fUnk70;        // 0x70
    TINT m_iQuitLevel;          // 0x74
    TINT m_iUnk78;          // 0x78
    TFLOAT m_fFade;        // 0x7C
    TINT m_iFadeMode;          // 0x80
    TFLOAT m_fUnk84;        // 0x84
    TINT m_iLevelCompleted;          // 0x88
    TINT m_iRestartLevel;          // 0x8C
    TINT m_iShowWeaponUpgrades;          // 0x90
    TINT m_iUnk94;          // 0x94
    TINT m_iUnk98;          // 0x98
    TFLOAT m_fEndDelay;        // 0x9C
    TINT m_iUpgradesShown;          // 0xA0
    TINT m_iScoresShown;          // 0xA4
    TINT m_iSavedHudFlags;          // 0xA8
    void *m_pLivesHud;         // 0xAC
    void *m_pScrew;         // 0xB0
#ifdef ANICKTOONSWORLDSTATE_SOURCE
    T2GUIRectangle m_oUnkB4; // 0xB4
#else
    TUINT8 m_aUnkB4[0x70]; // 0xB4: T2GUIRectangle
#endif
    TINT m_iUnk124;        // 0x124
    TUINT8 m_aUnk128[4];   // 0x128..0x12B
};

#endif
