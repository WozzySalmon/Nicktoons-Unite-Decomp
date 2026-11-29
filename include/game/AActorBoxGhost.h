#ifndef GAME_AACTORBOXGHOST_H
#define GAME_AACTORBOXGHOST_H

#include "game/AWorldPropAnimated.h"
#include "game/ANamedAnimationSet.h"
#include "game/AAnimatableObject.h"
#include "toshi/TString8.h"
#include "toshi/TRef.h"

class TUnk7F022F6C;

// The ghost in a box (0x180 bytes, 16-aligned). The code is in
// src/game/AActorBoxGhost.cpp.
class AActorBoxGhost : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    AActorBoxGhost();
    ~AActorBoxGhost();

    // Slot 33 in the primary vtable. The original's override takes no
    // arguments that its code reads; its recorded signature is kept here so
    // that it replaces the parent's slot.
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut);
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual TBOOL Unk7F08469C(); // slot 48

    void Unk7F19E254();

    TINT m_iUnk170;           // 0x170
    TINT m_iUnk174;           // 0x174
    TUnk7F022F6C *m_pUnk178;  // 0x178
    TUINT8 m_aUnk17C[0x4];    // 0x17C..0x17F
};

#endif
