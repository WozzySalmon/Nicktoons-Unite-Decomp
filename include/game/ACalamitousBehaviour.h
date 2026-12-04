#ifndef GAME_ACALAMITOUSBEHAVIOUR_H
#define GAME_ACALAMITOUSBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "toshi/TBitField.h"

// Calamitous' enemy behaviour (0x130 bytes, 16-aligned). Its code is in
// src/game/ACalamitousBehaviour.cpp. The three words at 0x120..0x128 are
// the attack index, a mask of the four available attacks and a flag; slot
// 14 chooses a schedule from them and slot 35 handles a shield event.
class ACalamitousBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    ACalamitousBehaviour();
    virtual ~ACalamitousBehaviour(); // slot 3

    virtual void Unk7F1B7760(); // slot 14
    virtual void Unk7F1B88AC(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk); // slot 35

    TBOOL IsAttackUsed(TINT a_iAttack) const { return (m_oUnk124.m_Values[0] & (1 << a_iAttack)) ? TTRUE : TFALSE; }

    TINT Unk7F11AECC();
    TINT Unk7F11B004();

    // Stand-in for a function the original linker removed: only its -1.0f
    // stays in this unit's .rodata, after slot 35's float.
    TFLOAT UnkStripped() TSTRIPPED;

    TINT m_iUnk120;           // 0x120
    TBitField<32> m_oUnk124;  // 0x124: bit per used attack
    TINT m_iUnk128;           // 0x128
    TUINT8 m_aUnk12C[0x4];    // 0x12C..0x12F
};

#endif
