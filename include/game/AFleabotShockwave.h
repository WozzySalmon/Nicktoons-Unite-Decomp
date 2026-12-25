#ifndef GAME_AFLEABOTSHOCKWAVE_H
#define GAME_AFLEABOTSHOCKWAVE_H

#include "toshi/Defines.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"
#include "game/AModelInstance.h"
#include "game/ALinearPair.h"

class ANTWorldEntity;
class ACollisionObject;

// One of the fleabot boss's two shockwave rings (0x60 bytes): four models (the
// "fx_flearobotshockwave", "fx_fleabossvolumelight", "fx_fleabossshockwave" and
// "fx_fleabossshockwaveadd" effects), a timer, a growth rate and a radius, and
// the shield-pushing search over the players. The code is in
// game/AFleabotShockwave.cpp.
class AFleabotShockwave {
public:
    AFleabotShockwave();
    ~AFleabotShockwave();
    // Makes the four models on first use, hides them when the ground below
    // the position can't take the ring, and starts the ring there.
    void Start(const TVector4 &a_rPosition, ACollisionObject *a_pIgnored, TINT a_iMode, ANTWorldEntity *a_pOwner);
    void Update(TFLOAT a_fDeltaTime);
    // Gives the four models back.
    void DestroyModels();
    // TTRUE when all four models exist.
    TBOOL HasModels();
    static void UpdateScrollCurve(TFLOAT a_fDeltaTime);

    TRef<AModelInstance> m_aModels[4]; // 0x00
    TFLOAT m_fAge;                   // 0x10: the ring's age
    TFLOAT m_fGrowth;                   // 0x14: the radius' growth speed
    TFLOAT m_fRadius;                   // 0x18: the radius
    ALinearPair m_oScroll;             // 0x1C
    TINT m_iKind;                     // 0x30: 0 or 1, the ring's kind
    TUINT8 m_aUnk34[0xC];              // 0x34..0x3F
    TVector4 m_vPosition;                 // 0x40: where the ring is
    ANTWorldEntity *m_pOwner;                    // 0x50: the entity that made it
    TUINT8 m_aUnk54[0xC];              // 0x54..0x5F
};

#endif
