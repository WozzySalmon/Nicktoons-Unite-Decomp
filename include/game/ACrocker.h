#ifndef GAME_ACROCKER_H
#define GAME_ACROCKER_H

#include "toshi/Defines.h"

class TClass;

// Placeholder for ACrocker (0x690 bytes), whose unit is still a stub. Only
// the non-virtual functions ACrockerSchedule calls are declared. The
// schedule holds a pointer to the behaviour at 0x20 and to the boss's world
// entity at 0x0C; the boss's TObject starts 0x10 bytes before the latter.
class ACrocker {
public:
    static TClass ms_oClass; // registered in the stub for Crocker
    TBOOL Unk7F10EBA8() __asm__("fn_7F10EBA8");
    TBOOL Unk7F10EBC4() __asm__("fn_7F10EBC4");
    TBOOL Unk7F10F0B0() __asm__("fn_7F10F0B0");
    TBOOL Unk7F10F14C() __asm__("fn_7F10F14C");
    // Called by ACrockerBehaviour's slot 14 and slot 35 with the value of
    // its Unk7F111FF0 and with 0.0f; the original writes it at 0x66C.
    void Unk7F10F16C(TFLOAT a_fValue) __asm__("fn_7F10F16C");
    TBOOL Unk7F10F174() __asm__("fn_7F10F174");

    TUINT8 m_aUnk0[0x410];    // 0x0..0x40F
    TINT m_iUnk410;           // 0x410: passed to Unk7F111FF0
};

#endif
