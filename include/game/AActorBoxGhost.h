#ifndef GAME_AACTORBOXGHOST_H
#define GAME_AACTORBOXGHOST_H

#include "game/AWorldPropAnimated.h"
#include "game/ANamedAnimationSet.h"
#include "game/AAnimatableObject.h"
#include "toshi/TString8.h"
#include "toshi/TRef.h"

class ANamedAnimation;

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
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition);
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual TBOOL CanInteract(); // slot 48

    void OnGameWon();

    TINT m_iGameWon;           // 0x170
    TINT m_iHasTalked;           // 0x174
    ANamedAnimation *m_pTalkAnimation;  // 0x178
    TUINT8 m_aUnk17C[0x4];    // 0x17C..0x17F
};

#endif
