#ifndef GAME_ASHIELDPOPPER_H
#define GAME_ASHIELDPOPPER_H

#include "game/AShield.h"
#include "game/TUnk7F0A7658.h"
#include "game/TUnk7F1F4810.h"

// A shield with three small impact effects at 0x150. Its main vtable is
// lbl_800A0150 and its TObject vtable lbl_800A0410. Only the virtual
// functions that differ from AShield (lbl_8009CC90) are declared here.
class AShieldPopper : public AShield {
    TDECLARE_CLASS();

public:
    AShieldPopper(void *a_pOwner);
    ~AShieldPopper();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual void Unk7F1ECAC4(); // slot 81
    virtual void Unk7F1ECBF8(); // slot 82

    // Stand-in for a function the original linker removed: only its -1.0f
    // constant remains in .rodata, after slot 33's 0.35f constant.
    TSTRIPPED TFLOAT UnkStrippedNegativeOne();
    // Stand-in for the empty string the original keeps just after
    // "bad_alloc" (four zero bytes before the "[ERROR]" message).
    const TCHAR *UnkStrippedEmpty() TSTRIPPED;
};

inline const TCHAR *AShieldPopper::UnkStrippedEmpty() { return ""; }

#endif
