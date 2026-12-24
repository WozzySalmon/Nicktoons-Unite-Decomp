#ifndef GAME_AINGAMEOPTIONSSCREEN_H
#define GAME_AINGAMEOPTIONSSCREEN_H

#include "game/AInGameMenuScreen.h"
#include "game/AGoddardSaveState.h"

class AGUIMenuSlider;
class AGUIMenuToggle;

// The in-game options screen (0x150 bytes, game/Unk7F1CAEC0.cpp): two
// sliders (volume), two on/off entries and a quit entry. Its vtable is
// lbl_80099180; the name is its constructor's address.
class AInGameOptionsScreen;
class AGUIFadingText;
struct TUnk7F1CBB30Entry {
    AInGameOptionsScreen *m_pScreen;
};

class AInGameOptionsScreen : public AInGameMenuScreen {
public:
    AInGameOptionsScreen(AInGameMainMenuState *a_pState, TINT a_iFlag);
    virtual ~AInGameOptionsScreen();
    virtual void Open();
    virtual void Close();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pEvent);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();

    // Callbacks of the entries (r3 is the screen, as the entry's data).
    static void BackCallback(TUnk7F1CBB30Entry *a_pEntry);
    TFLOAT GetSoundVolume();
    TFLOAT GetMusicVolume();
    void PlayVolumeSound();
    void ShowEntries(TINT a_bShow);
    void OnQuestionDone(TINT a_iFlag);
    void SetSpeakerOption(TINT a_iMode);
    void UpdateSpeakerOption();
    // The vibration option: a_iValue 0 switches it on, 1 off (for this
    // screen's controller when 0x144 is set, else for all of them).
    void SetVibrationOption(TINT a_iValue, TINT a_iUnk, TINT a_bNoTest);
    // Sets the vibration of this screen's controller.
    void SetControllerVibration(TINT a_bOff);
    // Shows the vibration option's state.
    void UpdateVibrationOption();

    AInGameOptionsScreen *m_pSelf;    // 0x120
    AGUIMenuSlider *m_pUnk124;  // 0x124: the "InGame" sounds' volume
    AGUIMenuSlider *m_pUnk128;  // 0x128: the music's volume
    AGUIMenuToggle *m_pUnk12C;  // 0x12C
    AGUIMenuToggle *m_pUnk130;  // 0x130
    TFLOAT m_fUnk134;         // 0x134
    TFLOAT m_fUnk138;         // 0x138
    TFLOAT m_fUnk13C;         // 0x13C
    TINT m_iUnk140;           // 0x140
    TINT m_iUnk144;           // 0x144
    TINT m_iUnk148;           // 0x148
    TINT m_iUnk14C;           // 0x14C
};

// The save/load object the options screen opens (0xB0 bytes, vtable
// lbl_80099050).
class TUnk7F1CBA30 : public SaveLoadSKU {
public:
    TUnk7F1CBA30(AInGameOptionsScreen *a_pScreen);
    virtual ~TUnk7F1CBA30();
    virtual void OnRemoval();

    AInGameOptionsScreen *m_pScreen; // 0xAC
};

// The in-game menu's second screen (0x1BC bytes, vtable lbl_80099278;
// named after its constructor, fn_7F1CD46C).
class TUnk7F1CD46C : public AInGameMenuScreen {
public:
    TUnk7F1CD46C(AInGameMainMenuState *a_pState, TINT a_iFlag);
    virtual ~TUnk7F1CD46C();
    virtual void Open();
    virtual void Close();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TBOOL Unk12();

    // Callbacks (the screen is the entry's data).
    static void OnEntry0(TUnk7F1CBB30Entry *a_pEntry);
    static void OnEntry1(TUnk7F1CBB30Entry *a_pEntry);

    TUnk7F1CD46C *m_pSelf;       // 0x120
    TINT m_iUnk124;              // 0x124
    AGUIFadingText *m_pUnk128;     // 0x128: the message
    TFLOAT m_fUnk12C;            // 0x12C
    TINT m_iUnk130;              // 0x130
    TWCHAR m_wszUnk134[0x40];    // 0x134: the player's name line
    TINT m_iUnk1B4;              // 0x1B4
    TINT m_iUnk1B8;              // 0x1B8
};

// The in-game menu's third screen (vtable lbl_80099358; named after its
// constructor, fn_7F1CDE44).
class TUnk7F1CDE44 : public AInGameMenuScreen {
public:
    TUnk7F1CDE44(AInGameMainMenuState *a_pState);
    virtual ~TUnk7F1CDE44();
    virtual void Open();
    virtual void Close();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void OnInputEvent(const TInputInterface::InputEvent *a_pEvent);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();

    static void OnEntry0(TUnk7F1CBB30Entry *a_pEntry);
    static void OnEntry1(TUnk7F1CBB30Entry *a_pEntry);
    static void OnEntry2(TUnk7F1CBB30Entry *a_pEntry);
    // A stand-in for a function the original linker removed: its 1.0f and
    // 0.0f are the last constants in TUnk7F1CDE44.cpp's .rodata.
    static TFLOAT UnkStripped(TFLOAT a_fValue) TSTRIPPED;

    TUnk7F1CDE44 *m_pSelf;       // 0x120
    T2GUIElement *m_pUnk124;   // 0x124
};

#endif
