#ifndef GAME_TUNK7F1F4810_H
#define GAME_TUNK7F1F4810_H

#include "game/TUnk7F1ED53C.h"

// One of the three small effects allocated by AShieldPopper (0x70 bytes,
// allocated with TMalloc in its constructor fn_7F1F4810). Its vtable is
// lbl_800A0090; all five virtual functions differ from TUnk7F1ED53C's.
class TUnk7F1F4810 : public TUnk7F1ED53C {
public:
    TUnk7F1F4810() __asm__("fn_7F1F4810");
    virtual ~TUnk7F1F4810();
    virtual void Unk7F1ED9E0(const TVector4 &a_rPosition, TVector4 *a_pUnk,
                             void *a_pUnk2);
    virtual void Unk7F1F49EC();
    virtual void Unk7F1F4A70(TFLOAT a_fUnk);
    virtual void Unk7F1F4DB4();

    // The constructor allocates 0x70 bytes, more than the fields it writes.
    TUINT8 m_aUnk38[0x38]; // 0x38..0x6F
};

#endif
