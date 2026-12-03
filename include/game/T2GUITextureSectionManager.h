#ifndef GAME_T2GUITEXTURESECTIONMANAGER_H
#define GAME_T2GUITEXTURESECTIONMANAGER_H

#include "toshi/Defines.h"
#include "toshi/TTRB.h"
#include "game/TUnk7F2AECAC.h"

// The table of the GUI's texture sections (as OpenBarnyard's
// T2GUITextureSectionManager, without the option of giving it a TTRB). The
// code is in game/Unk7F2AEBC4.cpp.
class T2GUITextureSectionManager {
public:
    struct TRBHeader {
        TUnk7F2AECAC *m_pSections; // 0x0
        TINT m_iNumSections;       // 0x4
    };

    // Loads the file (data/gui/texsec.trb) and makes the materials.
    static TBOOL Open(const TCHAR *a_szFileName);
    static void Close();
    static TUnk7F2AECAC *GetTextureSection(const TCHAR *a_szSectionName);
    static void CreateMaterials();
    static void DestroyMaterials();
    static void UpdateMaterials();

    static TTRB *g_trb;
    static TRBHeader *g_defblock;
    static TUnk7F2AECAC *g_sections;
};

#endif
