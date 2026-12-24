#ifndef GAME_TUNK8019599COBJECT4C_H
#define GAME_TUNK8019599COBJECT4C_H

#include "toshi/Defines.h"

// The larger object at AGameplayData::m_pUnk4C. It is not the same object as
// the 0x38-byte TUnk7F039648 at AApplication+0x4C: AWeaponGhostFist reads
// its eight floats at 0..0x1C, and AWeaponAirBlaster reads two more at 0x4C
// and 0x50. Its constructor is not known, so the class is named after the pointer
// (lbl_8019599C's object, +0x4C).
class TUnk8019599CObject4C {
public:
    TFLOAT m_fUnk00;       // 0x0
    TFLOAT m_fUnk04;       // 0x4
    TFLOAT m_fUnk08;       // 0x8
    TFLOAT m_fUnk0C;       // 0xC
    TFLOAT m_fUnk10;       // 0x10
    TFLOAT m_fUnk14;       // 0x14
    TFLOAT m_fUnk18;       // 0x18
    TFLOAT m_fUnk1C;       // 0x1C
    // AWeaponCleftBoyWonder's three attacks: the reach and the aim angle (in
    // degrees) of the first combo hit, the second and the slam.
    TFLOAT m_fUnk20;       // 0x20
    TFLOAT m_fUnk24;       // 0x24
    TFLOAT m_fUnk28;       // 0x28
    TFLOAT m_fUnk2C;       // 0x2C
    TFLOAT m_fUnk30;       // 0x30
    TFLOAT m_fUnk34;       // 0x34
    TFLOAT m_fUnk38;       // 0x38: AWeaponFoamGloves' aiming angle
    TFLOAT m_fUnk3C;       // 0x3C
    TFLOAT m_fUnk40;       // 0x40: ABob's karate lunge speed (also m_fUnk15C)
    TFLOAT m_fUnk44;       // 0x44: AWeaponStarFlinger's dot limit
    TFLOAT m_fUnk48;       // 0x48: its aim angle in degrees
    TFLOAT m_fUnk4C;       // 0x4C
    TFLOAT m_fUnk50;       // 0x50
};

#endif
