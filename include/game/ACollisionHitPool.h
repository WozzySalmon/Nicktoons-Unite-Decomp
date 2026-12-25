#ifndef GAME_ACOLLISIONHITPOOL_H
#define GAME_ACOLLISIONHITPOOL_H

#include "toshi/TStack.h"

// A 0x50-byte block of the global pool (g_oCollisionHitPool, 0x400 blocks).
struct ACollisionHitBlock {
    TINT m_iUnk00;           // 0x0
    TUINT8 m_aUnk04[0x4C];
};

typedef TStack<ACollisionHitBlock *, 0x400> TUnk7F062634Pool;

// An owner of blocks (0x208 bytes): it takes them from the pool and gives
// them back, at most 0x80 at a time.
class ACollisionHitBlockOwner {
public:
    ACollisionHitBlockOwner(TINT a_iUnk00);
    ~ACollisionHitBlockOwner();

    ACollisionHitBlock *NewBlock(TINT a_iValue);
    // Gives every block back to the pool.
    void ReturnBlocks();
    void ReturnAllBlocks();

    TINT m_iUnk00;                              // 0x0
    TStack<ACollisionHitBlock *, 0x80> m_oFree;  // 0x4
};

// Five owners and the five that are in use (0x30 bytes).
class ACollisionHitPool {
public:
    ACollisionHitPool();
    ~ACollisionHitPool();

    ACollisionHitBlockOwner *NewOwner(TINT a_iUnk);
    void ReturnOwner(ACollisionHitBlockOwner *a_pOwner);
    void ReturnOwners();
    void Clear();

    TStack<ACollisionHitBlockOwner *, 5> m_oFree;   // 0x0
    TStack<ACollisionHitBlockOwner *, 5> m_oInUse;  // 0x18
};

#endif
