#ifndef GAME_ACOLLISIONLIBRARY_H
#define GAME_ACOLLISIONLIBRARY_H

#include "toshi/Defines.h"
#include "game/ACollisionManager2.h"

// The parts of the OPCODE collision library and of the collision queries that
// ACollisionManager2.cpp and ACollisionModel.cpp both use. The library itself
// stays the original's code (CLAUDE.md, Scope).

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

// A reference count whose reader adds one (called by the section loops).
struct AHitStackView {
    TINT Size() __asm__("Size__13AHitStackView");
    TINT m_iUnk0;
};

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

#endif
