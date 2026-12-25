#ifndef GAME_ATAGGEDTEXT_H
#define GAME_ATAGGEDTEXT_H

#include "toshi/Defines.h"

// A short text (64 characters) filled by FormatTags (game/ATextFormat.h).
class ATaggedText {
public:
    TWCHAR m_wszText[0x80 / sizeof(TWCHAR)];
};

#endif
