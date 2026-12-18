#ifndef GAME_TUNK7F0A8010_H
#define GAME_TUNK7F0A8010_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class ANTCharEntity;
class ANTWorldEntity;
class APlayerEntity;

// The 0xA0-byte object a player allocates (APlayerEntity's 0x51C): a count at
// 0x0 and 0x20-byte entries from 0x10, one per character it has been asked
// to look at. Its constructor and functions are in game/Unk7F0A8010.cpp,
// which is still the original's code; only Unk7F0A7104 is in the player's
// unit (an inline function that GCC wrote there).
// One of the four slots at 0x10: the target at 0x0 and the position it was
// given at 0x10 (0x20 bytes; the constructor, fn_7F0A87BC, clears the target).
struct TUnk7F0A8010Entry {
    TUnk7F0A8010Entry();

    ANTCharEntity *m_pTarget;  // 0x0
    TUINT8 m_aUnk04[0xC];      // 0x4..0xF
    TVector4 m_vPosition;      // 0x10
};

class TUnk7F0A8010;

// An index into the entries (TUnk7F0A8010::Unk7F0A8634 makes one).
struct TUnk7F0A8010Iterator {
    TUnk7F0A8010Iterator() {}
    TUnk7F0A8010Iterator(TUnk7F0A8010 *a_pList, TINT a_iIndex) : m_iIndex(a_iIndex), m_pList(a_pList) {}
    // User-declared: the iterator is returned through a hidden pointer
    // argument with no `crclr` at the call (a plain struct return has one).
    TUnk7F0A8010Iterator(const TUnk7F0A8010Iterator &a_rcOther) : m_iIndex(a_rcOther.m_iIndex), m_pList(a_rcOther.m_pList) {}

    TINT m_iIndex;          // 0x0
    TUnk7F0A8010 *m_pList;  // 0x4
};

class TUnk7F0A8010 {
public:
    TUnk7F0A8010(APlayerEntity *a_pPlayer);

    // fn_7F0A806C: the destructor with its in-charge flag (3 deletes the
    // object); the player calls it directly.
    void Unk7F0A806C(TINT a_iFlags);
    // Adds a_pTarget (fn_7F0A8094).
    void Unk7F0A8094(ANTCharEntity *a_pTarget);
    // Looks for a_pTarget (fn_7F0A80D0); returns its entry.
    void *Unk7F0A80D0(ANTCharEntity *a_pTarget) __asm__("fn_7F0A80D0");
    void Unk7F0A8144(ANTWorldEntity *a_pOwner);
    // The number of entries.
    TINT Unk7F0A7104();

    // The rest of the unit: the entry made for a target and the slots'
    // positions (fn_7F0A81DC puts them in a fan around the player).
    void Unk7F0A81DC() __asm__("fn_7F0A81DC");
    TUnk7F0A8010Entry *Unk7F0A8614();
    // An iterator at a_iIndex. Not a constructor: the call returns nothing
    // in r3, so the caller sets r3 before r4 (fn_7F0A8144).
    TUnk7F0A8010Iterator Unk7F0A8634(TINT a_iIndex);
    // Takes an entry out and moves the later ones down (fn_7F0A8644);
    // returns an iterator to the same index.
    TUnk7F0A8010Iterator Unk7F0A8644(const TUnk7F0A8010Iterator &a_rcIterator) __asm__("fn_7F0A8644");
    // The entries' address as a value: fn_7F0A81DC's second loop adds the
    // index to it (kept in a register) and reads the position at +0x10.
    TUnk7F0A8010Entry *GetEntries() { return m_aEntries; }

    TINT m_iUnk00;                 // 0x0: the number of entries
    TUINT8 m_aUnk04[0xC];          // 0x4..0xF
    TUnk7F0A8010Entry m_aEntries[4]; // 0x10
    APlayerEntity *m_pPlayer;      // 0x90
    TUINT8 m_aUnk94[0xC];          // 0x94..0x9F
};

#endif
