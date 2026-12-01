#ifndef GAME_TUNK80195710_H
#define GAME_TUNK80195710_H

#include "toshi/Defines.h"

// The manager at lbl_80195710 (0x48 bytes). Only the functions and fields
// AFrontEndMainMenuState uses are declared.
class TUnk80195710 {
public:
    void Unk7F03A2AC(TFLOAT a_fUnk) __asm__("fn_7F03A2AC");
    // The first argument is the music id AMusicTrigger stores at +0xC.
    void Unk7F03A21C(TINT a_iUnk, TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F03A21C");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F039E8C");
    void Unk7F03A324(TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F03A324");
    TINT Unk7F03A3F4() __asm__("fn_7F03A3F4");
    void Unk7F03A078(TINT a_iUnk) __asm__("fn_7F03A078");
    // TTRUE when the track a_iTrack is the one playing (the front-end
    // screens test 0x2A, their music, before starting it).
    TBOOL Unk7F03A6AC(TINT a_iTrack) __asm__("fn_7F03A6AC");
    // Stops the music.
    void Unk7F03A780() __asm__("fn_7F03A780");

    // TTRUE while the list at 0x24 holds something or 0x1C is set; the
    // front end updates the manager until it is not.
    TBOOL IsBusy() const { return m_pUnk24 != &m_pUnk24 || m_pUnk1C != TNULL; }

    static TUnk80195710 *ms_pSingleton __asm__("lbl_80195710");

    TUINT8 m_aUnk00[0xC];
    TINT m_iUnkC;
    TUINT8 m_aUnk10[0xC];
    void *m_pUnk1C;
    TUINT8 m_aUnk20[0x4];
    void *m_pUnk24;
    TUINT8 m_aUnk28[0x44 - 0x28];
    TINT m_iUnk44; // 0x44
};

#endif
