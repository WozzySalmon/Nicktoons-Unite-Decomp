#ifndef GAME_TUNK7F2A2D4C_H
#define GAME_TUNK7F2A2D4C_H

#include "toshi/Defines.h"

class AModelInstanceView;
class TModelInstance;

class TUnk7F04601C {
public:
    TUINT8 m_aUnk0[0x8];                    // 0x0
    TINT m_iUnk8;                           // 0x8
    TUINT8 m_aUnkC[0x24];                   // 0xC
    TINT m_iUnk30;                          // 0x30
};

// The object at +0x4 of the argument of fn_7F045D98 (moved here from
// game/ATerrainInterface.h so files can use it without that header's
// strings). Its callback slots are at +0x8 and +0xC.
class TUnk7F2A2D4C {
public:
    void UpdateState() __asm__("UpdateState__17TSkeletonInstance");

    TUnk7F04601C *m_pUnk00;                 // 0x0
    AModelInstanceView *m_pUnk04;                // 0x4
    typedef void (*t_Callback)(TModelInstance *);
    t_Callback m_pfnUnk08;                            // 0x8
    void (*m_pfnUnk0C)();                   // 0xC
    void *m_pUnk10;                         // 0x10
};

#endif
