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

    // Slots of AWorldPropStatic (include/game/ANTWorldEntity.h).
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void SetMatrix(const TMatrix44 &a_rcTransform);
    virtual void SetPosition(const TVector4 &a_rcPosition);
    virtual void SetVisible(TINT a_iVisible);
    virtual void ProcessParams(AEntityParams *a_pProperties);

    void Create(const TVector4 &a_rUnk1, const TVector4 &a_rColour, const TCHAR *a_szCreator,
                     const TVector4 &a_rUnk2, const TCHAR *a_szWaterProp, TINT a_iLevel, TINT a_iInfinite,
                     TFLOAT a_fa_f1, TFLOAT a_fa_f2, TFLOAT a_fa_f3);

    APropWater *m_pWater;           // 0x110: the water prop this crater belongs to
    TFLOAT m_fWaterOffset;                // 0x114: the WaterOffset property
    TINT m_iNozzleBone;                  // 0x118: the nozzle bone
    AParticleSystemGeneric *m_pEffect;      // 0x11C
};

#endif
