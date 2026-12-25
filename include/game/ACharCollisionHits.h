#ifndef GAME_ACHARCOLLISIONHITS_H
#define GAME_ACHARCOLLISIONHITS_H

#include "toshi/TVector4.h"
#include "toshi/TPString8.h"

class ACollisionObject;

// A collision hit (0x30 bytes): the collision object hit, the surface
// normal and the collision group. ANTCharEntity::MoveAndCollide (game/ANTCharEntity.cpp)
// fills an array of them, which AGndMotorComponent's MoveOwner walks (the
// hit's type at 0x3C and entity at 0x34, the normal's y). The normal is
// 16-byte aligned: the original's copies (the array's Clear and Add) copy
// only the three fields, and ACharCollisionHits::AddHit builds one with a brace
// initialiser (GCC clears all 0x30 bytes with memset, then stores them).
class ACharCollisionHit {
public:
    ACollisionObject *m_pHit;                         // 0x0
    TVector4 m_vNormal __attribute__((aligned(16))); // 0x10
    TPString8 m_strGroup;                         // 0x20
};

// AGndMotorComponent's ground probe result (slot 14, read by AGndMotorComponent::CheckGround):
// the same three fields and the distance to the ground after the group.
class AGroundHit {
public:
    ACollisionObject *m_pHit;                         // 0x0
    TVector4 m_vNormal __attribute__((aligned(16))); // 0x10
    TPString8 m_strGroup;                         // 0x20
    TFLOAT m_fDistance;                           // 0x24
};

// Up to 5 hits after a count (the records start at 0x10). The functions are
// in game/ANTCharEntity.cpp.
class ACharCollisionHits {
public:
    ACharCollisionHits() : m_iCount(0) {}
    // Inline, but defined after its use in game/AGndMotorComponent.cpp, so that
    // unit has its own copy (0x7F0BAE48) that AGndMotorComponent::MoveOwner calls.
    ~ACharCollisionHits();
    void Clear();
    TINT GetCount();
    ACharCollisionHit &operator[](TINT a_iIndex) { ACharCollisionHit *pRecords = m_aRecords; return pRecords[a_iIndex]; }
    TINT GetCapacity();
    void Add(const ACharCollisionHit &a_rcRecord);
    // Adds a record for a_pHit unless the array is full or already holds it.
    void AddHit(ACollisionObject *a_pHit, const TVector4 &a_rcNormal, const TPString8 &a_rcGroup);

    TINT m_iCount; // 0x0
    ACharCollisionHit m_aRecords[5]; // 0x10
};

#endif
