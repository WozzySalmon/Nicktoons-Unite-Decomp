#ifndef GAME_TUNK800B7048_H
#define GAME_TUNK800B7048_H

#include "toshi/Defines.h"

// One of the ten controller-button records at lbl_800B7048: an array of
// 8-byte sound/float records and the number of records.
struct TUnk800B7048Float {
    TFLOAT m_fValue;
    TUINT8 m_aUnk04[4];
};

struct TUnk800B7048Entry {
    const TUnk800B7048Float *m_pSounds;
    TINT m_iCount;
};

#endif
