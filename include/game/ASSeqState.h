#ifndef GAME_ASSEQSTATE_H
#define GAME_ASSEQSTATE_H

#include "toshi/TSingleton.h"
#include "game/ALetterBoxHudElement.h"
#include "game/ALoadingScreenState.h"
#include "game/ANTGameState.h"
#include "game/AGUIMessagePrompt.h"
#include "game/AHudTimer.h"
#include "game/T2GUIElement.h"
#include "game/ASSeq.h"
#include "toshi/TString8.h"

class TPString8;
class T2GUITextureSection;

extern TPString8 g_strDialogInputMap __asm__("g_strDialogInputMap");
extern TBOOL (*g_pfnIsVisible)(void *) __asm__("_12T2GUIElement.ms_pfnIsVisible");

// The scripted-sequence state (0x3AC bytes). Its constructor takes the
// sequence's name and a flag; the code is in src/game/ASSeqState.cpp (was
// game/Unk7F23D16C.cpp). The virtual overrides keep their parents' names.
// The other functions keep their addresses' names; those that are inline in
// the original are defined after the class.
class ASSeqState : public ANTGameState, public TSingleton<ASSeqState> {
    TDECLARE_CLASS();

public:
    ASSeqState(const TString8 &a_rName, TINT a_iUnk);
    virtual ~ASSeqState();

    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TBOOL OnDeviceRemoved(void *a_pUnk);
    virtual TBOOL IsMessageShown();
    virtual void ShowMessage(const TWCHAR *a_wszText, TFLOAT a_fTime, TINT a_iPriority);
    virtual void HideMessage();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    // Resets the four letterbox text slots (called when the sequence skips).
    void ClearTextSlots();
    void SetMode(TINT a_iMode);
    // Adds a character's portrait and the chapter title to the letterbox.
    void AddCharacter(TINT a_iCharacter, TINT a_iUnk);
    static T2GUITextureSection *GetPortrait(TINT a_iCharacter);
    const TCHAR *GetPortraitFile(TINT a_iCharacter);
    void SetVibrationDisabled(TINT a_iValue);

    virtual TINT CheckForControllerRemoval();

    // 0x58: the empty TSingleton base (the sequence state being played)
    TString8 m_strSequence;              // 0x5C
    ALetterBoxHudElement m_oLetterBox; // 0x68
    TINT m_iJustInserted;                  // 0xC0
    ASSeq *m_pSequence;                // 0xC4: the sequence being played
    TFLOAT m_fSavedFarClip;                // 0xC8
    TFLOAT m_fPlayTime;                // 0xCC
    AHudTimer m_oTimer;          // 0xD0
    TINT m_iSequenceMode;                 // 0x12C: the sequence mode (0 or 1)
    T2GUIElement *m_pLeftIcons;      // 0x130
    T2GUIElement *m_pRightIcons;      // 0x134
    TINT m_aiTextureLibraries[4];             // 0x138
    TINT m_aiPictureShown[4];             // 0x148
    T2GUIRectangle m_aPictures[4];      // 0x158
    T2GUIRectangle m_oCrossHair;         // 0x318
    TINT m_iClearsEnemies;                 // 0x388
    AGUIMessagePrompt *m_pPrompt;        // 0x38C
    TINT m_iStarted;                 // 0x390
    TINT m_iTextShown;                 // 0x394
    TINT m_iTextStays;                 // 0x398
    TFLOAT m_fSkipDelay;               // 0x39C
    TINT m_iSavedHudFlags;                 // 0x3A0
    TINT m_iWaitingForMusic;                 // 0x3A4
    TFLOAT m_fMusicWaitTime;               // 0x3A8
};

inline TINT ASSeqState::CheckForControllerRemoval() { return 1; }

#endif
