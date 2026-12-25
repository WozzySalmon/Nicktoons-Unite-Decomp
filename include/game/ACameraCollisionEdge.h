#ifndef GAME_ACAMERACOLLISIONEDGE_H
#define GAME_ACAMERACOLLISIONEDGE_H

#include "toshi/T2DList.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "toshi/TTransformObject.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"
#include "game/ACollisionObject.h"
#include "game/ACollisionModel.h"

extern TMatrix44 g_mWorldToCollision;
extern const TFLOAT g_fPi;
extern const TFLOAT g_fHalfPi;

// The objects of this unit have no constructors in Toshi decomps, so they
// are named after the functions that make or use them.
class ACameraCollisionEdge;
class TResource;
class AModelInstance;
class TModelSceneObject;
class TModelCollisionData;
class TMatrix44;
class TModel;

// An entry of the collision set: one collision mesh of a model.


// ACameraCollisionEdge's filter. It declares no destructor: the one the
// compiler writes (ACameraCollisionObject::~ACameraCollisionObject, in its vtable lbl_80052B78)
// only calls the base destructor.
class ACameraCollisionObject : public ACollisionObject {
public:
    ACameraCollisionObject(TObject *a_pOwner, TINT a_iFlags)
        : ACollisionObject(a_pOwner, a_iFlags)
    {
    }
};

class ACameraCollisionEdge : public TObject {
    TDECLARE_CLASS();

public:
    ACameraCollisionEdge();
    virtual ~ACameraCollisionEdge();

    AModelInstance *m_pObject;     // 0x04
    TINT m_iUnk08;               // 0x08
    ACameraCollisionObject *m_pFilter;     // 0x0C
    ACollisionModelSet *m_pSet;        // 0x10
    ACollisionModelInstance *m_pList;       // 0x14
};


#endif
