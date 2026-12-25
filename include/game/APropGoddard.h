#ifndef GAME_APROPGODDARD_H
#define GAME_APROPGODDARD_H

#include "game/AWorldPropAnimated.h"

class ANamedAnimation;

// Goddard's animated world prop (0x190 bytes, 16-aligned). It builds six
// named animations (six pointers at 0x170) and cycles through seven states
// at 0x188,
// playing one animation per state and waiting on the timer at 0x18C. The
// code is in src/game/APropGoddard.cpp.
class APropGoddard : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropGoddard();
    virtual ~APropGoddard();

    virtual void Tick(TFLOAT a_fDeltaTime);                       // slot 11
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void PostCreate();                                          // slot 35
    virtual TBOOL CanInteract();                                         // slot 48
    virtual TFLOAT GetMarkerHeight();                                        // slot 69

    void SetGoddardState(TINT a_iState);

    ANamedAnimation *m_apAnimation170[6]; // 0x170
    TINT m_iState188;                  // 0x188
    TFLOAT m_fTimer18C;                // 0x18C
};

// Inline in the original: both are emitted after the static initialiser.
inline TBOOL APropGoddard::CanInteract() { return m_iState188 == 2; }
inline TFLOAT APropGoddard::GetMarkerHeight() { return 0.6f; }

#endif
