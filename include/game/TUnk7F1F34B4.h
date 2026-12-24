#ifndef GAME_TUNK7F1F34B4_H
#define GAME_TUNK7F1F34B4_H

#include "game/AShieldEffect.h"

// A small effect of the Calamitous shield. Its vtable is the original's
// lbl_8009F198; its stripped constructor gives the base the pooled name
// "fx_ttshieldimpact" and 1.0f. Its destructor and two overrides are defined
// in src/game/Unk7F1F34B4.cpp, after the constructor.
class TUnk7F1F34B4 : public AShieldEffect {
public:
    // The original linker removed the constructor but left its string and
    // constant in .rodata; UnkStripped1 stands for a removed inline function
    // whose "" comes before them.
    TSTRIPPED TUnk7F1F34B4();
    TSTRIPPED static const TCHAR *UnkStripped1();

    virtual ~TUnk7F1F34B4(); // slot 0
    virtual void Start(const TVector4 &a_rPosition, TVector4 *a_pUnk, void *a_pUnk2); // slot 1
    virtual void Update(TFLOAT a_fDeltaTime); // slot 3
};

inline const TCHAR *TUnk7F1F34B4::UnkStripped1() { return ""; }

#endif
