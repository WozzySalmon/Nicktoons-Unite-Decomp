#ifndef GAME_APARTICLESYSTEMGENERIC_H
#define GAME_APARTICLESYSTEMGENERIC_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class AParticleEmitter;
class AModelInstance;
class TPString8;

// A particle system: the object the particle manager makes for an effect
// (TUnk7F21D4E8::Unk7F21D4E8). Its class is registered as
// AParticleSystemGeneric in game/Unk7F22C4AC.cpp (0x1A0 bytes), which is
// still a stub with its own placeholder; this declares the offsets and
// functions other units use. The four functions are the last of that unit
// and keep their addresses' names. The emitter in use is at 0x110; each
// emitter's shared data (TUnk7F2346A0) points back here at its 0x0.
class AParticleSystemGeneric {
public:
    // Returns m_pUnk110. Every caller passes an emitter name in r4; the
    // function doesn't read it.
    AParticleEmitter *Unk7F22CE88(const TPString8 &a_rName) __asm__("fn_7F22CE88");
    // Makes the system follow a bone of a model (AAnimationBreakpointParticles).
    void Unk7F22CE90(AModelInstance *a_pModel, TINT a_iBone, TBOOL a_bUnk1, TBOOL a_bUnk2) __asm__("fn_7F22CE90");
    // Stores its first argument in the emitter data's 0x8C; when it is
    // nonzero, stores the second at 0x190 and, unless it is 1, in the
    // emitter data's 0x88.
    void Unk7F22CF48(TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F22CF48");
    // Sets the emitter data's 0x84 to 1 (stops the effect).
    void Unk7F22CF78() __asm__("fn_7F22CF78");
    void Unk7F22CB78() __asm__("fn_7F22CB78");
    // Sets the system up from a record of the position, direction and flag
    // (fn_7F22CDBC; the record is AParticleSystemCreateData).
    void Unk7F22CDBC(class AParticleSystemCreateData &a_rData) __asm__("fn_7F22CDBC"); // AWeaponBubbleWand calls it before moving the effect

    TUINT8 m_aUnk0[0x10]; // 0x0..0xF
    TVector4 m_vUnk10;    // 0x10: AProjectilePocketPoofer copies a vector here
    TVector4 m_vUnk20;    // 0x20: the position (Unk7F22CE90 sets it from the bone)
    TVector4 m_vUnk30;    // 0x30: the direction (the quad emitter turns it into Euler angles)
    TUINT8 m_aUnk40[0x28];   // 0x40..0x67
    TFLOAT m_fUnk68;         // 0x68
    TUINT8 m_aUnk6C[0x3C];   // 0x6C..0xA7
    TINT m_iUnkA8;           // 0xA8
    TUINT8 m_aUnkAC[0x30];   // 0xAC..0xDB
    TUINT32 m_uUnkDC;     // 0xDC: bit 4 is read by AProjectileGhostFist
    TUINT8 m_aUnkE0[0x30]; // 0xE0..0x10F
    AParticleEmitter *m_pUnk110; // 0x110: the emitter in use
};

#endif
