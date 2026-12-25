#ifndef GAME_AANIMATIONEVENTSVIEW_H
#define GAME_AANIMATIONEVENTSVIEW_H

#include "toshi/Defines.h"

class AAnimationBreakpointFrame;

// One 0x14-byte animation event in the list the c_r_hand listener receives
// (the count is at the start of the list, so the first event begins at +4).
// The first word is the event's type; type 2 carries a breakpoint pointer.
class AAnimationEventView {
public:
    TINT m_iType; // 0x0
    TUINT8 m_aUnk4[0x8]; // 0x4..0xB
    AAnimationBreakpointFrame *m_pBreakpoint; // 0xC (list + 0x10)
    TUINT8 m_aUnk10[0x4]; // 0x10..0x13
};

// The list passed as the third argument of the TGenericListener callback.
// AAnimationEventList::Size reads its count; the records follow it at 0x14-byte strides.
class AAnimationEventsView {
public:
    TINT m_iCount; // 0x0
    AAnimationEventView m_aEntries[1]; // 0x4..

    TINT GetCount() __asm__("Size__19AAnimationEventList");
};

#endif
