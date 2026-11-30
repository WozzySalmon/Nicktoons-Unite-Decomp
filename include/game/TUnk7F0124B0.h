#ifndef GAME_TUNK7F0124B0_H
#define GAME_TUNK7F0124B0_H

#include "toshi/Defines.h"

// The 0x80-byte property blocks the slot-select state fills through
// fn_7F0124B0 and fn_7F012460. Named after the first function called on
// them.
class TUnk7F0124B0 {
public:
    TWCHAR m_wszText[0x80 / sizeof(TWCHAR)]; // String16Copy target in fn_7F012500
};

#endif
