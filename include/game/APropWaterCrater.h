#ifndef GAME_APPROPWATERCRATER_H
#define GAME_APPROPWATERCRATER_H

#include "game/AWorldPropStatic.h"
#include "game/APropWater.h"
#include "game/AWeaponWaterSprayImpl.h"

class TMatrix44;
class AEntityParams;

// The water crater prop (0x120 bytes). It reads its water properties in slot
// 34 and creates the nozzle effects in slot 11. Its code is in
// src/game/APropWaterCrater.cpp.
class APropWaterCrater : public AWorldPropStatic {
    TDECLARE_CLASS();

public:
    APropWaterCrater();
    virtual ~APropWaterCrater();

    // Slots of AWorldPropStatic (the address names come from
    // include/game/ANTWorldEntity.h).
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime);
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform);
    virtual void Unk7F084118(const TVector4 &a_rcPosition);
    virtual void Unk7F08461C(TINT a_iUnk);
    virtual void Unk7F0828CC(AEntityParams *a_pProperties);

    void Unk7F13C748(const TVector4 &a_rUnk1, const TVector4 &a_rColour, const TCHAR *a_szCreator,
                     const TVector4 &a_rUnk2, const TCHAR *a_szWaterProp, TINT a_iUnk6, TINT a_iUnk7,
                     TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3);

    APropWater *m_pUnk110;           // 0x110: the water prop this crater belongs to
    TFLOAT m_fUnk114;                // 0x114: the WaterOffset property
    TINT m_iUnk118;                  // 0x118: the nozzle bone
    AParticleSystemGeneric *m_pEffect;      // 0x11C
};

#endif
