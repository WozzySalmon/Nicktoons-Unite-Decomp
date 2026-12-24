#ifndef GAME_AWORLDPROPANIMATED_H
#define GAME_AWORLDPROPANIMATED_H

#include "game/ANTWorldEntityAnimated.h"
#include "game/ATriggerUtil.h"

#include "toshi/TPString8.h"

class TUnk7F022F6C;

// An animated world prop (0x170 bytes), with ATriggerUtil at 0x150: the doors
// derive from it. Its source is src/game/AWorldPropAnimated.cpp. Its main
// vtable is lbl_8007A1A8: the slots below are the ones whose function differs
// from ANTWorldEntityAnimated's (tools/vtdecl.py wrote them), then its new
// slots, 81-83. lbl_8007A188 is its table for ATriggerUtil, whose second
// slot is slot 34's function.
class AWorldPropAnimated : public ANTWorldEntityAnimated, public ATriggerUtil {
    TDECLARE_CLASS();

public:
    AWorldPropAnimated();
    AWorldPropAnimated(const TPString8 &a_rName);
    virtual ~AWorldPropAnimated(); // slot 1

    // Builds the named animation and returns it (AActorBoxGhost keeps it at
    // 0x178). The name is passed by value: the caller adds the reference and
    // the callee releases it.
    TUnk7F022F6C *CreateNamedAnimation(TPString8 a_strName, TFLOAT a_fSpeed, TINT a_bLoop);
    // Removes an animation CreateNamedAnimation built from the set and deletes it.
    TBOOL DeleteNamedAnimation(TUnk7F022F6C *a_pAnimation);

    // Glows (the model's colour at 0x50) while it is phaseable and a player
    // that is phasing is near.
    // (Not matched yet: the original puts the glow colour's multiply setup
    // in the near branch and the zero colour after it.)
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F13DE64"); // slot 11
    // Slots 12 and 14 move the prop, then update the AABB's centre, the
    // model and the entity hash.
    virtual void SetMatrix(const TMatrix44 &a_rcTransform) __asm__("fn_7F13D90C"); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition) __asm__("fn_7F13DAB8"); // slot 14
    // Reads "AABBDimensions", "Phaseable" and "Solid".
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34

    // Creates the prop at a transform with an AABB and a model name. No
    // fourth argument: neither this nor APropTramp's override reads r7,
    // and their callers (APropTramp, APropPickupable::CreateAt) leave it unset.
    virtual void Create(const TMatrix44 *a_pTransform, const TVector4 *a_pAABB, const TCHAR *a_szName); // slot 81
    // Returns m_bPhaseable.
    virtual TINT IsPhaseable(); // slot 82
    // Plays an animation: APropTriggerAnimation's slot 11 passes its
    // "AnimationName", "Speed" and "Loop" properties and stores the duration
    // this returns (-1 when it doesn't play).
    virtual TFLOAT PlayNamedAnimation(const class TPString8 &a_rName, TFLOAT a_fSpeed, TBOOL a_bLoop); // slot 83

    TUINT8 m_aUnk158[0x8]; // 0x158
    TFLOAT m_fGlowTime;    // 0x160
    TINT m_bPhaseable;     // 0x164
    TUINT8 m_aUnk168[0x8]; // 0x168
};

#endif
