#ifndef GAME_AVIBRATIONPATTERN_H
#define GAME_AVIBRATIONPATTERN_H

#include "toshi/Defines.h"

// One of the ten controller-button records at s_aVibrationPatterns: an array of
// 8-byte sound/float records and the number of records.
struct AVibrationStep {
    TFLOAT m_fValue;
    TUINT8 m_aUnk04[4];
};

struct AVibrationPattern {
    const AVibrationStep *m_pSounds;
    TINT m_iCount;
};

#endif
