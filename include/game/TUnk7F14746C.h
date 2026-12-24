#ifndef GAME_TUNK7F14746C_H
#define GAME_TUNK7F14746C_H

// The 0x14-byte helper the mega pickup keeps an array of: a named model
// instance (fn_7F1475A4's name is passed to the model manager), two values
// used to build its transform, and a phase used for its scale. Its unit is
// game/Unk7F14746C.cpp, so the functions keep their addresses' names.

#include "game/AModelInstance.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/TUnk7F059C10.h"
#include "game/TUnk7F05EF50.h"
#include "toshi/TRef.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"

class TUnk7F14746C {
public:
    TRef<AModelInstance> m_refModel; // 0x00
    TUnk7F059C10 *m_pUnk04;         // 0x04
    TINT m_iUnk08;                 // 0x08: the bone index
    TFLOAT m_fUnk0C;                // 0x0C

    TUnk7F14746C();
    virtual ~TUnk7F14746C(); // fn_7F147488

    void CreateGlow(const TString8 &a_rName, TUnk7F059C10 *a_pUnk, TINT a_iBone, TFLOAT a_fUnk);
    void FollowBone();
    void SetVisible(TINT a_iShow); // passes a_iShow to the model's AModelInstance::SetVisible
    void UpdateGlow(TFLOAT a_fUnk);

}; // 0x14

#endif
