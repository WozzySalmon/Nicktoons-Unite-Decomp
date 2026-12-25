#ifndef GAME_ACARRYABLEPROP_H
#define GAME_ACARRYABLEPROP_H

// The abstract base of APropInteractable and APropPickupable: an
// AWorldPropAnimated with four new pure virtual slots (84-87) and no data.
// Both prop units have #pragma implementation of this header, so both write
// its vtables (0x80088810 and 0x80089060, each with the TObject and
// ATriggerUtil tables before it) and its inline destructor. The linker sent
// every reference to the first copies (game/APropInteractable.cpp) and left out
// the second destructor, which nothing calls: a unit that defines
// ACARRYABLEPROP_SECOND_COPY before including this header (game/APropPickupable.cpp)
// compiles it TSTRIPPED. Both derived destructors inline it, and ProDG then
// drops their own vtable stores as dead, so the original ~APropPickupable is
// byte-identical to this destructor.
#pragma interface

#include "game/AWorldPropAnimated.h"

#ifdef ACARRYABLEPROP_SECOND_COPY
#define ACARRYABLEPROP_COPY TSTRIPPED
#else
#define ACARRYABLEPROP_COPY
#endif

class ACarryableProp : public AWorldPropAnimated {
public:
    virtual ~ACarryableProp() ACARRYABLEPROP_COPY; // slot 1

    virtual void SetHeldLook(TINT a_iHeld) = 0; // slot 84
    virtual TBOOL CanBeThrown() = 0;           // slot 85
    virtual TBOOL IsHeld() = 0;           // slot 86
    virtual void OnReleased() = 0;            // slot 87
};

inline ACarryableProp::~ACarryableProp()
{
}

#endif
