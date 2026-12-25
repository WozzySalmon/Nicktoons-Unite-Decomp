#ifndef GAME_ACAMERACOLLISIONEDGE_H
#define GAME_ACAMERACOLLISIONEDGE_H

#include "toshi/T2DList.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "toshi/TTransformObject.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"
#include "game/ACollisionObject.h"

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
class ACollisionModelInstance;
class ACollisionModelView {
public:
    // The model's collision mesh.
    TModelCollisionData *GetCollisionData() __asm__("GetCollisionData__15ACollisionModel");
    // The searches of one mesh (OPCODE unit): the list is the one being
    // searched, then the caller's arguments.
    TBOOL CollideRay(ACollisionModelInstance *a_pList, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5) __asm__("CollideRay__15ACollisionModelP23ACollisionModelInstanceP8TVector4T2PfP17ACollisionHitListi");
    TBOOL CollideRay(ACollisionModelInstance *a_pList, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("CollideRay__15ACollisionModelP23ACollisionModelInstanceP8TVector4T2Pfi");
    TBOOL CollideSphere(ACollisionModelInstance *a_pList, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5) __asm__("CollideSphere__15ACollisionModelP23ACollisionModelInstanceP8TVector4PfT2iP20ATriangleFunctorView");
    TBOOL CollideSweptBox(ACollisionModelInstance *a_pList, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5, TFLOAT a_f1, TINT a_i6, TINT a_i7, TINT a_i8) __asm__("CollideSweptBox__15ACollisionModelP23ACollisionModelInstanceP8TVector4N22PfT2fT5iP20ATriangleFunctorView");
    TBOOL CollideSweptSphere(ACollisionModelInstance *a_pList, TINT a_i1, TFLOAT a_f1, TINT a_i2, TINT a_i3, TINT a_i4, TFLOAT a_f2, TINT a_i5, TINT a_i6, TINT a_i7) __asm__("CollideSweptSphere__15ACollisionModelP23ACollisionModelInstanceP8TVector4fT2PfT2fT5iP20ATriangleFunctorView");
    TBOOL TestBox(ACollisionModelInstance *a_pList, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("TestBox__15ACollisionModelP23ACollisionModelInstanceP8TVector4T2iPv");
    void CollideBox(ACollisionModelInstance *a_pList, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("CollideBox__15ACollisionModelP23ACollisionModelInstanceP8TVector4T2Pvi");
};

// The 0x94-byte collision set built by __18ACollisionModelSet; its only virtual
// function (vtable pointer at +0x90) is the destructor, ACollisionModelSet::~ACollisionModelSet.
class ACollisionModelSet {
public:
    ACollisionModelSet();
    void Create(TModel *a_pModel);
    TINT Size();
    virtual ~ACollisionModelSet();
    // The mesh array's address, as an inline (the searches add the offset of
    // the mesh to it).
    ACollisionModelView **GetMeshes() { return m_apMeshes; }
    TINT m_iCount;                     // 0x0: ACollisionModelSet::Size returns it
    ACollisionModelView *m_apMeshes[0x21]; // 0x4
    TINT m_iNumMeshes;               // 0x88
    TINT m_iFirstMesh;               // 0x8C
};

// The 0x10-byte list built by ACollisionModelInstance::ACollisionModelInstance. Its set's meshes
// are searched by the functions below, which add up their meshes' answers
// (ACollisionModel::CollideRay and the others are the meshes' own searches, in the OPCODE unit).
class ACollisionModelInstance : public T2GenericDList::Node {
public:
    ACollisionModelInstance();
    void Create(ACollisionModelSet *a_pSet, TModelSceneObject *a_pEntity);
    void Destruct(TINT a_iMode);
    // The set's collision mesh a_iIndex.
    TModelCollisionData *GetCollisionData(TINT a_iIndex);
    // The world matrix of bone a_iBone of the entity (-1: the entity's own).
    void GetTransformForBone(TINT a_iBone, TMatrix44 *a_pOut);
    // The searches over the set's meshes.
    TBOOL CollideRay(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5);
    TBOOL CollideRay(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4);
    TBOOL CollideSphere(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5);
    TBOOL CollideSweptBox(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5, TFLOAT a_f1, TINT a_i6, TINT a_i7, TINT a_i8);
    TBOOL CollideSweptSphere(TINT a_i1, TFLOAT a_f1, TINT a_i2, TINT a_i3, TINT a_i4, TFLOAT a_f2, TINT a_i5, TINT a_i6, TINT a_i7);
    TBOOL TestBox(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4);
    void CollideBox(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4);
    ACollisionModelSet *m_pSet;       // 0x8: set by Create
    TModelSceneObject *m_pEntity;    // 0xC: set by Create
};


// ACameraCollisionEdge's filter. It declares no destructor: the one the
// compiler writes (ACameraCollisionObject::~ACameraCollisionObject, in its vtable lbl_80052B78)
// only calls the base destructor.
class ACameraCollisionObject : public ACollisionObject {
public:
    ACameraCollisionObject(TObject *a_pOwner, TINT a_iUnk)
        : ACollisionObject(a_pOwner, a_iUnk)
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
