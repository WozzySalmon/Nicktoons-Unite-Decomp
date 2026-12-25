#ifndef GAME_ASUBQUESTITEMMANAGER_H
#define GAME_ASUBQUESTITEMMANAGER_H

#include "toshi/Defines.h"
#include "toshi/TArray.h"
#include "toshi/TSortedArray.h"
#include "toshi/TSingleton.h"

// A name and a colour: the 8 bytes of a table entry.
struct ASubquestItemInfo {
    ASubquestItemInfo() : m_szName(TNULL), m_uiColour(0) {}

    const char *m_szName; // 0x0: the name
    TUINT m_uiColour;      // 0x4: the colour (0xRRGGBBAA)
};

// An entry of the table (0xC bytes), sorted by its number.
struct ASubquestItem {
    ASubquestItem() {}
    ASubquestItem(TINT a_iNumber) : m_iNumber(a_iNumber) {}
    ASubquestItem(TINT a_iNumber, const ASubquestItemInfo &a_rcInfo) : m_iNumber(a_iNumber), m_oInfo(a_rcInfo) {}
    ~ASubquestItem() {}
    // Member by member: the info's two words are then copied after the
    // number is stored (ASubquestItemManager::InitItems's inserts).
    ASubquestItem &operator=(const ASubquestItem &a_rcOther)
    {
        m_iNumber = a_rcOther.m_iNumber;
        m_oInfo = a_rcOther.m_oInfo;
        return *this;
    }

    TINT m_iNumber;             // 0x0
    ASubquestItemInfo m_oInfo; // 0x4
};

// Orders the entries by their numbers.
struct ASubquestItemSort {
    TINT operator()(const ASubquestItem &a_rcA, const ASubquestItem &a_rcB) const
    {
        return a_rcA.m_iNumber - a_rcB.m_iNumber;
    }
};

// The table: an array kept sorted by the entries' numbers.
class ASubquestItemTable : public TSortedArray<ASubquestItem, ASubquestItemSort> {
public:
    ASubquestItemTable(TINT a_iGrowSize, TINT a_iSize)
        : TSortedArray<ASubquestItem, ASubquestItemSort>(a_iGrowSize, a_iSize)
    {
    }
};

class T2GUITextureSection;
T2GUITextureSection *T2GUITextureSectionManager_GetTextureSection(const TCHAR *a_szName) __asm__("GetTextureSection__26T2GUITextureSectionManagerPCc");

// The object in ASubquestItemManager::ms_pSingleton (0x1C bytes): the table of the ten items
// (the names "GhostRat", "zombie", ... that ASubquestItemManager::InitItems adds) and the
// current one.
class ASubquestItemManager : public TSingleton<ASubquestItemManager> {
public:
    ASubquestItemManager();
    virtual ~ASubquestItemManager();

    // Fills the table.
    void InitItems();
    // The sub-quest tokens the four players hold.
    TINT GetTokenTotal();
    void ClearTokens();
    // The icon of the current item, and its colour.
    T2GUITextureSection *GetIcon();
    TINT GetIconColour();

    typedef ASubquestItemTable::Iterator Iterator;

    ASubquestItemTable m_oItems; // 0x4
    TINT m_iCurrentItem;                     // 0x14: the current item, 11 for none
};

#endif
