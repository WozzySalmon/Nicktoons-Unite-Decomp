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

    virtual void SelectSchedule(); // slot 14
    virtual void HandleMessage(TObject *a_pSender, TINT a_iMessage, const TVector4 &a_rcPosition); // slot 35

    TINT PickNextCharacter();
    TINT CountUnusedCharacters();

    // Stand-in for a function the original linker removed: only its -1.0f
    // stays in this unit's .rodata, after slot 35's float.
    TFLOAT UnkStripped() TSTRIPPED;

    TINT m_iAttacksTried;           // 0x120
    TBitField<32> m_oUsedAttacks;  // 0x124: bit per used attack
    TINT m_iDefeated;           // 0x128
    TUINT8 m_aUnk12C[0x4];    // 0x12C..0x12F
};

#endif
