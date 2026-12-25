#ifndef GAME_ABONEGLOW_H
#define GAME_ABONEGLOW_H

// The 0x14-byte helper the mega pickup keeps an array of: a named model
// instance (fn_7F1475A4's name is passed to the model manager), two values
// used to build its transform, and a phase used for its scale. Its unit is
// game/ABoneGlow.cpp, so the functions keep their addresses' names.

#include "game/AModelInstance.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AStaticMesh.h"
#include "game/AModelManager.h"
#include "toshi/TRef.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"

class ABoneGlow {
public:
    TRef<AModelInstance> m_refModel; // 0x00
    AStaticMesh *m_pModel;         // 0x04
    TINT m_iBone;                 // 0x08: the bone index
    TFLOAT m_fPhaseOffset;                // 0x0C

    ABoneGlow();
    virtual ~ABoneGlow(); // fn_7F147488

    void CreateGlow(const TString8 &a_rName, AStaticMesh *a_pUnk, TINT a_iBone, TFLOAT a_fUnk);
    void FollowBone();
    void SetVisible(TINT a_iShow); // passes a_iShow to the model's AModelInstance::SetVisible
    void UpdateGlow(TFLOAT a_fUnk);

}; // 0x14

#endif
