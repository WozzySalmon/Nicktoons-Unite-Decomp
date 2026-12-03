#ifndef GAME_TUNK80195718_H
#define GAME_TUNK80195718_H

#include "toshi/Defines.h"

// Placeholder for the object whose pointer is at lbl_80195718. Only the
// fields APatrick and ADanny read are declared (its unit is still original
// code). Danny reads m_pUnk0, Patrick m_pUnk4: the inner type is assumed to
// be the same.
class TUnk80195718Inner {
public:
    TINT m_iUnk00;                  // 0x0
    TFLOAT m_fUnk04;                // 0x4
    TFLOAT m_fUnk08;                // 0x8
    union {
        TFLOAT m_fUnk0C;            // 0xC: ADanny reads it
        TINT m_iUnk0C;              // 0xC: Vlad's (m_pUnk14) is an int
    };
    TINT m_iUnk10;                  // 0x10
    TINT m_iUnk14;                  // 0x14
    TINT m_iUnk18;                  // 0x18
    TFLOAT m_fUnk1C;                // 0x1C: ABob passes it with 0x88 to slot 187
};

class TUnk80195718 {
public:
    TUnk80195718Inner *m_pUnk0;     // 0x0
    TUnk80195718Inner *m_pUnk4;     // 0x4
    TUnk80195718Inner *m_pUnk8;     // 0x8
    TUnk80195718Inner *m_pUnkC;     // 0xC
    TUnk80195718Inner *m_pUnk10;    // 0x10: APlankton reads it
    TUnk80195718Inner *m_pUnk14;    // 0x14: AVlad reads it

    static TUnk80195718 *ms_pSingleton __asm__("lbl_80195718");
};

#endif
