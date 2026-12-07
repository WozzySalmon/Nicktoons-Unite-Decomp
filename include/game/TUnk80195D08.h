#ifndef GAME_TUNK80195D08_H
#define GAME_TUNK80195D08_H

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
    TUnk80195D08Entry(TINT a_iNumber, const TUnk80195D08Info &a_rcInfo) : m_iUnk0(a_iNumber), m_oUnk4(a_rcInfo) {}
    ~TUnk80195D08Entry() {}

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

    // The first entry with a_rKey's number.
    Iterator Find(const TUnk80195D08Entry &a_rKey)
    {
        TINT iStart = 0;
        TINT iEnd = Size() - 1;
        while (iStart <= iEnd) {
            TINT iMiddle = (iStart + iEnd) / 2;
            TINT iResult = a_rKey.m_iUnk0 - m_pData[iMiddle].m_iUnk0;
            if (iResult < 0) {
                iEnd = iMiddle - 1;
            } else if (iResult > 0) {
                iStart = iMiddle + 1;
            } else {
                for (iMiddle--; iMiddle >= iStart && m_pData[iMiddle].m_iUnk0 == a_rKey.m_iUnk0; iMiddle--)
                    ;
                Iterator oFound;
                oFound.m_iIndex = iMiddle + 1;
                oFound.m_poArray = this;
                return oFound;
            }
        }
        return End();
    }
};

class TUnk7F2AECAC;
TUnk7F2AECAC *Unk7F2AECAC(const TCHAR *a_szName) __asm__("GetTextureSection__26T2GUITextureSectionManagerPCc");

// The object in lbl_80195D08 (0x1C bytes): the table of the ten items
// (the names "GhostRat", "zombie", ... that fn_7F1C305C adds) and the
// current one.
class TUnk80195D08 : public TSingleton<TUnk80195D08> {
public:
    TUnk80195D08();
    virtual ~TUnk80195D08();

    // Fills the table.
    void Unk7F1C305C() __asm__("fn_7F1C305C");
    // The sub-quest tokens the four players hold.
    TINT Unk7F1C5084();
    void Unk7F1C50C4();
    // The icon of the current item, and its colour.
    TUnk7F2AECAC *Unk7F1C5104() __asm__("fn_7F1C5104");
    TINT Unk7F1C5268() __asm__("fn_7F1C5268");

    typedef TUnk80195D08Table::Iterator Iterator;

    // The entry at a_rIterator (null for the end).
    static TUnk80195D08Entry *Get(const Iterator &a_rIterator)
    {
        if (a_rIterator.m_iIndex < 0)
            return TNULL;
        return &a_rIterator.m_poArray->m_pData[a_rIterator.m_iIndex];
    }

    TUnk80195D08Table m_oUnk4; // 0x4
    TINT m_iUnk14;                     // 0x14: the current item, 11 for none
};

#endif
