#ifndef GAME_ACOLLISIONHITPOOL_H
#define GAME_ACOLLISIONHITPOOL_H

#include "toshi/TStack.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"

// A polygon a box search found (0x50 bytes): a triangle, or a box (type 1)
// with its centre and half size where the first vertices are.
struct ACollisionHitBlock {
    enum { TYPE_TRIANGLE = 0, TYPE_BOX = 1, TYPE_FREE = 2 };

    ACollisionHitBlock() : m_iType(TYPE_FREE) {}

    TINT m_iType;            // 0x0
    TUINT8 m_aUnk04[0xC];    // 0x4
    TVector3 m_vVertex0;     // 0x10
    TVector3 m_vVertex1;     // 0x1C
    TVector3 m_vVertex2;     // 0x28
    TUINT8 m_aUnk34[0xC];    // 0x34
    TVector4 m_vNormal;      // 0x40

    TVector4 *GetBox() { return (TVector4 *)&m_vVertex0; }
    const TVector4 &GetBoxCentre() const { return *(const TVector4 *)&m_vVertex0; }
    const TVector4 &GetBoxExtents() const { return *(const TVector4 *)&m_aUnk04[0x1C]; }
};

class ACollisionObject;

typedef TStack<ACollisionHitBlock *, 0x400> TUnk7F062634Pool;

// What a box search found on one collision object (0x208 bytes): at most 0x80
// blocks, taken from the pool and given back.
class ACollisionHitBlockOwner {
public:
    ACollisionHitBlockOwner(ACollisionObject *a_pObject);
    ~ACollisionHitBlockOwner();

    ACollisionHitBlock *NewBlock(TINT a_iType);
    // Gives every block back to the pool.
    void ReturnBlocks();
    void ReturnAllBlocks();

    ACollisionObject *m_pObject;                  // 0x0
    TStack<ACollisionHitBlock *, 0x80> m_oBlocks; // 0x4
};

// Five owners and the five that are in use (0x30 bytes).
class ACollisionHitPool {
public:
    ACollisionHitPool();
    ~ACollisionHitPool();

    ACollisionHitBlockOwner *NewOwner(ACollisionObject *a_pObject);
    void ReturnOwner(ACollisionHitBlockOwner *a_pOwner);
    void ReturnOwners();
    void Clear();

    TStack<ACollisionHitBlockOwner *, 5> m_oFree;   // 0x0
    TStack<ACollisionHitBlockOwner *, 5> m_oInUse;  // 0x18
};

#endif
