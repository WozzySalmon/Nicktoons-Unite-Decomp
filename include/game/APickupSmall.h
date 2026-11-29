#ifndef GAME_APICKUPSMALL_H
#define GAME_APICKUPSMALL_H

#include "game/APickupSphere.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

// The 0x250-byte parent of APickupHealth. Its unit, game/Unk7F14746C.cpp, is
// not decompiled yet; its constructor is fn_7F1477A0 and its destructor
// fn_7F147A4C. Its main vtable is lbl_8007EC38: only slot 11 differs from
// APickupSphere's (tools/vtdecl.py). The inline destructor is emitted in
// APickupHealth's unit, as in the original.
class APickupSmall : public APickupSphere {
public:
    static TClass ms_oClass;

    APickupSmall(TINT a_iUnk, const TString8 &a_rName, const TString8 &a_rName2,
                 const TString8 &a_rName3, const TVector4 &a_rVector,
                 TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3) __asm__("fn_7F1477A0");
    virtual ~APickupSmall() {}

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F147864"); // slot 11

    TUINT8 m_aUnk240[0x250 - 0x240]; // 0x240..0x24F
};

#endif
