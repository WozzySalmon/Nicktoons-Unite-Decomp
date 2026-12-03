#ifndef GAME_TUNK7F1EE95C_H
#define GAME_TUNK7F1EE95C_H

#include "game/TUnk7F1ED53C.h"
#include "toshi/T2DList.h"

class AParticleEmitter;
class TUnk7F1EFFE8;

// One of the three glow effects made by AShieldTimmy's constructor (0x70
// bytes, vtable lbl_8009D600 at 0x34). Its code is in game/Unk7F1EE95C.cpp.
// Slots 1 to 5 replace the base's five virtuals.
class TUnk7F1EE95C : public TUnk7F1ED53C {
public:
    TUnk7F1EE95C() __asm__("fn_7F1EE95C");
    virtual ~TUnk7F1EE95C(); // slot 0: fn_7F1EE9F0

    virtual void Unk7F1ED9E0(const TVector4 &a_rcPosition, TVector4 *a_pUnk, void *a_pUnk2) __asm__("fn_7F1EEA38");
    virtual void Unk7F1EDC80() __asm__("fn_7F1EEB48");
    virtual void Unk7F1EDCD8(TFLOAT a_fDeltaTime) __asm__("fn_7F1EEC28");
    virtual void Unk7F1ED944(const TVector4 &a_rcPosition) __asm__("fn_7F1EEFC0");

    // Gives the particle emitter back and empties the list of sparks.
    void Unk7F1EEB88() __asm__("fn_7F1EEB88");

    TUINT8 m_aUnk38[0x8];         // 0x38..0x3F
    TFLOAT m_fUnk40;              // 0x40: the time left
    AParticleEmitter *m_pUnk44;   // 0x44: the sparks' emitter
    TUINT8 m_aUnk48[0x8];         // 0x48..0x4F
    TVector4 m_vUnk50;            // 0x50: the direction the sparks fly in
    TFLOAT m_fUnk60;              // 0x60: the time since the last spark
    T2DList<TUnk7F1EFFE8> m_oSparks; // 0x64
    TINT m_iUnk6C;                // 0x6C: the class is 0x70 bytes (AShieldTimmy allocates that)
};

#endif
