#ifndef GAME_ASUBQUESTITEMMANAGER_H
#define GAME_ASUBQUESTITEMMANAGER_H

#include "toshi/Defines.h"
#include "toshi/TArray.h"
#include "toshi/TSortedArray.h"
#include "toshi/TSingleton.h"

// A name and a colour: the 8 bytes of a table entry.
struct TUnk80195D08Info {
    TUnk80195D08Info() : m_pUnk0(TNULL), m_uiUnk4(0) {}

    const char *m_pUnk0; // 0x0: the name
    TUINT m_uiUnk4;      // 0x4: the colour (0xRRGGBBAA)
};

// An entry of the table (0xC bytes), sorted by its number.
struct TUnk80195D08Entry {
    TUnk80195D08Entry() {}
    TUnk80195D08Entry(TINT a_iNumber) : m_iUnk0(a_iNumber) {}
    TUnk80195D08Entry(TINT a_iNumber, const TUnk80195D08Info &a_rcInfo) : m_iUnk0(a_iNumber), m_oUnk4(a_rcInfo) {}
    ~TUnk80195D08Entry() {}
    // Member by member: the info's two words are then copied after the
    // number is stored (ASubquestItemManager::InitItems's inserts).
    TUnk80195D08Entry &operator=(const TUnk80195D08Entry &a_rcOther)
    {
        m_iUnk0 = a_rcOther.m_iUnk0;
        m_oUnk4 = a_rcOther.m_oUnk4;
        return *this;
    }

    TINT m_iUnk0;             // 0x0
    TUnk80195D08Info m_oUnk4; // 0x4
};

// Orders the entries by their numbers.
struct TUnk80195D08EntrySort {
    TINT operator()(const TUnk80195D08Entry &a_rcA, const TUnk80195D08Entry &a_rcB) const
    {
        return a_rcA.m_iUnk0 - a_rcB.m_iUnk0;
    }
};

// The table: an array kept sorted by the entries' numbers.
class TUnk80195D08Table : public TSortedArray<TUnk80195D08Entry, TUnk80195D08EntrySort> {
public:
    TUnk80195D08Table(TINT a_iGrowSize, TINT a_iSize)
        : TSortedArray<TUnk80195D08Entry, TUnk80195D08EntrySort>(a_iGrowSize, a_iSize)
    {
    }
};

class T2GUITextureSection;
T2GUITextureSection *Unk7F2AECAC(const TCHAR *a_szName) __asm__("GetTextureSection__26T2GUITextureSectionManagerPCc");

// The object in lbl_80195D08 (0x1C bytes): the table of the ten items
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

    typedef TUnk80195D08Table::Iterator Iterator;

    TUnk80195D08Table m_oUnk4; // 0x4
    TINT m_iUnk14;                     // 0x14: the current item, 11 for none
};

#endif
