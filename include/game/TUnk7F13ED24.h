#ifndef GAME_TUNK7F13ED24_H
#define GAME_TUNK7F13ED24_H

#include "toshi/T2SList.h"
#include "toshi/TString8.h"

// A base class with a list at 0 and its vtable pointer at 4 (8 bytes); its
// unit, game/Unk7F13ED24.cpp, is not decompiled yet. AEnemy and the
// world props have it as a later base. Its destructor (fn_7F13ED3C)
// moves the list's nodes onto the free list in lbl_80197400. Its vtable is
// lbl_8007A828 (two slots).
class TUnk7F13F218Node : public T2SList<TUnk7F13F218Node>::Node {
public:
    class ANTWorldEntity *m_pUnk4; // 0x4
};

class TUnk7F13ED24 {
public:
    TUnk7F13ED24() __asm__("fn_7F13ED24");
    virtual ~TUnk7F13ED24();                           // slot 1
    // Slot 2 has the name of ANTWorldEntity's slot 34: AEnemy and the props
    // put one function in both slots, so one override covers both.
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties) __asm__("fn_7F13EDB8"); // slot 2

    // The entity of the list's first node (0 when the list is empty).
    class ANTWorldEntity *Unk7F13F218() __asm__("fn_7F13F218");
    // Walks the list and passes a_pEntity to each node's entity.
    void Unk7F13F230(class ANTWorldEntity *a_pEntity) __asm__("fn_7F13F230");
    // Adds a node holding a_pEntity to the list (fn_7F13EFD0).
    TBOOL Unk7F13EFD0(class ANTWorldEntity *a_pEntity) __asm__("fn_7F13EFD0");

    // Returns the list node's string by value (r3 is its return slot).
    TString8 Unk7F13EF18(TINT a_iIndex) __asm__("fn_7F13EF18");
    // Writes the entity pointer into the node at the given index.
    void Unk7F13F020(class ANTWorldEntity *a_pEntity, TINT a_iIndex) __asm__("fn_7F13F020");

    T2GenericSList m_oList; // 0x0
};

#endif
