#ifndef GAME_ABUTTONHINTTEXTS_H
#define GAME_ABUTTONHINTTEXTS_H

#include "toshi/T2Vector.h"

// One line of a text record: the input command whose button it shows, the
// line's locale string and its scale.
struct AButtonHintText {
    TINT m_iCommand;  // 0x0
    TINT m_iStringId; // 0x4
    TFLOAT m_fScale;  // 0x8
};

// The 0x40-byte text record (up to five lines) that GetMenuText fills for
// AGUIMenu::SetScrollText and AButtonHintRow (callers copy it whole).
struct AButtonHintTexts : public T2Vector<AButtonHintText, 5> {
};

// Adds the lines of text record a_uiIndex (0 to 5, from the table
// g_aMenuTexts in game/AButtonHintRow.cpp) to a_pText; TFALSE for another index.
TBOOL GetMenuText(TUINT a_uiIndex, AButtonHintTexts *a_pText);

#endif
