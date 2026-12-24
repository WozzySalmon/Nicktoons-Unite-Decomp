#ifndef GAME_AVOICEDATA_H
#define GAME_AVOICEDATA_H

#include "toshi/Defines.h"

// Placeholder for the object whose pointer is at lbl_80195718. Only the
// fields APatrick and ADanny read are declared (its unit is still original
// code). Danny reads m_pUnk0, Patrick m_pUnk4: the inner type is assumed to
// be the same.
class ACharacterVoiceData {
public:
    TINT m_iUnk00;                  // 0x0
    TFLOAT m_fUnk04;                // 0x4
    TFLOAT m_fUnk08;                // 0x8
    union {
        TFLOAT m_fUnk0C;            // 0xC: ADanny reads it
        TINT m_iUnk0C;              // 0xC: Vlad's (m_pVlad) is an int
    };
    union {
        TINT m_iUnk10;              // 0x10
        TFLOAT m_fUnk10;            // 0x10: AJimmy passes it with 0x87 to slot 187
    };
    union {
        TFLOAT m_fUnk14;            // 0x14: Timmy's (m_pUnk0) goes with 0x89 to slot 187
        TINT m_iUnk14;              // 0x14: APlankton reads m_pPlankton's as an int
    };
    TFLOAT m_fUnk18;                // 0x18: ATimmy passes it with 0x8A to slot 187
    TFLOAT m_fUnk1C;                // 0x1C: ABob passes it with 0x88 to slot 187
};

class AVoiceData {
public:
    ACharacterVoiceData *m_pUnk0;     // 0x0
    ACharacterVoiceData *m_pUnk4;     // 0x4
    ACharacterVoiceData *m_pUnk8;     // 0x8
    ACharacterVoiceData *m_pUnkC;     // 0xC
    ACharacterVoiceData *m_pPlankton;    // 0x10: APlankton reads it
    ACharacterVoiceData *m_pVlad;    // 0x14: AVlad reads it

    static AVoiceData *ms_pSingleton __asm__("lbl_80195718");
};

#endif
