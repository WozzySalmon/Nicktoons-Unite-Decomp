#ifndef GAME_TUNK80195F00_H
#define GAME_TUNK80195F00_H

#include "game/TUnk7F23AB94.h"
#include "toshi/Defines.h"

// Placeholder for the object at lbl_80195F00, named after the singleton
// pointer. Only the helper below, used by AMusicTrigger's slot 32, is known.
class TUnk80195F00 {
public:
    TBOOL Unk7F23AC40() __asm__("fn_7F23AC40");
    // Finds a character's model instance by its sequence name.
    TUnk7F23AB94 *Unk7F23AB94(const TCHAR *a_szName) __asm__("fn_7F23AB94");
    void Unk7F23A4AC(TFLOAT a_fDeltaTime) __asm__("fn_7F23A4AC");

    TUINT8 m_aUnk00[0x5C]; // 0x00..0x5B
    // The sequence fade the state uses for its end-of-sequence test.
    void *m_pUnk5C; // 0x5C

    static TUnk80195F00 *ms_pSingleton __asm__("lbl_80195F00");
};

#endif
