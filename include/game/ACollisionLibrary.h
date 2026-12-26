#ifndef GAME_ACOLLISIONLIBRARY_H
#define GAME_ACOLLISIONLIBRARY_H

#include "toshi/Defines.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionHitPool.h"

// The parts of the OPCODE collision library and of the collision queries that
// ACollisionManager2.cpp and ACollisionModel.cpp both use. The library itself
// stays the original's code (CLAUDE.md, Scope). Members that start with a small m
// have OPCODE's names (from its source in OpenBarnyard).

struct OpcodePoint {
    OpcodePoint() {}
    OpcodePoint(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) : x(a_fX), y(a_fY), z(a_fZ) {}
    OpcodePoint(const OpcodePoint &a_rVec) : x(a_rVec.x), y(a_rVec.y), z(a_rVec.z) {}
    ~OpcodePoint() {}
    OpcodePoint &Zero()
    {
        x = y = z = 0.0f;
        return *this;
    }
    OpcodePoint &Set(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
    {
        x = a_fX;
        y = a_fY;
        z = a_fZ;
        return *this;
    }
    TFLOAT x, y, z;
};

// OPCODE's Container (from its Ice library): a growing array of words.
struct OpcodeContainer {
    OpcodeContainer() __asm__("fn_7F2465C0");
    TINT GetNbEntries() const { return mCurNbEntries; }
    TINT *GetEntries() const { return mEntries; }

    TINT mMaxNbEntries;   // 0x0
    TINT mCurNbEntries;   // 0x4
    TINT *mEntries;       // 0x8
    TFLOAT mGrowthFactor; // 0xC
};

// What a collider remembers for the next test (OPCODE's VolumeCache): the faces it touched.
struct OpcodeSphereCache : public OpcodeContainer {
    OpcodeSphereCache() : Model(TNULL), Center(0.0f, 0.0f, 0.0f), FatRadius2(0.0f), FatCoeff(1.1f)
    {
    }
    const void *Model;  // 0x10
    OpcodePoint Center; // 0x14
    TFLOAT FatRadius2;  // 0x20
    TFLOAT FatCoeff;    // 0x24
};

struct OpcodeAABBCache : public OpcodeContainer {
    OpcodeAABBCache()
    {
        Model = TNULL;
        FatCoeff = 1.1f;
        FatBoxCenter.Zero();
        FatBoxExtents.Zero();
    }
    const void *Model;         // 0x10
    OpcodePoint FatBoxCenter;  // 0x14: OPCODE has one box, FatBox
    OpcodePoint FatBoxExtents; // 0x20
    TFLOAT FatCoeff;           // 0x2C
};

// A triangle that a ray goes through.
struct OpcodeCollisionFace {
    TINT mFaceID;
    TFLOAT mDistance; // along the ray
    TFLOAT mU, mV;    // where on the triangle
};

// OPCODE's CollisionFaces: a container of them, four words each.
struct OpcodeCollisionFaces : public OpcodeContainer {
    TINT GetNbFaces() const { return (TUINT)mCurNbEntries >> 2; }
    OpcodeCollisionFace *GetFaces() const { return (OpcodeCollisionFace *)mEntries; }
};

// The base of OPCODE's colliders.
struct OpcodeColliderBase {
    enum {
        OPC_FIRST_CONTACT = 1 << 0,
        OPC_TEMPORAL_COHERENCE = 1 << 1,
        OPC_CONTACT = 1 << 2,
        OPC_TEMPORAL_HIT = 1 << 3,
        OPC_NO_PRIMITIVE_TESTS = 1 << 4
    };

    TUINT GetContactStatus() const { return mFlags & OPC_CONTACT; }

    TUINT mFlags;              // 0x0
    const void *mCurrentModel; // 0x4
    const void *mIMesh;        // 0x8
    void *m_pVTable;           // 0xC
};

struct OpcodeRayCollider : public OpcodeColliderBase {
    OpcodeRayCollider() __asm__("fn_7F2545B0");

    TFLOAT mOrigin[3];                   // 0x10
    TFLOAT mDir[3];                      // 0x1C: normalised
    TFLOAT mFDir[3];                     // 0x28: the same, without signs
    TFLOAT mData[3];                     // 0x34
    TFLOAT mData2[3];                    // 0x40
    TUINT mStabbedFace[4];               // 0x4C: the OpcodeCollisionFace that is hit now
    OpcodeCollisionFaces *mStabbedFaces; // 0x5C
    TUINT mNbRayBVTests;                 // 0x60
    TUINT mNbRayPrimTests;               // 0x64
    TUINT mNbIntersections;              // 0x68
    TFLOAT mCenterCoeff[3];              // 0x6C
    TFLOAT mExtentsCoeff[3];             // 0x78
    TFLOAT mMaxDist;                     // 0x84
    TBOOL mClosestHit;                   // 0x88
    TBOOL mCulling;                      // 0x8C
};

// The triangles of a mesh.
struct OpcodeMeshInterface {
    OpcodeMeshInterface() __asm__("fn_7F251D94");
    TBOOL SetPointers(TINT a_iTris, TINT a_iVerts) __asm__("fn_7F251EB4");
    // Inline setters (ACollisionModel::Create stores mNbVerts through the object's own
    // address, which it passes on to SetPointers).
    void SetNbTriangles(TINT a_iNb) { mNbTris = a_iNb; }
    void SetNbVertices(TINT a_iNb) { mNbVerts = a_iNb; }
    TINT mNbTris;  // 0x0
    TINT mNbVerts; // 0x4
    TINT mTris;    // 0x8
    TINT mVerts;   // 0xC
};

// How the model's tree is built (OPCODE's OPCODECREATE, 0x1C bytes).
struct OpcodeCreate {
    // mRules
    enum { SPLIT_SPLATTER_POINTS = 1 << 1, SPLIT_GEOM_CENTER = 1 << 5 };

    OpcodeCreate() __asm__("fn_7F24C23C");
    void *mIMesh;       // 0x0
    TINT mLimit;        // 0x4
    TINT mRules;        // 0x8
    TINT mNoLeaf;       // 0xC
    TINT mQuantized;    // 0x10
    TINT mKeepOriginal; // 0x14
    TINT mCanRemap;     // 0x18
};

// The hit list the ground tests build on the stack: a count followed by
// 0x100 empty records (each built by the record's constructor).
struct AGroundTestHits {
    AGroundTestHits() : m_iCount(0) {}
    TINT m_iCount;
    ACollisionHitRecord m_aHits[0x100];
};

struct OpcodeBox {
    TVector3 m_vCentre;
    TVector3 m_vExtents;
};

#endif
