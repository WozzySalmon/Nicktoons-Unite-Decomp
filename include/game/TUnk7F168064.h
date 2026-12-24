#ifndef GAME_TUNK7F168064_H
#define GAME_TUNK7F168064_H

// The abstract base of APropInteractable and APropPickupable: an
// AWorldPropAnimated with four new pure virtual slots (84-87) and no data.
// Both prop units have #pragma implementation of this header, so both write
// its vtables (0x80088810 and 0x80089060, each with the TObject and
// ATriggerUtil tables before it) and its inline destructor. The linker sent
// every reference to the first copies (game/Unk7F1617F0.cpp) and left out
// the second destructor, which nothing calls: a unit that defines
// TUNK7F168064_SECOND_COPY before including this header (game/APropPickupable.cpp)
// compiles it TSTRIPPED. Both derived destructors inline it, and ProDG then
// drops their own vtable stores as dead, so the original ~APropPickupable is
// byte-identical to this destructor.
#pragma interface

#include "game/AWorldPropAnimated.h"

#ifdef TUNK7F168064_SECOND_COPY
#define TUNK7F168064_COPY TSTRIPPED
#else
#define TUNK7F168064_COPY
#endif

class TUnk7F168064 : public AWorldPropAnimated {
public:
    virtual ~TUnk7F168064() TUNK7F168064_COPY; // slot 1

    virtual void SetHeldLook(TINT a_iUnk) = 0; // slot 84
    virtual TBOOL CanBeThrown() = 0;           // slot 85
    virtual TBOOL IsHeld() = 0;           // slot 86
    virtual void OnReleased() = 0;            // slot 87
};

inline TUnk7F168064::~TUnk7F168064()
{
}

#endif
