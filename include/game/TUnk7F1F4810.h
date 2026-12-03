#ifndef GAME_TUNK7F1F4810_H
#define GAME_TUNK7F1F4810_H

#include "game/TUnk7F1ED53C.h"
#include "game/AParticleEmitter.h"

// One of the three small effects allocated by AShieldPopper (0x70 bytes,
// allocated with TMalloc in its constructor). A burst of star particles: its
// vtable is lbl_800A0090, and all five virtual functions differ from
// TUnk7F1ED53C's. Its code is in game/Unk7F1F4810.cpp.
class TUnk7F1F4810 : public TUnk7F1ED53C {
public:
    TUnk7F1F4810();
    virtual ~TUnk7F1F4810();
    virtual void Unk7F1ED9E0(const TVector4 &a_rcPosition, TVector4 *a_pUnk, void *a_pUnk2);
    virtual void Unk7F1EDC80();
    virtual void Unk7F1EDCD8(TFLOAT a_fDeltaTime);
    virtual void Unk7F1ED944(const TVector4 &a_rcPosition);

    // Stops the star emitter and forgets it.
    void Unk7F1F4A20();

    TUINT8 m_aUnk38[0x8];        // 0x38..0x3F
    TFLOAT m_fUnk40;             // 0x40: time left
    AParticleEmitter *m_pUnk44;  // 0x44: the star emitter
    TUINT8 m_aUnk48[0x8];        // 0x48..0x4F
    TVector4 m_vUnk50;           // 0x50: the direction of the burst
    TFLOAT m_fUnk60;             // 0x60: time since the last star
    TUINT8 m_aUnk64[0xC];        // 0x64..0x6F
};

#endif
