#ifndef GAME_ACOLLISIONMODEL_H
#define GAME_ACOLLISIONMODEL_H

#include "toshi/T2DList.h"
#include "toshi/TMemory.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"
#include "game/ACollisionLibrary.h"

class TMatrix44;
class TModel;
class TModelCollisionData;
class TModelSceneObject;
class ACollisionModelInstance;
class ACollisionFunctor;
struct ACollisionHitList;

// The collision meshes of the models (code in game/ACollisionModel.cpp and
// game/ACollisionModelInstance.cpp) and the parts of the OPCODE collision
// library they use. The library itself stays the original's code (CLAUDE.md,
// Scope).

struct OpcodeSegment {
    OpcodePoint mP0;
    OpcodePoint mP1;
};

struct OpcodeLSS : public OpcodeSegment {
    TFLOAT mRadius;
};

struct OpcodeLSSCache : public OpcodeContainer {
    OpcodeLSSCache()
    {
        Model = TNULL;
        Previous.mP0 = OpcodePoint(0.0f, 0.0f, 0.0f);
        Previous.mP1 = OpcodePoint(0.0f, 0.0f, 0.0f);
        Previous.mRadius = 0.0f;
        FatCoeff = 1.1f;
    }
    const void *Model;
    OpcodeLSS Previous;
    TFLOAT FatCoeff;
};

struct OpcodeModel {
    OpcodeModel() __asm__("fn_7F251EE0");
    TBOOL Build(OpcodeCreate *a_pSettings) __asm__("fn_7F251F84");

    const OpcodeMeshInterface *mIMesh; // 0x0
    TUINT mModelCode;                  // 0x4
    void *mSource;                     // 0x8
    void *mTree;                       // 0xC
    void *m_pVTable;                   // 0x10
};

// A sphere for the sphere collider: centre and radius.
struct OpcodeSphere {
    TFLOAT m_aCentre[3];
    TFLOAT m_fRadius;
};

// OPCODE's VolumeCollider: the base of the colliders that find every triangle in a volume.
struct OpcodeCollider : public OpcodeColliderBase {
    // As in OPCODE, through the Container's own accessors: with the field
    // read directly, CSE reuses the count test's load for the list's test,
    // where the original reloads g_pCollisionQuery.
    TINT GetNbTouchedPrimitives() const { return mTouchedPrimitives ? mTouchedPrimitives->GetNbEntries() : 0; }
    const TINT *GetTouchedPrimitives() const { return mTouchedPrimitives ? mTouchedPrimitives->GetEntries() : TNULL; }

    OpcodeContainer *mTouchedPrimitives; // 0x10
    TFLOAT mCenterCoeff[3];              // 0x14
    TFLOAT mExtentsCoeff[3];             // 0x20
    TUINT mNbVolumeBVTests;              // 0x2C
    TUINT mNbVolumePrimTests;            // 0x30
};

// A box for the box collider: centre and half extents.
struct OpcodeAABB {
    TVector3 m_vCentre;
    TVector3 m_vExtents;
};

// The sphere collider (OPCODE's SphereCollider, 0x44 bytes).
struct OpcodeSphereCollider : public OpcodeCollider {
    OpcodeSphereCollider() __asm__("fn_7F25A8CC");
    TBOOL Collide(void *a_pCache, const OpcodeSphere &a_rSphere, OpcodeModel *a_pModel,
                  const TMatrix44 *a_pWorldS, const TMatrix44 *a_pWorldM) __asm__("fn_7F25A954");
    TFLOAT mCenter[3]; // 0x34
    TFLOAT mRadius2;   // 0x40: squared
};

// The box collider (OPCODE's AABBCollider, 0x88 bytes).
struct OpcodeAABBCollider : public OpcodeCollider {
    OpcodeAABBCollider() __asm__("fn_7F246828");
    TBOOL Collide(void *a_pCache, const OpcodeAABB &a_rBox, OpcodeModel *a_pModel) __asm__("fn_7F2468BC");
    TFLOAT mBox[2][3];       // 0x34: the centre and the half extents
    TFLOAT mMin[3];          // 0x4C
    TFLOAT mMax[3];          // 0x58
    TFLOAT mLeafVerts[3][3]; // 0x64: the triangle that is tested
};

// A capsule for the capsule collider: a segment and a radius.
struct OpcodeCapsule {
    TVector3 m_vStart;
    TVector3 m_vEnd;
    TFLOAT m_fRadius;
};

// The capsule collider (OPCODE's LSSCollider, 0x50 bytes).
struct OpcodeLSSCollider : public OpcodeCollider {
    OpcodeLSSCollider() __asm__("fn_7F24F460");
    TBOOL Collide(void *a_pCache, const OpcodeCapsule &a_rCapsule, OpcodeModel *a_pModel,
                  const TMatrix44 *a_pWorldL, const TMatrix44 *a_pWorldM) __asm__("fn_7F24F4CC");
    TFLOAT mSeg[2][3]; // 0x34: its two ends
    TFLOAT mRadius2;   // 0x4C: squared
};

class ACollisionQuery : public OpcodeRayCollider {
public:
    static void *operator new(TUINT) { return TMalloc(0x24c, TNULL, TNULL, -1); }
    ACollisionQuery();
    ~ACollisionQuery();

    OpcodeCollisionFaces m_oStabbedFaces; // 0x90: the triangles a ray hit
    TINT m_iRayCache;          // 0xA0: the last triangle that a ray hit
    OpcodeSphereCollider m_oSphereCollider;   // 0xA4
    OpcodeSphereCache m_oSphereCache; // 0xE8
    OpcodeAABBCollider m_oAABBCollider;   // 0x110
    OpcodeAABBCache m_oAABBCache; // 0x198
    OpcodeLSSCollider m_oLSSCollider;   // 0x1C8
    OpcodeLSSCache m_oLSSCache; // 0x218
};

// One collision mesh of a model with its OPCODE tree (0x50 bytes).
class ACollisionModel {
public:
    // TSTRIPPED and defined after the class: no copy of it is left here.
    static TSTRIPPED void *operator new(TUINT);
    ACollisionModel();
    virtual ~ACollisionModel();
    void Reset();
    TBOOL Create(TINT a_iIndex, TModel *a_pSource);
    OpcodeModel *GetTree();
    void CollideBox(class ACollisionModelInstance *a_pList, TVector4 *a_pCentre, TVector4 *a_pExtents, ACollisionHitBlockOwner *a_pPool,
                     TINT a_iMask);
    TBOOL TestBox(class ACollisionModelInstance *a_pList, TVector4 *a_pCentre, TVector4 *a_pExtents, TINT a_iMask,
                      ACollisionFunctor *a_pFilter);
    TBOOL CollideRay(class ACollisionModelInstance *a_pList, TVector4 *a_pStart, TVector4 *a_pDirection, TFLOAT *a_pfDistance,
                      TINT a_iMask);
    TBOOL CollideRay(class ACollisionModelInstance *a_pList, TVector4 *a_pStart, TVector4 *a_pDirection, TFLOAT *a_pfDistance,
                      struct ACollisionHitList *a_pHits, TINT a_iMask);
    TBOOL CollideSphere(class ACollisionModelInstance *a_pList, TVector4 *a_pSphere, TFLOAT *a_pfDepth, TVector4 *a_pNormal,
                      TINT a_iMask, class ACollisionFunctor *a_pFilter);
    TBOOL CollideSweptBox(class ACollisionModelInstance *a_pList, TVector4 *a_pCentre, TVector4 *a_pExtents, TVector4 *a_pDirection,
                      TFLOAT *a_pfTime, TVector4 *a_pNormal, TFLOAT a_fMaxStep, TFLOAT *a_pfStep, TINT a_iMask,
                      class ACollisionFunctor *a_pFilter);
    TBOOL CollideSweptSphere(class ACollisionModelInstance *a_pList, TVector4 *a_pStart, TFLOAT a_fRadius, TVector4 *a_pDirection,
                      TFLOAT *a_pfTime, TVector4 *a_pNormal, TFLOAT a_fMaxStep, TFLOAT *a_pfStep, TINT a_iMask,
                      class ACollisionFunctor *a_pFilter);
    TModelCollisionData *GetCollisionData();

    TVector4 m_vCentre;       // the bounding sphere's centre
    TFLOAT m_fRadius;         // and its radius
    TModel *m_pModel; // 0x14
    TINT m_iMesh;
    OpcodeModel m_oTree;   // 0x1C
    OpcodeMeshInterface m_oMeshInterface;   // 0x30
};

// A model's collision meshes (0x94 bytes): a fixed array of up to 0x20. The
// vtable pointer comes last.
class ACollisionModelSet {
public:
    ACollisionModelSet();
    virtual ~ACollisionModelSet();
    TINT Size();
    void Clear();
    void PushBack(ACollisionModel **a_ppItem);
    TBOOL Create(TModel *a_pModel);
    // The mesh array's address, as an inline (the searches add the offset of
    // the mesh to it).
    ACollisionModel **GetMeshes() TSTRIPPED;

    TINT m_iCount;                     // 0x0
    ACollisionModel *m_apMeshes[0x20]; // 0x4
    TModel *m_pModel;                  // 0x84
    TINT m_iNumMeshes;                 // 0x88: how many of them the searches use
    TINT m_iFirstMesh;                 // 0x8C: the first one the long ray search uses
};

inline ACollisionModel **ACollisionModelSet::GetMeshes() { return m_apMeshes; }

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
    TBOOL CollideRay(TVector4 *a_pStart, TVector4 *a_pDirection, TFLOAT *a_pfDistance, ACollisionHitList *a_pHits, TINT a_iMask);
    TBOOL CollideRay(TVector4 *a_pStart, TVector4 *a_pDirection, TFLOAT *a_pfDistance, TINT a_iMask);
    TBOOL CollideSphere(TVector4 *a_pSphere, TFLOAT *a_pfDepth, TVector4 *a_pNormal, TINT a_iMask, ACollisionFunctor *a_pFilter);
    TBOOL CollideSweptBox(TVector4 *a_pCentre, TVector4 *a_pExtents, TVector4 *a_pDirection, TFLOAT *a_pfTime, TVector4 *a_pNormal,
                          TFLOAT a_fMaxStep, TFLOAT *a_pfStep, TINT a_iMask, ACollisionFunctor *a_pFilter);
    TBOOL CollideSweptSphere(TVector4 *a_pStart, TFLOAT a_fRadius, TVector4 *a_pDirection, TFLOAT *a_pfTime, TVector4 *a_pNormal,
                             TFLOAT a_fMaxStep, TFLOAT *a_pfStep, TINT a_iMask, ACollisionFunctor *a_pFilter);
    TBOOL TestBox(TVector4 *a_pCentre, TVector4 *a_pExtents, TINT a_iMask, ACollisionFunctor *a_pFilter);
    void CollideBox(TVector4 *a_pCentre, TVector4 *a_pExtents, ACollisionHitBlockOwner *a_pHits, TINT a_iMask);

    ACollisionModelSet *m_pSet;       // 0x8: set by Create
    TModelSceneObject *m_pEntity;    // 0xC: set by Create
};

#endif
