#ifndef GAME_ACOLLISIONHITVIEW_H
#define GAME_ACOLLISIONHITVIEW_H

#include "toshi/TObject.h"

// The object returned by the collision search ACollisionManager2::CollideRay: its TObject is at
// +0x34, which is the only part the crocker projectile uses.
class ACollisionRayHitBase {
    TUINT8 m_aUnk00[0x34];
};

class ACollisionRayHit : public ACollisionRayHitBase, public TObject {
};

// AProjectileVlad's hit record holds the entity it hit at +0x34; its class
// is tested against AEnemy/ACalamitous and its ANTCharEntity fields are read.
class ANTWorldEntity;
// AProjectileWaterBomb reads a pointer to a TObject at +0x34 in the hit record
// returned by the same search.
class ACollisionHitView {
public:
    TUINT8 m_aUnk00[0x34];
    TObject *m_pObject; // 0x34
    TUINT8 m_aUnk38[4]; // 0x38
    TINT m_iOwnerKind;     // 0x3C: 1 or 2 makes AProjectileWaterSpray call the hit object
};

#endif
