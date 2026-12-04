#ifndef GAME_AWORLDPROPANIMATED_H
#define GAME_AWORLDPROPANIMATED_H

#include "game/ANTWorldEntityAnimated.h"
#include "game/TUnk7F13ED24.h"

#include "toshi/TPString8.h"

class TUnk7F022F6C;

// An animated world prop (0x170 bytes), with TUnk7F13ED24 at 0x150: the doors
// derive from it. Its source is src/game/AWorldPropAnimated.cpp. Its main
// vtable is lbl_8007A1A8: the slots below are the ones whose function differs
// from ANTWorldEntityAnimated's (tools/vtdecl.py wrote them), then its new
// slots, 81-83. lbl_8007A188 is its table for TUnk7F13ED24, whose second
// slot is slot 34's function.
class AWorldPropAnimated : public ANTWorldEntityAnimated, public TUnk7F13ED24 {
    TDECLARE_CLASS();

public:
    AWorldPropAnimated();
    AWorldPropAnimated(const TPString8 &a_rName);
    virtual ~AWorldPropAnimated(); // slot 1

    // Builds the named animation and returns it (AActorBoxGhost keeps it at
    // 0x178). The name is passed by value: the caller adds the reference and
    // the callee releases it.
    TUnk7F022F6C *Unk7F13E2C0(TPString8 a_strName, TFLOAT a_fSpeed, TINT a_bLoop);
    // Removes an animation Unk7F13E2C0 built from the set and deletes it.
    TBOOL Unk7F13E4D0(TUnk7F022F6C *a_pAnimation);

    // Glows (the model's colour at 0x50) while it is phaseable and a player
    // that is phasing is near.
    // (Not matched yet: the original puts the glow colour's multiply setup
    // in the near branch and the zero colour after it.)
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F13DE64"); // slot 11
    // Slots 12 and 14 move the prop, then update the AABB's centre, the
    // model and the entity hash.
    // (Not matched yet: registers of the old position and the argument are
    // swapped.)
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform) __asm__("fn_7F13D90C"); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition) __asm__("fn_7F13DAB8"); // slot 14
    // Reads "AABBDimensions", "Phaseable" and "Solid".
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties); // slot 34

    // Creates the prop at a transform with an AABB and a model name. The
    // last argument isn't read.
    virtual void Unk7F13D4A4(const TMatrix44 *a_pTransform, const TVector4 *a_pAABB, const TCHAR *a_szName,
                             void *a_pUnused); // slot 81
    // Returns m_bPhaseable.
    virtual TINT Unk7F13E2B8(); // slot 82
    // Plays an animation: APropTriggerAnimation's slot 11 passes its
    // "AnimationName", "Speed" and "Loop" properties and stores the duration
    // this returns (-1 when it doesn't play).
    virtual TFLOAT Unk7F13DC64(const class TPString8 &a_rName, TFLOAT a_fSpeed, TBOOL a_bLoop); // slot 83

    TUINT8 m_aUnk158[0x8]; // 0x158
    TFLOAT m_fGlowTime;    // 0x160
    TINT m_bPhaseable;     // 0x164
    TUINT8 m_aUnk168[0x8]; // 0x168
};

#endif
