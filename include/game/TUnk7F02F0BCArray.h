#ifndef GAME_TUNK7F02F0BCARRAY_H
#define GAME_TUNK7F02F0BCARRAY_H

#include "toshi/Defines.h"
#include "game/TUnk801956A0.h"

// A command plus the three fields the manager adds to it.
struct TUnk7F02E34CEntry : public TUnkCommand {
    // The defaults: a command from no device, then 5, 4 and 0.
    void Init()
    {
        ClearCommand(this);
        m_i10 = 5;
        m_i14 = 4;
        m_i18 = 0;
    }
    ~TUnk7F02E34CEntry() {}
    void SetCommand(TUnkCommand a_oCommand) { *(TUnkCommand *)this = TUnkCommand(a_oCommand); }
    TINT m_i10; // 5
    TINT m_i14; // 4
    TINT m_i18; // 0
};

struct TUnk7F02F0BCArray;

struct TUnk7F02F1F0Tag {};

struct TUnk7F02F1DCIterator {
    TUnk7F02F1DCIterator() {}
    TUnk7F02F1DCIterator(TUnk7F02F0BCArray *a_pArray);
    TUnk7F02F1DCIterator(TUnk7F02F0BCArray *a_pArray, TUnk7F02F1F0Tag);
    TINT m_iIndex;               // 0x0
    TUnk7F02F0BCArray *m_pArray; // 0x4

    TBOOL operator!=(const TUnk7F02F1DCIterator &a_rOther) const
    {
        return m_iIndex != a_rOther.m_iIndex || m_pArray != a_rOther.m_pArray;
    }
    TBOOL operator==(const TUnk7F02F1DCIterator &a_rOther) const
    {
        return m_iIndex == a_rOther.m_iIndex && m_pArray == a_rOther.m_pArray;
    }

    void Unk7F02F204(TUnk7F02F0BCArray *a_pArray, const TUnkCommand *a_pCommand, TINT a_iIndex); // fn_7F02F204
};

struct TUnk7F02F0BCArray {
    TINT m_iCount;                      // 0x0
    TUnk7F02E34CEntry m_aEntries[4];    // 0x4, 0x1C bytes each

    void Unk7F02F0BC();                                     // fn_7F02F0BC
    void Unk7F02F170(const TUnk7F02E34CEntry &a_rEntry);     // fn_7F02F170
    // Inline accessors kept out of line in game/AApplication.cpp's unit.
    TBOOL IsEmpty() __asm__("fn_7F006238");
    TUnk7F02E34CEntry &Back() __asm__("fn_7F006248");
};

#endif
