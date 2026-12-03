#ifndef GAME_TUNK7F1E8A5C_H
#define GAME_TUNK7F1E8A5C_H

#include "game/AModelInstance.h"
#include "game/TUnk7F1E50DC.h"

#include "toshi/TRef.h"
#include "toshi/TVector4.h"

// The 0x74-byte "invulnerabilityripples" effect at
// APickupInvulnerability+0x280: one model whose alpha and scale follow two
// keyframed values. The code is game/Unk7F1E8A5C.cpp. Its vtable pointer
// is at 0x70 (GCC 2.95 puts it after the members).
class TUnk7F1E8A5C {
public:
    TUnk7F1E8A5C();
    virtual ~TUnk7F1E8A5C();

    // Shows the model at a_rPosition and restarts both values.
    void Unk7F1E8D10(const TVector4 &a_rPosition);
    // Advances the values (while shown): the first is the model's alpha
    // (hidden once it reaches 0), the second its scale.
    void Unk7F1E8DC0(TFLOAT a_fDeltaTime);
    // Hides the model.
    void Unk7F1E8EA8();

    TRef<AModelInstance> m_oModel; // 0x00
    TUnk7F1E50DC m_oAlpha;         // 0x04..0x37
    TUnk7F1E50DC m_oScale;         // 0x38..0x6B
    TINT m_iUnk6C;                 // 0x6C: 1 while shown
}; // 0x74

#endif
