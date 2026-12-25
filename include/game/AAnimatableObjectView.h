#ifndef GAME_AANIMATABLEOBJECTVIEW_H
#define GAME_AANIMATABLEOBJECTVIEW_H

#include "game/AModelInstance.h"
#include "game/ANamedAnimationSet.h"
#include "toshi/TRef.h"

// The object AAnimatableObjectManager::CreateObjectFromModel and
// AAnimatableObjectManager::CreateObjectFromType return for APropBall's 0xD0: the counted model at
// 0x3C is the only part its code reads. (It is an AAnimatableObject,
// include/game/AAnimatableObject.h, whose model ref is private.)
class AAnimatableObjectView {
public:
    TRef<ANamedAnimationSet> GetNamedRef() const { return m_refNamedAnimations; }

    TUINT8 m_aUnk00[0x28]; // 0x0..0x27
    TRef<ANamedAnimationSet> m_refNamedAnimations; // 0x28: the named animations
    TUINT8 m_aUnk2C[0x10]; // 0x2C..0x3B
    TRef<AModelInstance> m_refModel;
};

#endif
