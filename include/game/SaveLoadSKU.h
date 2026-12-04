#ifndef GAME_SAVELOADSKU_H
#define GAME_SAVELOADSKU_H

#include "game/SaveLoad.h"

class TUnk7F203B2C;
class TUnk7F240314;
class TUnk7F2AE5C0;
class TUnk7F2AE940;
class TUnk801956C0;

// A memory-card job state of game/Unk7F24187C.cpp (GCSaveLoadState's
// class): it runs one save or load operation; SaveLoadSKU::OnUpdate updates
// it until it returns TNULL. Not decompiled yet.
class GCSaveLoadState : public ANTGameState {
public:
    virtual ~GCSaveLoadState();
    // Runs a step and returns the state to run next.
    virtual GCSaveLoadState *Unk27(TFLOAT a_fDeltaTime); // vtable 0xE0
    // Cancels the operation.
    virtual void Unk28(); // vtable 0xE8
};

// The memory-card job (0x7C bytes) every operation makes: it reads the mode
// from SaveLoadSKU's m_iMode.
class TUnk7F24187C : public GCSaveLoadState {
public:
    TUnk7F24187C() __asm__("fn_7F24187C");

    TUINT8 m_aUnk58[0x24]; // 0x58
};

// The GameCube's save/load state (0xAC bytes): it loads the memory card's
// icon and banner pictures, shows the save messages in a text box and runs
// the memory-card jobs. Its virtual functions after SaveLoad's start one
// operation each. The code is in src/game/SaveLoadSKU.cpp.
class SaveLoadSKU : public SaveLoad {
    TDECLARE_CLASS();

public:
    TSTRIPPED SaveLoadSKU();
    SaveLoadSKU(TUnk7F240314 *a_pSaveData, TBOOL a_bBackground);
    virtual ~SaveLoadSKU();

    // Passes the command to the job.
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    // Start an operation (modes 0, 1, 6, 4, 2, 3 and 6).
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual TINT Unk35();

    // Cancels and deletes the job (AApplication).
    void Unk7F241110();
    // Shows a message for a_fTime seconds (TNULL hides it).
    void ShowText(const TWCHAR *a_wszText, TFLOAT a_fTime);
    // Fills the save file's comment and its icon and banner pictures.
    void Unk7F241544();
    // Unmounts the card if the callbacks said so.
    void Unk7F24168C();
    void SetTextVisible(TBOOL a_bVisible);
    void SetTextTime(TFLOAT a_fTime);

    // The memory-card callbacks: they ask for the card to be unmounted.
    static void Unk7F2416D4(TINT a_iChannel, TINT a_iResult);
    static void Unk7F241704();

private:
    // Loads a whole file into an aligned buffer.
    void LoadFile(const TCHAR *a_szFileName, void **a_ppData, TUINT *a_puiSize);

public:
    TINT m_iMode;                  // 0x58: 7 when idle
    GCSaveLoadState *m_pJob;       // 0x5C
    TUnk7F2AE940 *m_pText;         // 0x60
    TUnk801956C0 *m_pFont;         // 0x64
    TFLOAT m_fTextScale;           // 0x68
    TFLOAT m_fTextTime;            // 0x6C
    TUnk7F240314 *m_pSaveData;     // 0x70
    TINT m_iResult;                // 0x74: the operation's result (the menus switch on it)
    void *m_pBanner;               // 0x78
    TUINT m_uiBannerSize;          // 0x7C
    void *m_pIcon;                 // 0x80
    TUINT m_uiIconSize;            // 0x84
    TBOOL m_bUnmount;              // 0x88
    TINT m_iUnmountResult;         // 0x8C
    TINT m_iUnk90;                 // 0x90
    TINT m_iUnk94;                 // 0x94
    TINT m_iUnk98;                 // 0x98
    TINT m_iUnk9C;                 // 0x9C
    TINT m_iUnkA0;                 // 0xA0
    TUnk7F2AE5C0 *m_pBackground;   // 0xA4
    TUnk7F203B2C *m_pUnkA8;        // 0xA8

    static SaveLoadSKU *ms_pSingleton;
};

inline SaveLoadSKU::SaveLoadSKU() : m_pSaveData(TNULL)
{
}

#endif
