#ifndef GAME_TUNK7F02F0BCARRAY_H
#define GAME_TUNK7F02F0BCARRAY_H

#include "toshi/Defines.h"
#include "toshi/T2Vector.h"
#include "game/TUnk801956A0.h"

// A command plus the three fields the manager adds to it.
struct TUnk7F02E34CEntry : public TUnkCommand {
    TUnkCommand GetCommand() const { return *this; }
    // Sets the command part and returns a copy of it (nobody reads it).
    TUnkCommand Set(const TUnkCommand &a_rCommand)
    {
        m_iUnk00 = a_rCommand.m_iUnk00;
        m_iUnk04 = a_rCommand.m_iUnk04;
        m_iCommand = a_rCommand.m_iCommand;
        m_pUnk0C = a_rCommand.m_pUnk0C;
        return *this;
    }
    void SetCommand(TUnkCommand a_oCommand) { Set(a_oCommand); }
    // The defaults: a command from no device, then 5, 4 and 0.
    TUnk7F02E34CEntry()
    {
        ClearCommand(this);
        m_i10 = 5;
        m_i14 = 4;
        m_i18 = 0;
    }
    ~TUnk7F02E34CEntry() {}
    TUnk7F02E34CEntry &operator=(const TUnk7F02E34CEntry &a_rOther)
    {
        Set(a_rOther);
        m_i10 = a_rOther.m_i10;
        m_i14 = a_rOther.m_i14;
        m_i18 = a_rOther.m_i18;
        return *this;
    }
    TBOOL IsSet() const { return m_i10 != 5 && m_i14 != 4; }
    void Reset()
    {
        m_i10 = 5;
        m_i14 = 4;
        m_i18 = 0;
    }
    TINT m_i10; // 5
    TINT m_i14; // 4
    TINT m_i18; // 0
};

// The command queue's arrays. Clear, PushBack, Begin, End and Erase are
// game/TUnk801956B4.cpp's copies; IsEmpty and Back are game/AApplication.cpp's.
typedef T2Vector<TUnk7F02E34CEntry, 4> TUnk7F02F0BCArray;

#endif
