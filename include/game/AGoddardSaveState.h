#ifndef GAME_AGODDARDSAVESTATE_H
#define GAME_AGODDARDSAVESTATE_H

#include "game/AApplication.h"
#include "game/ANTGameState.h"
#include "toshi/TPString8.h"
#include "toshi/TString16.h"
#include "game/AQuestionDialogState.h"
#include "game/SaveLoadSKU.h"

class AGoddardSaveState;

// The input-map manager (AApplication.cpp's AInputMapManagerView); GetInputMap takes
// the pooled string by value (a pointer to the caller's TPString8).
class AInputMapManagerView {
public:
    static AInputMapManagerView *ms_pSingleton __asm__("_t10TSingleton1Z16AInputMapManager.ms_pSingleton");
    void *GetInputMap(const TPString8 &a_rName) __asm__("FindMap__16AInputMapManagerRC9TPString8");
    // Pushes and pops the input map around a game state.
    void PushInputMap(void *a_pUnk) __asm__("PushInputMap__16AInputMapManagerP9AInputMap");
    void PopInputMap() __asm__("PopInputMap__16AInputMapManager");
    // AInputMapManager's string-to-ID lookups (OpenBarnyard).
    TINT GetCommandCode(const TPString8 &a_rName) __asm__("GetCommandCode__16AInputMapManagerRC9TPString8");
    TINT GetDoodadFromKey(const TPString8 &a_rName) __asm__("GetDoodadFromKey__16AInputMapManagerRC9TPString8");
};

// The slot list the save state pushes while it is saving (0xB4 bytes).
class ASlotSave : public SaveLoadSKU {
public:
    ASlotSave(AGoddardSaveState *a_pState, ASaveFile *a_pMemory);
    virtual ~ASlotSave();
    virtual void OnRemoval();

    AGoddardSaveState *m_pSaveState;
    ASaveFile *m_pSaveFile;
};

// The menu that asks where to save (0xB4 bytes, constructor fn_7F00F70C).
// 0xB4 bytes: the slot-select state's TMalloc(0xB4) before fn_7F00F70C
// proves this size; the members beyond the parent are not read here.
class ASavePrompt : public SaveLoadSKU {
public:
    // Code in game/ASavePrompt.cpp: *a_pAnswer becomes 1, 2 (result -8) or
    // 0 when the base is done.
    ASavePrompt(TINT *a_pAnswer, ASaveFile *a_pMemory);
    virtual ~ASavePrompt();
    virtual void OnRemoval();

    TINT *m_pAnswerAC;        // 0xAC
    ASaveFile *m_pMemoryB0;// 0xB0
};

class ASaveLoadScreen;

// The object the main menu's save/load screen (ASaveLoadScreen) opens for
// its save entry (0xB4 bytes, game/AFrontEndSaveCheck.cpp): when the base is
// done, the screen goes to the step for its result, or (result 1) to the
// save screen ASaveGameScreen.
class AFrontEndSaveCheck : public SaveLoadSKU {
public:
    AFrontEndSaveCheck(ASaveLoadScreen *a_pScreen, ASaveFile *a_pMemory);
    virtual void OnRemoval();
    virtual ~AFrontEndSaveCheck();

    ASaveLoadScreen *m_pScreen;   // 0xAC
    ASaveFile *m_pMemory;   // 0xB0
};

// The state that saves and loads a Goddard game (0x6C bytes). Its own
// functions keep their addresses' names. The code is in
// src/game/AGoddardSaveState.cpp.
class AGoddardSaveState : public ANTGameState {
    TDECLARE_CLASS();

public:
    AGoddardSaveState();
    virtual ~AGoddardSaveState();

    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    void StartSave();
    void SetStep(TINT a_iStep);
    void DeleteMemory();
    void SetOpener(TINT a_iUnk);

    TINT m_iStep;                 // 0x58
    ASaveFile *m_pSaveFile;       // 0x5C
    TINT m_iPromptAnswer;                // 0x60
    TINT m_iPanel;                // 0x64
    TINT m_iQuestionAnswer;                // 0x68
};

#endif
