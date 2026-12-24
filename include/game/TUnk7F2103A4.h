#ifndef GAME_TUNK7F2103A4_H
#define GAME_TUNK7F2103A4_H

#include "toshi/T2Vector.h"

// One line of a text record: the input command whose button it shows, the
// line's locale string and its scale.
struct TUnk7F2103A4Line {
    TINT m_iCommand;  // 0x0
    TINT m_iStringId; // 0x4
    TFLOAT m_fScale;  // 0x8
};

// The 0x40-byte text record (up to five lines) that GetMenuText fills for
// TUnk7F20EFA4::SetScrollText and TUnk7F2034D0 (callers copy it whole).
struct TUnk7F2103A4 : public T2Vector<TUnk7F2103A4Line, 5> {
};

// Adds the lines of text record a_uiIndex (0 to 5, from the table
// g_aMenuTexts in game/TUnk7F2034D0.cpp) to a_pText; TFALSE for another index.
TBOOL GetMenuText(TUINT a_uiIndex, TUnk7F2103A4 *a_pText);

#endif
