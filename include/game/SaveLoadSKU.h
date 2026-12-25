#ifndef GAME_SAVELOADSKU_H
#define GAME_SAVELOADSKU_H

#include "game/SaveLoad.h"
#include "game/GCSaveLoadState.h"

class AButtonHint;
class ASaveFile;
class T2GUIRectangle;
class T2GUITextBox;
class T2GUIFont;

// The GameCube's save/load state (0xAC bytes): it loads the memory card's
// icon and banner pictures, shows the save messages in a text box and runs
// the memory-card jobs. Its virtual functions after SaveLoad's start one
// operation each. The code is in src/game/SaveLoadSKU.cpp.
class SaveLoadSKU : public SaveLoad {
    TDECLARE_CLASS();

public:
    TSTRIPPED SaveLoadSKU();
    SaveLoadSKU(ASaveFile *a_pSaveData, TBOOL a_bBackground);
    virtual ~SaveLoadSKU();

    // Passes the command to the job.
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    // Start an operation (modes 0, 1, 6, 4, 2, 3 and 6).
    virtual void CheckCardAtStart();
    virtual void CheckCard();
    virtual void SaveOptions();
    virtual void LoadGame();
    virtual void LoadForNewGame();
    virtual void StartSaving();
    virtual void SaveGame();
    virtual TINT GetResult();

    // Cancels and deletes the job (AApplication).
    void CancelJob();
    // Shows a message for a_fTime seconds (TNULL hides it).
    void ShowText(const TWCHAR *a_wszText, TFLOAT a_fTime);
    // Fills the save file's comment and its icon and banner pictures.
    void FillSaveComment();
    // Unmounts the card if the callbacks said so.
    void UnmountIfNeeded();
    void SetTextVisible(TBOOL a_bVisible);
    // (The jobs' "mode is 3 or 4" tests compare twice, which an inline
    // getter gives; a direct read is folded into one range test. The
    // out-of-line copy this unit emits was dead-stripped.)
    TSTRIPPED TINT GetMode();
    void SetTextTime(TFLOAT a_fTime);

    // The memory-card callbacks: they ask for the card to be unmounted.
    static void OnCardMounted(TINT a_iChannel, TINT a_iResult);
    static void OnCardDetached();

    static TUINT8 ms_aWorkArea[]; // the memory-card library's

private:
    // Loads a whole file into an aligned buffer.
    void LoadFile(const TCHAR *a_szFileName, void **a_ppData, TUINT *a_puiSize);

public:
    TINT m_iMode;                  // 0x58: 7 when idle
    GCSaveLoadState *m_pJob;       // 0x5C
    T2GUITextBox *m_pText;         // 0x60
    T2GUIFont *m_pFont;         // 0x64
    TFLOAT m_fTextScale;           // 0x68
    TFLOAT m_fTextTime;            // 0x6C
    ASaveFile *m_pSaveData;     // 0x70
    TINT m_iResult;                // 0x74: the operation's result (the menus switch on it)
    void *m_pBanner;               // 0x78
    TUINT m_uiBannerSize;          // 0x7C
    void *m_pIcon;                 // 0x80
    TUINT m_uiIconSize;            // 0x84
    TBOOL m_bUnmount;              // 0x88
    TINT m_iUnmountResult;         // 0x8C
    TINT m_iCardSize;                 // 0x90
    TINT m_iSectorSize;                 // 0x94
    TINT m_iFileNumber;                 // 0x98
    TINT m_iFreeBytes;                 // 0x9C
    TINT m_iFreeFiles;                 // 0xA0
    T2GUIRectangle *m_pBackground;   // 0xA4
    AButtonHint *m_pButtonHint;        // 0xA8

    static SaveLoadSKU *ms_pSingleton;
};

inline SaveLoadSKU::SaveLoadSKU() : m_pSaveData(TNULL)
{
}

inline TINT SaveLoadSKU::GetMode()
{
    return m_iMode;
}

#endif
