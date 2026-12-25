#ifndef GAME_SAVELOAD_H
#define GAME_SAVELOAD_H

#include "game/ANTGameState.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TFile.h"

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
