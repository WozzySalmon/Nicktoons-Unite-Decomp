// Unit 0x7F064A8C-0x7F067CF8: the collision mesh sets and the collision material manager.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/ACollisionManager2.h"
#include "game/AEntityHash.h"
#include "game/ANTWorldEntity.h"
#include "toshi/TPString8Static.h"
#include "toshi/TUtil.h"
#include "toshi/TModel.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TPlane.h"
#include "toshi/T2Vector.h"
#include "toshi/T2SortedVector.h"

// The collision material names (bit names of the collision flags).
TPString8Static s_strCollisionChar("collision_char");
TPString8Static s_strCollisionWater("collision_water");
TPString8Static s_strCollisionGoo("collision_goo");
TPString8Static s_strCollisionPhase("collision_phase");
TPString8Static s_strCollisionDamage("collision_damage");
TPString8Static s_strCollisionKback("collision_kback");
TPString8Static s_strCollisionKbackdam("collision_kbackdam");
TPString8Static s_strCollisionNopathfind("collision_nopathfind");
TPString8Static s_strCollisionPathonly("collision_pathonly");
TPString8Static s_strCollisionCameraonly("collision_cameraonly");
TPString8Static s_strCollisionNoocclude("collision_noocclude");

// The collision query object the game keeps in g_pCollisionQuery (0x24c bytes).
// Its members are classes of the collision library that are still the
// original's code, so they are raw storage here and their constructors and
// destructors are called by address.
void Unk7F2545B0(void *a_pThis) __asm__("fn_7F2545B0");
void Unk7F2465C0(void *a_pThis) __asm__("fn_7F2465C0");
void Unk7F2465FC(void *a_pThis, TINT a_iFlags) __asm__("fn_7F2465FC");
void Unk7F25A8CC(void *a_pThis) __asm__("fn_7F25A8CC");
void Unk7F25A924(void *a_pThis, TINT a_iFlags) __asm__("fn_7F25A924");
void Unk7F246828(void *a_pThis) __asm__("fn_7F246828");
void Unk7F246870(void *a_pThis, TINT a_iFlags) __asm__("fn_7F246870");
void Unk7F24F460(void *a_pThis) __asm__("fn_7F24F460");
void Unk7F24F49C(void *a_pThis, TINT a_iFlags) __asm__("fn_7F24F49C");
void Unk7F254618(void *a_pThis, TINT a_iFlags) __asm__("fn_7F254618");

struct OpcodePoint {
    OpcodePoint() {}
    OpcodePoint(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) : m_fX(a_fX), m_fY(a_fY), m_fZ(a_fZ) {}
    OpcodePoint(const OpcodePoint &a_rVec) : m_fX(a_rVec.m_fX), m_fY(a_rVec.m_fY), m_fZ(a_rVec.m_fZ) {}
    ~OpcodePoint() {}
    OpcodePoint &Zero()
    {
        m_fX = m_fY = m_fZ = 0.0f;
        return *this;
    }
    OpcodePoint &Set(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
    {
        m_fX = a_fX;
        m_fY = a_fY;
        m_fZ = a_fZ;
        return *this;
    }
    TFLOAT m_fX, m_fY, m_fZ;
};

// The base of the three collision settings objects (fn_7F2465C0 builds it).
struct OpcodeContainer {
    OpcodeContainer() __asm__("fn_7F2465C0");
    TUINT8 m_aUnk00[0x10];
};

struct OpcodeSphereCache : public OpcodeContainer {
    OpcodeSphereCache() : m_iUnk10(0), m_vUnk14(0.0f, 0.0f, 0.0f), m_fUnk20(0.0f), m_fUnk24(1.1f)
    {
    }
    TINT m_iUnk10;
    OpcodePoint m_vUnk14;
    TFLOAT m_fUnk20, m_fUnk24;
};

struct OpcodeAABBCache : public OpcodeContainer {
    OpcodeAABBCache()
    {
        m_iUnk10 = 0;
        m_fUnk2C = 1.1f;
        m_vUnk14.Zero();
        m_vUnk20.Zero();
    }
    TINT m_iUnk10;
    OpcodePoint m_vUnk14;
    OpcodePoint m_vUnk20;
    TFLOAT m_fUnk2C;
};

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
        m_iUnk10 = 0;
        m_oPrevious.mP0 = OpcodePoint(0.0f, 0.0f, 0.0f);
        m_oPrevious.mP1 = OpcodePoint(0.0f, 0.0f, 0.0f);
        m_oPrevious.mRadius = 0.0f;
        m_fFatCoeff = 1.1f;
    }
    TINT m_iUnk10;
    OpcodeLSS m_oPrevious;
    TFLOAT m_fFatCoeff;
};

struct OpcodeRayCollider {
    OpcodeRayCollider() __asm__("fn_7F2545B0");
    TUINT8 m_aUnk00[0x90];
};
// The faces a collision query found (a count and the face indices).
struct OpcodeTouchedFaces {
    TINT m_iUnk0;
    TINT m_iCount;
    TINT *m_pItems;
    TINT GetNbEntries() const { return m_iCount; }
    TINT *GetEntries() const { return m_pItems; }
};

// A sphere for the sphere collider: centre and radius.
struct OpcodeSphere {
    TFLOAT m_aCentre[3];
    TFLOAT m_fRadius;
};

struct OpcodeModel;

// The fields of the collision library's volume colliders (OPCODE's
// Collider and VolumeCollider) the queries read: the flags at 0x0 (bit 2:
// something was touched) and the list of touched faces at 0x10, after
// Collider's vtable pointer.
struct OpcodeCollider {
    TUINT GetContactStatus() const { return m_uiFlags & 4; }
    // As in OPCODE, through the Container's own accessors: with the field
    // read directly, CSE reuses the count test's load for the list's test,
    // where the original reloads g_pCollisionQuery.
    TINT GetNbTouchedPrimitives() const { return m_pTouched ? m_pTouched->GetNbEntries() : 0; }
    const TINT *GetTouchedPrimitives() const { return m_pTouched ? m_pTouched->GetEntries() : TNULL; }

    TUINT m_uiFlags;                // 0x0
    TUINT8 m_aUnk04[0xC];
    OpcodeTouchedFaces *m_pTouched;  // 0x10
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
    TUINT8 m_aUnk14[0x30];
};
// The box collider (OPCODE's AABBCollider, 0x88 bytes).
struct AABBColliderView : public OpcodeCollider {
    AABBColliderView() __asm__("fn_7F246828");
    TBOOL Collide(void *a_pCache, const OpcodeAABB &a_rBox, OpcodeModel *a_pModel) __asm__("fn_7F2468BC");
    TUINT8 m_aUnk14[0x74];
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
    TUINT8 m_aUnk14[0x3C];
};

class ACollisionQuery : public OpcodeRayCollider {
public:
    static void *operator new(TUINT) { return TMalloc(0x24c, TNULL, TNULL, -1); }
    ACollisionQuery();
    ~ACollisionQuery();

    OpcodeContainer m_oUnk90;     // 0x90
    TINT m_iUnkA0;             // 0xA0
    OpcodeSphereCollider m_oUnkA4;   // 0xA4
    OpcodeSphereCache m_oUnkE8; // 0xE8
    AABBColliderView m_oUnk110;   // 0x110
    OpcodeAABBCache m_oUnk198; // 0x198
    OpcodeLSSCollider m_oUnk1C8;   // 0x1C8
    OpcodeLSSCache m_oUnk218; // 0x218
};

// A collision mesh section: its two members are classes of the collision
// library (still the original's code).
struct OpcodeCreate;
struct OpcodeModel {
    OpcodeModel() __asm__("fn_7F251EE0");
    TBOOL Unk7F251F84(OpcodeCreate *a_pSettings) __asm__("fn_7F251F84");
    TUINT8 m_aUnk00[0x14];
};
struct OpcodeMeshInterface {
    OpcodeMeshInterface() __asm__("fn_7F251D94");
    TBOOL Unk7F251EB4(TINT a_iUnk, TINT a_iUnk2) __asm__("fn_7F251EB4");
    // Inline setters (ACollisionModel::Create stores m_iUnk4 through the object's own
    // address, which it passes on to Unk7F251EB4).
    void SetUnk0(TINT a_iUnk0) { m_iUnk0 = a_iUnk0; }
    void SetUnk4(TINT a_iUnk4) { m_iUnk4 = a_iUnk4; }
    TINT m_iUnk0;
    TINT m_iUnk4;
    TINT m_iUnk8;
    TINT m_iUnkC;
};
void Unk7F251F1C(void *a_pThis, TINT a_iFlags) __asm__("fn_7F251F1C");
void Unk7F251DB0(void *a_pThis, TINT a_iFlags) __asm__("fn_7F251DB0");

// The settings object the collision library's build takes (0x1C bytes).
struct OpcodeCreate {
    OpcodeCreate() __asm__("fn_7F24C23C");
    void *m_pUnk0;
    TINT m_iUnk4;
    TINT m_iUnk8;
    TINT m_iUnkC;
    TINT m_iUnk10;
    TINT m_iUnk14;
    TINT m_iUnk18;
};

class ACollisionModel {
public:
    // TSTRIPPED and defined after the class: no copy of it is left here.
    static TSTRIPPED void *operator new(TUINT);
    ACollisionModel();
    virtual ~ACollisionModel();
    void Reset();
    TBOOL Create(TINT a_iIndex, TModel *a_pSource);
    OpcodeModel *GetTree();
    void CollideBox(class ACollisionModelInstance *a_pList, TVector4 *a_pCentre, TVector4 *a_pExtents, void *a_pPool,
                     TINT a_iMask);
    TBOOL TestBox(class ACollisionModelInstance *a_pList, TVector4 *a_pCentre, TVector4 *a_pExtents, TINT a_iMask,
                      void *a_pFilter);
    TBOOL CollideRay(class ACollisionModelInstance *a_pList, TVector4 *a_pStart, TVector4 *a_pDirection, TFLOAT *a_pfDistance,
                      TINT a_iMask);
    TBOOL CollideRay(class ACollisionModelInstance *a_pList, TVector4 *a_pStart, TVector4 *a_pDirection, TFLOAT *a_pfDistance,
                      struct ACollisionHitList *a_pHits, TINT a_iMask);
    TBOOL CollideSphere(class ACollisionModelInstance *a_pList, TVector4 *a_pSphere, TFLOAT *a_pfDepth, TVector4 *a_pNormal,
                      TINT a_iMask, class ATriangleFunctorView *a_pFilter);
    TBOOL CollideSweptBox(class ACollisionModelInstance *a_pList, TVector4 *a_pCentre, TVector4 *a_pExtents, TVector4 *a_pDirection,
                      TFLOAT *a_pfTime, TVector4 *a_pNormal, TFLOAT a_fMaxStep, TFLOAT *a_pfStep, TINT a_iMask,
                      class ATriangleFunctorView *a_pFilter);
    TBOOL CollideSweptSphere(class ACollisionModelInstance *a_pList, TVector4 *a_pStart, TFLOAT a_fRadius, TVector4 *a_pDirection,
                      TFLOAT *a_pfTime, TVector4 *a_pNormal, TFLOAT a_fMaxStep, TFLOAT *a_pfStep, TINT a_iMask,
                      class ATriangleFunctorView *a_pFilter);
    TModelCollisionData *GetCollisionData();

    TVector4 m_vUnk00;       // the bounding sphere's centre
    TFLOAT m_fUnk10;         // and its radius
    TModel *m_pUnk14; // 0x14
    TINT m_iUnk18;
    OpcodeModel m_oUnk1C;   // 0x1C
    OpcodeMeshInterface m_oUnk30;   // 0x30
};

inline void *ACollisionModel::operator new(TUINT) { return TMalloc(0x50, TNULL, TNULL, -1); }

// A fixed array of 0x20 collision mesh sections (vtable lbl_8004FC60).
class ACollisionModelSet {
public:
    ACollisionModelSet();
    virtual ~ACollisionModelSet();
    TINT Size() __asm__("Size__18ACollisionModelSet");
    ACollisionModel **At(TINT a_iIndex);
    void Clear();
    void PushBack(ACollisionModel **a_ppItem);
    TBOOL Create(TModel *a_pSource);

    TINT m_iCount;                  // 0x0
    ACollisionModel *m_apUnk04[0x20];  // 0x4
    TModel *m_pUnk84;   // 0x84
    TINT m_iUnk88;                  // 0x88
    TINT m_iUnk8C;                  // 0x8C
};

extern ACollisionQuery *g_pCollisionQuery __asm__("g_pCollisionQuery");

// FLT_MAX (in .sdata2).
extern const TFLOAT g_fMaxFloat __asm__("g_fMaxFloat");

// A reference count whose reader adds one (called by the section loops).
struct AHitStackView {
    TINT Size() __asm__("Size__13AHitStackView");
    TINT m_iUnk0;
};

// A logging stub: it does nothing, but a function with `...` still saves the
// argument registers.
void DebugPrintf(const TCHAR *a_szFormat, ...) __asm__("DebugPrintf__FPCce");

// A triangle the sphere test (ACollisionModel::CollideSphere) touches: its collision group,
// its plane's normal and its three vertices. 0x30 bytes and 16-aligned, so
// the vector's items start at 0x10. Copied as a block.
struct ASphereHit {
    ASphereHit() {}
    TINT m_iGroup;                                    // 0x0
    TVector4 m_vNormal __attribute__((aligned(16)));  // 0x10
    void *m_apVertices[3];                            // 0x20
};

// Sorts the triangles by how far their normal points along z (either way).
struct ASphereHitNormalSort {
    TINT operator()(const ASphereHit &a_rcHit1, const ASphereHit &a_rcHit2) const
    {
        return TMath::Compare(TMath::Abs(a_rcHit1.m_vNormal.z) - TMath::Abs(a_rcHit2.m_vNormal.z));
    }
};

typedef T2Vector<ASphereHit, 100> TUnk7F065644HitVector;
typedef T2SortedVector<ASphereHit, TUnk7F065644HitVector, ASphereHitNormalSort> TUnk7F065644Hits;

template <>
TINT TUnk7F065644HitVector::Size() const;

template <>
TUnk7F065644HitVector::Iterator::Iterator(TUnk7F065644HitVector *a_pVector, TINT a_iIndex);

// Both the binary search and the scan of equal normals use the same
// items pointer. At() in the scan folds the z offset into the pointer.
template <>
inline TUnk7F065644Hits::Iterator TUnk7F065644Hits::FindInsertionPoint(const ASphereHit &a_rcValue, TBOOL &a_rbNotUnique)
{
    TINT iSearchStart = 0;
    TINT iSearchEnd = TUnk7F065644HitVector::Size() - 1;
    a_rbNotUnique = TFALSE;

    while (iSearchStart <= iSearchEnd) {
        TINT iMiddle = (iSearchStart + iSearchEnd) / 2;
        ASphereHit *pItems = m_aItems;
        TINT iSortResult = ASphereHitNormalSort()(a_rcValue, pItems[iMiddle]);

        if (iSortResult < 0) {
            iSearchEnd = iMiddle - 1;
        } else if (iSortResult > 0) {
            iSearchStart = iMiddle + 1;
        } else {
            // Skips the equal items, so the new one goes after them.
            for (++iMiddle; iMiddle <= iSearchEnd && ASphereHitNormalSort()(a_rcValue, pItems[iMiddle]) == 0; ++iMiddle)
                ;
            a_rbNotUnique = TTRUE;
            return Iterator(this, iMiddle);
        }
    }

    return Iterator(this, iSearchStart);
}

// The iterators over the hit list the ray casts return (see
// ACollisionHitIteratorView in ACollisionManager2.h).
struct ACollisionHitBegin {
    ACollisionHitBegin(ACollisionHitArray *a_pList) __asm__("__18ACollisionHitBeginP18ACollisionHitArray");
    TINT m_iUnk0;
    ACollisionHitArray *m_pUnk4;
};

struct ACollisionHitEnd {
    ACollisionHitEnd(ACollisionHitArray *a_pList) __asm__("__16ACollisionHitEndP18ACollisionHitArray");
    TINT m_iUnk0;
    ACollisionHitArray *m_pUnk4;
};

template <>
void TUnk7F065644HitVector::InsertGap(TINT a_iGapAt, TINT a_iGapSize, TBOOL a_bUseMemMove);

template <>
TUnk7F065644HitVector::Iterator TUnk7F065644HitVector::InsertBefore(Iterator a_itInsertBefore, const ASphereHit &a_rItem,
                                                                    TBOOL a_bUseMemMove);

// A triangle the swept sphere test (ACollisionModel::CollideSweptSphere) touches: its collision
// group, its plane, the start's distance from the plane and its three
// vertices (0x30 bytes, 16-aligned; copied member by member).
struct ASweptSphereHit {
    ASweptSphereHit() {}
    ASweptSphereHit &operator=(const ASweptSphereHit &a_rOther)
    {
        m_iGroup = a_rOther.m_iGroup;
        m_oPlane = a_rOther.m_oPlane;
        m_fDistance = a_rOther.m_fDistance;
        for (TINT i = 0; i < 3; i++)
            m_apVertices[i] = a_rOther.m_apVertices[i];
        return *this;
    }
    TINT m_iGroup;                                   // 0x0
    TPlane m_oPlane __attribute__((aligned(16)));  // 0x10: the normal, then the distance
    TFLOAT m_fDistance;                              // 0x20
    void *m_apVertices[3];                           // 0x24
};

// Sorts the triangles by the start's distance from their plane.
struct ASweptHitDistanceSort {
    TINT operator()(const ASweptSphereHit &a_rcHit1, const ASweptSphereHit &a_rcHit2) const
    {
        return TMath::Compare(a_rcHit1.m_fDistance - a_rcHit2.m_fDistance);
    }
};

typedef T2Vector<ASweptSphereHit, 100> TUnk7F066A50HitVector;
typedef T2SortedVector<ASweptSphereHit, TUnk7F066A50HitVector, ASweptHitDistanceSort> TUnk7F066A50Hits;

template <>
TINT TUnk7F066A50HitVector::Size() const;

template <>
TUnk7F066A50HitVector::Iterator::Iterator(TUnk7F066A50HitVector *a_pVector, TINT a_iIndex);

template <>
inline TUnk7F066A50Hits::Iterator TUnk7F066A50Hits::FindInsertionPoint(const ASweptSphereHit &a_rcValue, TBOOL &a_rbNotUnique)
{
    TINT iSearchStart = 0;
    TINT iSearchEnd = TUnk7F066A50HitVector::Size() - 1;
    a_rbNotUnique = TFALSE;

    while (iSearchStart <= iSearchEnd) {
        TINT iMiddle = (iSearchStart + iSearchEnd) / 2;
        ASweptSphereHit *pItems = m_aItems;
        TINT iSortResult = ASweptHitDistanceSort()(a_rcValue, pItems[iMiddle]);

        if (iSortResult < 0) {
            iSearchEnd = iMiddle - 1;
        } else if (iSortResult > 0) {
            iSearchStart = iMiddle + 1;
        } else {
            // Skips the equal items, so the new one goes after them.
            for (++iMiddle; iMiddle <= iSearchEnd && ASweptHitDistanceSort()(a_rcValue, pItems[iMiddle]) == 0; ++iMiddle)
                ;
            a_rbNotUnique = TTRUE;
            return Iterator(this, iMiddle);
        }
    }

    return Iterator(this, iSearchStart);
}

template <>
void TUnk7F066A50HitVector::InsertGap(TINT a_iGapAt, TINT a_iGapSize, TBOOL a_bUseMemMove);

template <>
TUnk7F066A50HitVector::Iterator TUnk7F066A50HitVector::InsertBefore(Iterator a_itInsertBefore, const ASweptSphereHit &a_rItem,
                                                                    TBOOL a_bUseMemMove);

// The object that tells a collision query which collision objects to skip
// (slot 7 returning 1) and which to accept without the flag test (slot 5).
class ACollisionFunctorView {
public:
    virtual ~ACollisionFunctorView();
    virtual void PreFilterSweptSpherePoly();
    virtual void PreFilterSpherePoly();
    virtual TBOOL PreFilterAABBPoly(void *a_pUnk);
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pObject);
    virtual void HitGroup();
    virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject);
};

class ACollisionModelInstance;
TBOOL TestBox(ACollisionModelInstance *a_pList, const TVector4 &a_rStart, TVector4 *a_pBox, TINT a_iType,
                  ACollisionFunctorView *a_pFilter) __asm__("TestBox__23ACollisionModelInstanceiiii");
TBOOL TMath_AABBVsAABB(const TVector4 &a_rStart, TVector4 *a_pBox, TVector4 *a_pMin, TVector4 *a_pMax,
                  TINT a_iUnk) __asm__("AABBVsAABB__5TMathRC8TVector4N31Pi");

// The record ACollisionManager2::CollectInBox reads: a box (centre at 0x10, extents at 0x20), the
// query flags, the mask and the collision object to ignore.
struct ACollisionBoxQuery {
    TUINT8 m_aUnk00[0x10];
    TVector4 m_vUnk10;
    TVector4 m_vUnk20;
    TINT m_iUnk30;           // flags: 1 skips the entity search, 2 the list
    TINT m_iUnk34;           // mask
    TINT m_iUnk38;
    ACollisionObject *m_pUnk3C;  // ignored
    AEntityHashCallback *m_pUnk40;
};

// The cache of per-object results (NewOwner finds or makes an entry).
struct ACollisionCacheEntry {
    TINT m_iUnk0;
    AHitStackView m_oUnk4;
};

class ACollisionCacheView {
public:
    ACollisionCacheEntry *NewOwner(ACollisionObject *a_pObject) __asm__("NewOwner__17ACollisionHitPooli");
    void ReturnOwner(ACollisionCacheEntry *a_pEntry) __asm__("ReturnOwner__17ACollisionHitPoolP23ACollisionHitBlockOwner");
};

void CollideBox(ACollisionObject *a_pObject, TVector4 *a_pCentre, TVector4 *a_pExtents, ACollisionCacheEntry *a_pEntry,
                 TINT a_iUnk) __asm__("CollideBox__16ACollisionObjectRC8TVector4T1Pvi");

TBOOL CollideRay(ACollisionObject *a_pObject, const TVector4 &a_rStart, const TVector4 &a_rDirection,
                  TFLOAT *a_pfDistance, TINT a_iUnk) __asm__("CollideRay__16ACollisionObjectRC8TVector4T1Rfi");

TBOOL CollideSphere(ACollisionObject *a_pObject, TVector4 *a_pQuery, TFLOAT *a_pfValue, void *a_pUnk, TINT a_iUnk3,
                  ACollisionFunctorView *a_pFilter) __asm__("CollideSphere__16ACollisionObjectRC8TVector4iiii");

TBOOL CollideSweptSphere(ACollisionObject *a_pObject, const TVector4 &a_rStart, TFLOAT a_fRadius, void *a_pUnk,
                  TFLOAT *a_pfDistance, void *a_pUnk2, TFLOAT a_fExtra, void *a_pUnk3,
                  ACollisionFunctorView *a_pFilter, TINT a_iType) __asm__("CollideSweptSphere__16ACollisionObjectRC8TVector4T1PfP8TVector4iiiff");

TBOOL CollideRay(ACollisionObject *a_pObject, const TVector4 &a_rStart, const TVector4 &a_rDirection,
                  TFLOAT *a_pfDistance, void *a_pHits, TINT a_iType) __asm__("CollideRay__16ACollisionObjectRC8TVector4T1RfPvi");

// The hit list the ground tests build on the stack: a count followed by
// 0x100 empty records (each built by the record's constructor).
struct AGroundTestHits {
    AGroundTestHits() : m_iCount(0) {}
    TINT m_iCount;
    ACollisionHitRecord m_aHits[0x100];
};

// How ACollisionModel::CollideRay sees the collision query object in g_pCollisionQuery: the ray
// it fills in, the result flags and the list of triangle hits.
struct ACollisionQueryHit {
    TINT m_iUnk0;       // the triangle
    TFLOAT m_fUnk4;     // where along the ray
    TINT m_aUnk8[2];
};

struct ACollisionQueryData {
    TINT m_iUnk0;            // bit 2: something was hit
    TUINT8 m_aUnk04[0x58];
    void *m_pUnk5C;          // 0x5C
    TUINT8 m_aUnk60[0x24];
    TFLOAT m_fUnk84;         // 0x84: the longest distance
    TINT m_iUnk88;
    TINT m_iUnk8C;
    TUINT8 m_aUnk90[4];
    TUINT m_iUnk94;          // 0x94: bytes of hits
    ACollisionQueryHit *m_pUnk98;
};

void ACollisionModelInstance_GetTransformForBone(class ACollisionModelInstance *a_pList, TINT a_iBone, TMatrix44 *a_pOut) __asm__("GetTransformForBone__23ACollisionModelInstanceiP9TMatrix44");
void Unk7F2546E8(void *a_pQuery, TFLOAT *a_pRay, OpcodeModel *a_pMesh, TMatrix44 *a_pMatrix, TINT *a_pOut) __asm__("fn_7F2546E8");

// The object the sphere, box and capsule tests ask about each triangle
// (with the triangle's normal in world space; TTRUE skips it: slot 0 for
// the box sweep, slot 1 for the sphere sweep, slot 2 for the sphere) and
// tell which collision group they settled on (slot 5). Its first slot is
// not a destructor.
class ATriangleFunctorView {
public:
    virtual TBOOL PreFilterSweptAABBPoly(TVector4 *a_pNormal);
    virtual TBOOL PreFilterSweptSpherePoly(TVector4 *a_pNormal);
    virtual TBOOL PreFilterSpherePoly(TVector4 *a_pNormal);
    virtual void PreFilterAABBPoly();
    virtual void HitNonSolidObject();
    virtual void HitGroup(TModelCollisionData::CollGroup *a_pGroup);
};

// The normal of the triangle through three vertices.
void TMath_TriangleUnscaledNormalCounterClockwise(TVector4 *a_pOut, void **a_ppVertices) __asm__("TriangleUnscaledNormalCounterClockwise__5TMathR8TVector4PCPC8TVector3");

// The three axes, for the side of the box a sweep hit.
extern const TVector4 *const s_apUnk800B7FEC[3] __asm__("lbl_800B7FEC");
extern const TFLOAT g_fEpsilon __asm__("g_fEpsilon");

// A triangle of a collision mesh as the ray test sees it: three vertices
// at 0x10, 0x1C and 0x28 and an object with a vtable at 0x40.
struct ACollisionTriangle {
    TINT m_iUnk0;
    TUINT8 m_aUnk04[0xC];
    TFLOAT m_aVertices[3][3];   // 0x10
    TUINT8 m_aUnk34[0xC];
    TVector4 m_vUnk40;          // the triangle's normal
};

// The array the triangles are kept in (count first, then the pointers).
struct ACollisionTriangleArray {
    TINT Size() __asm__("Size__13AHitStackView");
    ACollisionTriangle **At(TINT a_iIndex) __asm__("At__18ACollisionModelSeti");
};

struct ACollisionTriangleSet {
    TINT m_iUnk0;
    ACollisionTriangleArray m_oArray; // 0x4
};

TBOOL TMath_RayVsTriangle(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT **a_ppVertices,
                  TFLOAT *a_pfOut) __asm__("RayVsTriangle__5TMathRC8TVector4T1PCPC8TVector3Rf");

// The ray against a set of triangles: the nearest hit distance is stored.
TBOOL CollideRayWithTriangles(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT *a_pfDistance,
                  ACollisionTriangleSet *a_pSet, ACollisionFunctorView *a_pFilter);

// The box tests build the box in the 0x110 member of the query object: its
// flags at 0x110, and the faces it found behind a pointer at 0x120.

struct ACollisionQueryBoxView {
    TUINT8 m_aUnk00[0x110];
    TINT m_iUnk110;
    TUINT8 m_aUnk114[0xC];
    OpcodeTouchedFaces *m_pUnk120;
};

struct OpcodeBox {
    TVector3 m_vCentre;
    TVector3 m_vExtents;
};

void Unk7F2468BC(void *a_pBox, void *a_pUnk, OpcodeBox *a_pData, OpcodeModel *a_pMesh) __asm__("fn_7F2468BC");

ACollisionTriangle *NewBlock(void *a_pPool, TINT a_iUnk) __asm__("NewBlock__23ACollisionHitBlockOwneri");

ACollisionQuery::ACollisionQuery()
{
    m_iUnkA0 = -1;
}

ACollisionQuery::~ACollisionQuery()
{
    Unk7F2465FC(&m_oUnk218, 2);
    Unk7F24F49C(&m_oUnk1C8, 2);
    Unk7F2465FC(&m_oUnk198, 2);
    Unk7F246870(&m_oUnk110, 2);
    Unk7F2465FC(&m_oUnkE8, 2);
    Unk7F25A924(&m_oUnkA4, 2);
    Unk7F2465FC(&m_oUnk90, 2);
    Unk7F254618(this, 2);
}

ACollisionModel::ACollisionModel() : m_pUnk14(TNULL)
{
}

ACollisionModel::~ACollisionModel()
{
    Reset();
    Unk7F251DB0(&m_oUnk30, 2);
    Unk7F251F1C(&m_oUnk1C, 2);
}

void CreateStaticCache()
{
    g_pCollisionQuery = new ACollisionQuery();
}

void DestroyStaticCache()
{
    if (g_pCollisionQuery != TNULL)
        delete g_pCollisionQuery;
    g_pCollisionQuery = TNULL;
}

TBOOL ACollisionModel::Create(TINT a_iIndex, TModel *a_pModel)
{
    m_pUnk14 = a_pModel;
    TBOOL bValid = TFALSE;
    m_iUnk18 = a_iIndex;
    TModelCollisionData *pCollision = &a_pModel->m_pCollisionMeshes[a_iIndex];
    if ((TINT)pCollision->m_uiNumVertices > 0 && (TINT)pCollision->m_uiNumIndices > 0)
        bValid = TTRUE;
    if (!bValid)
        return TFALSE;

    m_vUnk00.Set(0.0f, 0.0f, 0.0f, 1.0f);
    m_fUnk10 = g_fMaxFloat;
    m_oUnk30.SetUnk0((TINT)pCollision->m_uiNumIndices / 3);
    m_oUnk30.SetUnk4(pCollision->m_uiNumVertices);
    m_oUnk30.Unk7F251EB4((TINT)pCollision->m_pIndices, (TINT)pCollision->m_pVertices);
    OpcodeCreate oSettings;
    oSettings.m_pUnk0 = &m_oUnk30;
    oSettings.m_iUnk8 = 0x22;
    TBOOL bBuilt = m_oUnk1C.Unk7F251F84(&oSettings);
    if (bBuilt) {
        // The test calls Size() and the vector is read through the mesh
        // each time: the loop pass then leaves the name addresses in the
        // loop, as the original does. Each of the three damage names has
        // its own block (one `||` test gives them one block that CSE can't
        // reach with the offset still known).
        for (TINT i = 0; i < pCollision->m_vecCollGroups.Size(); i++) {
            TModelCollisionData::CollGroup *pGroup = &pCollision->m_vecCollGroups.Data()[i];
            pGroup->uiUnk3 |= 0x27;
            if (pGroup->strName == s_strCollisionChar.m_oString) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~2;
            } else if (pGroup->strName == s_strCollisionWater.m_oString
                       || pGroup->strName == s_strCollisionGoo.m_oString) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~1;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~4;
            } else if (pGroup->strName == s_strCollisionPhase.m_oString) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~1;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~2;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~4;
            } else if (pGroup->strName == s_strCollisionDamage.m_oString) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~1;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~4;
            } else if (pGroup->strName == s_strCollisionKback.m_oString) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~1;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~4;
            } else if (pGroup->strName == s_strCollisionKbackdam.m_oString) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~1;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~4;
            } else if (pGroup->strName == s_strCollisionNopathfind.m_oString) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~1;
            } else if (pGroup->strName == s_strCollisionPathonly.m_oString) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~1;
                pCollision->m_vecCollGroups[i].uiUnk3 |= 8;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~4;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~2;
            } else if (pGroup->strName == s_strCollisionCameraonly.m_oString) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~4;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~1;
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~2;
                pCollision->m_vecCollGroups[i].uiUnk3 |= 0x10;
            } else if (pGroup->strName == s_strCollisionNoocclude.m_oString) {
                pCollision->m_vecCollGroups[i].uiUnk3 &= ~0x20;
            }
        }
    }
    return bBuilt;
}

void ACollisionModel::Reset()
{
    m_pUnk14 = TNULL;
}

TBOOL ACollisionModel::CollideRay(ACollisionModelInstance *a_pList, TVector4 *a_pStart, TVector4 *a_pDirection,
                                TFLOAT *a_pfDistance, ACollisionHitList *a_pHits, TINT a_iMask)
{
    TMatrix44 oMatrix;
    TModelCollisionData *pCollision = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
    ACollisionModelInstance_GetTransformForBone(a_pList, pCollision->m_iBoneID, &oMatrix);
    {
        TVector4 vCentre = m_vUnk00;
        oMatrix.TransformVector(vCentre);
        TFLOAT fNear;
        TFLOAT fFar;
        if (!TMath::RayVsCircle3D(*(TVector3 *)a_pStart, *(TVector3 *)a_pDirection, *(TVector3 *)&vCentre, m_fUnk10, fNear, fFar))
            return TFALSE;
        if (fNear > *a_pfDistance)
            return TFALSE;
    }

    TBOOL bFound;
    TFLOAT aRay[6];
    aRay[0] = a_pStart->x;
    aRay[1] = a_pStart->y;
    aRay[2] = a_pStart->z;
    aRay[3] = a_pDirection->x;
    aRay[4] = a_pDirection->y;
    aRay[5] = a_pDirection->z;
    ACollisionQueryData *pQuery = (ACollisionQueryData *)g_pCollisionQuery;
    pQuery->m_iUnk88 = 0;
    pQuery->m_iUnk8C = 0;
    pQuery->m_fUnk84 = *a_pfDistance;
    pQuery->m_pUnk5C = (TUINT8 *)g_pCollisionQuery + 0x90;
    bFound = TTRUE;
    OpcodeModel *pMesh = GetTree();
    Unk7F2546E8(g_pCollisionQuery, aRay, pMesh, &oMatrix, (TINT *)((TUINT8 *)g_pCollisionQuery + 0xA0));
    if (!(((ACollisionQueryData *)g_pCollisionQuery)->m_iUnk0 & 4))
        bFound = TFALSE;
    if (bFound) {
        TModelCollisionData *pGroupData = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
        TINT iHits = ((ACollisionQueryData *)g_pCollisionQuery)->m_iUnk94 >> 2;
        TFLOAT fBest = *a_pfDistance;
        TINT iBest = -1;
        TINT i;
        for (i = 0; i < iHits; i++) {
            ACollisionQueryHit *pHit = &((ACollisionQueryData *)g_pCollisionQuery)->m_pUnk98[i];
            TFLOAT fHit = pHit->m_fUnk4;
            if (fHit < fBest) {
                TINT iFace = pHit->m_iUnk0;
                TINT iGroup = pGroupData->GetGroupForTriangleImp(iFace);
                TModelCollisionData::CollGroupVector &rGroups = pGroupData->m_vecCollGroups;
                TModelCollisionData::CollGroup *pGroup = &((TModelCollisionData::CollGroup *)rGroups.m_poElements)[iGroup];
                TBOOL bMatch = (pGroup->uiUnk3 & a_iMask) != 0;
                if (bMatch) {
                    fBest = fHit;
                    iBest = iFace;
                }
            }
        }
        if (iBest != -1) {
            if (a_pHits) {
                for (TINT j = 0; j < a_pHits->Size(); j++) {
                    if (a_pHits->m_aHits[j].m_fDistance > fBest) {
                        a_pHits->Erase(a_pHits->GetIterator(j));
                    }
                }
            }
        } else {
            bFound = TFALSE;
        }
        if (a_pHits) {
            for (i = 0; i < iHits; i++) {
                ACollisionQueryHit *pHit = &((ACollisionQueryData *)g_pCollisionQuery)->m_pUnk98[i];
                TFLOAT fHit = pHit->m_fUnk4;
                TINT iGroup = pGroupData->GetGroupForTriangleImp(pHit->m_iUnk0);
                TModelCollisionData::CollGroupVector &rGroups = pGroupData->m_vecCollGroups;
                TModelCollisionData::CollGroup *pGroup = &((TModelCollisionData::CollGroup *)rGroups.m_poElements)[iGroup];
                if (pGroup->uiUnk3 & a_iMask) {
                    ACollisionHitRecord *pRecord = a_pHits->PushBack();
                    pRecord->m_iModelInstance = (TINT)a_pList;
                    pRecord->m_iMesh = m_iUnk18;
                    pRecord->m_iTriangle = pHit->m_iUnk0;
                    pRecord->m_fDistance = fHit;
                }
            }
            if (bFound) {
                ACollisionHitRecord *pRecord = a_pHits->PushBack();
                pRecord->m_iModelInstance = (TINT)a_pList;
                pRecord->m_iMesh = m_iUnk18;
                pRecord->m_iTriangle = iBest;
                pRecord->m_fDistance = fBest;
            }
        }
        if (bFound)
            *a_pfDistance = fBest;
    }
    return bFound;
}

TBOOL ACollisionModel::CollideRay(ACollisionModelInstance *a_pList, TVector4 *a_pStart, TVector4 *a_pDirection,
                                TFLOAT *a_pfDistance, TINT a_iMask)
{
    TMatrix44 oMatrix;
    TModelCollisionData *pCollision = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
    ACollisionModelInstance_GetTransformForBone(a_pList, pCollision->m_iBoneID, &oMatrix);
    TVector4 vCentre = m_vUnk00;
    oMatrix.TransformVector(vCentre);
    TFLOAT fNear;
    TFLOAT fFar;
    if (!TMath::RayVsCircle3D(*(TVector3 *)a_pStart, *(TVector3 *)a_pDirection, *(TVector3 *)&vCentre, m_fUnk10, fNear, fFar))
        return TFALSE;
    if (fNear > *a_pfDistance)
        return TFALSE;

    TBOOL bFound;
    TFLOAT aRay[6];
    aRay[0] = a_pStart->x;
    aRay[1] = a_pStart->y;
    aRay[2] = a_pStart->z;
    aRay[3] = a_pDirection->x;
    aRay[4] = a_pDirection->y;
    aRay[5] = a_pDirection->z;
    ACollisionQueryData *pQuery = (ACollisionQueryData *)g_pCollisionQuery;
    pQuery->m_iUnk88 = 1;
    pQuery->m_iUnk8C = 0;
    pQuery->m_fUnk84 = *a_pfDistance;
    pQuery->m_pUnk5C = (TUINT8 *)g_pCollisionQuery + 0x90;
    bFound = TTRUE;
    OpcodeModel *pMesh = GetTree();
    Unk7F2546E8(g_pCollisionQuery, aRay, pMesh, &oMatrix, (TINT *)((TUINT8 *)g_pCollisionQuery + 0xA0));
    if (!(((ACollisionQueryData *)g_pCollisionQuery)->m_iUnk0 & 4))
        bFound = TFALSE;
    if (bFound) {
        TModelCollisionData *pGroupData = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
        TINT iHits = ((ACollisionQueryData *)g_pCollisionQuery)->m_iUnk94 >> 2;
        TFLOAT fBest = *a_pfDistance;
        TINT iBest = -1;
        for (TINT k = 0; k < iHits; k++) {
            ACollisionQueryHit *pHit = &((ACollisionQueryData *)g_pCollisionQuery)->m_pUnk98[k];
            TFLOAT fHit = pHit->m_fUnk4;
            if (fHit < fBest) {
                TINT iFace = pHit->m_iUnk0;
                TINT iGroup = pGroupData->GetGroupForTriangleImp(iFace);
                TModelCollisionData::CollGroupVector &rGroups = pGroupData->m_vecCollGroups;
                TModelCollisionData::CollGroup *pGroup = &((TModelCollisionData::CollGroup *)rGroups.m_poElements)[iGroup];
                TBOOL bMatch = (pGroup->uiUnk3 & a_iMask) != 0;
                if (bMatch) {
                    fBest = fHit;
                    iBest = iFace;
                }
            }
        }
        if (iBest == -1)
            bFound = TFALSE;
        if (bFound)
            *a_pfDistance = fBest;
    }
    return bFound;
}

TBOOL ACollisionModel::CollideSphere(ACollisionModelInstance *a_pList, TVector4 *a_pSphere, TFLOAT *a_pfDepth, TVector4 *a_pNormal,
                                TINT a_iMask, ATriangleFunctorView *a_pFilter)
{
    TMatrix44 oMatrix;
    // The bone is read through a pointer to the mesh (the queries below do
    // the same): indexing inside the argument adds the index before the
    // array pointer (lwzx rD,rIndex,rBase) where the original adds the
    // pointer first.
    {
        TModelCollisionData *pMesh = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
        ACollisionModelInstance_GetTransformForBone(a_pList, pMesh->m_iBoneID, &oMatrix);
    }
    TVector4 vCentre = m_vUnk00;
    oMatrix.TransformVector(vCentre);
    if (TVector4::DistanceSq(vCentre, *a_pSphere) > (m_fUnk10 + a_pSphere->w) * (m_fUnk10 + a_pSphere->w))
        return TFALSE;

    TMatrix44 oInverse = oMatrix;
    oInverse.InvertOrthogonal();
    TVector4 vSphere = *a_pSphere;
    vSphere.w = 1.0f;
    TMatrix44::TransformVector(vCentre, oInverse, vSphere);
    OpcodeSphere oSphere;
    oSphere.m_aCentre[0] = vCentre.x;
    oSphere.m_aCentre[1] = vCentre.y;
    oSphere.m_aCentre[2] = vCentre.z;
    oSphere.m_fRadius = a_pSphere->w;
    g_pCollisionQuery->m_oUnkA4.m_uiFlags &= ~0x13;
    OpcodeModel *pModel = GetTree();
    g_pCollisionQuery->m_oUnkA4.Collide(&g_pCollisionQuery->m_oUnkE8, oSphere, pModel, TNULL, TNULL);
    if (!g_pCollisionQuery->m_oUnkA4.GetContactStatus())
        return TFALSE;

    TModelCollisionData *pCollision = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
    TINT iCount = g_pCollisionQuery->m_oUnkA4.GetNbTouchedPrimitives();
    const TINT *pFaces = g_pCollisionQuery->m_oUnkA4.GetTouchedPrimitives();
    if (iCount > 100)
        iCount = 100;

    // DEADLOCAL: 16 untouched bytes. Type and name guessed from the box test below.
    TVector4 vNormal;
    TVector4 vWorld;
    TUnk7F065644Hits oHits;
    ASphereHit oHit;
    TPlane oPlane;
    for (TINT i = 0; i < iCount; i++) {
        TINT iFace = pFaces[i];
        pCollision->GetTriangleVertices(iFace, oHit.m_apVertices);
        oHit.m_iGroup = pCollision->GetGroupForTriangleImp(iFace);
        TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[oHit.m_iGroup];
        if (rGroup.uiUnk3 & a_iMask) {
            oPlane.SetFromPoints(*(TVector3 *)oHit.m_apVertices[0], *(TVector3 *)oHit.m_apVertices[1],
                               *(TVector3 *)oHit.m_apVertices[2]);
            if (TVector3::DotProduct(vCentre.AsVector3(), oPlane.m_Normal) - oPlane.m_fDistance < -oSphere.m_fRadius)
                continue;
            oHit.m_vNormal = oPlane.GetNormal();
            if (a_pFilter) {
                TMatrix44::RotateVector(vWorld, oMatrix, oHit.m_vNormal);
                if (a_pFilter->PreFilterSpherePoly(&vWorld))
                    continue;
            }
            oHits.Push(oHit);
        }
    }

    TINT iHits = 0;
    iCount = oHits.Size();
    TINT iGroup = -1;
    TVector4 vSum = TVector4::VEC_ZERO;
    TFLOAT fDepth = 0.0f;
    TPlane oPlane2;
    for (TINT j = 0; j < iCount; j++) {
        oPlane2.SetFromPoints(*(TVector3 *)oHits.At(j).m_apVertices[0], *(TVector3 *)oHits.At(j).m_apVertices[1],
                            *(TVector3 *)oHits.At(j).m_apVertices[2]);
        TFLOAT fDistance = TMath::Abs(TVector3::DotProduct(vCentre.AsVector3(), oPlane2.m_Normal) - oPlane2.m_fDistance);
        if (fDistance >= oSphere.m_fRadius)
            continue;
        TVector4 vNormal;
        vNormal.Set(oPlane2.GetNormal());
        fDepth += fDistance;
        iHits++;
        vSum.Add(vNormal);
        iGroup = oHits.At(j).m_iGroup;
    }

    if (iHits > 0) {
        TFLOAT fScale = 1.0f / iHits;
        TVector4 vAverage = vSum * fScale;
        *a_pNormal = vAverage;
        *a_pfDepth = fDepth * fScale;
        a_pNormal->Normalise();
        oMatrix.RotateVector(*a_pNormal);
        if (a_pFilter)
            a_pFilter->HitGroup(&pCollision->m_vecCollGroups.Data()[iGroup]);
    }
    return iHits > 0;
}

void ACollisionModel::CollideBox(ACollisionModelInstance *a_pList, TVector4 *a_pCentre, TVector4 *a_pExtents, void *a_pPool,
                               TINT a_iMask)
{
    TVector4 vCentre;
    TVector4 vExtents;
    TMatrix44 oMatrix;
    {
        TModelCollisionData *pMesh = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
        ACollisionModelInstance_GetTransformForBone(a_pList, pMesh->m_iBoneID, &oMatrix);
    }
    TMatrix44 oInverse = oMatrix;
    oInverse.InvertOrthogonal();
    TMatrix44::TransformVector(vCentre, oInverse, *a_pCentre);
    TMatrix44::RotateVector(vExtents, oInverse, *a_pExtents);
    vExtents.Abs4();
    TModelCollisionData *pCollision = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
    ((ACollisionQueryBoxView *)g_pCollisionQuery)->m_iUnk110 &= ~3;
    OpcodeBox oData;
    oData.m_vCentre = vCentre.AsVector3();
    oData.m_vExtents = vExtents.AsVector3();
    OpcodeModel *pMesh = GetTree();
    Unk7F2468BC(&g_pCollisionQuery->m_oUnk110, &g_pCollisionQuery->m_oUnk198, &oData, pMesh);
    AABBColliderView *pBox = &g_pCollisionQuery->m_oUnk110;
    if (!pBox->GetContactStatus())
        return;
    TINT iCount = pBox->GetNbTouchedPrimitives();
    const TINT *pFaces = g_pCollisionQuery->m_oUnk110.GetTouchedPrimitives();
    // DEADLOCAL: 32 bytes of the original's frame that no instruction
    // touches; the function matches only with an unused local here. Its type
    // and name are guesses.
    TVector4 vUnused1;
    TVector4 vUnused2;
    TVector4 vNormal;
    for (TINT i = 0; i < iCount; i++) {
        TINT iFace = pFaces[i];
        TINT iGroup = pCollision->GetGroupForTriangleImp(iFace);
        TModelCollisionData::CollGroupVector &rGroups = pCollision->m_vecCollGroups;
        TModelCollisionData::CollGroup *pGroup = &((TModelCollisionData::CollGroup *)rGroups.m_poElements)[iGroup];
        if (pGroup->uiUnk3 & a_iMask) {
            ACollisionTriangle *pTriangle = NewBlock(a_pPool, 0);
            if (!pTriangle)
                break;
            void *apVertices[3];
            pCollision->GetTriangleVertices(iFace, apVertices);
            TMath_TriangleUnscaledNormalCounterClockwise(&vNormal, apVertices);
            TMatrix44::TransformVector(*(TVector3 *)pTriangle->m_aVertices[0], oMatrix, *(TVector3 *)apVertices[0]);
            TMatrix44::TransformVector(*(TVector3 *)pTriangle->m_aVertices[1], oMatrix, *(TVector3 *)apVertices[1]);
            TMatrix44::TransformVector(*(TVector3 *)pTriangle->m_aVertices[2], oMatrix, *(TVector3 *)apVertices[2]);
            TMatrix44::TransformVector(pTriangle->m_vUnk40, oMatrix, vNormal);
            pTriangle->m_vUnk40.Normalise();
        }
    }
}

TBOOL ACollisionModel::TestBox(ACollisionModelInstance *a_pList, TVector4 *a_pCentre, TVector4 *a_pExtents, TINT a_iMask,
                                void *a_pFilter)
{
    ACollisionFunctorView *pFilter = (ACollisionFunctorView *)a_pFilter;
    TVector4 vCentre;
    TVector4 vExtents;
    TMatrix44 oMatrix;
    {
        TModelCollisionData *pMesh = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
        ACollisionModelInstance_GetTransformForBone(a_pList, pMesh->m_iBoneID, &oMatrix);
    }
    TMatrix44 oInverse = oMatrix;
    oInverse.InvertOrthogonal();
    TMatrix44::TransformVector(vCentre, oInverse, *a_pCentre);
    TMatrix44::RotateVector(vExtents, oInverse, *a_pExtents);
    vExtents.Abs4();
    TModelCollisionData *pCollision = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
    g_pCollisionQuery->m_oUnk110.m_uiFlags &= ~3;
    OpcodeBox oData;
    oData.m_vCentre = vCentre.AsVector3();
    oData.m_vExtents = vExtents.AsVector3();
    OpcodeModel *pMesh = GetTree();
    Unk7F2468BC(&g_pCollisionQuery->m_oUnk110, &g_pCollisionQuery->m_oUnk198, &oData, pMesh);
    AABBColliderView *pBox = &g_pCollisionQuery->m_oUnk110;
    if (pBox->GetContactStatus()) {
        TINT iHits = 0;
        TINT iCount = pBox->GetNbTouchedPrimitives();
        const TINT *pFaces = g_pCollisionQuery->m_oUnk110.GetTouchedPrimitives();
        TVector4 vWorld;
        // DEADLOCAL: 16 bytes of the original's frame that no instruction
        // touches; the function matches only with an unused local here. Its
        // type and name are guesses.
        TVector4 vUnused;
        TVector4 vNormal;
        // pFaces[i], not *pFaces++: the loop pass then makes the pointer
        // after the loop's entry test, as the original does.
        for (TINT i = 0; i < iCount; i++) {
            void *apVertices[3];
            TINT iFace = pFaces[i];
            pCollision->GetTriangleVertices(iFace, apVertices);
            TMath_TriangleUnscaledNormalCounterClockwise(&vNormal, apVertices);
            if (pFilter) {
                TMatrix44::RotateVector(vWorld, oMatrix, vNormal);
                vWorld.Normalise();
                if (pFilter->PreFilterAABBPoly(&vWorld))
                    continue;
            }
            TINT iGroup = pCollision->GetGroupForTriangleImp(iFace);
            TModelCollisionData::CollGroupVector &rGroups = pCollision->m_vecCollGroups;
            TModelCollisionData::CollGroup *pGroup = &((TModelCollisionData::CollGroup *)rGroups.m_poElements)[iGroup];
            if (pGroup->uiUnk3 & a_iMask)
                iHits++;
        }
        return iHits > 0;
    }
    return TFALSE;
}

// Functions the original linker dropped left -1.0f and 0.0f here.
static TSTRIPPED TFLOAT Unk7F064A8C_StrippedConstants(TFLOAT a_fValue)
{
    if (a_fValue == -1.0f)
        return 0.0f;
    return a_fValue;
}

// The box (centre and half extents) swept along a_pDirection for the time
// *a_pfTime against the mesh: the triangles facing the sweep are sorted,
// and the earliest hit gives the new time, the normal (the side of the box
// that hit, or the triangle's) and how far up the hit triangle reaches
// above the box's bottom (-1 when it is higher than a_fMaxStep).
TBOOL ACollisionModel::CollideSweptBox(ACollisionModelInstance *a_pList, TVector4 *a_pCentre, TVector4 *a_pExtents, TVector4 *a_pDirection,
                                TFLOAT *a_pfTime, TVector4 *a_pNormal, TFLOAT a_fMaxStep, TFLOAT *a_pfStep, TINT a_iMask,
                                ATriangleFunctorView *a_pFilter)
{
    *a_pfStep = -1.0f;
    TVector4 vCentre;
    TVector4 vExtents;
    TVector4 vDirection;
    TMatrix44 oMatrix;
    {
        TModelCollisionData *pMesh = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
        ACollisionModelInstance_GetTransformForBone(a_pList, pMesh->m_iBoneID, &oMatrix);
    }
    TMatrix44 oInverse = oMatrix;
    TBOOL bHit = TFALSE;
    TINT iGroup = -1;
    oInverse.InvertOrthogonal();
    TMatrix44::TransformVector(vCentre, oInverse, *a_pCentre);
    TMatrix44::RotateVector(vDirection, oInverse, *a_pDirection);
    TMatrix44::RotateVector(vExtents, oInverse, *a_pExtents);
    vExtents.Abs4();

    TModelCollisionData *pCollision = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
    g_pCollisionQuery->m_oUnk110.m_uiFlags &= ~3;
    const TVector4 &rcDirection = vDirection;
    const TVector4 &rcCentre = vCentre;
    const TVector4 &rcExtents = vExtents;
    OpcodeAABB oBox;
    TVector4 vMiddle = rcDirection;
    vMiddle *= *a_pfTime * 0.5f;
    TVector4 vSize = vMiddle;
    vSize.Abs4();
    // Through AsVector3: the inlined adds and copies then read the frame
    // through the vectors' address registers, as in the original.
    vSize.Add(rcExtents.AsVector3());
    vMiddle.Add(rcCentre.AsVector3());
    oBox.m_vCentre = vMiddle.AsVector3();
    oBox.m_vExtents = vSize.AsVector3();
    OpcodeModel *pModel = GetTree();
    g_pCollisionQuery->m_oUnk110.Collide(&g_pCollisionQuery->m_oUnk198, oBox, pModel);

    TUnk7F065644Hits oHits;
    if (g_pCollisionQuery->m_oUnk110.GetContactStatus()) {
        TFLOAT fStep = -1.0f;
        TINT iCount = g_pCollisionQuery->m_oUnk110.GetNbTouchedPrimitives();
        const TINT *pFaces = g_pCollisionQuery->m_oUnk110.GetTouchedPrimitives();
        if (iCount > 100)
            iCount = 100;

        TVector4 vNormal;
        TVector4 vWorld;
        ASphereHit oHit;
        for (TINT i = 0; i < iCount; i++) {
            TINT iFace = pFaces[i];
            pCollision->GetTriangleVertices(iFace, oHit.m_apVertices);
            TMath_TriangleUnscaledNormalCounterClockwise(&oHit.m_vNormal, oHit.m_apVertices);
            if (a_pFilter) {
                TMatrix44::RotateVector(vWorld, oMatrix, oHit.m_vNormal);
                vWorld.Normalise();
                if (a_pFilter->PreFilterSweptAABBPoly(&vWorld))
                    continue;
            }
            if (oHit.m_vNormal.DotProduct3(rcDirection) >= 0.0f)
                continue;
            oHit.m_iGroup = pCollision->GetGroupForTriangleImp(iFace);
            TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[oHit.m_iGroup];
            if (!(rGroup.uiUnk3 & a_iMask))
                continue;
            oHit.m_vNormal.Normalise();
            oHits.Push(oHit);
        }

        iCount = oHits.Size();
        TFLOAT afAxis[3];
        TVector4 vPoint;
        for (TINT j = 0; j < iCount; j++) {
            ASphereHit &rHit = oHits.Data()[j];
            vPoint = rcCentre;
            TFLOAT fOldTime = *a_pfTime;
            if (!TMath::SweptAABBVsTriangle(rcCentre, rcExtents, rcDirection, (const TVector3 *const *)rHit.m_apVertices,
                                            *a_pfTime, &vPoint))
                continue;
            if (*a_pfTime < 0.0f)
                *a_pfTime = 0.0f;
            if (*a_pfTime >= fOldTime)
                continue;

            bHit = TTRUE;
            TVector4 vDelta;
            vDelta.Substract(vPoint, rcCentre);
            if (vDelta.MagnitudeSq() > g_fEpsilon) {
                afAxis[0] = TVector4::DotProduct3(vDelta, *s_apUnk800B7FEC[0]) / rcExtents.x;
                afAxis[1] = vDelta.DotProduct3(*s_apUnk800B7FEC[1]) / rcExtents.y;
                afAxis[2] = vDelta.DotProduct3(*s_apUnk800B7FEC[2]) / rcExtents.z;
                TINT iAxis;
                TFLOAT fX = TMath::Abs(afAxis[0]);
                TFLOAT fY = TMath::Abs(afAxis[1]);
                TFLOAT fZ = TMath::Abs(afAxis[2]);
                if (fX > fY) {
                    TBOOL bGreater = fZ > fX;
                    iAxis = bGreater * 2;
                } else
                    iAxis = (fZ > fY) ? 2 : 1;
                TFLOAT fSign = -TMath::Sign(afAxis[iAxis]);
                vNormal = *s_apUnk800B7FEC[iAxis] * fSign;
            } else {
                vNormal = rHit.m_vNormal;
            }
            TFLOAT fHeight = TMath::Max(((TVector3 *)rHit.m_apVertices[0])->z,
                                        ((TVector3 *)rHit.m_apVertices[1])->z,
                                        ((TVector3 *)rHit.m_apVertices[2])->z) -
                    (rcCentre.z - rcExtents.z);
            fStep = (fHeight > a_fMaxStep) ? -1.0f : fHeight;
            iGroup = rHit.m_iGroup;
            if (*a_pfTime < 0.0f) {
                *a_pfTime = 0.0f;
                break;
            }
        }

        if (bHit) {
            *a_pNormal = vNormal;
            TMatrix44::RotateVector(*a_pNormal, oMatrix, *a_pNormal);
            *a_pfStep = fStep;
            if (a_pFilter)
                a_pFilter->HitGroup(&pCollision->m_vecCollGroups.Data()[iGroup]);
        }
    }
    return bHit;
}

// A function the original linker dropped left 1.0f here.
static TSTRIPPED TFLOAT Unk7F064A8C_StrippedOne()
{
    return 1.0f;
}

// The sphere (radius a_fRadius) swept from a_pStart along a_pDirection for
// the time *a_pfTime against the mesh: the triangles facing the sweep are
// sorted by the start's distance from their plane, and the earliest hit
// gives the new time, the normal (the sum of the hit normals) and how far
// up the hit triangle reaches above the sphere's bottom (-1 when it is
// higher than a_fMaxStep).
TBOOL ACollisionModel::CollideSweptSphere(ACollisionModelInstance *a_pList, TVector4 *a_pStart, TFLOAT a_fRadius, TVector4 *a_pDirection,
                                TFLOAT *a_pfTime, TVector4 *a_pNormal, TFLOAT a_fMaxStep, TFLOAT *a_pfStep, TINT a_iMask,
                                ATriangleFunctorView *a_pFilter)
{
    *a_pfStep = -1.0f;
    TVector4 vStart;
    TVector4 vDirection;
    TMatrix44 oMatrix;
    {
        TModelCollisionData *pMesh = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
        ACollisionModelInstance_GetTransformForBone(a_pList, pMesh->m_iBoneID, &oMatrix);
    }
    TMatrix44 oInverse = oMatrix;
    TBOOL bHit = TFALSE;
    TINT iGroup = -1;
    oInverse.InvertOrthogonal();
    TMatrix44::TransformVector(vStart, oInverse, *a_pStart);
    TMatrix44::RotateVector(vDirection, oInverse, *a_pDirection);

    TModelCollisionData *pCollision = &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
    g_pCollisionQuery->m_oUnk1C8.m_uiFlags &= ~3;
    OpcodeCapsule oCapsule;
    oCapsule.m_vStart = vStart.AsVector3();
    TVector4 vNormal = vStart + vDirection * *a_pfTime;
    oCapsule.m_vEnd = vNormal.AsVector3();
    oCapsule.m_fRadius = a_fRadius;
    TVector4 vWorld;
    TVector4 vPlaneNormal;
    OpcodeModel *pModel = GetTree();
    g_pCollisionQuery->m_oUnk1C8.Collide(&g_pCollisionQuery->m_oUnk218, oCapsule, pModel, TNULL, TNULL);

    const TVector4 &rcStart = vStart;
    const TVector4 &rcDirection = vDirection;
    TUnk7F066A50Hits oHits;
    if (g_pCollisionQuery->m_oUnk1C8.GetContactStatus()) {
        vNormal.Set(0.0f, 0.0f, 0.0f, 1.0f);
        TFLOAT fStep = -1.0f;
        TINT iCount = g_pCollisionQuery->m_oUnk1C8.GetNbTouchedPrimitives();
        const TINT *pFaces = g_pCollisionQuery->m_oUnk1C8.GetTouchedPrimitives();
        if (iCount > 100)
            iCount = 100;

        ASweptSphereHit oHit;
        TPlane oPlane;
        for (TINT i = 0; i < iCount; i++) {
            TINT iFace = pFaces[i];
            pCollision->GetTriangleVertices(iFace, oHit.m_apVertices);
            oPlane.SetFromPoints(*(TVector3 *)oHit.m_apVertices[0], *(TVector3 *)oHit.m_apVertices[1],
                               *(TVector3 *)oHit.m_apVertices[2]);
            oHit.m_oPlane = oPlane;
            oHit.m_iGroup = pCollision->GetGroupForTriangleImp(iFace);
            TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[oHit.m_iGroup];
            if (!(rGroup.uiUnk3 & a_iMask))
                continue;
            if (a_pFilter) {
                vPlaneNormal = oHit.m_oPlane.m_Normal;
                TMatrix44::RotateVector(vWorld, oMatrix, vPlaneNormal);
                vWorld.Normalise();
                if (a_pFilter->PreFilterSweptSpherePoly(&vWorld))
                    continue;
            }
            if (TVector3::DotProduct(oHit.m_oPlane.m_Normal, rcDirection.AsVector3()) >= 0.0f)
                continue;
            oHit.m_fDistance = oHit.m_oPlane.GetDistance(rcStart);
            oHits.Push(oHit);
        }

        TFLOAT fTime = *a_pfTime;
        TFLOAT fNearest = g_fMaxFloat;
        TFLOAT fClosest = fNearest;
        iCount = oHits.Size();
        for (TINT i = 0; i < iCount; i++) {
            ASweptSphereHit &rHit = oHits.Data()[i];
            TVector4 vFrom;
            TVector4 vHitNormal;
            TVector4 vAlong;
            vFrom = rcStart;
            vAlong = rcDirection;
            vHitNormal = rHit.m_oPlane.GetNormal();
            TFLOAT fOldTime = *a_pfTime;
            if (!TMath::SweptSphereVsTriangle(rcStart, a_fRadius, rcDirection, (const TVector3 *const *)rHit.m_apVertices, fTime,
                                              rHit.m_oPlane, vHitNormal))
                continue;
            *a_pfTime = fTime;
            fTime += 1.0f;
            if (fTime > *a_pfTime)
                fTime = *a_pfTime;
            if (*a_pfTime >= fOldTime)
                continue;
            if (fNearest < *a_pfTime)
                continue;

            vNormal.Add(vHitNormal);
            TVector4 vPoint = rcStart + rcDirection * *a_pfTime;
            TFLOAT fDistance = rHit.m_oPlane.GetDistance(vPoint);
            if (fClosest > fDistance)
                fClosest = fDistance;
            if (fNearest < *a_pfTime)
                continue;

            fNearest = *a_pfTime;
            bHit = TTRUE;
            iGroup = rHit.m_iGroup;
            TFLOAT fHeight = TMath::Max(((TVector3 *)rHit.m_apVertices[0])->z,
                                        ((TVector3 *)rHit.m_apVertices[1])->z,
                                        ((TVector3 *)rHit.m_apVertices[2])->z) -
                    (rcStart.z - a_fRadius);
            fStep = (fHeight > a_fMaxStep) ? -1.0f : fHeight;
        }

        if (bHit) {
            *a_pNormal = vNormal.AsVector3();
            a_pNormal->Normalise();
            TMatrix44::RotateVector(*a_pNormal, oMatrix, *a_pNormal);
            *a_pfStep = fStep;
            if (a_pFilter)
                a_pFilter->HitGroup(&pCollision->m_vecCollGroups.Data()[iGroup]);
        }
    }
    return bHit;
}

TBOOL CollideRayWithTriangles(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT *a_pfDistance,
                  ACollisionTriangleSet *a_pSet, ACollisionFunctorView *a_pFilter)
{
    TINT iHits = 0;
    for (TINT i = 0; i < a_pSet->m_oArray.Size(); i++) {
        if ((*a_pSet->m_oArray.At(i))->m_iUnk0 == 0) {
            ACollisionTriangle *pTriangle = *a_pSet->m_oArray.At(i);
            TFLOAT *apVertices[3];
            apVertices[0] = pTriangle->m_aVertices[0];
            apVertices[1] = pTriangle->m_aVertices[1];
            apVertices[2] = pTriangle->m_aVertices[2];
            if (a_pFilter && a_pFilter->PreFilterAABBPoly(&pTriangle->m_vUnk40))
                continue;
            TFLOAT fHit;
            if (TMath_RayVsTriangle(a_rOrigin, a_rDirection, apVertices, &fHit)) {
                if (fHit >= 0.0f && fHit < *a_pfDistance) {
                    *a_pfDistance = fHit;
                    iHits++;
                }
            }
        }
    }
    return iHits > 0;
}

OpcodeModel *ACollisionModel::GetTree()
{
    return &m_oUnk1C;
}

TModelCollisionData *ACollisionModel::GetCollisionData()
{
    return &m_pUnk14->m_pCollisionMeshes[m_iUnk18];
}

// A function the original linker dropped left -1.0f here.
static TSTRIPPED TFLOAT Unk7F064A8C_StrippedMinusOne()
{
    return -1.0f;
}

ACollisionModelSet::ACollisionModelSet()
{
    m_iCount = 0;
    m_pUnk84 = TNULL;
    m_iUnk88 = 0;
    m_iUnk8C = 0;
}

ACollisionModelSet::~ACollisionModelSet()
{
    TINT iCount = Size();
    for (TINT i = 0; i < iCount; i++) {
        ACollisionModel *pItem = m_apUnk04[i];
        if (pItem)
            delete pItem;
    }
    Clear();
}

TBOOL ACollisionModelSet::Create(TModel *a_pSource)
{
    m_pUnk84 = a_pSource;
    TBOOL bResult = TTRUE;
    TINT iCount = a_pSource->m_iNumCollisionMeshes;
    for (TINT i = 0; i < iCount; i++) {
        ACollisionModel *pSection = new ACollisionModel();
        TBOOL bLoaded = pSection->Create(i, a_pSource);
        bResult = (bResult != 0) & (bLoaded != 0);
        PushBack(&pSection);
    }
    if (iCount > 1) {
        m_iUnk88 = iCount;
        m_iUnk8C = 0;
    } else {
        m_iUnk88 = 1;
        m_iUnk8C = 0;
    }
    return bResult;
}

ACollisionHitListIterator ACollisionHitList::GetIterator(TINT i)
{
    return ACollisionHitListIterator(i, this);
}

ACollisionHitListIterator ACollisionHitList::Erase(const ACollisionHitListIterator &a_rIterator)
{
    for (TINT i = a_rIterator.m_iIndex; i < m_iCount - 1; i++)
        m_aHits[i] = m_aHits[i + 1];
    ACollisionHitRecord oEmpty;
    m_aHits[m_iCount - 1] = oEmpty;
    m_iCount--;
    return ACollisionHitListIterator(a_rIterator.m_iIndex, this);
}

template <>
TINT TUnk7F065644HitVector::Size() const
{
    return m_iNumElements;
}

template <>
TUnk7F065644HitVector::Iterator::Iterator(TUnk7F065644HitVector *a_pVector, TINT a_iIndex)
    : m_iIndex(a_iIndex), m_pVector(a_pVector)
{
}

template <>
void TUnk7F065644HitVector::InsertGap(TINT a_iGapAt, TINT a_iGapSize, TBOOL a_bUseMemMove)
{
    if (a_iGapAt < m_iNumElements) {
        if (a_bUseMemMove) {
            TUtil::MemMove(&m_aItems[a_iGapAt + a_iGapSize], &m_aItems[a_iGapAt], (m_iNumElements - a_iGapAt) * sizeof(ASphereHit));
        } else {
            for (TINT i = m_iNumElements - 1; i >= a_iGapAt; i--)
                m_aItems[i + a_iGapSize] = m_aItems[i];
        }
    }

    m_iNumElements += a_iGapSize;
}

template <>
TUnk7F065644HitVector::Iterator TUnk7F065644HitVector::InsertBefore(Iterator a_itInsertBefore, const ASphereHit &a_rItem,
                                                                    TBOOL a_bUseMemMove)
{
    InsertGap(a_itInsertBefore.Index(), 1, a_bUseMemMove);
    m_aItems[a_itInsertBefore.Index()] = a_rItem;
    return a_itInsertBefore;
}

ACollisionModel **ACollisionModelSet::At(TINT a_iIndex)
{
    return &m_apUnk04[a_iIndex];
}

template <>
TINT TUnk7F066A50HitVector::Size() const
{
    return m_iNumElements;
}

template <>
TUnk7F066A50HitVector::Iterator::Iterator(TUnk7F066A50HitVector *a_pVector, TINT a_iIndex)
    : m_iIndex(a_iIndex), m_pVector(a_pVector)
{
}

template <>
void TUnk7F066A50HitVector::InsertGap(TINT a_iGapAt, TINT a_iGapSize, TBOOL a_bUseMemMove)
{
    if (a_iGapAt < m_iNumElements) {
        if (a_bUseMemMove) {
            TUtil::MemMove(&m_aItems[a_iGapAt + a_iGapSize], &m_aItems[a_iGapAt], (m_iNumElements - a_iGapAt) * sizeof(ASweptSphereHit));
        } else {
            for (TINT i = m_iNumElements - 1; i >= a_iGapAt; i--)
                m_aItems[i + a_iGapSize] = m_aItems[i];
        }
    }

    m_iNumElements += a_iGapSize;
}

template <>
TUnk7F066A50HitVector::Iterator TUnk7F066A50HitVector::InsertBefore(Iterator a_itInsertBefore, const ASweptSphereHit &a_rItem,
                                                                    TBOOL a_bUseMemMove)
{
    InsertGap(a_itInsertBefore.Index(), 1, a_bUseMemMove);
    m_aItems[a_itInsertBefore.Index()] = a_rItem;
    return a_itInsertBefore;
}

void ACollisionModelSet::Clear()
{
    for (TINT i = 0; i < m_iCount; i++)
        m_apUnk04[i] = TNULL;
    m_iCount = 0;
}

void ACollisionModelSet::PushBack(ACollisionModel **a_ppItem)
{
    m_apUnk04[m_iCount] = *a_ppItem;
    m_iCount++;
}
