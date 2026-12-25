#ifndef GAME_ACRYSTAL_H
#define GAME_ACRYSTAL_H

#include "game/ANTWorldEntityStaticMesh.h"
#include "game/AKeyframedValue.h"
#include "toshi/TString8.h"

// A crystal (0x190 bytes). Its unit, game/APowerupEffectManager.cpp, is not
// decompiled yet. The declarations are the three slots of its vtable
// (lbl_800A0EE8) that differ from ANTWorldEntityStaticMesh's: an inline
// destructor, an override of slot 11 and the new slot 72. The two keyframed
// values are initialised by its constructor and advanced by its update.
class ACrystal : public ANTWorldEntityStaticMesh {
    TDECLARE_CLASS();

public:
    ACrystal();
    ACrystal(TFLOAT a_fUnk1, TFLOAT a_fUnk2);
    virtual ~ACrystal() {}

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void LoadModel(const TString8 &a_rModelName);                   // slot 72

    void StartGrowing();

    // Stands for an inline member the original linker stripped: its 0.0f
    // constant is the first float in this unit's .rodata.
    TFLOAT UnkStripped1() TSTRIPPED;


    AKeyframedValue m_oGrowScale; // 0x100
    AKeyframedValue m_oOpacity; // 0x144
    TINT m_iActive;         // 0x188: whether the crystal is active
    TUINT8 m_aUnk18C[0x4];  // 0x18C
};

#endif
