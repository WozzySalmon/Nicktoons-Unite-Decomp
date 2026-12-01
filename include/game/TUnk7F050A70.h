#ifndef GAME_TUNK7F050A70_H
#define GAME_TUNK7F050A70_H

#include "game/TUnk7F050A5C.h"
#include "toshi/TMatrix44.h"

struct TUnk7F050A70 {
    TUINT8 m_aPad00[0x20];
    TUnk7F050A5C *m_pUnk20;
};

struct TUnk7F050A74 {
    TUINT8 m_aPad00[0x8];
    void *m_pUnk08;
};

struct TUnk7F050A78 {
    TUINT8 m_aPad00[0x4];
    TINT16 m_iUnk04;
};

struct TUnk7F050A7C {
    TUINT8 m_aPad00[0x28];
    void *m_pUnk28;
};

struct TUnk7F050A84 {
    TUINT8 m_aPad00[0x20];
    TMatrix44 m_oMatrix;
};

#endif
