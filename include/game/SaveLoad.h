#ifndef GAME_SAVELOAD_H
#define GAME_SAVELOAD_H

#include "game/ANTGameState.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TFile.h"

struct TUnk7F23FA60Entry
{
    TCHAR m_szName[0x40]; // 0x00
    TINT m_iFlag;         // 0x40
};

struct TUnk7F23FA60Header
{
    TUINT8 m_aMagic[8];                 // 0x00
    TUINT8 m_aUnk8[4];                  // 0x08
    TUINT32 m_uiCount;                  // 0x0C
    TUnk7F23FA60Entry m_aEntries[64];  // 0x10
};

struct TUnk7F23FA60Unk4
{
    T2GenericDynamicVector m_oUnk0; // 0x00
    TUINT8 m_aUnk14[4];         // 0x14
    T2GenericDynamicVector m_oUnk18; // 0x18
    TUINT8 m_aUnk2C[4];             // 0x2C
    T2GenericDynamicVector m_oUnk30; // 0x30
    TUINT8 m_aUnk44[4];             // 0x44
    T2GenericDynamicVector m_oUnk48; // 0x48
};

struct TUnk7F23FA60Context
{
    TFile *m_pFile;             // 0x00
    TUnk7F23FA60Unk4 *m_pUnk4; // 0x04
    TINT m_iUnk8;               // 0x08
    TINT m_iState;              // 0x0C
    TUINT32 m_uiCount;          // 0x10
};

struct TUnk7F23FEntry48
{
    TUINT32 m_uiUnk0;     // 0x00
    TCHAR m_szName[0x40]; // 0x04
    TUINT32 m_uiUnk44;    // 0x44
};

struct TUnk7F23FEntry4C
{
    TUINT32 m_uiUnk0;     // 0x00
    TCHAR m_szName[0x40]; // 0x04
    TUINT32 m_uiUnk44;    // 0x44
    TUINT32 m_uiType;     // 0x48
};

// The save/load state. It adds the save-system operations to ANTGameState;
// the names after Unk26 are its slot numbers. The code is in
// src/game/SaveLoad.cpp.
class ASaveFile;

class SaveLoad : public ANTGameState {
    TDECLARE_CLASS();

public:
    // Inline (SaveLoadSKU's default constructor has it inlined; this unit's
    // copy was stripped).
    TSTRIPPED SaveLoad();
    // The constructor SaveLoadSKU's other constructor calls (its arguments
    // are still in place at the call; the save data is a guess).
    SaveLoad(ASaveFile *a_pSaveData, TBOOL a_bUnk);
    // Inline: SaveLoadSKU's destructor has it inlined, and this unit emits
    // it after its static initialiser.
    virtual ~SaveLoad() {}

    virtual void CheckCardAtStart() = 0;
    virtual void CheckCard() = 0;
    virtual void SaveOptions() = 0;
    virtual void LoadGame() = 0;
    virtual void LoadForNewGame() = 0;
    virtual void StartSaving() = 0;
    virtual void SaveGame() = 0;
    virtual void Unk34() {}
    virtual TINT GetResult() = 0;
};

inline SaveLoad::SaveLoad()
{
}

#endif
