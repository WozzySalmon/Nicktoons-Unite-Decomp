#ifndef GAME_AMAINMENUSCREEN_H
#define GAME_AMAINMENUSCREEN_H

#include "toshi/Defines.h"
#include "toshi/TInputInterface.h"
#include "game/ATaggedText.h"

class AFrontEndMainMenuState;
class AGUIMenu;
class T2GUIElement;

// The base of the front end's menu screens (code in game/AMainMenuScreen.cpp;
// each screen is a source file of its own before game/AGameLoader.cpp).
// Its data comes before the virtual functions, so GCC puts the vtable
// pointer at 0x14. The virtual functions keep their slot numbers.
class AMainMenuScreen {
public:
    // What a menu entry's callback gets in some screens: the entry's
    // number sets the screen's step (m_iStep).
    struct Entry {
        AMainMenuScreen *m_pScreen;
        TINT m_iIndex;
    };

    // a_iNumItems: the menu's entries (no menu when 0).
    AMainMenuScreen(AFrontEndMainMenuState *a_pState, TINT a_iNumItems);

    // Builds the menu again with a_iNumItems entries.
    void RebuildMenu(TINT a_iNumItems);
    // Hands the main menu to a_pNext and deletes this screen.
    void SwitchTo(AMainMenuScreen *a_pNext);
    // Starts (1) or stops the front end's music.
    void SetMenuMusic(TINT a_iOn);

    AFrontEndMainMenuState *m_pState; // 0x0
    AGUIMenu *m_pMenu;            // 0x4
    TINT m_iStep;                    // 0x8: -1 at first (slot 10 sets it)
    T2GUIElement *m_pElement;       // 0xC: the menu's GUI element
    TINT m_iHintText;                    // 0x10: 2 at first (the menu's text set)

    virtual ~AMainMenuScreen();
    // Colours the menu and loads its text.
    virtual void Open();
    virtual void Close() = 0;
    // Passes the command on to the screen (its menu, normally).
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent) = 0;
    // Passes the event on to the screen's menu.
    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pEvent);
    virtual void OnInputEvent(const TInputInterface::InputEvent *a_pEvent);
    virtual void Update(TFLOAT a_fDeltaTime) = 0;
    virtual void OnActivate() = 0;
    virtual void OnDeactivate() = 0;
    virtual TBOOL HasIdleTimeout();
    virtual void SetStep(TINT a_iStep);
    virtual TBOOL HasScrollText();
};

// The first screen of the main menu (0x20 bytes, game/AMainMenuStartScreen.cpp):
// three entries (text 0x119, 0xFA and 0x10F); each sets m_iStep to the
// step Update takes next.
class AMainMenuStartScreen : public AMainMenuScreen {
public:
    AMainMenuStartScreen(AFrontEndMainMenuState *a_pState);
    virtual ~AMainMenuStartScreen();
    virtual void Open();
    virtual void Close();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TBOOL HasIdleTimeout() { return TTRUE; }

    TINT m_iUnk18;          // 0x18
    AMainMenuStartScreen *m_pSelf;  // 0x1C: the entries' callbacks get its address
};

class ACreditsLine;
class T2GUIFont;

// Steps through the credits' line styles (game/ACreditsScreen.cpp's table).
class ACreditsStyles {
public:
    enum { NUM_LINES = 251 };

    ACreditsStyles();
    // The next line's style (0 to 2).
    const TINT *Next();
    TBOOL IsDone();

    TINT m_iIndex; // 0x0

    static const TINT ms_aiStyles[NUM_LINES];
};

// The credits (0x90 bytes, game/ACreditsScreen.cpp): 20 lines reused as they
// scroll up, text 0x425 onwards. When they end (or on command 1 or 7) it
// goes back to the first screen if a_bToFirst, else to AExtrasScreen.
class ACreditsScreen : public AMainMenuScreen {
public:
    struct Style {
        T2GUIFont *m_pFont;
        TFLOAT m_fSpacing;
    };

    ACreditsScreen(AFrontEndMainMenuState *a_pState, TBOOL a_bToFirst);
    virtual ~ACreditsScreen();
    virtual void Open();
    virtual void Close();
    virtual void OnDeactivate();
    virtual void OnActivate();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    // Leaves the credits.
    void Leave();
    virtual void Update(TFLOAT a_fDeltaTime);

    ACreditsLine *m_apLines[20]; // 0x18
    TINT m_iLine;                // 0x68: the newest line
    ACreditsStyles m_oStyles;      // 0x6C
    Style m_aStyles[3];          // 0x70
    TINT m_iText;                // 0x88: the newest line's text
    TBOOL m_bToFirst;            // 0x8C
};

// A screen with two entries (0x30 bytes, game/AExtrasScreen.cpp): text 0x103
// opens AMoviesScreen, text 0x101 the credits; it goes back to the first
// screen when the menu closes.
class AExtrasScreen : public AMainMenuScreen {
public:
    AExtrasScreen(AFrontEndMainMenuState *a_pState);
    virtual ~AExtrasScreen();
    virtual void Open();
    virtual void Close();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnDeactivate();
    virtual void OnActivate();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);

    Entry m_aEntries[3]; // 0x18: entry 0 has no menu entry
};

// A screen with three entries (0x30 bytes, game/AUnlocksScreen.cpp): texts
// 0x104, 0x107 and 0x108; as many are enabled as the save data has bits
// set in ASaveFileData::m_uiUnkCC. It goes back to
// AExtrasScreen when the menu closes.
class AUnlocksScreen : public AMainMenuScreen {
public:
    AUnlocksScreen(AFrontEndMainMenuState *a_pState);
    virtual ~AUnlocksScreen();
    virtual void Open();
    virtual void Close();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnDeactivate();
    virtual void OnActivate();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);

    Entry m_aEntries[3]; // 0x18
};

struct AButtonHintTexts;
class AButtonHintRow;

// A picture gallery (abstract, game/AGalleryScreen.cpp): commands 1 and 6 step
// through a_uiNumPictures pictures named "<prefix><number>_NTSC", shown
// through the main menu's SetPicture; command 2 leaves.
class AGalleryScreen : public AMainMenuScreen {
public:
    AGalleryScreen(AFrontEndMainMenuState *a_pState, TINT a_iText, TUINT a_uiNumPictures, const TCHAR *a_szPrefix);
    virtual ~AGalleryScreen();
    virtual void Open();
    virtual void Close();
    virtual void Update(TFLOAT a_fDeltaTime) = 0;
    virtual void OnDeactivate();
    virtual void OnActivate();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    // Shows the current picture.
    void ShowPicture();

    TUINT m_uiPicture;       // 0x18: counts down from the last picture
    TINT m_iText;            // 0x1C
    TUINT m_uiNumPictures;   // 0x20
    const TCHAR *m_szPrefix; // 0x24
};

// The concept-art gallery (0x2C bytes, game/AConceptArtScreen.cpp): 50 pictures
// and a caption (text record 5).
class AConceptArtScreen : public AGalleryScreen {
public:
    AConceptArtScreen(AFrontEndMainMenuState *a_pState);
    virtual ~AConceptArtScreen();
    virtual void Update(TFLOAT a_fDeltaTime);
    // Makes the caption.
    void CreateCaption(AButtonHintTexts a_oText);

    AButtonHintRow *m_pCaption; // 0x28
};

class AGUIMenuToggle;

// An on/off option screen (0x30 bytes, game/AUnlockOptionScreen.cpp): texts 0x104
// (0x106 and 0x105 for its two values) and 0x167 (leave). The value is
// g_iUseCutsceneModels, which the playable characters read to pick their model.
class AUnlockOptionScreen : public AMainMenuScreen {
public:
    AUnlockOptionScreen(AFrontEndMainMenuState *a_pState);
    virtual ~AUnlockOptionScreen();
    virtual void Open();
    // Shows the stored value.
    void ShowValue();
    virtual void Close();
    virtual void Update(TFLOAT a_fDeltaTime);
    // Stores the toggle's value.
    void StoreValue();
    virtual void OnDeactivate();
    virtual void OnActivate();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);

    AGUIMenuToggle *m_pToggle;   // 0x18
    Entry m_aEntries[1];       // 0x1C: the toggle's callback data
    AUnlockOptionScreen *m_pSelf;     // 0x24: the leave entry's callback data
    TINT m_iUnk28;             // 0x28
    TINT m_iOldValue;          // 0x2C: the toggle's value when the screen opened
};

// The movies screen (0x44 bytes, game/AMoviesScreen.cpp): four entries
// (texts 0x111 to 0x114), each playing a movie; any button but 0x10 to 0x13
// stops it.
class AMoviesScreen : public AMainMenuScreen {
public:
    AMoviesScreen(AFrontEndMainMenuState *a_pState);
    virtual ~AMoviesScreen();
    virtual void Open();
    virtual void Close();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnDeactivate();
    virtual void OnActivate();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);

    Entry m_aEntries[5]; // 0x18: 1 to 4 are the entries' callback data
    TINT m_iMovie;       // 0x40: the chosen movie (1 to 4)
};

// The options screen (0x60 bytes, game/AOptionsScreen.cpp): four on/off
// options (texts 0x109, 0x10A, 0x10C and 0x10D; 0x156 and 0x157 for their
// values) and leave (0x167). The options change as the toggles do; closing
// the menu puts the old values back. Both go back to AUnlocksScreen.
class AOptionsScreen : public AMainMenuScreen {
public:
    AOptionsScreen(AFrontEndMainMenuState *a_pState);
    virtual void Open();
    virtual ~AOptionsScreen();
    // Shows the options' values.
    void ShowValues();
    // Sets the options from the toggles.
    void StoreValues();
    virtual void Close();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnDeactivate();
    virtual void OnActivate();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);

    AGUIMenuToggle *m_apToggles[4]; // 0x18
    Entry m_aEntries[4];          // 0x28: the toggles' callback data
    AOptionsScreen *m_pSelf;        // 0x48: the leave entry's callback data
    TINT m_iUnk4C;                // 0x4C
    TINT m_aiOldValues[4];        // 0x50: the toggles' values when the screen opened
};

class ASaveFile;

// The save-slot screens' base (game/ASaveSlotScreen.cpp): a menu of the three
// slots of a_pMemory's save data, each showing its level, its icon and
// two numbers. Choosing a slot stores its number in m_iSlot and calls
// OnSlotChosen. When the menu closes, it deletes a_pMemory and goes back to
// ASaveLoadScreen. With a_bDisableEmpty, empty slots can't be chosen.
class ASaveSlotScreen : public AMainMenuScreen {
public:
    ASaveSlotScreen(AFrontEndMainMenuState *a_pState, ASaveFile *a_pMemory, TBOOL a_bDisableEmpty);
    virtual void Open();
    virtual ~ASaveSlotScreen();
    virtual void Close();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void OnDeactivate();
    virtual void OnActivate();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    // The chosen slot is m_iSlot.
    virtual void OnSlotChosen() = 0;

    // Shows the empty slots as empty.
    void MarkEmptySlots();

    ASaveFile *m_pMemory;  // 0x18
    TINT m_iSlot;             // 0x1C
    TUINT8 m_aUnk20[0xC0];    // 0x20
    Entry m_aEntries[3];      // 0xE0
    TBOOL m_bDisableEmpty;    // 0xF8
    ATaggedText m_aTexts[4]; // 0xFC: the entries' texts
};

// The save screen (0x308 bytes, game/ASaveGameScreen.cpp, title text 0xF6):
// after asking (text 0x3D8 for an empty slot, 0x3D9 to overwrite), it
// saves the game into the chosen slot and writes the save data through
// ASavePrompt.
class ASaveGameScreen : public ASaveSlotScreen {
public:
    ASaveGameScreen(AFrontEndMainMenuState *a_pState, ASaveFile *a_pMemory);
    virtual ~ASaveGameScreen();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Open();
    virtual void OnSlotChosen();

    TINT m_iAnswer;      // 0x2FC: the question's answer
    TINT m_iSaveAnswer;  // 0x300: ASavePrompt's result
    TINT m_iSlotState;   // 0x304: the slot's state before saving
};

// The load screen (0x2FC bytes, game/ALoadGameScreen.cpp, title text 0x11C):
// empty slots can't be chosen. Choosing a slot loads it; a slot that was
// never played starts a new game (ALevelSelectScreen otherwise).
class ALoadGameScreen : public ASaveSlotScreen {
public:
    ALoadGameScreen(AFrontEndMainMenuState *a_pState, ASaveFile *a_pMemory);
    virtual ~ALoadGameScreen();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Open();
    virtual void OnSlotChosen();
};

class AGUIFadingPicture;

// The level picker (0x58 bytes, game/ALevelSelectScreen.cpp), opened after a slot
// is loaded: pages of four levels (title text 0x11A), up to the last one
// the save has reached, with an arrow above and below when there are more.
// Choosing a level starts it (level 0 starts 0xE); leaving goes back to
// the load screen.
class ALevelSelectScreen : public AMainMenuScreen {
public:
    ALevelSelectScreen(AFrontEndMainMenuState *a_pState, ASaveFile *a_pMemory);
    virtual ~ALevelSelectScreen();
    virtual void Open();
    virtual void Close();
    virtual void OnDeactivate();
    virtual void OnActivate();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual void OnInputEvent(const TInputInterface::InputEvent *a_pEvent);
    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pEvent);

    // Up (0x10) and down (0x11) turn the page at its ends; TTRUE: the menu
    // handles the command.
    TBOOL HandleCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    // Builds the page's entries.
    void BuildPage();
    // Down: TTRUE if the next level is on this page.
    TBOOL IsNextLevelOnPage();
    // Shows the page from a_iFirst, with the first (a_bAtTop) or last entry
    // selected.
    void ShowPage(TINT a_iFirst, TBOOL a_bAtTop);
    // Up: TTRUE if the previous level is on this page.
    TBOOL IsPreviousLevelOnPage();
    // Makes the two arrows.
    void CreateArrows();
    // Deletes the arrows.
    void DeleteArrows();

    Entry m_aEntries[4];             // 0x18: the entries' callback data (screen, level)
    TINT m_iSelected;                // 0x38
    TINT m_iFirst;                   // 0x3C: the page's first level
    TINT m_iLevel;                   // 0x40: the chosen level (-1: none)
    TINT m_iUnk44;                   // 0x44
    TINT m_iNumShown;                // 0x48: the page's entries that can be chosen
    AGUIFadingPicture *m_apArrows[2];     // 0x4C: up, down
    ASaveFile *m_pMemory;         // 0x54
};

// The save/load screen (0x2C bytes, game/ASaveLoadScreen.cpp): two entries,
// save (text 0xF6) and load (0x11C), under the title 0xF5. Each makes new
// save data (m_pMemory) and opens a save/load object on it, which reports
// the next step to this screen when it is done. With a_bCheck, the save
// entry's step (2) starts at once.
class ASaveLoadScreen : public AMainMenuScreen {
public:
    ASaveLoadScreen(AFrontEndMainMenuState *a_pState, TBOOL a_bCheck);
    virtual void Open();
    virtual ~ASaveLoadScreen();
    virtual void Close();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    // Makes slot 0 of m_pMemory the game's save data.
    void UseSlotZero();
    // 9: asks (text 0x3CC) into m_iAnswer; 10: deletes m_pMemory and
    // starts a new game. Other steps are only stored.
    virtual void SetStep(TINT a_iStep);
    virtual void Update(TFLOAT a_fDeltaTime);
    // Deletes m_pMemory.
    void DeleteMemory();
    virtual void OnActivate();
    virtual void OnDeactivate();

    TINT m_iUnk18;              // 0x18
    ASaveLoadScreen *m_pSelf;      // 0x1C: the entries' callbacks get its address
    ASaveFile *m_pMemory;    // 0x20
    TINT m_iSaveAnswer;         // 0x24: ASavePrompt's result
    TINT m_iAnswer;             // 0x28: the question's answer
};

#endif
