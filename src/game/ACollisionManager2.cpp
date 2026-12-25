// Unit 0x7F062D44-0x7F064A8C: the collision world (ACollisionManager2, the list of
// collision objects and its ray casts).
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
    TFLOAT m_fX, m_fY, m_fZ;
};

// The base of the three collision settings objects (fn_7F2465C0 builds it).
struct OpcodeContainer {
    OpcodeContainer() __asm__("fn_7F2465C0");
    TUINT8 m_aUnk00[0x10];
};

struct OpcodeSphereCache : public OpcodeContainer {
    OpcodeSphereCache() : m_vUnk14(0.0f, 0.0f, 0.0f)
    {
        m_iUnk10 = 0;
        m_fUnk20 = 0.0f;
        m_fUnk24 = 1.1f;
    }
    TINT m_iUnk10;
    OpcodePoint m_vUnk14;
    TFLOAT m_fUnk20, m_fUnk24;
};

struct OpcodeAABBCache : public OpcodeContainer {
    OpcodeAABBCache() : m_vUnk14(0.0f, 0.0f, 0.0f), m_vUnk20(0.0f, 0.0f, 0.0f)
    {
        m_fUnk2C = 1.1f;
        m_iUnk10 = 0;
    }
    TINT m_iUnk10;
    OpcodePoint m_vUnk14;
    OpcodePoint m_vUnk20;
    TFLOAT m_fUnk2C;
};

struct OpcodeLSSCache : public OpcodeContainer {
    OpcodeLSSCache()
    {
        m_iUnk10 = 0;
        m_vUnk14 = OpcodePoint(0.0f, 0.0f, 0.0f);
        m_vUnk20 = OpcodePoint(0.0f, 0.0f, 0.0f);
        m_fUnk30 = 1.1f;
        m_fUnk2C = 0.0f;
    }
    TINT m_iUnk10;
    OpcodePoint m_vUnk14;
    OpcodePoint m_vUnk20;
    TFLOAT m_fUnk2C, m_fUnk30;
};

struct OpcodeRayCollider {
    OpcodeRayCollider() __asm__("fn_7F2545B0");
    TUINT8 m_aUnk00[0x90];
};

struct OpcodeSphereCollider {
    OpcodeSphereCollider() __asm__("fn_7F25A8CC");
    TUINT8 m_aUnk00[0x44];
};

struct AABBColliderView {
    AABBColliderView() __asm__("fn_7F246828");
    TUINT8 m_aUnk00[0x88];
};

struct OpcodeLSSCollider {
    OpcodeLSSCollider() __asm__("fn_7F24F460");
    TUINT8 m_aUnk00[0x50];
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
    static void *operator new(TUINT) { return TMalloc(0x50, TNULL, TNULL, -1); }
    ACollisionModel();
    virtual ~ACollisionModel();
    void Reset() __asm__("Reset__15ACollisionModel");
    TBOOL Create(TINT a_iIndex, TModel *a_pSource) __asm__("Create__15ACollisionModeliP6TModel");
    OpcodeModel *GetTree() __asm__("GetTree__15ACollisionModel");
    void CollideBox(class ACollisionModelInstance *a_pList, TVector4 *a_pCentre, TVector4 *a_pExtents, void *a_pPool,
                     TINT a_iMask) __asm__("CollideBox__15ACollisionModelP23ACollisionModelInstanceP8TVector4T2Pvi");
    TBOOL TestBox(class ACollisionModelInstance *a_pList, TVector4 *a_pCentre, TVector4 *a_pExtents, TINT a_iMask,
                      void *a_pFilter) __asm__("TestBox__15ACollisionModelP23ACollisionModelInstanceP8TVector4T2iPv");
    TBOOL CollideRay(class ACollisionModelInstance *a_pList, TVector4 *a_pStart, TVector4 *a_pDirection, TFLOAT *a_pfDistance,
                      TINT a_iMask) __asm__("CollideRay__15ACollisionModelP23ACollisionModelInstanceP8TVector4T2Pfi");
    TBOOL CollideRay(class ACollisionModelInstance *a_pList, TVector4 *a_pStart, TVector4 *a_pDirection, TFLOAT *a_pfDistance,
                      struct ACollisionHitList *a_pHits, TINT a_iMask) __asm__("CollideRay__15ACollisionModelP23ACollisionModelInstanceP8TVector4T2PfP17ACollisionHitListi");
    TModelCollisionData *GetCollisionData() __asm__("GetCollisionData__15ACollisionModel");

    TVector4 m_vUnk00;       // the bounding sphere's centre
    TFLOAT m_fUnk10;         // and its radius
    TModel *m_pUnk14; // 0x14
    TINT m_iUnk18;
    OpcodeModel m_oUnk1C;   // 0x1C
    OpcodeMeshInterface m_oUnk30;   // 0x30
};

// A fixed array of 0x20 collision mesh sections (vtable lbl_8004FC60).
class ACollisionModelSet {
public:
    ACollisionModelSet() __asm__("__18ACollisionModelSet");
    virtual ~ACollisionModelSet();
    TINT Size() __asm__("Size__18ACollisionModelSet");
    ACollisionModel **At(TINT a_iIndex) __asm__("At__18ACollisionModelSeti");
    void Clear() __asm__("Clear__18ACollisionModelSet");
    void PushBack(ACollisionModel **a_ppItem) __asm__("PushBack__18ACollisionModelSetPP15ACollisionModel");
    TBOOL Create(TModel *a_pSource) __asm__("Create__18ACollisionModelSetP6TModel");

    TINT m_iCount;                  // 0x0
    ACollisionModel *m_apUnk04[0x20];  // 0x4
    TModel *m_pUnk84;   // 0x84
    TINT m_iUnk88;                  // 0x88
    TINT m_iUnk8C;                  // 0x8C
};

extern ACollisionQuery *g_pCollisionQuery __asm__("g_pCollisionQuery");

// A reference count whose reader adds one (called by the section loops).
struct AHitStackView {
    TINT Size();
    TINT m_iUnk0;
};

// A logging stub: it does nothing, but a function with `...` still saves the
// argument registers.
void DebugPrintf(const TCHAR *a_szFormat, ...);

// Iterators and counters of the other arrays the unit uses (template copies
// for other element types; each keeps an index and the array).
// The iterators over the hit list the ray casts return (see
// ACollisionHitIteratorView in ACollisionManager2.h).
struct ACollisionHitBegin {
    ACollisionHitBegin(ACollisionHitArray *a_pList);
    TINT m_iUnk0;
    ACollisionHitArray *m_pUnk4;
};

struct ACollisionHitEnd {
    ACollisionHitEnd(ACollisionHitArray *a_pList);
    TINT m_iUnk0;
    ACollisionHitArray *m_pUnk4;
};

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
    TINT m_iUnk94;           // 0x94: bytes of hits
    ACollisionQueryHit *m_pUnk98;
};

void ACollisionModelInstance_GetTransformForBone(class ACollisionModelInstance *a_pList, TINT a_iBone, TMatrix44 *a_pOut) __asm__("GetTransformForBone__23ACollisionModelInstanceiP9TMatrix44");

void Unk7F2546E8(void *a_pQuery, TFLOAT *a_pRay, OpcodeModel *a_pMesh, TMatrix44 *a_pMatrix, TINT *a_pOut) __asm__("fn_7F2546E8");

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
                  ACollisionTriangleSet *a_pSet, ACollisionFunctorView *a_pFilter) __asm__("CollideRayWithTriangles__FRC8TVector4T0PfP21ACollisionTriangleSetP21ACollisionFunctorView");

// The box tests build the box in the 0x110 member of the query object: its
// flags at 0x110, and the faces it found behind a pointer at 0x120.
struct OpcodeTouchedFaces {
    TINT m_iUnk0;
    TINT m_iCount;
    TINT *m_pItems;
};

struct ACollisionQueryBoxView {
    TUINT8 m_aUnk00[0x110];
    TINT m_iUnk110;
    TUINT8 m_aUnk114[0xC];
    OpcodeTouchedFaces *m_pUnk120;
};

struct OpcodeBox {
    TFLOAT m_aCentre[3];
    TFLOAT m_aExtents[3];
};

void Unk7F2468BC(void *a_pBox, void *a_pUnk, OpcodeBox *a_pData, OpcodeModel *a_pMesh) __asm__("fn_7F2468BC");

void TMath_TriangleUnscaledNormalCounterClockwise(TVector4 *a_pOut, void **a_ppVertices) __asm__("TriangleUnscaledNormalCounterClockwise__5TMathR8TVector4PCPC8TVector3");

ACollisionTriangle *NewBlock(void *a_pPool, TINT a_iUnk) __asm__("NewBlock__23ACollisionHitBlockOwneri");

ACollisionManager2::ACollisionManager2()
    : m_oList()
{
}

ACollisionManager2::~ACollisionManager2()
{
    ms_pSingleton = TNULL;
}

ACollisionObject *ACollisionManager2::CollideAABB(const TVector4 &a_rcUnk, void *a_pUnk, void *a_pUnk2,
                                        void *a_pUnk3, TINT a_iUnk, TINT a_iUnk2, TINT a_iUnk3)
{
    TVector4 *pBox = (TVector4 *)a_pUnk;
    ACollisionObject *pIgnore = (ACollisionObject *)a_pUnk2;
    ACollisionFunctorView *pFilter = (ACollisionFunctorView *)a_pUnk3;
    ACollisionObject *pObject;
    if (!(a_iUnk & 2)) {
        ACollisionObjectList::Iterator itNode = m_oList.Begin();
        ACollisionObjectList::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            ACollisionObject *pNode = (ACollisionObject *)itNode.m_pNode;
            pObject = pNode;
            if (pIgnore == pObject)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            TBOOL bHit;
            if (pObject->m_pList)
                bHit = TestBox((ACollisionModelInstance *)pObject->m_pList, a_rcUnk, pBox, a_iUnk3, pFilter);
            else
                bHit = TMath_AABBVsAABB(a_rcUnk, pBox, &pObject->m_vCentre, &pObject->m_vHalfSize, 0);
            if (bHit) {
                TBOOL bMatch = (pNode->m_iFlags & a_iUnk2) != 0;
                if (bMatch || (pFilter && pFilter->HitNonSolidObject(pNode)))
                    return pNode;
            }
        }
    }
    if ((a_iUnk & 1) == 0) {
        TFLOAT *pfY = &pBox->y;
        TFLOAT *pfZ = &pBox->z;
        TFLOAT *pfMax = pfY;
        if (*pfY < *pfZ)
            pfMax = pfZ;
        TFLOAT *pfRadius = &pBox->x;
        if (*pfRadius < *pfMax)
            pfRadius = pfMax;
        TUINT32 uiCount;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&a_rcUnk, *pfRadius, &uiCount,
                                                                              TNULL, 0, 0x1F4, 0);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iUnk & 8) {
                if (pResults[i].m_pEntity->IsCharacter())
                    continue;
            }
            if (a_iUnk & 0x20) {
                if (pResults[i].m_pEntity->IsPlayer())
                    continue;
            }
            pObject = pResults[i].m_pEntity->m_pCollision;
            if (pIgnore == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            TBOOL bHit;
            if (pObject->m_pList)
                bHit = TestBox((ACollisionModelInstance *)pObject->m_pList, a_rcUnk, pBox, a_iUnk3, pFilter);
            else
                bHit = TMath_AABBVsAABB(a_rcUnk, pBox, &pObject->m_vCentre, &pObject->m_vHalfSize, 0);
            if (bHit) {
                TBOOL bMatch = (pObject->m_iFlags & a_iUnk2) != 0;
                if (bMatch || (pFilter && pFilter->HitNonSolidObject(pObject)))
                    return pObject;
            }
        }
    }
    return TNULL;
}

void *ACollisionManager2::CollideSweptAABB(const TVector4 &a_rStart, const TVector4 &a_rvFilter,
                                const TVector4 &a_rvDirection, TFLOAT *a_pfDelta,
                                TVector4 *a_pvOut, TFLOAT a_fDistance, TINT *a_piOut,
                                void *a_pIgnored, void *a_pOwner, TINT a_iFlags,
                                TINT a_iMask, TINT a_iUnk)
{
    ACollisionFunctorView *pFilter = (ACollisionFunctorView *)a_pOwner;
    ACollisionObject *pIgnored = (ACollisionObject *)a_pIgnored;
    ACollisionObject *pResult = TNULL;
    TUINT32 uiCount;
    TFLOAT fBest = *a_pfDelta;
    if ((a_iFlags & 1) == 0) {
        TVector4 vBox = a_rvFilter;
        vBox.Add(vBox * fBest);
        TFLOAT *pfMax = &vBox.y;
        if (vBox.y < vBox.z)
            pfMax = &vBox.z;
        TFLOAT *pfRadius = &vBox.x;
        if (vBox.x < *pfMax)
            pfRadius = pfMax;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&a_rStart, *pfRadius, &uiCount,
                                                                              TNULL, 0, 0x1F4, 0);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iFlags & 8) {
                if (pResults[i].m_pEntity->IsCharacter())
                    continue;
            }
            if (a_iFlags & 0x20) {
                if (pResults[i].m_pEntity->IsPlayer())
                    continue;
            }
            ACollisionObject *pObject = pResults[i].m_pEntity->m_pCollision;
            if (pIgnored == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfDelta = fBest;
            if (pObject->CollideSweptBox(a_rStart, (void *)&a_rvFilter, a_rvDirection, a_pfDelta, *a_pvOut,
                                     a_fDistance, a_piOut, a_iUnk, (TINT)pFilter)) {
                TBOOL bMask = (pObject->m_iFlags & a_iMask) != 0;
                if (bMask) {
                    if (*a_pfDelta >= fBest)
                        continue;
                    fBest = *a_pfDelta;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    *a_pfDelta = 0.0f;
                    return pResult;
                } else if (pFilter) {
                    pFilter->HitNonSolidObject(pObject);
                }
            }
        }
    }
    if (!(a_iFlags & 2)) {
        ACollisionObjectList::Iterator itNode = m_oList.Begin();
        ACollisionObjectList::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            ACollisionObject *pObject = (ACollisionObject *)itNode.m_pNode;
            if (pIgnored == pObject)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfDelta = fBest;
            if (pObject->CollideSweptBox(a_rStart, (void *)&a_rvFilter, a_rvDirection, a_pfDelta, *a_pvOut,
                                     a_fDistance, a_piOut, a_iUnk, (TINT)pFilter)) {
                TBOOL bMask = (pObject->m_iFlags & a_iMask) != 0;
                if (bMask) {
                    if (*a_pfDelta >= fBest)
                        continue;
                    fBest = *a_pfDelta;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    *a_pfDelta = 0.0f;
                    return pResult;
                } else if (pFilter) {
                    pFilter->HitNonSolidObject(pObject);
                }
            }
        }
    }
    return pResult;
}

ACollisionObject *ACollisionManager2::CollideRay(const TVector4 &a_rStart, const TVector4 &a_rDirection,
                                        const TFLOAT &a_rDistance, void *a_pHits, void *a_pFilter,
                                        void *a_pCallback, TINT a_iUnk3, TINT a_iUnk4, TINT a_iUnk5)
{
    ACollisionFunctorView *pFilter = (ACollisionFunctorView *)a_pCallback;
    ACollisionObject *pIgnored = (ACollisionObject *)a_pFilter;
    TFLOAT *pfDistance = (TFLOAT *)&a_rDistance;
    TFLOAT fInitial = *pfDistance;
    TFLOAT fBest = fInitial;
    ACollisionObject *pResult = TNULL;
    TUINT32 uiCount;
    if ((a_iUnk3 & 1) == 0) {
        TFLOAT fHalf = fInitial * 0.5f;
        TVector4 vCentre = a_rStart + a_rDirection * fHalf;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&vCentre, fHalf, &uiCount,
                                                                              TNULL, 0, 0x1F4, 0);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iUnk3 & 8) {
                if (pResults[i].m_pEntity->IsCharacter())
                    continue;
            }
            if (a_iUnk3 & 0x20) {
                if (pResults[i].m_pEntity->IsPlayer())
                    continue;
            }
            ACollisionObject *pObject = pResults[i].m_pEntity->m_pCollision;
            if (pIgnored == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            *pfDistance = fInitial;
            if (::CollideRay(pObject, a_rStart, a_rDirection, pfDistance, a_pHits, a_iUnk5)) {
                TBOOL bMask = (pObject->m_iFlags & a_iUnk4) != 0;
                if (bMask || (pFilter && pFilter->HitNonSolidObject(pObject))) {
                    if (a_pHits == TNULL)
                        return pResults[i].m_pEntity->m_pCollision;
                    if (*pfDistance >= fBest)
                        continue;
                    fBest = *pfDistance;
                    pResult = pResults[i].m_pEntity->m_pCollision;
                    if (fBest > 0.0f)
                        continue;
                    *pfDistance = 0.0f;
                    return pResult;
                }
            }
        }
    }
    if (!(a_iUnk3 & 2)) {
        ACollisionObjectList::Iterator itNode = m_oList.Begin();
        ACollisionObjectList::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            ACollisionObject *pObject = (ACollisionObject *)itNode.m_pNode;
            *pfDistance = fInitial;
            if (pIgnored == pObject)
                continue;
            if (::CollideRay(pObject, a_rStart, a_rDirection, pfDistance, a_pHits, a_iUnk5)) {
                TBOOL bMask = (pObject->m_iFlags & a_iUnk4) != 0;
                if (bMask || (pFilter && pFilter->HitNonSolidObject(pObject))) {
                    if (a_pHits == TNULL)
                        return pObject;
                    if (*pfDistance >= fBest)
                        continue;
                    fBest = *pfDistance;
                    pResult = pObject;
                    if (fBest <= 0.0f) {
                        *pfDistance = 0.0f;
                        return pResult;
                    }
                }
            }
        }
    }
    if (pResult)
        *pfDistance = fBest;
    return pResult;
}

TBOOL ACollisionManager2::CollideRayUp(const TFLOAT &a_rDistance, void *a_pFilter, TVector4 *a_pStart,
                                TVector4 *a_pHit, TVector4 *a_pScaled)
{
    TFLOAT *pfDistance = (TFLOAT *)&a_rDistance;
    TFLOAT fInitial = *pfDistance;
    if (fInitial <= 0.0f)
        return TFALSE;
    {
        AGroundTestHits oHits;
        ACollisionObject *pHit = ms_pSingleton->CollideRay(*a_pStart, TVector4::VEC_POSY, a_rDistance, &oHits, a_pFilter, TNULL,
                                         10, -0xB1, 0x27);
        if (pHit && (TUINT32)(pHit->m_iOwnerKind - 1) <= 1U && *pfDistance >= 0.0f) {
            ANTWorldEntity *pEntity = GetHitEntity(pHit);
            TBOOL bGround = pEntity->TestEntityBits(0x80);
            if (bGround) {
                *a_pHit = *a_pStart + TVector4::VEC_POSY * *pfDistance;
                *a_pScaled = TVector4::VEC_NEGY;
                return TTRUE;
            }
        }
    }
    *pfDistance = fInitial;
    {
        AGroundTestHits oHits;
        ACollisionObject *pHit = ms_pSingleton->CollideRay(*a_pStart, TVector4::VEC_POSY, a_rDistance, &oHits, a_pFilter, TNULL,
                                         1, -0xB1, 0x27);
        if (pHit) {
            ACollisionHitList *pHits = (ACollisionHitList *)&oHits;
            ACollisionHitListIterator itBegin = pHits->Begin();
            ACollisionHitListIterator itEnd = pHits->End();
            if (itBegin != itEnd) {
                *a_pHit = *a_pStart + TVector4::VEC_POSY * *pfDistance;
                TVector4 vNormal = GetHitNormal(itBegin.operator->());
                *a_pScaled = vNormal;
                return TTRUE;
            }
        }
    }
    *pfDistance = fInitial;
    return TFALSE;
}

ACollisionObject *ACollisionManager2::CollideRaySolidFast(const TVector4 &a_rStart, const TVector4 &a_rDirection,
                                        TFLOAT &a_rDistance, void *a_pFilter, void *a_pCallback,
                                        TINT a_iFlags, TINT a_iMask, TINT a_iUnk)
{
    ACollisionFunctorView *pFilter = (ACollisionFunctorView *)a_pCallback;
    ACollisionObject *pIgnored = (ACollisionObject *)a_pFilter;
    if (a_rDistance <= 0.0f)
        return TNULL;
    TFLOAT fBest = a_rDistance;
    ACollisionObject *pResult = TNULL;
    TUINT32 uiCount;
    if ((a_iFlags & 1) == 0) {
        TFLOAT fHalf = fBest * 0.5f;
        TVector4 vCentre = a_rStart + a_rDirection * fHalf;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&vCentre, fHalf, &uiCount,
                                                                              TNULL, 0, 0x1F4, 0);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iFlags & 8) {
                if (pResults[i].m_pEntity->IsCharacter())
                    continue;
            }
            if (a_iFlags & 0x20) {
                if (pResults[i].m_pEntity->IsPlayer())
                    continue;
            }
            ACollisionObject *pObject = pResults[i].m_pEntity->m_pCollision;
            if (pIgnored == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            a_rDistance = fBest;
            if (::CollideRay(pObject, a_rStart, a_rDirection, &a_rDistance, a_iUnk)) {
                TBOOL bMask = (pObject->m_iFlags & a_iMask) != 0;
                if (bMask) {
                    if (a_rDistance >= fBest)
                        continue;
                    fBest = a_rDistance;
                    pResult = pResults[i].m_pEntity->m_pCollision;
                    if (fBest > 0.0f)
                        continue;
                    a_rDistance = 0.0f;
                    return pResult;
                } else if (pFilter) {
                    pFilter->HitNonSolidObject(pObject);
                }
            }
        }
    }
    if (!(a_iFlags & 2)) {
        ACollisionObjectList::Iterator itNode = m_oList.Begin();
        ACollisionObjectList::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            ACollisionObject *pObject = (ACollisionObject *)itNode.m_pNode;
            a_rDistance = fBest;
            if (pIgnored == pObject)
                continue;
            if (::CollideRay(pObject, a_rStart, a_rDirection, &a_rDistance, a_iUnk)) {
                TBOOL bMask = (pObject->m_iFlags & a_iMask) != 0;
                if (bMask) {
                    if (a_rDistance >= fBest)
                        continue;
                    fBest = a_rDistance;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    a_rDistance = 0.0f;
                    return pResult;
                } else if (pFilter) {
                    pFilter->HitNonSolidObject(pObject);
                }
            }
        }
    }
    return pResult;
}

ACollisionObject *ACollisionManager2::CollideSweptSphere(const TVector4 &a_rStart, TFLOAT a_fRadius, TFLOAT a_fExtra, void *a_pUnk,
                                        TFLOAT *a_pfDistance, void *a_pUnk2, void *a_pUnk3, void *a_pFilter,
                                        void *a_pIgnored, TINT a_iMask, TINT a_iFlags, TINT a_iType)
{
    ACollisionFunctorView *pFilter = (ACollisionFunctorView *)a_pFilter;
    ACollisionObject *pIgnored = (ACollisionObject *)a_pIgnored;
    ACollisionObject *pResult = TNULL;
    TFLOAT fBest = *a_pfDistance;
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&a_rStart, fBest + (a_fRadius + a_fRadius),
            &uiCount, TNULL, 0, 0x1F4, 0);
    if ((a_iFlags & 1) == 0) {
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iFlags & 0x20) {
                if (pResults[i].m_pEntity->IsPlayer())
                    continue;
            }
            ACollisionObject *pObject = pResults[i].m_pEntity->m_pCollision;
            if (pIgnored == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfDistance = fBest;
            if (::CollideSweptSphere(pObject, a_rStart, a_fRadius, a_pUnk, a_pfDistance, a_pUnk2, a_fExtra, a_pUnk3, pFilter, a_iType)) {
                TBOOL bMask = (pObject->m_iFlags & a_iMask) != 0;
                if (bMask) {
                    if (*a_pfDistance >= fBest)
                        continue;
                    fBest = *a_pfDistance;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    *a_pfDistance = 0.0f;
                    return pResult;
                } else if (pFilter) {
                    pFilter->HitNonSolidObject(pObject);
                }
            }
        }
    }
    if (!(a_iFlags & 2)) {
        ACollisionObjectList::Iterator itNode = m_oList.Begin();
        ACollisionObjectList::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            ACollisionObject *pObject = (ACollisionObject *)itNode.m_pNode;
            if (pIgnored == pObject)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfDistance = fBest;
            if (::CollideSweptSphere(pObject, a_rStart, a_fRadius, a_pUnk, a_pfDistance, a_pUnk2, a_fExtra, a_pUnk3, pFilter, a_iType)) {
                TBOOL bMask = (pObject->m_iFlags & a_iMask) != 0;
                if (bMask) {
                    if (*a_pfDistance >= fBest)
                        continue;
                    fBest = *a_pfDistance;
                    pResult = pObject;
                    if (fBest > 0.0f)
                        continue;
                    *a_pfDistance = 0.0f;
                    return pResult;
                } else if (pFilter) {
                    pFilter->HitNonSolidObject(pObject);
                }
            }
        }
    }
    return pResult;
}

ACollisionObject *ACollisionManager2::CollideSphere(TVector4 *a_pQuery, TFLOAT *a_pfValue, void *a_pUnk,
                                        void *a_pIgnored, void *a_pUnk2, TINT a_iUnk1, TINT a_iUnk2,
                                        TINT a_iUnk3)
{
    ACollisionFunctorView *pFilter = (ACollisionFunctorView *)a_pUnk2;
    ACollisionObject *pIgnored = (ACollisionObject *)a_pIgnored;
    TFLOAT fValue = *a_pfValue;
    if ((a_iUnk1 & 1) == 0) {
        TUINT32 uiCount;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(a_pQuery, a_pQuery->w, &uiCount,
                                                                              TNULL, 0, 0x1F4, 0);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (a_iUnk1 & 8) {
                if (pResults[i].m_pEntity->IsCharacter())
                    continue;
            }
            if (a_iUnk1 & 0x20) {
                if (pResults[i].m_pEntity->IsPlayer())
                    continue;
            }
            ACollisionObject *pObject = pResults[i].m_pEntity->m_pCollision;
            if (pIgnored == pObject || pObject == TNULL)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfValue = fValue;
            if (::CollideSphere(pObject, a_pQuery, a_pfValue, a_pUnk, a_iUnk3, pFilter)) {
                TBOOL bMask = (pObject->m_iFlags & a_iUnk2) != 0;
                if (bMask)
                    return pObject;
                if (pFilter) {
                    if (pFilter->HitNonSolidObject(pObject))
                        return pObject;
                }
            }
        }
    }
    if (!(a_iUnk1 & 2)) {
        ACollisionObjectList::Iterator itNode = m_oList.Begin();
        ACollisionObjectList::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            ACollisionObject *pObject = (ACollisionObject *)itNode.m_pNode;
            if (pIgnored == pObject)
                continue;
            TBOOL bSkip = TFALSE;
            if (pFilter)
                bSkip = pFilter->HitIgnorableObject(pObject) == 1;
            if (bSkip)
                continue;
            *a_pfValue = fValue;
            if (::CollideSphere(pObject, a_pQuery, a_pfValue, a_pUnk, a_iUnk3, pFilter)) {
                TBOOL bMask = (pObject->m_iFlags & a_iUnk2) != 0;
                if (bMask)
                    return pObject;
                if (pFilter) {
                    if (pFilter->HitNonSolidObject(pObject))
                        return pObject;
                }
            }
        }
    }
    return TNULL;
}

void ACollisionManager2::AddObject(ACollisionObject *a_pFilter)
{
    m_oList.PushBack(a_pFilter);
}

void ACollisionManager2::CollectInBox(void *a_pCache, void *a_pQuery, TINT a_iUnk)
{
    ACollisionCacheView *pCache = (ACollisionCacheView *)a_pCache;
    ACollisionBoxQuery *pQuery = (ACollisionBoxQuery *)a_pQuery;
    TVector4 *pCentre = &pQuery->m_vUnk10;
    TVector4 *pExtents = &pQuery->m_vUnk20;
    ACollisionObject *pObject;
    if (!(pQuery->m_iUnk30 & 2)) {
        ACollisionObjectList::Iterator itNode = m_oList.Begin();
        ACollisionObjectList::Iterator itEnd = m_oList.End();
        for (; itNode != itEnd; itNode++) {
            pObject = (ACollisionObject *)itNode.m_pNode;
            if (pQuery->m_pUnk3C == pObject)
                continue;
            TINT iMask = pQuery->m_iUnk34;
            TBOOL bMask = (pObject->m_iFlags & iMask) != 0;
            if (!bMask)
                continue;
            ACollisionCacheEntry *pEntry = pCache->NewOwner(pObject);
            if (!pEntry)
                break;
            ::CollideBox(pObject, pCentre, pExtents, pEntry, a_iUnk);
            if (pEntry->m_oUnk4.Size() <= 0)
                pCache->ReturnOwner(pEntry);
        }
    }
    if ((pQuery->m_iUnk30 & 1) == 0) {
        TFLOAT *pfY = &pExtents->y;
        TFLOAT *pfZ = &pExtents->z;
        TFLOAT *pfMax = pfY;
        if (*pfY < *pfZ)
            pfMax = pfZ;
        TFLOAT *pfRadius = &pExtents->x;
        if (*pfRadius < *pfMax)
            pfRadius = pfMax;
        TUINT32 uiCount;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(pCentre, *pfRadius * 1.414f, &uiCount,
                                                                              pQuery->m_pUnk40, 0, 0x1F4, 0);
        for (TUINT32 i = 0; i < uiCount; i++) {
            if (pQuery->m_iUnk30 & 8) {
                if (pResults[i].m_pEntity->IsCharacter())
                    continue;
            }
            if (pQuery->m_iUnk30 & 0x20) {
                if (pResults[i].m_pEntity->IsPlayer())
                    continue;
            }
            pObject = pResults[i].m_pEntity->m_pCollision;
            if (pQuery->m_pUnk3C == pObject || pObject == TNULL)
                continue;
            TINT iMask = pQuery->m_iUnk34;
            TBOOL bMask = (pObject->m_iFlags & iMask) != 0;
            if (!bMask)
                continue;
            ACollisionCacheEntry *pEntry = pCache->NewOwner(pObject);
            if (!pEntry)
                break;
            ::CollideBox(pObject, pCentre, pExtents, pEntry, a_iUnk);
            if (pEntry->m_oUnk4.Size() <= 0)
                pCache->ReturnOwner(pEntry);
        }
    }
}

ACollisionObjectList::Iterator ACollisionObjectList::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

ACollisionObjectList::Iterator ACollisionObjectList::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

ACollisionHitBegin::ACollisionHitBegin(ACollisionHitArray *a_pList)
    : m_iUnk0(0), m_pUnk4(a_pList)
{
}

ACollisionHitEnd::ACollisionHitEnd(ACollisionHitArray *a_pList)
    : m_iUnk0(a_pList->m_iUnk0), m_pUnk4(a_pList)
{
}

void ACollisionObjectList::PushBack(ACollisionObject *a_pItem)
{
    a_pItem->m_oNode.InsertBefore(&m_oRoot);
}

TINT AHitStackView::Size()
{
    return m_iUnk0 + 1;
}

void DebugPrintf(const TCHAR *a_szFormat, ...)
{
}

// The original's last constants, 0.0f and -1.0f, belong to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT Unk7F062D44_Stripped(TBOOL a_bFlag) { return a_bFlag ? 0.0f : -1.0f; }
