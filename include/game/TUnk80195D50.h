#ifndef GAME_TUNK80195D50_H
#define GAME_TUNK80195D50_H

#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F1DFF10.h"

class ANTCharEntity;
class AParticleEmitter;

// The ground shockwaves (0xA20 bytes, in lbl_80195D50): 16 shots
// (TUnk7F1DFF10, "dust_ring") and the particle emitters of the three kinds
// of shockwave ("shockwave", "shockwave_phase_sholdier" and
// "shockwave_fleabot"), made when first used and dropped when no shot is
// left. The enemy pool of game/Unk7F0C3DA8.cpp makes and deletes it. Its
// vtable pointer is last. The code is in src/game/Unk7F1E0AA8.cpp.
class TUnk80195D50 : public TSingleton<TUnk80195D50> {
public:
    enum { NUM_SHOTS = 16, NUM_KINDS = 3 };

    TUnk80195D50() __asm__("fn_7F1E0AA8");
    virtual ~TUnk80195D50();
    // Starts a shockwave of kind a_iKind at a_pPos; the entity is the owner.
    // fn_7F1E0B30 reads only r4-r7 and f1-f4; r8/r9 at its call sites are
    // leftovers (a constant address and a zero), not arguments.
    void Unk7F1E0B30(ANTCharEntity *a_pEntity, TINT a_iUnk, TVector4 *a_pPos, TINT a_iKind,
        TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4) __asm__("fn_7F1E0B30");
    // Called once per frame (fn_7F1E0D34).
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F1E0D34");
    // The first shot that isn't running (TNULL: none).
    TUnk7F1DFF10 *GetFreeShot() __asm__("fn_7F1E0DD8");

    TUINT8 m_aUnk04[0xC];                     // 0x4
    TUnk7F1DFF10 m_aShots[NUM_SHOTS];         // 0x10
    AParticleEmitter *m_apEmitters[NUM_KINDS]; // 0xA10
};

#endif
