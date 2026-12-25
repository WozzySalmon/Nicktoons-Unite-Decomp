#ifndef GAME_ACOLLISIONHITVIEW_H
#define GAME_ACOLLISIONHITVIEW_H

#include "toshi/TObject.h"

// The object returned by the collision search fn_7F063540: its TObject is at
// +0x34, which is the only part the crocker projectile uses. Its own unit is
// still the original's code.
class TUnk7F063540Base {
    TUINT8 m_aUnk00[0x34];
};

class TUnk7F063540Result : public TUnk7F063540Base, public TObject {
};

// AProjectileVlad's hit record holds the entity it hit at +0x34; its class
// is tested against AEnemy/ACalamitous and its ANTCharEntity fields are read.
class ANTWorldEntity;
class TUnk7F063540VladResult {
public:
    TUINT8 m_aUnk00[0x34];
    ANTWorldEntity *m_pEntity; // 0x34: the hit entity
};

// AProjectileWaterBomb reads a pointer to a TObject at +0x34 in the hit
// record returned by the same search. Its own unit is still original code.
class ACollisionHitView {
public:
    TUINT8 m_aUnk00[0x34];
    TObject *m_pObject; // 0x34
    TUINT8 m_aUnk38[4]; // 0x38
    TINT m_iUnk3C;     // 0x3C: 1 or 2 makes AProjectileWaterSpray call the hit object
};

#endif
