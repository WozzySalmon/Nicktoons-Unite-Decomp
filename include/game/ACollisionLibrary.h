#ifndef GAME_ACOLLISIONLIBRARY_H
#define GAME_ACOLLISIONLIBRARY_H

#include "toshi/Defines.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionHitPool.h"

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

// The iterators over the hit list the ray casts return (see
// ACollisionHitListIterator in ACollisionManager2.h).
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

struct OpcodeBox {
    TVector3 m_vCentre;
    TVector3 m_vExtents;
};

#endif
