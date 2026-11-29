#ifndef GAME_TUNK7F1ED53C_H
#define GAME_TUNK7F1ED53C_H

#include "toshi/TString8.h"

class TVector4;

// The base of the small shield effects (0x38 bytes): data up to 0x34, then
// its vtable pointer there. Its vtable is lbl_8009D080. The virtual
// functions are named after their own addresses; the destructor needs no name
// label (ProDG drops a destructor call from a labelled destructor).
class TUnk7F1ED53C {
public:
    TUnk7F1ED53C(const TString8 &a_rName, TFLOAT a_fUnk) __asm__("fn_7F1ED53C");
    virtual ~TUnk7F1ED53C(); // slot 0: fn_7F1ED74C

    // AShieldDoomsday's slot-33 call passes the effect's position, a second
    // vector and a word stored at 0x14 (read by fn_7F1ED9E0).
    virtual void Unk7F1ED9E0(const TVector4 &a_rPosition, TVector4 *a_pUnk,
                             void *a_pUnk2) __asm__("fn_7F1ED9E0"); // slot 1
    virtual void Unk7F1EDC80() __asm__("fn_7F1EDC80"); // slot 2
    virtual void Unk7F1EDCD8() __asm__("fn_7F1EDCD8"); // slot 3
    virtual void Unk7F1ED944() __asm__("fn_7F1ED944"); // slot 4

    TUINT8 m_aUnk00[0x34]; // 0x00..0x33
};

#endif
