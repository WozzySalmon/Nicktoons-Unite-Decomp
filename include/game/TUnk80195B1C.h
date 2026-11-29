#ifndef GAME_TUNK80195B1C_H
#define GAME_TUNK80195B1C_H

#include "toshi/Defines.h"

// What the schedules read through the sdata pointer at 0x80195B1C: a
// pointer at +0xC to an object whose float at +0x128 is the time limit for
// ACalamitousSchedule's 0xAF interrupt (APlanktonSchedule's slot 19 reads
// the float at +0xF8). AProjectileCrockerSeekerMissile's slot 3 reads the
// float at +0xE4.
struct TUnk80195B1CObject {
    TFLOAT m_fUnk00;       // 0x00: AWalkerShockwave subtracts this from its radius
    TUINT8 m_aUnk04[0x4];  // 0x04..0x07
    // AActor's c_r_hand breakpoint scales its direction by this float.
    TFLOAT m_fUnk8;        // 0x08
    TUINT8 m_aUnkC[0xC];   // 0x0C..0x17
    TFLOAT m_fUnk18;       // 0x18: AWalkerSchedule's slot 15 copies this
    TFLOAT m_fUnk1C;       // 0x1C: AWalkerSchedule's slot 15 copies this
    TUINT8 m_aUnk20[0x18]; // 0x20..0x37
    TFLOAT m_fUnk38;       // 0x38: read by the Vlad fast-attack missile
    TUINT8 m_aUnk3C[0x8];  // 0x3C..0x43
    TFLOAT m_fUnk44;       // 0x44
    TFLOAT m_fUnk48;       // 0x48
    TFLOAT m_fUnk4C;       // 0x4C
    TFLOAT m_fUnk50;       // 0x50
    TUINT8 m_aUnk54[0x10]; // 0x54..0x63
    TFLOAT m_fUnk64;       // 0x64: the pulse grenade reads these three
    TFLOAT m_fUnk68;       // 0x68
    TFLOAT m_fUnk6C;       // 0x6C
    TUINT8 m_aUnk70[0x74]; // 0x70..0xE3
    TFLOAT m_fUnkE4;       // 0xE4
    TUINT8 m_aUnkE8[0x10]; // 0xE8..0xF7
    TFLOAT m_fUnkF8;       // 0xF8
    TUINT8 m_aUnkFC[0x28]; // 0xFC..0x123
    TFLOAT m_fUnk124;      // 0x124: APropShieldGenerator's fade-out limit
    TFLOAT m_fUnk128;      // 0x128: ACalamitousSchedule's time limit
};

struct TUnk80195B1C {
    static TUnk80195B1C *ms_pUnk80195B1C __asm__("lbl_80195B1C");

    TUINT8 m_aUnk0[0xC];       // 0x00..0x0B
    TUnk80195B1CObject *m_pUnkC; // 0x0C
    TUnk80195B1CObject *m_pUnk10; // 0x10: the aiming values read by the pulse grenade
};

extern TUnk80195B1C *g_pUnk80195B1C __asm__("lbl_80195B1C");

#endif
