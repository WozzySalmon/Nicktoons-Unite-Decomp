#ifndef GAME_AAIWAYPOINT_H
#define GAME_AAIWAYPOINT_H

#include "toshi/T2DList.h"
#include "toshi/TVector4.h"
#include "game/AAINode.h"

// The game's AAIWaypoint (OpenToshi's class of the same name), 0x30 bytes.
// The list node is first here; the TObject part of the object is at 0x2c
// (fn_7F1B721C stores lbl_80097660 there, fn_7F1B7290 reads it).
// The global free list. Its (empty) destructor is why the unit has a static
// destructor entry, as T2DList's does.
class AAIWaypointFreeList : public T2GenericDList {
public:
    ~AAIWaypointFreeList() {}

    // Deletes every waypoint (game/Unk7F00FBB4.cpp's copy; AGameLoader calls it).
    void DeleteAll();
};

class AAIWaypoint : public T2DList<AAIWaypoint>::Node {
public:
    // m_uiFlags (names from Volcano Island's)
    enum {
        FLAG_Unk1 = 0x1, // the path's optimisation doesn't cut it
        FLAG_Jump = 0x2,
        FLAG_Fly = 0x4,
    };

    TUINT8 m_aUnk08[8];             // 0x08
    TVector4 m_vPosition;           // 0x10
    TFLOAT m_fRadius;               // 0x20: 0.01f
    AAINode *m_pNode;          // 0x24
    union {
        TUINT8 m_uiFlags;           // 0x28: 2 = jump (the constructor clears it in a loop of one)
        TUINT8 m_auiFlags[1];       // 0x28: the same byte as a bit set (AAIWaypointSetFlag)
    };
    TUINT8 m_aUnk29[3];             // 0x29
    AAIWaypoint();
    virtual ~AAIWaypoint();         // the vtable pointer is at 0x2C

    static AAIWaypoint *GetFreeWaypoint() __asm__("fn_7F1B72C4");
    // OpenToshi's global free list of waypoints.
    static AAIWaypointFreeList sm_FreeList __asm__("lbl_80197484");
};

// The zeroing sequence used by every waypoint maker in AAIPathFinder and
// AAIPath: the flags byte at 0x28 and the three bytes after it. A free
// function: an inline member would be written out in game/Unk7F1B6EEC.cpp,
// the unit that holds the class's vtable (the original has no copy).
inline void AAIWaypointClearFlags(AAIWaypoint *a_pWaypoint)
{
    a_pWaypoint->m_uiFlags = 0;
    a_pWaypoint->m_aUnk29[0] = 0;
    a_pWaypoint->m_aUnk29[1] = 0;
    a_pWaypoint->m_aUnk29[2] = 0;
}

// The flags byte works as a one-byte bit set in the original, taking bit
// numbers: setting or testing a bit indexes the bit's byte through the
// array (`addi rB,rW,0x28; li rN,0; lbzx`; two sets in a row become one
// `ori`, AAISteer::AttemptSteer). Free functions for the reason given above.
inline void AAIWaypointSetFlag(TUINT8 (&a_rauiFlags)[1], TUINT8 a_uiBit)
{
    a_rauiFlags[a_uiBit / 8] |= TUINT8(1 << (a_uiBit % 8));
}

// Gives every byte of the flags one value (the names are guesses).
inline void AAIWaypointFillFlags(AAIWaypoint *a_pWaypoint, TUINT8 a_uiValue)
{
    // DEADCODE: the loop sets the counter again, so nothing uses this zero.
    // Two functions show it: where a register is known to hold 0, the original
    // starts the counter as a copy of it (`mr r6,r24` in
    // AAIPathFinder::PathFindLocal_Imp, `mr r6,r29` in
    // AAINetwork::GetClosestNode), which the compiler does only for a counter
    // set to 0 twice; set once it is `li r6,0`.
    TINT i = 0;
    for (i = 0; i >= 0; i--)
        (&a_pWaypoint->m_uiFlags)[i] = a_uiValue;
}

// The test is written with `== 0` and two returns: it gives the original's
// `li rN,1; ...; andi.; bne; li rN,0` (a single `return ... != 0` gives
// `mfcr` when the result is negated into a variable, and `if (bit) return
// TTRUE;` gives `li rN,0; beq; li rN,1`; AAINavigator::SetGoalWaypoint).
inline TBOOL AAIWaypointIsFlagSet(const TUINT8 (&a_rauiFlags)[1], TUINT8 a_uiBit)
{
    if ((a_rauiFlags[a_uiBit / 8] & (1 << (a_uiBit % 8))) == 0)
        return TFALSE;
    return TTRUE;
}

// The same by mask, and one without the branches (AAINavigator::SetGoalWaypoint
// has both kinds, here and in Volcano Island: they give other registers).
inline TBOOL AAIWaypointIsFlagSet(const AAIWaypoint *a_pWaypoint, TUINT8 a_uiFlag)
{
    if ((a_pWaypoint->m_uiFlags & a_uiFlag) == 0)
        return TFALSE;
    return TTRUE;
}

inline TBOOL AAIWaypointIsFlagged(const AAIWaypoint *a_pWaypoint, TUINT8 a_uiFlag)
{
    return (a_pWaypoint->m_uiFlags & a_uiFlag) != 0;
}

#endif
