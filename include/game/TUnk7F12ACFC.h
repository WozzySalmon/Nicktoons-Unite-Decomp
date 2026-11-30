#ifndef GAME_TUNK7F12ACFC_H
#define GAME_TUNK7F12ACFC_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class AProjectileDoodleBob;

// The objective/target object game/Unk7F129738.cpp hands out through
// fn_7F12ACFC. Only the fields this unit reads are declared.
class TUnk7F12ACFC {
public:
    void SetPosition(const TVector4 &a_rPosition) __asm__("fn_7F12A244");
    void Unk7F129C84() __asm__("fn_7F129C84");
    void Unk7F12A0D4() __asm__("fn_7F12A0D4");
    void SetFlag(TBOOL a_bFlag) __asm__("fn_7F12AA50");
    void Unk7F129EBC(TFLOAT a_fDeltaTime) __asm__("fn_7F129EBC");

    AProjectileDoodleBob *m_pOwner; // 0x0
    TUINT8 m_aUnk04[0x68];          // 0x4..0x6B
    TINT m_iUnk6C;                  // 0x6C: 1 means the owner must release it
    TUINT8 m_aUnk70[8];             // 0x70..0x77
    TINT m_iUnk78;                  // 0x78
};

#endif
