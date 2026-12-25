#ifndef GAME_ASHIELDPOPPER_H
#define GAME_ASHIELDPOPPER_H

#include "game/AShield.h"
#include "game/TUnk7F0A7658.h"
#include "game/APopperShieldEffect.h"

// A shield with three small impact effects at 0x150. Its main vtable is
// _vt.13AShieldPopper and its TObject vtable _vt.13AShieldPopper.7TObject. Only the virtual
// functions that differ from AShield (_vt.7AShield) are declared here.
class AShieldPopper : public AShield {
    TDECLARE_CLASS();

public:
    AShieldPopper(void *a_pOwner);
    ~AShieldPopper();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void Raise(); // slot 81
    virtual void Lower(); // slot 82

    // Stand-in for a function the original linker removed: only its -1.0f
    // constant remains in .rodata, after slot 33's 1.4f constant.
    TSTRIPPED TFLOAT UnkStrippedNegativeOne();
    // Stand-in for the empty string the original keeps just after
    // "bad_alloc" (four zero bytes before the "[ERROR]" message).
    const TCHAR *UnkStrippedEmpty() TSTRIPPED;
};

inline const TCHAR *AShieldPopper::UnkStrippedEmpty() { return ""; }

#endif
