#ifndef GAME_TUNK7F1E8A5C_H
#define GAME_TUNK7F1E8A5C_H

#include "game/AModelInstance.h"
#include "game/TUnk7F1E50DC.h"

#include "toshi/TRef.h"
#include "toshi/TVector4.h"

// The 0x74-byte "invulnerabilityripples" effect at
// APickupInvulnerability+0x280. Its constructor is fn_7F1E8A5C and its
// virtual destructor is fn_7F1E8BE4 (both in another unit); the other
// functions below keep their addresses' names. Its vtable pointer is at 0x70.
class TUnk7F1E8A5C {
public:
    TUnk7F1E8A5C() __asm__("fn_7F1E8A5C");
    virtual ~TUnk7F1E8A5C();

    void Unk7F1E8D10(const TVector4 &a_rPosition) __asm__("fn_7F1E8D10");
    void Unk7F1E8DC0(TFLOAT a_fDeltaTime) __asm__("fn_7F1E8DC0");
    void Unk7F1E8EA8() __asm__("fn_7F1E8EA8");

    TRef<AModelInstance> m_oModel; // 0x00
    TUnk7F1E50DC m_oValue1;         // 0x04..0x37: first interp value
    TUnk7F1E50DC m_oValue2;         // 0x38..0x6B: second interp value
    TINT m_iUnk6C;                 // 0x6C; the vtable pointer follows at 0x70
}; // 0x74

#endif
