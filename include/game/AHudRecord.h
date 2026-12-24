#ifndef GAME_AHUDRECORD_H
#define GAME_AHUDRECORD_H

#include "toshi/Defines.h"

// A walk-bar's record (0x24 bytes), passed by value to fn_7F018998.
struct AHudRecord {
    void *m_p00;
    const TCHAR *m_p04;
    void *m_p08;
    void *m_p0C;
    void *m_p10;
    void *m_p14;
    void *m_p18;
    void *m_p1C;
    void *m_p20;
};

#endif
