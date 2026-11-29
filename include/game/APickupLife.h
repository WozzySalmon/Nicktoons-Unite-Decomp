#ifndef GAME_APICKUPLIFE_H
#define GAME_APICKUPLIFE_H

#include "game/APickupSphere.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "toshi/TString8.h"

// A life pickup (0x250 bytes, 16-byte aligned). The code is in
// src/game/APickupLife.cpp (was game/Unk7F1448EC.cpp). The 0x240 object is an
// AAnimatableObject; its model instance and named animation set are used to
// play "LifePickUpGlow" while the pickup's glow fades.
class APickupLife : public APickupSphere {
    TDECLARE_CLASS();

public:
    APickupLife();
    virtual ~APickupLife(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual void Unk7F083C50(); // slot 22
    virtual void Unk7F1428AC(); // slot 72
    virtual TINT Unk73(); // slot 73
    virtual void Unk7F142384(); // slot 77
    virtual void Unk7F1423E4(); // slot 78
    // The original's slot-79 body reads r4 even though main's shared
    // declaration of that slot has no argument. It stays a separate member
    // here so the shared vtable slot's signature is unchanged.
    void Unk7F144D38(TINT a_iUnk);
    void Unk7F148F78(TINT a_iUnk) __asm__("fn_7F148F78");

    // The original's calls to APickupSphere's slots 81/82 pass f1; main's
    // shared no-argument declarations are kept, so these are separate
    // direct calls to the same functions (no new virtual slots).
    void Unk7F149230(TFLOAT a_fUnk) __asm__("fn_7F149230");
    void Unk7F149254(TFLOAT a_fUnk) __asm__("fn_7F149254");

    void Unk7F144D98(const TString8 &a_rName);
    void Unk7F145064();

    AAnimatableObject *m_pUnk240; // 0x240
    TUnk7F022F6C *m_pUnk244;      // 0x244: the named animation
    TFLOAT m_fUnk248;             // 0x248: the glow strength, clamped to 1..1.5
    TUINT8 m_aUnk24C[4];          // 0x24C
};

#endif
