#ifndef GAME_T2GUITEXTURESECTIONMANAGER_H
#define GAME_T2GUITEXTURESECTIONMANAGER_H

#include "toshi/Defines.h"
#include "toshi/TTRB.h"
#include "game/T2GUITextureSection.h"

// The table of the GUI's texture sections (as OpenBarnyard's
// T2GUITextureSectionManager, without the option of giving it a TTRB). The
// code is in game/T2GUITextureSectionManager.cpp.
class T2GUITextureSectionManager {
public:
    struct TRBHeader {
        T2GUITextureSection *m_pSections; // 0x0
        TINT m_iNumSections;       // 0x4
    };

    // Loads the file (data/gui/texsec.trb) and makes the materials.
    static TBOOL Open(const TCHAR *a_szFileName);
    static void Close();
    static T2GUITextureSection *GetTextureSection(const TCHAR *a_szSectionName);
    static void CreateMaterials();
    static void DestroyMaterials();
    static void UpdateMaterials();

    static TTRB *g_trb;
    static TRBHeader *g_defblock;
    static T2GUITextureSection *g_sections;
};

#endif
