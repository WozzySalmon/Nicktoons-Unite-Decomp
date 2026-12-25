#ifndef GAME_AUNLIMITEDPOWEREFFECT_H
#define GAME_AUNLIMITEDPOWEREFFECT_H

#include "game/AModelInstance.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"

// The 0x18-byte helper embedded in APickupUnlimitedPower (at 0x328, stride
// 0x18). It owns the "powerupsmall" model and two optional models found by
// name; the code is in src/game/APickupSubquestToken.cpp. Its one-slot
// vtable is _vt.21AUnlimitedPowerEffect.
class AUnlimitedPowerEffect {
public:
    AUnlimitedPowerEffect();
    virtual ~AUnlimitedPowerEffect();

    void Create(const TString8 &a_rName1, const TString8 &a_rName2, TFLOAT a_fTurnSpeed1, TFLOAT a_fTurnSpeed2);
    void SetVisible(TINT a_iVisible);
    void Update(const TMatrix44 &a_rMatrix, TFLOAT a_fScale);
    void PlaceModels(const TMatrix44 &a_rMatrix);
    void UpdateBillboards();

    TRef<AModelInstance> m_apModels[2]; // 0x0, 0x4
    TRef<AModelInstance> m_pGlowModel;    // 0x8
    TFLOAT m_fTurnSpeed1;                  // 0xC
    TFLOAT m_fTurnSpeed2;                 // 0x10
};

#endif
