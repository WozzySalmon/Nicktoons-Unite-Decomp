#ifndef GAME_AFOLLOWPOSITIONS_H
#define GAME_AFOLLOWPOSITIONS_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class ANTCharEntity;
class ANTWorldEntity;
class APlayerEntity;

// The 0xA0-byte object a player allocates (APlayerEntity's 0x51C): a count at
// 0x0 and 0x20-byte entries from 0x10, one per character it has been asked
// to look at. Its constructor and functions are in game/AFollowPositions.cpp;
// only GetNumFollowers is in the player's unit (an inline function that GCC
// wrote there).
// One of the four slots at 0x10: the target at 0x0 and the position it was
// given at 0x10 (0x20 bytes; the constructor, AFollowPosition::AFollowPosition, clears the target).
struct AFollowPosition {
    AFollowPosition();

    ANTCharEntity *m_pTarget;  // 0x0
    TUINT8 m_aUnk04[0xC];      // 0x4..0xF
    TVector4 m_vPosition;      // 0x10
};

class AFollowPositions;

// An index into the entries (AFollowPositions::GetIterator makes one).
struct AFollowPositionsIterator {
    AFollowPositionsIterator() {}
    AFollowPositionsIterator(AFollowPositions *a_pList, TINT a_iIndex) : m_iIndex(a_iIndex), m_pList(a_pList) {}
    // User-declared: the iterator is returned through a hidden pointer
    // argument with no `crclr` at the call (a plain struct return has one).
    AFollowPositionsIterator(const AFollowPositionsIterator &a_rcOther) : m_iIndex(a_rcOther.m_iIndex), m_pList(a_rcOther.m_pList) {}

    TINT m_iIndex;          // 0x0
    AFollowPositions *m_pList;  // 0x4
};

class AFollowPositions {
public:
    AFollowPositions(APlayerEntity *a_pPlayer);

    // The destructor with its in-charge flag (3 deletes the
    // object); the player calls it directly.
    void Destruct(TINT a_iFlags);
    // Adds a_pTarget.
    void Add(ANTCharEntity *a_pTarget);
    // Looks for a_pTarget (AFollowPositions::GetPosition); returns its entry.
    void *GetPosition(ANTCharEntity *a_pTarget);
    void Remove(ANTWorldEntity *a_pOwner);
    // The number of entries.
    TINT GetNumFollowers();

    // The rest of the unit: the entry made for a target and the slots'
    // positions (AFollowPositions::UpdatePositions puts them in a fan around the player).
    void UpdatePositions();
    AFollowPosition *PushBack();
    // An iterator at a_iIndex. Not a constructor: the call returns nothing
    // in r3, so the caller sets r3 before r4 (AFollowPositions::Remove).
    AFollowPositionsIterator GetIterator(TINT a_iIndex);
    // Takes an entry out and moves the later ones down (AFollowPositions::EraseEntry);
    // returns an iterator to the same index.
    AFollowPositionsIterator EraseEntry(const AFollowPositionsIterator &a_rcIterator);
    // The entries' address as a value: AFollowPositions::UpdatePositions's second loop adds the
    // index to it (kept in a register) and reads the position at +0x10.
    AFollowPosition *GetEntries() { return m_aEntries; }

    TINT m_iCount;                 // 0x0: the number of entries
    TUINT8 m_aUnk04[0xC];          // 0x4..0xF
    AFollowPosition m_aEntries[4]; // 0x10
    APlayerEntity *m_pPlayer;      // 0x90
    TUINT8 m_aUnk94[0xC];          // 0x94..0x9F
};

#endif
