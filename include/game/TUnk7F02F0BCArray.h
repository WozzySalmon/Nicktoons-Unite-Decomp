#ifndef GAME_TUNK7F02F0BCARRAY_H
#define GAME_TUNK7F02F0BCARRAY_H

#include "toshi/Defines.h"
#include "toshi/T2Vector.h"
#include "game/AInputDeviceManager.h"

// A command plus the three fields the manager adds to it.
struct TUnk7F02E34CEntry : public ADeviceCommand {
    // By value: the copy is made before the assignment's.
    void SetCommand(ADeviceCommand a_oCommand) { ADeviceCommand::operator=(a_oCommand); }
    // The defaults: a command from no device, then 5, 4 and 0.
    TUnk7F02E34CEntry()
    {
        ClearCommand(this);
        m_i10 = 5;
        m_i14 = 4;
        m_i18 = 0;
    }
    ~TUnk7F02E34CEntry() {}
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
// game/AJoinManager.cpp's copies; IsEmpty and Back are game/AApplication.cpp's.
typedef T2Vector<TUnk7F02E34CEntry, 4> TUnk7F02F0BCArray;

#endif
