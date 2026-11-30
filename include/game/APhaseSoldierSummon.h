#ifndef GAME_APHASESOLDIERSUMMON_H
#define GAME_APHASESOLDIERSUMMON_H

#include "toshi/Defines.h"

// Placeholder for the summon helper owned by APhaseSoldier at +0x410. Its
// unit (game/Unk7F1E69A4.cpp) is still the original's code: its constructor
// is fn_7F1E7180 and its destructor fn_7F1E73E8. The state word at 0x150
// drives the summon phases; 0x158 is its owner. Only the fields and calls
// APhaseSoldier needs are declared here.
class ANTWorldEntity;
class TVector4;

class APhaseSoldierSummon {
public:
    APhaseSoldierSummon(ANTWorldEntity *a_pOwner) __asm__("fn_7F1E7180");
    ~APhaseSoldierSummon();

    void Unk7F1E7740() __asm__("fn_7F1E7740");
    void Unk7F1E7864() __asm__("fn_7F1E7864");
    void Unk7F1E799C(TFLOAT a_fDeltaTime) __asm__("fn_7F1E799C");
    void Unk7F1E7AA0(const TVector4 &a_rPosition) __asm__("fn_7F1E7AA0");
    void Unk7F1E7B48() __asm__("fn_7F1E7B48");

    TUINT8 m_aUnk00[0x14];      // 0x0..0x13
    void *m_pUnk14;             // 0x14: vtable
    void *m_pUnk18;             // 0x18: vtable
    TUINT8 m_aUnk1C[0x134];     // 0x1C..0x14F
    TINT m_iUnk150;             // 0x150: summon phase
    TFLOAT m_fUnk154;           // 0x154
    ANTWorldEntity *m_pUnk158;  // 0x158: the soldier
    TUINT8 m_aUnk15C[0x30];     // 0x15C..0x18B
    TUINT8 m_aUnk18C[0x58];     // 0x18C..0x1E3
    void *m_pUnk1E4;            // 0x1E4
    void *m_pUnk1E8;            // 0x1E8
    TUINT8 m_aUnk1EC[4];        // 0x1EC..0x1EF
};

#endif
