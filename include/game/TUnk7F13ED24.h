#ifndef GAME_TUNK7F13ED24_H
#define GAME_TUNK7F13ED24_H

#include "toshi/T2SList.h"
#include "toshi/TString8.h"

class ANTWorldEntity;
class TUnk7F069E78;

// A target of TUnk7F13ED24 (0x14 bytes): the entity, or the name of the
// entity still to be found. The nodes come from a free list of 0x80 made
// when it is first empty (game/Unk7F13ED24.cpp).
class TUnk7F13F218Node : public T2SList<TUnk7F13F218Node>::Node {
public:
    TUnk7F13F218Node() : m_pUnk4(TNULL), m_strName("") {}

    ANTWorldEntity *m_pUnk4; // 0x4
    TString8 m_strName;      // 0x8
};

// The targets of a trigger (8 bytes, a list at 0 and its vtable pointer at
// 4): the entities a trigger, a door or an enemy passes its events to,
// read from the "Target", "ExtraTargets" and "SpecialTarget" properties.
// AEnemy and the world props have it as a later base. Its vtable is
// lbl_8007A828. The code is in game/Unk7F13ED24.cpp.
class TUnk7F13ED24 {
public:
    typedef T2SList<TUnk7F13F218Node> List;

    TUnk7F13ED24() __asm__("fn_7F13ED24");
    virtual ~TUnk7F13ED24();                           // slot 1
    // Slot 2 has the name of ANTWorldEntity's slot 34: AEnemy and the props
    // put one function in both slots, so one override covers both. Reads
    // the targets' names.
    virtual void Unk7F0828CC(TUnk7F069E78 *a_pProperties) __asm__("fn_7F13EDB8"); // slot 2

    // Returns the name of the target at a_iIndex (empty when there is none).
    TString8 Unk7F13EF18(TINT a_iIndex) __asm__("fn_7F13EF18");
    // Adds a target holding a_pEntity (TFALSE for none).
    TBOOL Unk7F13EFD0(ANTWorldEntity *a_pEntity) __asm__("fn_7F13EFD0");
    // Sets the entity of the target at a_iIndex.
    void Unk7F13F020(ANTWorldEntity *a_pEntity, TINT a_iIndex) __asm__("fn_7F13F020");
    // Forgets every target.
    void Unk7F13F060() __asm__("fn_7F13F060");
    // The entity of the first target (TNULL when there are none).
    ANTWorldEntity *Unk7F13F218() __asm__("fn_7F13F218");
    // Passes a_pEntity to each target's entity (its slot 43).
    void Unk7F13F230(ANTWorldEntity *a_pEntity) __asm__("fn_7F13F230");

    List m_oList; // 0x0
};

#endif
