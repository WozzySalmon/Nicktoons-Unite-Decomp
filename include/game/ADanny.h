#ifndef GAME_ADANNY_H
#define GAME_ADANNY_H

#include "game/APlayerEntity.h"

class TUnk7F1972ACObject;

// Danny's player entity (0x590 bytes, parent APlayerEntity). Its unit,
// game/Unk7F090440.cpp, is still a stub. APropPlayerTeleport compares a
// player's class with ms_oClass; AWeaponPhaseShift reads the object at 0x554.
class ADanny : public APlayerEntity {
public:
    ADanny() __asm__("fn_7F0904D8");

    static TClass ms_oClass;

    TUINT8 m_aUnk540[0x554 - 0x540]; // 0x540..0x553
    TUnk7F1972ACObject *m_pUnk554;   // 0x554: called by AWeaponPhaseShift (fn_7F193B7C)
    TUINT8 m_aUnk558[0x590 - 0x558]; // 0x558..0x58F
};

#endif
