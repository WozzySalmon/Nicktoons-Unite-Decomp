#ifndef GAME_AAINAVIGATOR_H
#define GAME_AAINAVIGATOR_H

#include "game/ANavigatingComponent.h"
#include "toshi/TVector4.h"

// Placeholder for the AI navigator (0x110 bytes). Its unit,
// game/Unk7F1BC44C.cpp, is not decompiled yet; the functions below are the
// ones ASanyEscortSchedule calls.
class AAINavigator : public ANavigatingComponent {
public:
    // Its class object (fn_7F074AB4 reads it).
    static TClass ms_oClass;

    void Unk7F1BCC7C(TINT a_iUnk) __asm__("fn_7F1BCC7C");
    TBOOL Unk7F1BD1FC(const TVector4 &a_rUnk, void *a_pUnk, TINT a_iUnk,
                      TFLOAT a_fUnk) __asm__("fn_7F1BD1FC");

    TUINT8 m_aUnk18[0xE8 - 0x18]; // 0x18..0xE7
    TFLOAT m_fUnkE8;              // 0xE8
    TUINT8 m_aUnkEC[0x110 - 0xEC]; // 0xEC..0x10F
};

#endif
