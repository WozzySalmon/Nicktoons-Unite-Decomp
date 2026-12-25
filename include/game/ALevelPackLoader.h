#ifndef GAME_ALEVELPACKLOADER_H
#define GAME_ALEVELPACKLOADER_H

#include "toshi/Defines.h"
#include "toshi/T2DynamicVector.h"

class TFile;

// The names in a pack's header: the terrain sections it holds.
struct ALevelPackSection {
    TCHAR m_szName[0x40]; // 0x00
    TINT m_iOptional;     // 0x40: 1: only wanted when everything is loaded
};

struct ALevelPackHeader {
    TUINT8 m_aMagic[8];              // 0x00: "NTA-File"
    TUINT8 m_aUnk8[4];               // 0x08
    TUINT32 m_uiCount;               // 0x0C
    ALevelPackSection m_aEntries[64]; // 0x10
};

// The world's lists a pack adds to (ALevelPackLists in game/ALevelWorld.h,
// seen as untyped vectors).
struct ALevelPackListsView {
    T2GenericDynamicVector m_oModels;           // 0x00
    TUINT8 m_aUnk14[4];                         // 0x14
    T2GenericDynamicVector m_oKeyLibraries;     // 0x18
    TUINT8 m_aUnk2C[4];                         // 0x2C
    T2GenericDynamicVector m_oTextureLibraries; // 0x30
    TUINT8 m_aUnk44[4];                         // 0x44
    T2GenericDynamicVector m_oTerrainSections;  // 0x48
};

// What stands before each file in a pack.
struct ALevelPackFile {
    TUINT32 m_uiSize;     // 0x00
    TCHAR m_szName[0x40]; // 0x04
    TUINT32 m_uiPadding;  // 0x44: bytes to skip before the file
};

struct ALevelPackModel : public ALevelPackFile {
    TUINT32 m_uiType;     // 0x48: 1: only wanted when everything is loaded
};

// Loads a level's asset pack (an "NTA-File": texture libraries, keyframe
// libraries, models and terrain in one file), a part with each Update.
class ALevelPackLoader {
public:
    ALevelPackLoader();
    // Declared: the loading world's delete tests the pointer first.
    ~ALevelPackLoader() {}

    // a_bLoadAll also loads what the level normally loads from its own
    // folder; a_bNow loads the whole pack before returning.
    void Open(const TCHAR *a_szFileName, struct ALevelPackLists *a_pLists, TBOOL a_bLoadAll, TBOOL a_bNow);
    // Loads the next part; TTRUE when the pack is finished.
    TBOOL Update();
    void LoadModelPart();
    void LoadModel();
    void LoadTextures();
    void LoadKeyLibraries();
    void LoadTerrain();

    TFile *m_pFile;                 // 0x00
    ALevelPackListsView *m_pLists;  // 0x04
    TINT m_iLoadAll;                // 0x08
    TINT m_iState;                  // 0x0C
    TUINT32 m_uiNumModels;          // 0x10
};

#endif
