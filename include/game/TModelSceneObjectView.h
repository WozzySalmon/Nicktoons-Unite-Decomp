#ifndef GAME_TMODELSCENEOBJECTVIEW_H
#define GAME_TMODELSCENEOBJECTVIEW_H

#include "game/AModelInstance.h"
#include "toshi/TRef.h"
#include "toshi/TManagedModel.h"
#include "toshi/TModel.h"
#include "toshi/TTransformObject.h"

// The transform object at AModelInstance's 0x4, which a bone matrix is
// read from (its unit is not decompiled). Only what the ghost units use is
// declared.
// It is the scene object of toshi/TModelSceneObject.h (TModelSceneObject, OpenBarnyard's
// TSceneObject) declared a second time: the managed model at 0x0, the Toshi
// model instance at 0x4 (whose TModel holds the bounding sphere the entities
// cull with, and whose skeleton instance AAnimatableObject animates), the
// transform at 0x10 and the flags at 0x70.
class TModelSceneObjectViewBase {
public:
    TManagedModel *m_pModelRef;       // 0x0
    TModelInstance *m_pModelInstance; // 0x4
    TUINT8 m_aUnk08[0x4];             // 0x8..0xB
    TFLOAT m_fUnk0C;                  // 0xC
};

class TModelSceneObjectView : public TModelSceneObjectViewBase, public TTransformObject {
public:
    // fn_7F053CF8 sets this on each model's transform object.
    TUINT32 m_uiFlags;   // 0x70: AAnimatableObject sets bit 4
    TUINT8 m_aUnk74[0x14]; // 0x74..0x87
    TFLOAT m_fOpacity;       // 0x88: AAnimatableObject sets 1.0
    TFLOAT m_fShadeCoeff;       // 0x8C
};

#endif
