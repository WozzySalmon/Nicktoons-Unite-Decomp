#ifndef GAME_APROPCALAMITOUSBARRIER_H
#define GAME_APROPCALAMITOUSBARRIER_H

#include "game/AWorldPropAnimated.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F1F6E64.h"
#include "toshi/TRef.h"

class AEntityParams;

// A world prop that hides the player behind three animated, fading models
// (0x1F0 bytes, 16-aligned). Its code is in
// src/game/APropCalamitousBarrier.cpp.
class APropCalamitousBarrier : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropCalamitousBarrier();
    virtual ~APropCalamitousBarrier(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F0828CC(AEntityParams *a_pProperties); // slot 34
    virtual void Unk7F084654(); // slot 35
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43

    TINT m_iUnk170;             // 0x170: 0 idle, 1 fading, 2 opened
    TFLOAT m_fUnk174;           // 0x174: time in the fade
    TFLOAT m_fUnk178;           // 0x178: "FadeCycleTime"
    TFLOAT m_fUnk17C;           // 0x17C: accumulated UV scroll time
    TFLOAT m_fUnk180;           // 0x180: "AlphaRangeMin"
    TFLOAT m_fUnk184;           // 0x184: "AlphaRangeMax"
    TUnk7F1F6E64 m_oUnk188;     // 0x188: the first model's UV scroll
    TRef<AModelInstance> m_aModels19C[3]; // 0x19C..0x1AF
    TUnk7F1F6E64 m_aUnk1A8[3];  // 0x1A8..0x1E3: the other models' UV scroll
    TUINT8 m_aUnk1E4[0xC];      // 0x1E4: unknown (CreateTObject allocates 0x1F0)
};

#endif
