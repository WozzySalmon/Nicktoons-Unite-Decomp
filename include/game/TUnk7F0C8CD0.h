#ifndef GAME_TUNK7F0C8CD0_H
#define GAME_TUNK7F0C8CD0_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"

class ANTEntityManager;

// Placeholder for the breakable-toy spawner whose methods are the first
// functions of the ASyndicateGrunt unit. Its own unit is still the original's
// code; the names are the addresses of its functions.
class TUnk7F0C8CD0 {
public:
    TUnk7F0C8CD0(ANTEntityManager *a_pManager);
    void Unk7F0C8EFC(TINT a_iFlag);
    TINT Unk7F0C8F38();
    void Unk7F0C8F8C(void *a_pProp);

    TUINT8 m_aUnk00[0x8];         // 0x0..0x7
    void *m_apProps[10];          // 0x8..0x2F
    TINT m_aiFlags[10];           // 0x30..0x57
    TINT m_iUnk58;                // 0x58
    void *m_pUnk5C;               // 0x5C
};


#endif
