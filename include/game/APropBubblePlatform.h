#ifndef GAME_APROPBUBBLEPLATFORM_H
#define GAME_APROPBUBBLEPLATFORM_H

#include "game/APropPlatform.h"

class TPString8;
class APropTramp;

// The large bubble platform: it gives the player the bubble powerup when it
// is hit. Its eight overrides are the entries that differ from
// APropPlatform's main vtable (_vt.13APropPlatform).
class APropBubblePlatform : public APropPlatform {
    TDECLARE_CLASS();

public:
    APropBubblePlatform();
    virtual ~APropBubblePlatform(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43
    virtual void Bounce(); // slot 85

    APropTramp *m_pTramp;   // 0x260
    TUINT8 m_aUnk264[0xC];  // 0x264..0x26F
};

#endif
