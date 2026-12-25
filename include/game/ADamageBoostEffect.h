#ifndef GAME_ADAMAGEBOOSTEFFECT_H
#define GAME_ADAMAGEBOOSTEFFECT_H

#include "game/AModelInstance.h"
#include "game/AOscillatingValue.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRef.h"

// The 0x80-byte helper embedded three times in APickupDamageBoost (at
// 0x250, stride 0x80: its constructor calls this class's constructor at
// that stride and stores no other vtable). It owns the "DamageBoost" model, a matrix and a glow
// controller; the code is in src/game/APickupSubquestToken.cpp. Its one-slot
// vtable is _vt.18ADamageBoostEffect.
class ADamageBoostEffect {
public:
    ADamageBoostEffect();
    virtual ~ADamageBoostEffect();

    void Create(const TString8 &a_rName1, const TString8 &a_rName2, TFLOAT a_fTurnSpeed, TFLOAT a_fTurnSpeed2, TFLOAT a_fUnk3);
    void SetVisible(TINT a_iVisible);
    void Update(const TMatrix44 &a_rMatrix, TFLOAT a_fScale);
    void PlaceModels(const TMatrix44 &a_rMatrix);
    void UpdateBillboards();

    TRef<AModelInstance> m_apModels[2]; // 0x0, 0x4
    TRef<AModelInstance> m_pGlowModel;    // 0x8
    TINT m_iUnkC;                    // 0xC
    TMatrix44 m_oMatrix;             // 0x10
    AOscillatingValue m_oSwing;          // 0x50..0x67
    TFLOAT m_fTurnSpeed; // 0x68: the two models' turning speed
    TFLOAT m_fTurnSpeed2;                 // 0x6C

    // The vtable pointer sits at 0x70, after the data of this class. GCC
    // puts it after all of a class's own data, so the size of 0x80 can't
    // come from more members: the class is 16-byte aligned (the original's
    // TClass records alignment 0x10 for most classes with vectors or
    // matrices; TVector4 and TMatrix44 don't model it here).
} __attribute__((aligned(16)));

#endif
