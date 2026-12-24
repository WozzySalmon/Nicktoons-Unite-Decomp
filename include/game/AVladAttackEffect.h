#ifndef GAME_AVLADATTACKEFFECT_H
#define GAME_AVLADATTACKEFFECT_H

#include "toshi/Defines.h"
#include "toshi/TRef.h"
#include "game/AModelInstance.h"
#include "game/ALinearPair.h"

// The Vlad attack effect (the "fx_vladfattack" models): four models that
// follow the attack and two animated values. Only its destructor is in the
// game (the rest was removed by the linker); the code is in
// game/AVladAttackEffect.cpp. Its vtable pointer is after the data, at 0x48.
class AVladAttackEffect {
public:
    virtual ~AVladAttackEffect();

    TRef<AModelInstance> m_aoModels[2]; // 0x0: the attack models
    TRef<AModelInstance> m_oGlow;       // 0x8
    TRef<AModelInstance> m_oGlowAdd;    // 0xC
    ALinearPair m_aoValues[2];         // 0x10
    TUINT8 m_aUnk38[0x10];              // 0x38..0x47
};

#endif
